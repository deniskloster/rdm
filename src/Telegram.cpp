// ---------------------------------------------------------------------------
// Telegram - mailing notifications through a Telegram bot. See Telegram.h.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <System.IniFiles.hpp>
#include "httpsend.hpp"
#include "blcksock.hpp"
#include "Telegram.h"

#pragma package(smart_init)

namespace telegram {
namespace {

String IniPath() {
	return ExtractFileDir(ParamStr(0)) + "\\Options.ini";
}

String Json(const String &s) {
	String out = "\"";
	for (int i = 1; i <= s.Length(); i++) {
		wchar_t c = s[i];
		switch (c) {
		case L'"': out += "\\\""; break;
		case L'\\': out += "\\\\"; break;
		case L'\n': out += "\\n"; break;
		case L'\r': break;
		case L'\t': out += "\\t"; break;
		default:
			if (c < 0x20)
				out += "\\u" + IntToHex((int)c, 4);
			else
				out += String(&c, 1);
		}
	}
	return out + "\"";
}

// "description":"..." from a Telegram answer.
String Description(const String &answer) {
	int p = answer.Pos("\"description\":\"");
	if (p == 0)
		return String();
	String rest = answer.SubString(p + 15, answer.Length());
	String out;
	for (int i = 1; i <= rest.Length(); i++) {
		wchar_t c = rest[i];
		if (c == L'\\' && i < rest.Length()) {
			wchar_t e = rest[++i];
			out += String(&e, 1);
			continue;
		}
		if (c == L'"')
			break;
		out += String(&c, 1);
	}
	return out;
}

struct Proxy {
	String scheme, host, port, user, password;
};

bool ParseProxy(const String &text, Proxy &p, String &error) {
	String s = text.Trim();
	p.scheme = "socks5";
	int sep = s.Pos("://");
	if (sep > 0) {
		p.scheme = s.SubString(1, sep - 1).LowerCase();
		s = s.SubString(sep + 3, s.Length());
	}
	if (p.scheme == "socks")
		p.scheme = "socks5";
	if (p.scheme == "https")
		p.scheme = "http";
	if (p.scheme != "socks5" && p.scheme != "socks4" && p.scheme != "http") {
		error = "proxy type " + p.scheme + " is not supported";
		return false;
	}
	int at = s.LastDelimiter("@");
	if (at > 0) {
		String cred = s.SubString(1, at - 1);
		s = s.SubString(at + 1, s.Length());
		int colon = cred.Pos(":");
		p.user = colon > 0 ? cred.SubString(1, colon - 1) : cred;
		p.password = colon > 0 ? cred.SubString(colon + 1, cred.Length()) : String();
	}
	while (s.Length() > 0 && s[s.Length()] == L'/')
		s.Delete(s.Length(), 1);
	int colon = s.LastDelimiter(":");
	if (colon > 0) {
		p.host = s.SubString(1, colon - 1);
		p.port = s.SubString(colon + 1, s.Length());
	}
	else {
		p.host = s;
		p.port = p.scheme == "http" ? "8080" : "1080";
	}
	if (p.host.IsEmpty() || StrToIntDef(p.port, 0) <= 0) {
		error = "proxy address is not host:port";
		return false;
	}
	return true;
}

class TSendThread : public TThread {
	Config FConfig;
	String FText;
	TDone FDone;
	bool FOk;
	String FError;

	void __fastcall Finish() {
		if (FDone)
			FDone(FOk, FError);
	}

protected:
	void __fastcall Execute() {
		FOk = Send(FConfig, FText, FError);
		if (FDone)
			Synchronize(&Finish);
	}

public:
	__fastcall TSendThread(const Config &cfg, const String &text, TDone done)
		: TThread(true), FConfig(cfg), FText(text), FDone(done), FOk(false) {
		FreeOnTerminate = true;
	}
};

} // namespace

Config Load() {
	Config c;
	c.enabled = false;
	c.onStart = true;
	c.onFinish = true;
	c.onProgress = false;
	c.progressMinutes = 30;
	try {
		TIniFile *ini = new TIniFile(IniPath());
		try {
			c.enabled = ini->ReadBool("Telegram", "Enabled", false);
			c.token = ini->ReadString("Telegram", "Token", "").Trim();
			c.chatId = ini->ReadString("Telegram", "ChatId", "").Trim();
			c.proxy = ini->ReadString("Telegram", "Proxy", "").Trim();
			c.onStart = ini->ReadBool("Telegram", "OnStart", true);
			c.onFinish = ini->ReadBool("Telegram", "OnFinish", true);
			c.onProgress = ini->ReadBool("Telegram", "OnProgress", false);
			c.progressMinutes = ini->ReadInteger("Telegram", "ProgressMinutes", 30);
		}
		__finally {
			delete ini;
		}
	}
	catch (...) {
		// unreadable Options.ini: notifications off
	}
	if (c.progressMinutes < 1)
		c.progressMinutes = 1;
	return c;
}

void Save(const Config &c) {
	TIniFile *ini = new TIniFile(IniPath());
	try {
		ini->WriteBool("Telegram", "Enabled", c.enabled);
		ini->WriteString("Telegram", "Token", c.token);
		ini->WriteString("Telegram", "ChatId", c.chatId);
		ini->WriteString("Telegram", "Proxy", c.proxy);
		ini->WriteBool("Telegram", "OnStart", c.onStart);
		ini->WriteBool("Telegram", "OnFinish", c.onFinish);
		ini->WriteBool("Telegram", "OnProgress", c.onProgress);
		ini->WriteInteger("Telegram", "ProgressMinutes", c.progressMinutes);
	}
	__finally {
		delete ini;
	}
}

bool Ready(const Config &c) {
	return c.enabled && !c.token.IsEmpty() && !c.chatId.IsEmpty();
}

String Html(const String &text) {
	String out = StringReplace(text, "&", "&amp;", TReplaceFlags() << rfReplaceAll);
	out = StringReplace(out, "<", "&lt;", TReplaceFlags() << rfReplaceAll);
	return StringReplace(out, ">", "&gt;", TReplaceFlags() << rfReplaceAll);
}

bool Send(const Config &cfg, const String &html, String &error) {
	error = "";
	if (cfg.token.IsEmpty() || cfg.chatId.IsEmpty()) {
		error = "bot token or chat ID is empty";
		return false;
	}
	Proxy proxy;
	bool useProxy = !cfg.proxy.IsEmpty();
	if (useProxy && !ParseProxy(cfg.proxy, proxy, error))
		return false;

	THTTPSend *http = new THTTPSend;
	try {
		http->Timeout = 20000;
		http->Sock->ConnectionTimeout = http->Timeout; // connect and TLS too
		if (useProxy) {
			if (proxy.scheme == "http") {
				http->ProxyHost = proxy.host;
				http->ProxyPort = proxy.port;
				http->ProxyUser = proxy.user;
				http->ProxyPass = proxy.password;
			}
			else {
				http->Sock->SocksIP = proxy.host;
				http->Sock->SocksPort = proxy.port;
				http->Sock->SocksUsername = proxy.user;
				http->Sock->SocksPassword = proxy.password;
				http->Sock->SocksType = proxy.scheme == "socks4" ?
					Blcksock::TSocksType::ST_Socks4 : Blcksock::TSocksType::ST_Socks5;
				http->Sock->SocksResolver = true;
			}
		}
		String json = "{\"chat_id\":" + Json(cfg.chatId) + ",\"text\":" + Json(html) +
			",\"parse_mode\":\"HTML\",\"disable_web_page_preview\":true}";
		UTF8String body = UTF8String(json);
		http->MimeType = "application/json";
		http->Document->Write(body.c_str(), body.Length());

		String url = "https://api.telegram.org/bot" + cfg.token + "/sendMessage";
		bool sent = http->HTTPMethod("POST", url);

		String answer;
		if (http->Document->Size > 0) {
			UTF8String raw;
			raw.SetLength((int)http->Document->Size);
			http->Document->Position = 0;
			http->Document->Read(raw.c_str(), (int)http->Document->Size);
			answer = UTF8ToString(raw.c_str());
		}
		if (!sent || http->ResultCode == 0) {
			error = "no connection to api.telegram.org";
			String why = http->Sock->LastErrorDesc;
			if (!why.IsEmpty())
				error += ": " + why;
			return false;
		}
		if (http->ResultCode != 200 || answer.Pos("\"ok\":true") == 0) {
			String desc = Description(answer);
			error = "Telegram " + IntToStr(http->ResultCode) +
				(desc.IsEmpty() ? String() : ": " + desc);
			return false;
		}
		return true;
	}
	__finally {
		delete http;
	}
}

void SendAsync(const Config &cfg, const String &html, TDone done) {
	TSendThread *t = new TSendThread(cfg, html, done);
	t->Start();
}

} // namespace telegram
