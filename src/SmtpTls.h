// ---------------------------------------------------------------------------
// SmtpTls - the start of an SMTP session with TLS: connect, TLS right away
// ("SSL: yes" servers), greeting, EHLO/HELO, STARTTLS by the TLS profile and
// the plain-text retry when STARTTLS fails. Used by both send functions, the
// "Check" page of the TLS settings and /uishots tlstest.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#ifndef SmtpTlsH
#define SmtpTlsH

#include <System.hpp>
#include <functional>
#include <memory>
#include <vector>
#include <blcksock.hpp>
#include "TlsCore.h"
#include "SmtpDialog.h"

enum SmtpOpenResult {
	SmtpOpenOk,
	SmtpOpenConnectError,  // TCP/proxy/implicit TLS failed: try again later
	SmtpOpenTlsRefused,    // the TLS rule of the profile forbids going on
	SmtpOpenProtocolError  // the server answered with an error
};

struct SmtpOpenParams {
	Blcksock::TTCPBlockSocket *tcp;
	std::shared_ptr<tlscore::Context> tls; // NULL = never encrypt
	String host;
	String port;
	bool implicitTls;   // TLS right after connect (SMTP server "SSL: yes")
	int heloMode;       // 0 = none, 1 = HELO, 2 = EHLO
	String heloName;
	String certName;    // self-signed client certificate name, "" = none
	String proxyKey;    // "" for a direct connection
	int timeout;        // ms
	bool verbose;       // log every step (test send, check)
	bool inspect;       // check the server certificate for the report
	std::function<void(const String&)> log; // may be empty
	SmtpOpenParams() : tcp(NULL), implicitTls(false), heloMode(2), timeout(40000),
		verbose(false), inspect(false) {
	}
};

struct SmtpOpenInfo {
	bool encrypted;       // the session is under TLS now
	bool startTlsOffered; // EHLO listed STARTTLS
	bool fellBack;        // STARTTLS failed, reconnected without it
	String reason;        // why TLS failed or was refused
	String greeting;
	String ehloReply;
	tlscore::Info tls;    // handshake details when encrypted
	SmtpOpenInfo() : encrypted(false), startTlsOffered(false), fellBack(false) {
	}
};

// reply: the last server answer, or the reason of the failure.
SmtpOpenResult SmtpOpen(const SmtpOpenParams &p, SmtpOpenInfo &info,
	String &reply);
// A whole SMTP reply, all "250-" lines up to the "250 " line.
String SmtpReadReply(Blcksock::TTCPBlockSocket *tcp, int timeout);
int SmtpCode(const String &reply);
// ConnectError -> the send loop retries (errorConnect); others are send errors.
bool SmtpErrorIsConnect(SmtpOpenResult r);

// One message by the campaign SMTP dialog: connect (TLS right away for
// "SSL: yes"), run the dialog, on a failed STARTTLS reconnect and run it
// without TLS when the profile allows, close the connection.
struct SmtpSendParams : SmtpOpenParams {
	std::shared_ptr<const std::vector<smtpdialog::Step> > dialog;
	smtpdialog::Vars vars;
	std::function<bool()> cancelled; // "Stop" pressed (checked in sleep steps)
	bool logAll;                     // "Test": every line; "Start": errors only
	bool forceHelo;                  // the server list says HELO
	SmtpSendParams() : logAll(false), forceHelo(false) {
	}
};

struct SmtpSendResult {
	bool connectError;          // could not connect: try again (next proxy)
	smtpdialog::Result dialog;  // outcome, per-recipient replies
	String reply;               // the reply or reason for the log and filters
	bool encrypted;
	String tlsLine;             // "TLSv1.3, cipher, group" when encrypted
	SmtpSendResult() : connectError(false), encrypted(false) {
	}
};

SmtpSendResult SmtpSendMessage(SmtpSendParams &p);

#endif
