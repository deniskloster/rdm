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

SmtpOpenResult Attempt(const SmtpOpenParams &p, SmtpOpenInfo &info,
	String &reply, bool plainOnly) {
	const tlsprofile::Profile *prof = p.tls ? &p.tls->GetProfile() : NULL;
	int rule = prof ? prof->startTls : tlsprofile::StartTlsNever;
	info.encrypted = false;
	info.startTlsOffered = false;
	p.tcp->CloseSocket();
	p.tcp->SSLDoShutdown();
	p.tcp->LineBuffer = ""; // nothing from the previous connection
	if (p.verbose)
		Log(p, tr("Соединяемся с сервером"));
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

} // namespace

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
