// ---------------------------------------------------------------------------
// Telegram - mailing notifications through a Telegram bot.
//
// Messages go to https://api.telegram.org/bot<token>/sendMessage with Synapse
// (HTTPS over the bundled OpenSSL), directly or through a proxy:
//   socks5://[user:password@]host:port   (host:port alone means SOCKS5)
//   socks4://host:port
//   http://[user:password@]host:port
// With SOCKS the proxy resolves api.telegram.org, so it works where the name
// or the address is blocked.
//
// Settings live in Options.ini, section [Telegram]:
//   Enabled, Token, ChatId, Proxy, OnStart, OnFinish, OnProgress, ProgressMinutes
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#ifndef TelegramH
#define TelegramH

#include <System.hpp>

namespace telegram {

struct Config {
	bool enabled;
	String token;
	String chatId;
	String proxy;
	bool onStart;
	bool onFinish;
	bool onProgress;
	int progressMinutes;
};

Config Load();
void Save(const Config &cfg);

// true when the bot token and the chat are filled in and sending is on.
bool Ready(const Config &cfg);

// Escapes <, > and & for parse_mode=HTML.
String Html(const String &text);

// Sends one message and waits for the answer (up to ~30 s). Returns false and
// a readable reason on failure. Call it from a worker thread.
bool Send(const Config &cfg, const String &html, String &error);

typedef void __fastcall (__closure *TDone)(bool ok, const String error);

// Sends in a background thread. done, when given, runs in the main thread.
void SendAsync(const Config &cfg, const String &html, TDone done = NULL);

} // namespace telegram

#endif
