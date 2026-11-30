// ---------------------------------------------------------------------------
// SmtpTls - see SmtpTls.h.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "SmtpTls.h"
#include "TlsSocket.h"
#include "Lang.h"

#pragma package(smart_init)

namespace {

const String kCrLf = "\r\n";

void Log(const SmtpOpenParams &p, const String &text) {
	if (p.log)
		p.log(text);
}

bool Offers(const String &ehlo, const String &word) {
	TStringList *lines = new TStringList;
	lines->Text = ehlo;
	bool found = false;
	for (int i = 0; i < lines->Count && !found; i++) {
		String l = lines->Strings[i].Trim().UpperCase();
		if (l.Length() > 4 && l.SubString(5, l.Length()).Trim() == word)
			found = true;
	}
	delete lines;
	return found;
}

String TlsLine(const tlscore::Info &i) {
	String s = String(i.version.c_str()) + ", " + String(i.cipher.c_str());
	if (!i.group.empty())
		s += ", " + String(i.group.c_str());
	if (i.resumed)
		s += ", " + tr("сессия повторена");
	return s;
}

bool StartTls(const SmtpOpenParams &p, SmtpOpenInfo &info, String &reason) {
	TRdmSsl *ssl = tlssocket::Of(p.tcp);
	if (!ssl || !p.tls) {
		reason = tr("TLS недоступен") + " " + tlssocket::InitError();
		return false;
	}
	ssl->Attach(p.tls, p.host, p.proxyKey + "|" + p.host + ":" + p.port,
		p.certName, p.timeout, p.inspect, !p.proxyKey.IsEmpty());
	p.tcp->SSLDoConnect();
	info.tls = ssl->ConnInfo();
	if (p.tcp->LastError != 0) {
		reason = ssl->TlsError();
		if (reason.IsEmpty())
			reason = p.tcp->LastErrorDesc;
		return false;
	}
	info.encrypted = true;
	return true;
}

// Connect and, for "SSL: yes" servers, TLS right away.
SmtpOpenResult Connect(const SmtpOpenParams &p, SmtpOpenInfo &info,
	String &reply) {
	info.encrypted = false;
	info.startTlsOffered = false;
	p.tcp->CloseSocket();
	p.tcp->SSLDoShutdown();
	p.tcp->LineBuffer = ""; // nothing from the previous connection
	if (p.verbose)
		Log(p, tr("Соединяемся с сервером"));
	p.tcp->ConnectionTimeout = p.timeout; // Synapse RDM patch
	p.tcp->Connect(p.host, p.port);
	if (p.tcp->LastError != 0) {
		reply = p.tcp->LastErrorDesc;
		return SmtpOpenConnectError;
	}
	if (p.implicitTls) {
		if (p.verbose)
			Log(p, tr("Поднимаем ssl соединение"));
		String why;
		if (!StartTls(p, info, why)) {
			reply = why;
			info.reason = why;
			Log(p, tr("TLS не поднялся: ") + why);
			// The handshake itself worked and the certificate was refused by
			// the profile: retrying the same server would never help.
			return info.tls.version.empty() ? SmtpOpenConnectError :
				SmtpOpenTlsRefused;
		}
		if (p.verbose)
			Log(p, "TLS: " + TlsLine(info.tls));
	}
	if (p.verbose)
		Log(p, tr("Подключено"));
	return SmtpOpenOk;
}

SmtpOpenResult Attempt(const SmtpOpenParams &p, SmtpOpenInfo &info,
	String &reply, bool plainOnly) {
	const tlsprofile::Profile *prof = p.tls ? &p.tls->GetProfile() : NULL;
	int rule = prof ? prof->startTls : tlsprofile::StartTlsNever;
	SmtpOpenResult connected = Connect(p, info, reply);
	if (connected != SmtpOpenOk)
		return connected;
	reply = SmtpReadReply(p.tcp, p.timeout);
	info.greeting = reply;
	if (p.tcp->LastError != 0)
		return SmtpOpenProtocolError;
	if (p.verbose)
		Log(p, tr("Сервер: ") + reply);
	bool wantTls = !p.implicitTls && !plainOnly && rule != tlsprofile::StartTlsNever;
	if (p.heloMode == 2) {
		String cmd = "EHLO " + p.heloName;
		if (p.verbose)
			Log(p, tr("Клиент: ") + cmd);
		p.tcp->SendString(AnsiString(cmd + kCrLf));
		reply = SmtpReadReply(p.tcp, p.timeout);
		info.ehloReply = reply;
		if (p.tcp->LastError != 0 || SmtpCode(reply) != 250)
			return SmtpOpenProtocolError;
		if (p.verbose)
			Log(p, tr("Сервер: ") + reply);
		info.startTlsOffered = Offers(reply, "STARTTLS");
		if (wantTls && info.startTlsOffered) {
			if (p.verbose)
				Log(p, tr("Клиент: ") + "STARTTLS");
			p.tcp->SendString("STARTTLS\r\n");
			String answer = SmtpReadReply(p.tcp, p.timeout);
			String why;
			bool ok = p.tcp->LastError == 0 && SmtpCode(answer) == 220;
			if (!ok)
				why = tr("сервер ответил на STARTTLS: ") + answer.Trim();
			// Bytes after "220" came before TLS and could be forged: they must
			// never be read as if they were encrypted.
			else if (!p.tcp->LineBuffer.IsEmpty() || p.tcp->WaitingDataEx() > 0) {
				ok = false;
				why = tr("сервер прислал данные до начала TLS");
			}
			else if (!StartTls(p, info, why))
				ok = false;
			if (!ok) {
				info.reason = why;
				if (rule == tlsprofile::StartTlsIfOffered && prof->fallbackPlain) {
					Log(p, tr("STARTTLS не удался (") + why +
						tr("), отправляем без шифрования"));
					info.fellBack = true;
					SmtpOpenResult r = Attempt(p, info, reply, true);
					info.fellBack = true;
					info.reason = why;
					return r;
				}
				Log(p, tr("STARTTLS не удался: ") + why);
				reply = why;
				return SmtpOpenTlsRefused;
			}
			if (p.verbose)
				Log(p, "TLS: " + TlsLine(info.tls));
			cmd = "EHLO " + p.heloName;
			if (p.verbose)
				Log(p, tr("Клиент: ") + cmd);
			p.tcp->SendString(AnsiString(cmd + kCrLf));
			reply = SmtpReadReply(p.tcp, p.timeout);
			info.ehloReply = reply;
			if (p.tcp->LastError != 0 || SmtpCode(reply) != 250)
				return SmtpOpenProtocolError;
			if (p.verbose)
				Log(p, tr("Сервер: ") + reply);
		}
		else if (wantTls && rule == tlsprofile::StartTlsRequired) {
			reply = tr("сервер не поддерживает STARTTLS");
			info.reason = reply;
			Log(p, tr("STARTTLS не удался: ") + reply);
			return SmtpOpenTlsRefused;
		}
	}
	else {
		if (p.heloMode == 1) {
			String cmd = "HELO " + p.heloName;
			if (p.verbose)
				Log(p, tr("Клиент: ") + cmd);
			p.tcp->SendString(AnsiString(cmd + kCrLf));
			reply = SmtpReadReply(p.tcp, p.timeout);
			if (p.tcp->LastError != 0 || SmtpCode(reply) != 250)
				return SmtpOpenProtocolError;
			if (p.verbose)
				Log(p, tr("Сервер: ") + reply);
		}
		if (wantTls && rule == tlsprofile::StartTlsRequired) {
			reply = tr("STARTTLS требует EHLO, а выбран HELO");
			info.reason = reply;
			Log(p, tr("STARTTLS не удался: ") + reply);
			return SmtpOpenTlsRefused;
		}
	}
	return SmtpOpenOk;
}

std::string Bytes(const String &s) {
	AnsiString a = s;
	return std::string(a.c_str(), a.Length());
}

String Text(const std::string &s) {
	return String(AnsiString(s.c_str(), (int)s.size()));
}

// The campaign dialog over the socket of a send thread.
class SocketTransport : public smtpdialog::Transport {
public:
	SocketTransport(const SmtpSendParams &p, SmtpOpenInfo &info) : p_(p),
		info_(info) {
	}

	String Why() const {
		return why_;
	}

	bool Write(const std::string &bytes) override {
		p_.tcp->SendString(AnsiString(bytes.data(), (int)bytes.size()));
		return p_.tcp->LastError == 0;
	}

	bool ReadReply(std::string &reply) override {
		String r = SmtpReadReply(p_.tcp, p_.timeout);
		if (p_.tcp->LastError != 0)
			return false;
		reply = Bytes(r);
		return true;
	}

	smtpdialog::TlsOutcome StartTls(std::string &reply, std::string &why)
		override {
		p_.tcp->SendString("STARTTLS\r\n");
		String answer = SmtpReadReply(p_.tcp, p_.timeout);
		reply = Bytes(answer);
		if (p_.logAll && !answer.IsEmpty())
			::Log(p_, tr("Сервер: ") + answer);
		if (p_.tcp->LastError != 0 || SmtpCode(answer) != 220) {
			why_ = tr("сервер ответил на STARTTLS: ") + answer.Trim();
			why = Bytes(why_);
			return smtpdialog::TlsServerRefused;
		}
		// Bytes after "220" came before TLS and could be forged: they must
		// never be read as if they were encrypted.
		if (!p_.tcp->LineBuffer.IsEmpty() || p_.tcp->WaitingDataEx() > 0) {
			why_ = tr("сервер прислал данные до начала TLS");
			why = Bytes(why_);
			return smtpdialog::TlsFailed;
		}
		if (!::StartTls(p_, info_, why_)) {
			why = Bytes(why_);
			return smtpdialog::TlsFailed;
		}
		if (p_.logAll)
			::Log(p_, "TLS: " + TlsLine(info_.tls));
		return smtpdialog::TlsOk;
	}

	void Pause(int ms) override {
		DWORD start = GetTickCount();
		while ((int)(GetTickCount() - start) < ms && !Cancelled())
			::Sleep(ms - (int)(GetTickCount() - start) > 250 ? 250 :
				ms - (int)(GetTickCount() - start));
	}

	bool Cancelled() override {
		return p_.cancelled ? p_.cancelled() : false;
	}

	void Log(bool fromClient, const std::string &text) override {
		if (!p_.logAll)
			return;
		if (!fromClient)
			::Log(p_, tr("Сервер: ") + Text(text));
		else if (text.size() > 5000)
			::Log(p_, tr("Клиент: (длинный заголовок)"));
		else
			::Log(p_, tr("Клиент: ") + Text(text));
	}

private:
	const SmtpSendParams &p_;
	SmtpOpenInfo &info_;
	String why_;
};

String TlsWhyText(const std::string &code, const String &why) {
	if (code == "no-starttls")
		return tr("сервер не поддерживает STARTTLS");
	if (code == "not-encrypted")
		return tr("соединение не зашифровано, а профиль TLS требует шифрования");
	return why;
}

} // namespace

SmtpSendResult SmtpSendMessage(SmtpSendParams &p) {
	SmtpSendResult res;
	const tlsprofile::Profile *prof = p.tls ? &p.tls->GetProfile() : NULL;
	int rule = prof ? prof->startTls : tlsprofile::StartTlsNever;
	smtpdialog::Options o;
	o.tls = rule == tlsprofile::StartTlsRequired ? smtpdialog::TlsRequired :
		rule == tlsprofile::StartTlsIfOffered ? smtpdialog::TlsIfOffered :
		smtpdialog::TlsNever;
	o.fallbackPlain = prof ? prof->fallbackPlain : false;
	o.alreadyTls = p.implicitTls;
	smtpdialog::Vars v = p.vars;
	v.forceHelo = p.forceHelo;
	if (!p.tcp || !p.dialog) {
		res.connectError = true;
		res.reply = "SMTP dialog error";
		return res;
	}
	for (int attempt = 0; attempt < 2; attempt++) {
		SmtpOpenInfo info;
		String reply;
		try {
			SmtpOpenResult c = Connect(p, info, reply);
			if (c == SmtpOpenConnectError) {
				res.connectError = true;
				res.reply = reply;
				break;
			}
			if (c != SmtpOpenOk) {
				res.dialog.outcome = smtpdialog::OutTlsRefused;
				res.reply = reply;
				break;
			}
			SocketTransport t(p, info);
			res.dialog = smtpdialog::Run(*p.dialog, v, o, t);
			res.encrypted = res.dialog.encrypted;
			if (res.encrypted)
				res.tlsLine = TlsLine(info.tls);
			switch (res.dialog.outcome) {
			case smtpdialog::OutNeedPlainRetry:
				Log(p, tr("STARTTLS не удался (") + t.Why() +
					tr("), отправляем без шифрования"));
				o.tls = smtpdialog::TlsNever;
				continue;
			case smtpdialog::OutTlsRefused:
				res.reply = TlsWhyText(res.dialog.tlsWhy, t.Why());
				Log(p, tr("STARTTLS не удался: ") + res.reply);
				break;
			case smtpdialog::OutNetwork:
				res.reply = IntToStr(p.tcp->LastError) + " " + p.tcp->LastErrorDesc;
				break;
			default:
				res.reply = Text(res.dialog.reply);
				break;
			}
			break;
		}
		catch (Exception &e) {
			res.connectError = true;
			res.reply = e.Message;
			break;
		}
		catch (...) {
			res.connectError = true;
			res.reply = "SMTP/TLS error";
			break;
		}
	}
	// Do not keep the connection (Exim-like dialogs leave QUIT unanswered).
	p.tcp->CloseSocket();
	p.tcp->SSLDoShutdown();
	return res;
}

String SmtpReadReply(Blcksock::TTCPBlockSocket *tcp, int timeout) {
	String all;
	for (int i = 0; i < 200; i++) {
		String line = tcp->RecvString(timeout);
		if (tcp->LastError != 0)
			break;
		if (!all.IsEmpty())
			all += "\r\n";
		all += line;
		if (line.Length() < 4 || line[4] != L'-')
			break;
	}
	return all;
}

int SmtpCode(const String &reply) {
	if (reply.Length() < 3)
		return 0;
	return StrToIntDef(reply.SubString(1, 3), 0);
}

bool SmtpErrorIsConnect(SmtpOpenResult r) {
	return r == SmtpOpenConnectError;
}

SmtpOpenResult SmtpOpen(const SmtpOpenParams &p, SmtpOpenInfo &info,
	String &reply) {
	info = SmtpOpenInfo();
	if (!p.tcp)
		return SmtpOpenConnectError;
	try {
		return Attempt(p, info, reply, false);
	}
	catch (Exception &e) {
		reply = e.Message;
		return SmtpOpenConnectError;
	}
	catch (...) {
		reply = "SMTP/TLS error";
		return SmtpOpenConnectError;
	}
}
