// ---------------------------------------------------------------------------
// SmtpDialog - the SMTP dialog of a campaign: a JSON array of steps (what the
// client sends and which reply codes it waits for), its checks, the presets
// (Postfix, Exim, classic RDM) and running it over a transport.
// Pure C++ (no VCL): texts for the user are made by the caller from codes.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#ifndef SmtpDialogH
#define SmtpDialogH

#include <string>
#include <vector>

namespace smtpdialog {

enum Action { ActSend, ActExpect, ActStartTls, ActAuth, ActData, ActSleep };

struct Step {
	Action action;
	std::string raw;     // send: one command line, without CRLF
	int code;            // expect: 100..599
	int ms;              // sleep: 1..600000
	std::string method;  // auth: "login" or "plain"
	std::string comment;
	bool enabled;
	int line;            // line of the step in the JSON text (1-based)
	Step();
};

enum ProblemCode {
	PrNone, PrJson, PrNotArray, PrEmpty, PrNotObject, PrUnknownField,
	PrUnknownAction, PrMissingField, PrBadCode, PrBadMs, PrBadMethod,
	PrRawNewline, PrRawEmpty, PrUnknownMacro, PrNoData, PrManyData, PrNoRcpt,
	PrNoDataCommand, PrRepliesBeforeData, PrPendingBeforeTls, PrTlsWithoutEhlo,
	PrPendingBeforeAuth, PrExpectWithoutCommand, PrUnanswered, PrBadType
};

struct Problem {
	ProblemCode code;
	int step;            // 1-based step number, 0 = the whole text
	int line;            // 1-based line, 0 = unknown
	std::string detail;  // field, action, macro, command or parser message
	Problem();
};

// JSON text -> steps (syntax, field names and types, required fields).
bool Parse(const std::string &json, std::vector<Step> &steps, Problem &problem);
// Values and order of the steps. consumers (optional): for every send/data
// step the index of the expect step that checks its reply, -1 otherwise
// (for example a QUIT nobody waits for).
bool Validate(const std::vector<Step> &steps, Problem &problem,
	std::vector<int> *consumers = 0);
bool Load(const std::string &json, std::vector<Step> &steps, Problem &problem);
// One step per line, CRLF line ends.
std::string ToJson(const std::vector<Step> &steps);

struct Preset {
	std::string id;
	std::string json;
};
const std::vector<Preset> &Presets(); // postfix, exim, classic
bool PresetJson(const std::string &id, std::string &json);
// The commands RDM sent before 3.7: heloMode 0 = no greeting, 1 = HELO,
// 2 = EHLO (the "classic" preset).
std::string ClassicJson(int heloMode);
// Same steps (spacing and line breaks do not matter).
bool SameDialog(const std::string &a, const std::string &b);

// ---- running a dialog -----------------------------------------------------

enum TlsRule { TlsNever, TlsIfOffered, TlsRequired };
enum TlsOutcome { TlsOk, TlsServerRefused, TlsFailed };

// The connection the dialog talks over (a socket in RDM, a script in tests).
class Transport {
public:
	virtual ~Transport() {
	}
	virtual bool Write(const std::string &bytes) = 0; // false: socket error
	// A whole reply (all "250-" lines up to "250 "), lines joined by CRLF.
	virtual bool ReadReply(std::string &reply) = 0;
	// STARTTLS, its 220 (logged here), the check for data sent before TLS
	// and the handshake.
	virtual TlsOutcome StartTls(std::string &reply, std::string &why) = 0;
	virtual void Pause(int ms) = 0;
	virtual bool Cancelled() = 0;
	// Client lines (passwords already masked) and server replies.
	virtual void Log(bool fromClient, const std::string &text) = 0;
};

struct Vars {
	std::string helo, from;
	std::vector<std::string> to;   // recipient addresses of this message
	std::string payload;           // dot-stuffed message, ends with ".\r\n"
	size_t size;                   // message size for {{SIZE}}
	bool eightBit;                 // the message has bytes >= 0x80
	bool hasAccount;               // SMTP account: "auth" runs
	std::string login, password;
	bool forceHelo;                // the server list says HELO: EHLO -> HELO
	Vars();
};

struct Options {
	TlsRule tls;                   // the campaign TLS profile rule
	bool fallbackPlain;            // STARTTLS failed: send without TLS
	bool alreadyTls;               // TLS from the first byte ("SSL: yes")
	Options();
};

enum Outcome {
	OutSent,             // the server accepted the message
	OutNetwork,          // socket error or timeout
	OutRejected,         // a reply did not match
	OutAllRcptRejected,  // every recipient was refused
	OutTlsRefused,       // the TLS rule of the profile forbids going on
	OutNeedPlainRetry,   // STARTTLS failed: reconnect and run without TLS
	OutCancelled         // "Stop" during a sleep step
};

struct Result {
	Outcome outcome;
	int step;                      // 1-based step where it stopped, 0 = none
	std::string reply;             // the reply that stopped the dialog
	std::vector<int> rcptCodes;    // per recipient, 0 = no reply
	std::vector<std::string> rcptReplies;
	std::vector<bool> rcptAccepted; // per recipient: the expected code came
	bool encrypted;
	bool dataSent;                 // the message body was written
	bool accepted;                 // the server said 250 to the end of data
	std::string tlsWhy;            // why TLS failed ("no-starttls", ...)
	Result();
};

Result Run(const std::vector<Step> &steps, const Vars &v, const Options &o,
	Transport &t);
std::string ExpandMacros(const std::string &raw, const Vars &v,
	const std::string &to);
std::string Base64(const std::string &bytes);

} // namespace smtpdialog

#endif
