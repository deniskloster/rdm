// ---------------------------------------------------------------------------
// SMTP self-test: the campaign SMTP dialog (format, checks, presets, run on a
// scripted server), send logic (pause gate, recipient batches, campaign
// checks) and, on Windows, the MX lookup against live DNS.
//
//   smtp_selftest            (Mac: clang++ -std=c++17; VM: tests\build-tests.cmd)
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#include <cstdio>
#include <deque>
#include <set>
#include <string>
#include <vector>
#include <functional>
#include <mutex>
#include <thread>
#include "SmtpDialog.h"
#include "SendLogic.h"
#ifdef _WIN32
#include <windows.h>
#include <psapi.h>
#include "MxLookup.h"
#endif

using namespace smtpdialog;

static int failures = 0;

static void Expect(bool ok, const std::string &what) {
	std::printf("%s %s\n", ok ? "PASS" : "FAIL", what.c_str());
	if (!ok)
		failures++;
}

static void ExpectEq(const std::string &got, const std::string &want,
	const std::string &what) {
	Expect(got == want, what);
	if (got != want)
		std::printf("     got  %s\n     want %s\n", got.c_str(), want.c_str());
}

static void ExpectInt(long long got, long long want, const std::string &what) {
	Expect(got == want, what);
	if (got != want)
		std::printf("     got  %lld\n     want %lld\n", got, want);
}


static std::string Narrow(const std::wstring &w) {
	std::string s;
	for (size_t i = 0; i < w.size(); i++)
		s += w[i] < 128 ? (char)w[i] : '?';
	return s;
}

template <class T, class V> static bool Has(const std::vector<T> &v, V x) {
	for (size_t i = 0; i < v.size(); i++)
		if (v[i] == x)
			return true;
	return false;
}

// A dialog from a list of step objects, one per line.
static std::string Dlg(const std::vector<std::string> &rows) {
	std::string s = "[\r\n";
	for (size_t i = 0; i < rows.size(); i++)
		s += "  " + rows[i] + (i + 1 < rows.size() ? ",\r\n" : "\r\n");
	return s + "]\r\n";
}

// The shortest valid dialog with the step `extra` put before MAIL.
static std::vector<std::string> Base() {
	std::vector<std::string> r;
	r.push_back("{\"action\": \"expect\", \"code\": 220}");
	r.push_back("{\"action\": \"send\", \"raw\": \"EHLO {{HELO}}\"}");
	r.push_back("{\"action\": \"expect\", \"code\": 250}");
	r.push_back("{\"action\": \"send\", \"raw\": \"MAIL FROM:<{{FROM}}>\"}");
	r.push_back("{\"action\": \"expect\", \"code\": 250}");
	r.push_back("{\"action\": \"send\", \"raw\": \"RCPT TO:<{{TO}}>\"}");
	r.push_back("{\"action\": \"expect\", \"code\": 250}");
	r.push_back("{\"action\": \"send\", \"raw\": \"DATA\"}");
	r.push_back("{\"action\": \"expect\", \"code\": 354}");
	r.push_back("{\"action\": \"data\"}");
	r.push_back("{\"action\": \"expect\", \"code\": 250}");
	r.push_back("{\"action\": \"send\", \"raw\": \"QUIT\"}");
	return r;
}

static Problem LoadProblem(const std::string &json) {
	std::vector<Step> steps;
	Problem p;
	Load(json, steps, p);
	return p;
}

static void TestFormat() {
	std::vector<Step> steps;
	Problem p;
	std::string json;

	// Presets and the classic variants pass every check.
	Expect(Presets().size() == 3, "three presets");
	const char *ids[] = {"postfix", "exim", "classic"};
	for (int i = 0; i < 3; i++) {
		Expect(PresetJson(ids[i], json), std::string("preset exists ") + ids[i]);
		Expect(Load(json, steps, p), std::string("preset valid ") + ids[i]);
		ExpectEq(ToJson(steps), json, std::string("round trip ") + ids[i]);
	}
	Expect(!PresetJson("exchange", json), "unknown preset");
	for (int m = 0; m < 3; m++) {
		Expect(Load(ClassicJson(m), steps, p),
			"classic helo mode valid " + std::to_string(m));
	}

	// ClassicHeloValid: HELO has no extensions, so no starttls after it.
	Load(ClassicJson(1), steps, p);
	bool helo = false, tls = false;
	for (size_t i = 0; i < steps.size(); i++) {
		helo = helo || steps[i].raw == "HELO {{HELO}}";
		tls = tls || steps[i].action == ActStartTls;
	}
	Expect(helo && !tls, "classic HELO without starttls");
	Load(ClassicJson(0), steps, p);
	bool greet = false;
	for (size_t i = 0; i < steps.size(); i++)
		greet = greet || steps[i].raw.find("HELO") != std::string::npos ||
			steps[i].action == ActStartTls;
	Expect(!greet, "classic without greeting");
	PresetJson("classic", json);
	ExpectEq(ClassicJson(2), json, "classic preset is EHLO mode");

	// ParsesPresetPostfix
	PresetJson("postfix", json);
	Load(json, steps, p);
	ExpectInt((long long)steps.size(), 15, "postfix steps");
	ExpectEq(steps[5].raw, "MAIL FROM:<{{FROM}}> SIZE={{SIZE}} BODY=8BITMIME",
		"postfix MAIL");
	Expect(steps[4].action == ActAuth && steps[4].method == "login",
		"postfix auth login");
	Expect(steps[14].action == ActExpect && steps[14].code == 221,
		"postfix waits for 221");
	ExpectInt(steps[0].line, 2, "first step on line 2");
	PresetJson("exim", json);
	Load(json, steps, p);
	ExpectInt((long long)steps.size(), 14, "exim steps");
	ExpectEq(steps[5].raw, "MAIL FROM:<{{FROM}}> SIZE={{SIZE_PLUS}}", "exim MAIL");
	Expect(steps[4].method == "plain", "exim auth plain");
	Expect(steps[13].action == ActExpect && steps[13].code == 250,
		"exim leaves QUIT unanswered");
	PresetJson("classic", json);
	Load(json, steps, p);
	ExpectEq(steps[5].raw, "MAIL FROM: <{{FROM}}> SIZE={{SIZE}}", "classic MAIL");
	ExpectEq(steps[7].raw, "RCPT TO: <{{TO}}>", "classic RCPT");

	// Consumers: which expect checks each command.
	PresetJson("postfix", json);
	Load(json, steps, p);
	std::vector<int> consumers;
	Expect(Validate(steps, p, &consumers), "validate with consumers");
	ExpectInt(consumers[1], 2, "EHLO checked by step 3");
	ExpectInt(consumers[5], 8, "MAIL checked by step 9");
	ExpectInt(consumers[6], 9, "RCPT checked by step 10");
	ExpectInt(consumers[7], 10, "DATA checked by step 11");
	ExpectInt(consumers[11], 13, "end of data checked by step 14");
	ExpectInt(consumers[12], 14, "QUIT checked by step 15");
	PresetJson("exim", json);
	Load(json, steps, p);
	Validate(steps, p, &consumers);
	ExpectInt(consumers[12], -1, "exim QUIT not checked");

	// JsonErrorHasLine
	std::vector<std::string> rows = Base();
	std::string bad = Dlg(rows);
	size_t at = bad.find("}", bad.find("\"code\": 250")); // line 4, step 3
	bad.insert(at + 1, " x");
	p = LoadProblem(bad);
	Expect(p.code == PrJson && p.line == 4, "json error on line 4");
	{ // a missing comma at the end of line 4 is reported on line 4
		std::vector<std::string> r = Base();
		std::string text = Dlg(r);
		size_t end = text.find("},", text.find("\"code\": 250"));
		text.erase(end + 1, 1);
		p = LoadProblem(text);
		Expect(p.code == PrJson && p.line == 4 && p.detail == "comma-array",
			"missing comma: line of the step before it");
		text = Dlg(r);
		end = text.find("250}", text.find("\"code\": 250"));
		text.erase(end + 3, 1);
		p = LoadProblem(text);
		Expect(p.code == PrJson && p.line == 4 && p.detail == "key",
			"missing brace: line of the step before it");
		text = Dlg(r);
		end = text.find("\"expect\", \"code\": 250");
		text.erase(end + 8, 1);
		p = LoadProblem(text);
		Expect(p.code == PrJson && p.line == 4 && p.detail == "comma-object",
			"missing comma between fields");
	}
	p = LoadProblem("{\"action\": \"send\"}");
	Expect(p.code == PrNotArray, "not an array");
	p = LoadProblem("[ ]");
	Expect(p.code == PrEmpty, "empty array");
	p = LoadProblem("[1]");
	Expect(p.code == PrNotObject && p.step == 1, "step not an object");
	p = LoadProblem("[{\"action\": \"send\", \"raw\": 5}]");
	Expect(p.code == PrBadType && p.detail == "raw", "raw must be a string");

	// UnknownFieldNamed
	rows = Base();
	rows[1] = "{\"action\": \"send\", \"raw\": \"EHLO x\", \"cod\": 1}";
	p = LoadProblem(Dlg(rows));
	Expect(p.code == PrUnknownField && p.detail == "cod" && p.step == 2 &&
		p.line == 3, "unknown field named, step 2, line 3");
	rows = Base();
	rows[1] = "{\"action\": \"shout\"}";
	p = LoadProblem(Dlg(rows));
	Expect(p.code == PrUnknownAction && p.detail == "shout", "unknown action");
	rows = Base();
	rows[2] = "{\"action\": \"expect\"}";
	p = LoadProblem(Dlg(rows));
	Expect(p.code == PrMissingField && p.detail == "code" && p.step == 3,
		"expect without code");

	// RawCrlfTrimmed, RawNewlineInside, empty raw
	rows = Base();
	rows[1] = "{\"action\": \"send\", \"raw\": \"EHLO x\\r\\n\"}";
	Expect(Load(Dlg(rows), steps, p) && steps[1].raw == "EHLO x", "CRLF trimmed");
	rows[1] = "{\"action\": \"send\", \"raw\": \"EHLO x\\r\\nNOOP\"}";
	p = LoadProblem(Dlg(rows));
	Expect(p.code == PrRawNewline && p.step == 2, "newline inside raw");
	rows[1] = "{\"action\": \"send\", \"raw\": \"\"}";
	p = LoadProblem(Dlg(rows));
	Expect(p.code == PrRawEmpty, "empty raw");
	rows[1] = "{\"action\": \"send\", \"raw\": \"EHLO \\u0078\\/y\"}";
	Expect(Load(Dlg(rows), steps, p) && steps[1].raw == "EHLO x/y",
		"string escapes");

	// UnknownMacro
	rows = Base();
	rows[3] = "{\"action\": \"send\", \"raw\": \"MAIL FROM:<{{SUBJECT}}>\"}";
	p = LoadProblem(Dlg(rows));
	Expect(p.code == PrUnknownMacro && p.detail == "{{SUBJECT}}", "unknown macro");

	// ExpectWithoutCommand
	rows = Base();
	rows.insert(rows.begin() + 3, "{\"action\": \"expect\", \"code\": 250}");
	p = LoadProblem(Dlg(rows));
	Expect(p.code == PrExpectWithoutCommand && p.step == 4,
		"expect without a command");

	// DataNeedsDataCommand, NoRcpt, TwoData, NoData
	rows = Base();
	rows[7] = "{\"action\": \"send\", \"raw\": \"NOOP\"}";
	p = LoadProblem(Dlg(rows));
	Expect(p.code == PrNoDataCommand, "data after NOOP");
	rows = Base();
	rows[5] = "{\"action\": \"send\", \"raw\": \"RCPT TO:<x@y>\"}";
	p = LoadProblem(Dlg(rows));
	Expect(p.code == PrNoRcpt, "no {{TO}} before data");
	rows = Base();
	rows.push_back("{\"action\": \"data\"}");
	p = LoadProblem(Dlg(rows));
	Expect(p.code == PrManyData, "two data steps");
	rows = Base();
	rows.erase(rows.begin() + 9, rows.begin() + 11);
	p = LoadProblem(Dlg(rows));
	Expect(p.code == PrNoData, "no data step");
	rows = Base();
	rows.erase(rows.begin() + 8); // DATA reply not checked before data
	p = LoadProblem(Dlg(rows));
	Expect(p.code == PrRepliesBeforeData, "data with a reply pending");

	// StartTlsPending, TlsWithoutEhlo, auth pending
	rows = Base();
	rows.insert(rows.begin() + 2, "{\"action\": \"starttls\"}");
	p = LoadProblem(Dlg(rows));
	Expect(p.code == PrPendingBeforeTls && p.step == 3, "starttls with reply pending");
	rows = Base();
	rows[1] = "{\"action\": \"send\", \"raw\": \"HELO {{HELO}}\"}";
	rows.insert(rows.begin() + 3, "{\"action\": \"starttls\"}");
	p = LoadProblem(Dlg(rows));
	Expect(p.code == PrTlsWithoutEhlo, "starttls after HELO");
	rows = Base();
	rows.insert(rows.begin() + 2, "{\"action\": \"auth\"}");
	p = LoadProblem(Dlg(rows));
	Expect(p.code == PrPendingBeforeAuth, "auth with reply pending");
	rows = Base();
	rows.insert(rows.begin() + 3, "{\"action\": \"auth\"}");
	Expect(Load(Dlg(rows), steps, p) && steps[3].method == "login",
		"auth defaults to login");

	// UnansweredMail, QuitMayStayUnanswered
	rows = Base();
	rows.push_back("{\"action\": \"send\", \"raw\": \"mail from:<a@b>\"}");
	p = LoadProblem(Dlg(rows));
	Expect(p.code == PrUnanswered && p.detail == "MAIL", "unanswered MAIL");
	Expect(Load(Dlg(Base()), steps, p), "unanswered QUIT is fine");

	// DisabledStepSkipped
	rows = Base();
	rows.insert(rows.begin() + 3,
		"{\"action\": \"expect\", \"code\": 999, \"enabled\": false}");
	Expect(Load(Dlg(rows), steps, p) && !steps[3].enabled,
		"disabled bad expect ignored");
	rows = Base();
	rows.insert(rows.begin() + 3, "{\"action\": \"bogus\", \"enabled\": false}");
	p = LoadProblem(Dlg(rows));
	Expect(p.code == PrUnknownAction, "disabled unknown action is an error");

	// BadCode, BadMs, BadMethod
	rows = Base();
	rows[0] = "{\"action\": \"expect\", \"code\": 99}";
	Expect(LoadProblem(Dlg(rows)).code == PrBadCode, "code 99");
	rows[0] = "{\"action\": \"expect\", \"code\": 600}";
	Expect(LoadProblem(Dlg(rows)).code == PrBadCode, "code 600");
	rows = Base();
	rows.insert(rows.begin() + 1, "{\"action\": \"sleep\", \"ms\": 0}");
	Expect(LoadProblem(Dlg(rows)).code == PrBadMs, "sleep 0 ms");
	rows[1] = "{\"action\": \"sleep\", \"ms\": 600001}";
	Expect(LoadProblem(Dlg(rows)).code == PrBadMs, "sleep too long");
	rows[1] = "{\"action\": \"sleep\", \"ms\": 250}";
	Expect(Load(Dlg(rows), steps, p) && steps[1].ms == 250, "sleep 250 ms");
	rows = Base();
	rows.insert(rows.begin() + 3, "{\"action\": \"auth\", \"method\": \"cram\"}");
	Expect(LoadProblem(Dlg(rows)).code == PrBadMethod, "auth method cram");

	// SameDialogIgnoresSpacing
	PresetJson("exim", json);
	std::string packed;
	for (size_t i = 0; i < json.size(); i++)
		if (json[i] != '\r' && json[i] != '\n')
			packed += json[i];
	Expect(SameDialog(json, packed), "same dialog without line breaks");
	std::string other;
	PresetJson("postfix", other);
	Expect(!SameDialog(json, other), "exim is not postfix");
	rows = Base();
	rows[0] = "{\"action\": \"expect\", \"code\": 220, \"comment\": \"hi \\\"x\\\"\"}";
	Expect(Load(Dlg(rows), steps, p) && steps[0].comment == "hi \"x\"",
		"comment kept");
	Expect(Load(ToJson(steps), steps, p) && steps[0].comment == "hi \"x\"",
		"comment escaped on output");
}


// ---- running a dialog against a scripted server ---------------------------

struct FakeServer : Transport {
	std::vector<std::string> caps;      // EHLO keywords, e.g. "PIPELINING"
	std::set<std::string> rejectRcpt;   // addresses answered with 550
	bool multiline;                     // 550 in three lines
	int mailCode;
	bool dropOnQuit;                    // close instead of 221
	bool silentAfterData;               // no reply to "."
	bool cancelInPause;
	TlsOutcome tls;
	bool encrypted, cancelled, dataMode, dead;
	int authStage, accepted, pauses;
	std::vector<std::string> writes;
	std::deque<std::string> replies;
	std::vector<std::string> log;
	std::string line, body;

	FakeServer() : multiline(false), mailCode(250), dropOnQuit(false),
		silentAfterData(false), cancelInPause(false), tls(TlsOk),
		encrypted(false), cancelled(false), dataMode(false), dead(false),
		authStage(0),
		accepted(0), pauses(0) {
		replies.push_back("220 fake.test ESMTP");
	}

	static std::vector<std::string> Caps(const char *list) {
		std::vector<std::string> v;
		std::string s(list), w;
		for (size_t i = 0; i <= s.size(); i++)
			if (i == s.size() || s[i] == ',') {
				if (!w.empty())
					v.push_back(w);
				w.clear();
			}
			else
				w += s[i];
		return v;
	}

	void Command(const std::string &l) {
		if (dead)
			return;
		std::string u;
		for (size_t i = 0; i < l.size(); i++)
			u += (char)toupper((unsigned char)l[i]);
		if (authStage == 1) {
			authStage = 2;
			replies.push_back("334 UGFzc3dvcmQ6");
			return;
		}
		if (authStage == 2) {
			authStage = 0;
			replies.push_back("235 2.7.0 ok");
			return;
		}
		if (u.compare(0, 4, "EHLO") == 0) {
			std::string r = "250-fake.test";
			for (size_t i = 0; i < caps.size(); i++)
				if (!(encrypted && caps[i] == "STARTTLS"))
					r += "\r\n250-" + caps[i];
			size_t last = r.rfind("250-");
			if (last != std::string::npos)
				r[last + 3] = ' ';
			replies.push_back(r);
		}
		else if (u.compare(0, 4, "HELO") == 0)
			replies.push_back("250 fake.test");
		else if (u.compare(0, 10, "AUTH LOGIN") == 0) {
			authStage = 1;
			replies.push_back("334 VXNlcm5hbWU6");
		}
		else if (u.compare(0, 10, "AUTH PLAIN") == 0)
			replies.push_back("235 2.7.0 ok");
		else if (u.compare(0, 4, "MAIL") == 0)
			replies.push_back(mailCode == 250 ? "250 2.1.0 ok" :
				"550 5.7.1 sender rejected");
		else if (u.compare(0, 4, "RCPT") == 0) {
			size_t a = l.find('<'), b = l.find('>');
			std::string addr = a != std::string::npos && b != std::string::npos ?
				l.substr(a + 1, b - a - 1) : "";
			if (rejectRcpt.count(addr))
				replies.push_back(multiline ? "550-5.1.1 no such user\r\n"
					"550-5.1.1 try again\r\n550 5.1.1 NoSuchUser" :
					"550 5.1.1 no such user");
			else {
				accepted++;
				replies.push_back("250 2.1.5 ok");
			}
		}
		else if (u == "DATA") {
			if (accepted > 0) {
				dataMode = true;
				replies.push_back("354 go ahead");
			}
			else
				replies.push_back("554 5.5.1 no valid recipients");
		}
		else if (u == "QUIT") {
			if (!dropOnQuit)
				replies.push_back("221 2.0.0 bye");
		}
		else
			replies.push_back("502 5.5.2 unknown");
	}

	bool Write(const std::string &bytes) override {
		writes.push_back(bytes);
		for (size_t i = 0; i < bytes.size(); i++) {
			if (dataMode) {
				body += bytes[i];
				if (body.size() >= 5 &&
					body.compare(body.size() - 5, 5, "\r\n.\r\n") == 0) {
					dataMode = false;
					if (silentAfterData)
						dead = true; // no reply to "." and nothing after it
					else
						replies.push_back("250 2.0.0 queued");
				}
				continue;
			}
			line += bytes[i];
			if (line.size() >= 2 &&
				line.compare(line.size() - 2, 2, "\r\n") == 0) {
				Command(line.substr(0, line.size() - 2));
				line.clear();
			}
		}
		return true;
	}

	bool ReadReply(std::string &reply) override {
		if (replies.empty())
			return false;
		reply = replies.front();
		replies.pop_front();
		return true;
	}

	TlsOutcome StartTls(std::string &reply, std::string &why) override {
		writes.push_back("<starttls>");
		reply = tls == TlsServerRefused ? "454 4.7.0 TLS not available" :
			"220 2.0.0 ready";
		if (tls == TlsOk)
			encrypted = true;
		else
			why = "handshake failed";
		return tls;
	}

	void Pause(int ms) override {
		pauses += ms;
		if (cancelInPause)
			cancelled = true;
	}

	bool Cancelled() override {
		return cancelled;
	}

	void Log(bool fromClient, const std::string &text) override {
		log.push_back((fromClient ? "C: " : "S: ") + text);
	}

	bool Wrote(const std::string &w) const {
		for (size_t i = 0; i < writes.size(); i++)
			if (writes[i] == w)
				return true;
		return false;
	}

	bool WroteText(const std::string &w) const {
		for (size_t i = 0; i < writes.size(); i++)
			if (writes[i].find(w) != std::string::npos)
				return true;
		return false;
	}

	bool Logged(const std::string &w) const {
		for (size_t i = 0; i < log.size(); i++)
			if (log[i].find(w) != std::string::npos)
				return true;
		return false;
	}
};

static const char *kFullCaps = "PIPELINING,SIZE 52428800,8BITMIME,STARTTLS,AUTH LOGIN PLAIN";

static Vars TestVars() {
	Vars v;
	v.helo = "h.test";
	v.from = "f@x";
	v.to.push_back("a@y");
	v.to.push_back("b@y");
	v.payload = "Subject: t\r\n\r\nhi\r\n.\r\n";
	v.size = 10;
	v.eightBit = false;
	v.hasAccount = true;
	v.login = "user@x";
	v.password = "secret";
	return v;
}

static Options IfOffered() {
	Options o;
	o.tls = TlsIfOffered;
	o.fallbackPlain = true;
	return o;
}

static Result RunPreset(const std::string &id, FakeServer &f, const Vars &v,
	const Options &o) {
	std::string json;
	std::vector<Step> steps;
	Problem p;
	if (id.compare(0, 7, "classic") == 0 && id.size() == 8)
		json = ClassicJson(id[7] - '0');
	else
		PresetJson(id, json);
	Load(json, steps, p);
	return Run(steps, v, o, f);
}

static void TestRun() {
	const std::string payload = "Subject: t\r\n\r\nhi\r\n.\r\n";
	ExpectEq(ExpandMacros("SIZE={{SIZE}} P={{SIZE_PLUS}} H={{HELO}} F={{FROM}} "
		"T={{TO}}", TestVars(), "a@y"), "SIZE=10 P=1034 H=h.test F=f@x T=a@y",
		"macros expanded");
	ExpectEq(Base64("secret"), "c2VjcmV0", "base64");
	ExpectEq(Base64(std::string("\0user@x\0secret", 14)), "AHVzZXJAeABzZWNyZXQ=",
		"base64 auth plain");

	{ // PostfixPipelinesMailRcptData
		FakeServer f;
		f.caps = FakeServer::Caps(kFullCaps);
		Result r = RunPreset("postfix", f, TestVars(), IfOffered());
		Expect(r.outcome == OutSent && r.accepted && r.encrypted, "postfix sent");
		Expect(f.Wrote("MAIL FROM:<f@x> SIZE=10\r\nRCPT TO:<a@y>\r\nRCPT TO:<b@y>\r\n"
			"DATA\r\n"), "postfix MAIL+RCPT+DATA in one write, no BODY for 7-bit");
		Expect(f.Wrote(payload + "QUIT\r\n"), "postfix body and QUIT in one write");
		Expect(f.replies.empty(), "postfix read 221");
		Expect(r.rcptCodes.size() == 2 && r.rcptCodes[0] == 250 &&
			r.rcptCodes[1] == 250, "both recipients accepted");
	}
	{ // EightBitKeepsBody
		FakeServer f;
		f.caps = FakeServer::Caps(kFullCaps);
		Vars v = TestVars();
		v.eightBit = true;
		RunPreset("postfix", f, v, IfOffered());
		Expect(f.WroteText("MAIL FROM:<f@x> SIZE=10 BODY=8BITMIME\r\n"),
			"8-bit keeps BODY=8BITMIME");
	}
	{ // SizeDroppedWithoutCap
		FakeServer f;
		f.caps = FakeServer::Caps("PIPELINING,8BITMIME");
		Vars v = TestVars();
		v.eightBit = true;
		RunPreset("postfix", f, v, IfOffered());
		Expect(f.WroteText("MAIL FROM:<f@x> BODY=8BITMIME\r\n"), "SIZE dropped");
		FakeServer g;
		g.caps = FakeServer::Caps("PIPELINING,SIZE 1000");
		RunPreset("postfix", g, v, IfOffered());
		Expect(g.WroteText("MAIL FROM:<f@x> SIZE=10\r\n"),
			"BODY dropped without 8BITMIME");
	}
	{ // NoPipeliningOneByOne
		FakeServer f;
		f.caps = FakeServer::Caps("SIZE 1000,8BITMIME,STARTTLS,AUTH LOGIN PLAIN");
		Result r = RunPreset("postfix", f, TestVars(), IfOffered());
		Expect(r.outcome == OutSent, "no pipelining sent");
		Expect(f.Wrote("MAIL FROM:<f@x> SIZE=10\r\n") &&
			f.Wrote("RCPT TO:<a@y>\r\n") && f.Wrote("RCPT TO:<b@y>\r\n") &&
			f.Wrote("DATA\r\n") && f.Wrote(payload) && f.Wrote("QUIT\r\n"),
			"no pipelining: one command per write");
	}
	{ // HeloStripsParams
		FakeServer f;
		f.caps = FakeServer::Caps(kFullCaps);
		Vars v = TestVars();
		v.forceHelo = true;
		Result r = RunPreset("postfix", f, v, IfOffered());
		Expect(r.outcome == OutSent && !r.encrypted, "forced HELO sent, no TLS");
		Expect(f.Wrote("HELO h.test\r\n") && !f.WroteText("EHLO"), "EHLO sent as HELO");
		Expect(f.Wrote("MAIL FROM:<f@x>\r\n"), "no MAIL parameters after HELO");
		Expect(!f.Wrote("<starttls>"), "starttls skipped after HELO");
	}
	{ // OneRcptRejected + MultiLineReply
		FakeServer f;
		f.caps = FakeServer::Caps(kFullCaps);
		f.rejectRcpt.insert("b@y");
		f.multiline = true;
		Result r = RunPreset("postfix", f, TestVars(), IfOffered());
		Expect(r.outcome == OutSent, "one rejected recipient: still sent");
		Expect(r.rcptCodes.size() == 2 && r.rcptCodes[0] == 250 &&
			r.rcptCodes[1] == 550, "rcpt codes 250, 550");
		Expect(r.rcptAccepted.size() == 2 && r.rcptAccepted[0] &&
			!r.rcptAccepted[1], "rcpt accepted flags");
		Expect(r.rcptReplies.size() == 2 &&
			r.rcptReplies[1].find("NoSuchUser") != std::string::npos &&
			r.rcptReplies[1].find("try again") != std::string::npos,
			"multi-line reply read whole");
		FakeServer g;
		g.caps = FakeServer::Caps("SIZE 1000,AUTH LOGIN");
		g.rejectRcpt.insert("a@y");
		g.multiline = true;
		r = RunPreset("classic", g, TestVars(), IfOffered());
		Expect(r.outcome == OutSent && r.rcptCodes[0] == 550 &&
			r.rcptCodes[1] == 250, "multi-line reply does not shift the next one");
	}
	{ // AllRcptRejected
		FakeServer f;
		f.caps = FakeServer::Caps(kFullCaps);
		f.rejectRcpt.insert("a@y");
		f.rejectRcpt.insert("b@y");
		Result r = RunPreset("postfix", f, TestVars(), IfOffered());
		Expect(r.outcome == OutAllRcptRejected && !r.accepted,
			"all recipients rejected");
		Expect(!f.Wrote(payload) && !f.WroteText(payload), "no body sent");
	}
	{ // MailRejectedStops
		FakeServer f;
		f.caps = FakeServer::Caps(kFullCaps);
		f.mailCode = 550;
		Result r = RunPreset("postfix", f, TestVars(), IfOffered());
		Expect(r.outcome == OutRejected && r.step == 9 &&
			r.reply.compare(0, 3, "550") == 0, "MAIL rejected at step 9");
		FakeServer g;
		g.caps = FakeServer::Caps("SIZE 1000,AUTH LOGIN");
		g.mailCode = 550;
		r = RunPreset("postfix", g, TestVars(), IfOffered());
		Expect(r.outcome == OutRejected && !g.WroteText("RCPT") &&
			!g.WroteText("DATA"), "no pipelining: stop at MAIL, nothing after");
	}
	{ // AuthLoginMasked
		FakeServer f;
		f.caps = FakeServer::Caps(kFullCaps);
		RunPreset("postfix", f, TestVars(), IfOffered());
		Expect(f.Wrote("AUTH LOGIN\r\n") && f.Wrote("dXNlckB4\r\n") &&
			f.Wrote("c2VjcmV0\r\n"), "AUTH LOGIN exchange");
		Expect(f.Logged("C: ***") && !f.Logged("c2VjcmV0") && !f.Logged("dXNlckB4"),
			"AUTH LOGIN masked in the log");
	}
	{ // AuthPlain and its fallback
		FakeServer f;
		f.caps = FakeServer::Caps(kFullCaps);
		RunPreset("exim", f, TestVars(), IfOffered());
		Expect(f.Wrote("AUTH PLAIN AHVzZXJAeABzZWNyZXQ=\r\n"), "AUTH PLAIN one line");
		Expect(f.Logged("C: AUTH PLAIN ***") && !f.Logged("AHVzZXJA"),
			"AUTH PLAIN masked");
		FakeServer g;
		g.caps = FakeServer::Caps("PIPELINING,STARTTLS,AUTH LOGIN");
		RunPreset("exim", g, TestVars(), IfOffered());
		Expect(g.Wrote("AUTH LOGIN\r\n"), "plain preferred but only LOGIN offered");
		FakeServer h;
		h.caps = FakeServer::Caps("PIPELINING,STARTTLS,AUTH PLAIN");
		RunPreset("postfix", h, TestVars(), IfOffered());
		Expect(h.WroteText("AUTH PLAIN "), "login preferred but only PLAIN offered");
	}
	{ // AuthSkippedForMx
		FakeServer f;
		f.caps = FakeServer::Caps(kFullCaps);
		Vars v = TestVars();
		v.hasAccount = false;
		Result r = RunPreset("postfix", f, v, IfOffered());
		Expect(r.outcome == OutSent && !f.WroteText("AUTH"), "no AUTH in MX mode");
	}
	{ // StartTls fallback / refused / repeated EHLO
		FakeServer f;
		f.caps = FakeServer::Caps(kFullCaps);
		f.tls = TlsFailed;
		Result r = RunPreset("postfix", f, TestVars(), IfOffered());
		Expect(r.outcome == OutNeedPlainRetry && !r.tlsWhy.empty() &&
			!f.WroteText("AUTH"), "STARTTLS failed: plain retry");
		FakeServer g;
		g.caps = FakeServer::Caps(kFullCaps);
		g.tls = TlsServerRefused;
		Options strict;
		strict.tls = TlsRequired;
		r = RunPreset("postfix", g, TestVars(), strict);
		Expect(r.outcome == OutTlsRefused, "STARTTLS refused under required");
		FakeServer h;
		h.caps = FakeServer::Caps("PIPELINING,SIZE 1000,AUTH LOGIN");
		r = RunPreset("postfix", h, TestVars(), strict);
		Expect(r.outcome == OutTlsRefused && r.tlsWhy == "no-starttls" &&
			!h.WroteText("AUTH"), "required but STARTTLS not offered");
		FakeServer k;
		k.caps = FakeServer::Caps(kFullCaps);
		r = RunPreset("postfix", k, TestVars(), IfOffered());
		int ehlo = 0;
		for (size_t i = 0; i < k.writes.size(); i++)
			ehlo += k.writes[i] == "EHLO h.test\r\n" ? 1 : 0;
		Expect(ehlo == 2 && r.encrypted, "EHLO repeated after STARTTLS");
		FakeServer m;
		m.caps = FakeServer::Caps(kFullCaps);
		Options never;
		never.tls = TlsNever;
		r = RunPreset("postfix", m, TestVars(), never);
		Expect(r.outcome == OutSent && !m.Wrote("<starttls>"), "TLS never: skipped");
		FakeServer q;
		q.caps = FakeServer::Caps(kFullCaps);
		Options already = strict;
		already.alreadyTls = true;
		r = RunPreset("postfix", q, TestVars(), already);
		Expect(r.outcome == OutSent && !q.Wrote("<starttls>") && r.encrypted,
			"implicit TLS: starttls skipped");
	}
	{ // RequiredWithoutStartTlsStep
		FakeServer f;
		f.caps = FakeServer::Caps(kFullCaps);
		Options strict;
		strict.tls = TlsRequired;
		Result r = RunPreset("classic0", f, TestVars(), strict);
		Expect(r.outcome == OutTlsRefused && !f.WroteText("AUTH"),
			"required profile: no AUTH without TLS");
		FakeServer g;
		g.caps = FakeServer::Caps(kFullCaps);
		Vars v = TestVars();
		v.hasAccount = false;
		r = RunPreset("classic1", g, v, strict);
		Expect(r.outcome == OutTlsRefused && !g.WroteText("hi\r\n"),
			"required profile: no body without TLS");
	}
	{ // RequiredProfileNoEnvelopeInPlain: no starttls step, MX mode
		FakeServer f;
		f.caps = FakeServer::Caps(kFullCaps);
		Options strict;
		strict.tls = TlsRequired;
		Vars v = TestVars();
		v.hasAccount = false;
		Result r = RunPreset("classic0", f, v, strict);
		Expect(r.outcome == OutTlsRefused && !f.WroteText("MAIL") &&
			!f.WroteText("RCPT") && !f.WroteText("DATA"),
			"required profile: no MAIL/RCPT/DATA in plain text");
		FakeServer g;
		g.caps = FakeServer::Caps(kFullCaps);
		r = RunPreset("classic1", g, v, strict);
		Expect(r.outcome == OutTlsRefused && g.WroteText("HELO") &&
			!g.WroteText("MAIL"), "required profile: stops after HELO, as in 3.6");
	}
	{ // EximLeavesQuitUnanswered
		FakeServer f;
		f.caps = FakeServer::Caps(kFullCaps);
		Result r = RunPreset("exim", f, TestVars(), IfOffered());
		Expect(r.outcome == OutSent && f.replies.size() == 1 &&
			f.replies.front().compare(0, 3, "221") == 0, "exim: 221 not read");
		Expect(f.Wrote(payload + "QUIT\r\n"), "exim body and QUIT in one write");
		FakeServer g;
		g.caps = FakeServer::Caps("SIZE 1000,STARTTLS,AUTH PLAIN");
		r = RunPreset("exim", g, TestVars(), IfOffered());
		Expect(r.outcome == OutSent && g.replies.size() == 1,
			"exim without pipelining: 221 not read");
	}
	{ // AcceptedThenQuitFails
		FakeServer f;
		f.caps = FakeServer::Caps(kFullCaps);
		f.dropOnQuit = true;
		Result r = RunPreset("postfix", f, TestVars(), IfOffered());
		Expect(r.outcome == OutSent && r.accepted, "accepted, then no 221: sent");
	}
	{ // NetworkErrorAfterData
		FakeServer f;
		f.caps = FakeServer::Caps(kFullCaps);
		f.silentAfterData = true;
		Result r = RunPreset("exim", f, TestVars(), IfOffered());
		Expect(r.outcome == OutNetwork && r.dataSent && !r.accepted,
			"no reply to the body: network error after data");
	}
	{ // EarlyTalker: EHLO before the greeting is checked, no PIPELINING
		FakeServer f;
		f.caps = FakeServer::Caps("SIZE 1000");
		std::string json;
		PresetJson("classic", json);
		std::vector<Step> steps;
		Problem p;
		Load(json, steps, p);
		std::swap(steps[0], steps[1]); // send EHLO; expect 220; expect 250
		Expect(Validate(steps, p), "early talker dialog valid");
		Vars v = TestVars();
		v.hasAccount = false;
		Result r = Run(steps, v, IfOffered(), f);
		Expect(r.outcome == OutSent, "early talker: greeting read before EHLO reply");
	}
	{ // CancelledInSleep
		FakeServer f;
		f.caps = FakeServer::Caps(kFullCaps);
		f.cancelInPause = true;
		std::string json;
		PresetJson("postfix", json);
		std::vector<Step> steps;
		Problem p;
		Load(json, steps, p);
		Step pause;
		pause.action = ActSleep;
		pause.ms = 300;
		steps.insert(steps.begin() + 3, pause);
		Result r = Run(steps, TestVars(), IfOffered(), f);
		Expect(r.outcome == OutCancelled && f.pauses == 300 &&
			!f.WroteText("MAIL"), "stop during sleep");
	}
}

// ---- send logic -----------------------------------------------------------

static void TestSendLogic() {
	using namespace sendlogic;
	const unsigned long long t0 = 1000000;
	{ // PauseAfterN
		PauseGate g;
		g.Configure(true, 2, 1);
		ExpectInt(g.OnProcessed(1, t0), 0, "no pause after 1");
		ExpectInt(g.OnProcessed(2, t0), 1, "pause after 2");
		ExpectInt(g.RemainingMs(t0 + 1000), 59000, "59 s left");
		ExpectInt(g.OnProcessed(3, t0 + 1000), 0, "no new pause at 3");
		ExpectInt(g.OnProcessed(4, t0 + 70000), 1, "pause again at 4");
		ExpectInt(g.RemainingMs(t0 + 70000), 60000, "new pause from now");
		ExpectInt(g.RemainingMs(t0 + 130000), 0, "pause over");
	}
	{ // PauseNotStackedWhilePaused: letters in flight finish during a pause
		PauseGate g;
		g.Configure(true, 2, 1);
		ExpectInt(g.OnProcessed(2, t0), 1, "pause after 2");
		ExpectInt(g.OnProcessed(4, t0 + 3000), 0, "4 during the pause: no new pause");
		ExpectInt(g.RemainingMs(t0 + 3000), 57000, "pause not extended");
		ExpectInt(g.OnProcessed(5, t0 + 61000), 0, "5 after the pause");
		ExpectInt(g.OnProcessed(6, t0 + 62000), 1, "next pause at 6");
	}
	{ // PauseJumpOver
		PauseGate g;
		g.Configure(true, 2, 1);
		ExpectInt(g.OnProcessed(7, t0), 1, "one pause for a jump to 7");
		ExpectInt(g.OnProcessed(7, t0 + 61000), 0, "7 again: no pause");
		ExpectInt(g.OnProcessed(8, t0 + 61000), 1, "next pause at 8");
	}
	{ // PauseDisabled, Freeze
		PauseGate g;
		g.Configure(false, 2, 1);
		ExpectInt(g.OnProcessed(10, t0), 0, "disabled gate never pauses");
		g.Freeze(2, t0);
		ExpectInt(g.RemainingMs(t0), 120000, "freeze works with pause off");
		g.Freeze(1, t0 + 1000);
		ExpectInt(g.RemainingMs(t0 + 1000), 119000, "freeze takes the longer");
		g.Freeze(3, t0 + 1000);
		ExpectInt(g.RemainingMs(t0 + 1000), 180000, "freeze extends");
		g.Freeze(0, t0 + 1000);
		ExpectInt(g.RemainingMs(t0 + 1000), 180000, "freeze 0 does nothing");
		g.Configure(true, 5, 1);
		ExpectInt(g.RemainingMs(t0 + 1000), 0, "configure clears");
	}
	{ // EndNoticeOnce
		PauseGate g;
		g.Configure(true, 1, 1);
		Expect(!g.TakeEndNotice(t0), "no notice before a pause");
		g.OnProcessed(1, t0);
		Expect(!g.TakeEndNotice(t0 + 1000), "no notice while paused");
		Expect(g.TakeEndNotice(t0 + 60000), "notice when over");
		Expect(!g.TakeEndNotice(t0 + 61000), "notice only once");
	}
	{ // GateThreadSafe: totals grow under one lock, as under mutex 1
		PauseGate g;
		g.Configure(true, 10, 1);
		std::mutex m;
		long long total = 0;
		int pauses = 0;
		std::vector<std::thread> threads;
		for (int k = 0; k < 8; k++)
			threads.push_back(std::thread([&]() {
				for (int n = 0; n < 1000; n++) {
					std::lock_guard<std::mutex> lock(m);
					total++;
					// a minute apart: pauses never overlap
					if (g.OnProcessed(total, t0 + (unsigned long long)total * 61000ULL))
						pauses++;
				}
			}));
		for (size_t k = 0; k < threads.size(); k++)
			threads[k].join();
		ExpectInt(pauses, 800, "8000 letters, pause every 10 -> 800 pauses");
	}
	// RecipientDomain, TakeBatch
	ExpectEq(Narrow(RecipientDomain(L"a@B.Ru;Name")), "b.ru", "domain of a line");
	ExpectEq(Narrow(RecipientDomain(L" c@x.test ")), "x.test", "domain trimmed");
	ExpectEq(Narrow(RecipientDomain(L"nodomain")), "", "no domain");
	{
		std::vector<std::wstring> base;
		for (int i = 1; i <= 5; i++)
			base.push_back(L"u" + std::to_wstring(i) + L"@x.test");
		size_t at = 0;
		std::function<std::wstring()> next = [&]() {
			return at < base.size() ? base[at++] : std::wstring();
		};
		std::wstring carry;
		std::vector<size_t> sizes;
		for (;;) {
			std::vector<std::wstring> b = TakeBatch(2, false, carry, next);
			if (b.empty())
				break;
			sizes.push_back(b.size());
		}
		Expect(sizes.size() == 3 && sizes[0] == 2 && sizes[1] == 2 && sizes[2] == 1,
			"tail batch of 1 kept");
	}
	{
		std::vector<std::wstring> base;
		base.push_back(L"a@x.test");
		base.push_back(L"b@X.test;B");
		base.push_back(L"c@y.test");
		base.push_back(L"d@y.test");
		base.push_back(L"e@z.test");
		size_t at = 0;
		std::function<std::wstring()> next = [&]() {
			return at < base.size() ? base[at++] : std::wstring();
		};
		std::wstring carry;
		std::vector<std::wstring> b1 = TakeBatch(3, true, carry, next);
		std::vector<std::wstring> b2 = TakeBatch(3, true, carry, next);
		std::vector<std::wstring> b3 = TakeBatch(3, true, carry, next);
		std::vector<std::wstring> b4 = TakeBatch(3, true, carry, next);
		Expect(b1.size() == 2 && b2.size() == 2 && b2[0] == L"c@y.test" &&
			b3.size() == 1 && b3[0] == L"e@z.test" && b4.empty(),
			"same-domain batches with carry");
		at = 0;
		carry.clear();
		Expect(TakeBatch(3, false, carry, next).size() == 3, "mixed domains allowed");
	}
	{ // ThreadSeed
		std::set<unsigned> seeds;
		for (int k = 1; k <= 8; k++)
			seeds.insert(ThreadSeed(123456, k, 0));
		ExpectInt((long long)seeds.size(), 8, "seeds differ for threads of one tick");
		Expect(ThreadSeed(1, 1, 100) != ThreadSeed(1, 1, 101), "seed uses thread id");
	}
	// OneLine: a multi-line reply for one line of the send log
	Expect(OneLine(L"550-5.1.1 a\r\n550-5.1.1 b\r\n550 5.1.1 c") ==
		L"550-5.1.1 a | 550-5.1.1 b | 550 5.1.1 c", "multi-line reply in one line");
	Expect(OneLine(L"a\nb\rc") == L"a | b | c", "bare CR and LF too");
	Expect(OneLine(L"250 ok") == L"250 ok", "one line stays");
	// HeloOrDefault
	ExpectEq(HeloOrDefault("", "f@mail.ru"), "mail.ru", "empty HELO -> sender domain");
	ExpectEq(HeloOrDefault("  ", ""), "localhost", "no sender -> localhost");
	ExpectEq(HeloOrDefault(" mx.a ", "f@b"), "mx.a", "HELO kept, trimmed");
	{ // CheckCampaign
		CampaignInput ok;
		ok.timeout = L"40000";
		ok.threads = L"5";
		ok.rcptFrom = L"1";
		ok.rcptTo = L"2";
		ok.helo = L"mx.test";
		ok.fromNames = ok.fromAddresses = ok.subjects = ok.encodings = 1;
		ok.accounts = 3;
		ok.headersChecked = 1;
		ok.testRecipient = 0;
		Expect(CheckCampaign(ok, KindStart).empty(), "good campaign passes");
		CampaignInput c = ok;
		c.timeout = L"";
		Expect(Has(CheckCampaign(c, KindStart), IssTimeout), "empty timeout");
		c = ok;
		c.timeout = L"999";
		Expect(Has(CheckCampaign(c, KindStart), IssTimeout), "timeout 999");
		c = ok;
		c.threads = L"1001";
		Expect(Has(CheckCampaign(c, KindStart), IssThreads), "1001 threads");
		Expect(!Has(CheckCampaign(c, KindTest), IssThreads), "test ignores threads");
		c = ok;
		c.threads = L"abc";
		Expect(Has(CheckCampaign(c, KindStart), IssThreads), "threads not a number");
		c = ok;
		c.rcptFrom = L"3";
		c.rcptTo = L"2";
		Expect(Has(CheckCampaign(c, KindStart), IssRecipients), "from > to");
		c.rcptFrom = L"1";
		c.rcptTo = L"1001";
		Expect(Has(CheckCampaign(c, KindStart), IssRecipients), "1001 recipients");
		c = ok;
		c.pause = true;
		c.pauseEvery = L"";
		c.pauseMinutes = L"5";
		Expect(Has(CheckCampaign(c, KindStart), IssPause), "pause without count");
		c.pauseEvery = L"10";
		Expect(CheckCampaign(c, KindStart).empty(), "pause filled");
		c = ok;
		c.subjects = 0;
		Expect(Has(CheckCampaign(c, KindStart), IssSubjects), "no subject chosen");
		Expect(Has(CheckCampaign(c, KindPreview), IssSubjects), "preview needs subject");
		// 1.0.11: an encoding is needed only when a template uses {%ENCODING%}
		c = ok;
		c.encodings = 0;
		Expect(Has(CheckCampaign(c, KindPreview), IssEncodings),
			"ENCODING used (default), none chosen -> issue");
		c.encodingUsed = false;
		Expect(!Has(CheckCampaign(c, KindPreview), IssEncodings) &&
			!Has(CheckCampaign(c, KindStart), IssEncodings),
			"no template uses ENCODING -> no encoding needed");
		Expect(UsesMacro(L"Content-Type: text/html; charset={%ENCODING%}\r\n", L"ENCODING"),
			"UsesMacro: found");
		Expect(!UsesMacro(L"Content-Type: text/html; charset=utf-8\r\n", L"ENCODING") &&
			!UsesMacro(L"ENCODING without braces", L"ENCODING") &&
			!UsesMacro(L"", L"ENCODING"), "UsesMacro: not found");
		c = ok;
		c.fromAddresses = 0;
		Expect(Has(CheckCampaign(c, KindStart), IssFromAddresses), "no sender address");
		c = ok;
		c.accounts = 0;
		Expect(Has(CheckCampaign(c, KindStart), IssAccounts), "no accounts");
		c.mxMode = true;
		c.mxSelected = -1;
		Expect(!Has(CheckCampaign(c, KindStart), IssAccounts) &&
			Has(CheckCampaign(c, KindStart), IssMx), "MX mode: MX needed, no accounts");
		c.autoMx = true;
		Expect(!Has(CheckCampaign(c, KindStart), IssMx), "auto MX is enough");
		c = ok;
		c.messagesChecked = 10;
		Expect(Has(CheckCampaign(c, KindStart), IssMessages), "10 messages");
		c = ok;
		c.headersChecked = 0;
		Expect(Has(CheckCampaign(c, KindPreview), IssHeaders), "no header");
		c.headersChecked = 10;
		Expect(Has(CheckCampaign(c, KindStart), IssHeaders), "10 headers");
		c = ok;
		c.helo = L"\x043c\x0445.ru";
		Expect(Has(CheckCampaign(c, KindStart), IssHelo), "non-ASCII HELO");
		c = ok;
		c.testRecipient = -1;
		Expect(Has(CheckCampaign(c, KindTest), IssTestRecipient) &&
			!Has(CheckCampaign(c, KindStart), IssTestRecipient), "test recipient");
		c = ok;
		c.threads = L"";
		c.timeout = L"";
		Expect(CheckCampaign(c, KindPreview).empty(), "preview ignores numbers");
	}
}

// 1.0.9: proxy lines and temporary failures
static void TestSendLogic109() {
	using namespace sendlogic;
	Expect(ProxyLineValid("1.2.3.4:1080"), "proxy host:port");
	Expect(ProxyLineValid("  proxy.test:8080:user:pass  "), "proxy with login, spaces around");
	Expect(!ProxyLineValid(""), "proxy: empty line");
	Expect(!ProxyLineValid("1.2.3.4"), "proxy: no port");
	Expect(!ProxyLineValid("1.2.3.4:"), "proxy: empty port");
	Expect(!ProxyLineValid(":1080"), "proxy: no host");
	Expect(!ProxyLineValid("1.2.3.4:abc"), "proxy: port not a number");
	Expect(!ProxyLineValid("1.2.3.4:70000"), "proxy: port too big");
	Expect(!ProxyLineValid("1.2.3.4:0"), "proxy: port 0");
	Expect(!ProxyLineValid("a b:1080"), "proxy: space in the host");
	Expect(!ProxyLineValid("<html>:80"), "proxy: an HTML page is not a list");

	Expect(IsTemporary(false, false, 450, ""), "temporary: RCPT 450");
	Expect(IsTemporary(false, true, 421, ""), "temporary: RCPT 421 after data");
	Expect(!IsTemporary(false, false, 550, ""), "permanent: RCPT 550");
	Expect(IsTemporary(true, false, 0, ""), "temporary: network before data");
	Expect(!IsTemporary(true, true, 0, ""), "not again: network after data");
	Expect(IsTemporary(false, false, 0, "451 4.7.1 try later"), "temporary: 451 reply");
	Expect(IsTemporary(false, true, 0, "452 4.3.1 queue full"), "temporary: 452 to the end of data");
	Expect(!IsTemporary(false, false, 0, "554 5.7.1 no"), "permanent: 554 reply");
	Expect(!IsTemporary(false, false, 0, ""), "no reason: not temporary");
	Expect(IsTemporary(false, false, 550, "451 later") == false, "the RCPT code wins");
	Expect(ReplyCode("250-first\r\n250 ok") == 250 && ReplyCode("x") == 0 &&
		ReplyCode(" 421 bye") == 421, "ReplyCode");
}

#ifdef _WIN32
// ---- MX lookup (live DNS) -------------------------------------------------

static void TestMx() {
	mx::Answer a = mx::Lookup("gmail.com");
	Expect(a.status == mx::MxFound && !a.hosts.empty() &&
		a.hosts[0] == "gmail-smtp-in.l.google.com", "gmail.com: lowest preference first");
	ExpectEq(mx::Host(a, "gmail.com"), "gmail-smtp-in.l.google.com", "gmail.com host");
	a = mx::Lookup("example.com");
	Expect(a.status == mx::MxNull && mx::Host(a, "example.com").empty(),
		"example.com: null MX");
	a = mx::Lookup("neverssl.com");
	Expect(a.status == mx::MxImplicit, "neverssl.com: no MX");
	ExpectEq(mx::Host(a, "neverssl.com"), "neverssl.com", "no MX -> the domain");
	a = mx::Lookup("nonexistent-rdm-check.invalid");
	Expect(a.status == mx::MxNoDomain && mx::Host(a, "x").empty(),
		"no such domain");
	std::set<std::string> first;
	for (int i = 0; i < 20; i++) {
		a = mx::Lookup("iana.org");
		if (!a.hosts.empty())
			first.insert(a.hosts[0]);
	}
	Expect(first.size() >= 2, "iana.org: equal preferences shuffled");
	// No memory growth when a domain is unknown or has no MX (the answer
	// list must be freed on every path).
	PROCESS_MEMORY_COUNTERS_EX pmc;
	pmc.cb = sizeof(pmc);
	GetProcessMemoryInfo(GetCurrentProcess(), (PROCESS_MEMORY_COUNTERS*)&pmc,
		sizeof(pmc));
	SIZE_T before = pmc.PrivateUsage;
	for (int i = 0; i < 2000; i++) {
		mx::Lookup("nonexistent-rdm-check.invalid");
		mx::Lookup("neverssl.com");
	}
	GetProcessMemoryInfo(GetCurrentProcess(), (PROCESS_MEMORY_COUNTERS*)&pmc,
		sizeof(pmc));
	long long grown = (long long)pmc.PrivateUsage - (long long)before;
	std::printf("     memory after 4000 lookups: %+lld bytes\n", grown);
	Expect(grown < 256 * 1024, "MX lookups do not leak");
}
#endif

int main() {
	TestFormat();
	TestRun();
	TestSendLogic();
	TestSendLogic109();
#ifdef _WIN32
	TestMx();
#endif
	std::printf("%s (%d failed)\n", failures ? "SOME FAILED" : "ALL PASS", failures);
	return failures ? 1 : 0;
}
