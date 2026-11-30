// ---------------------------------------------------------------------------
// SmtpDialog - see SmtpDialog.h.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#include "SmtpDialog.h"

#include <cctype>
#include <cstdlib>
#include <deque>
#include <set>
#include <utility>

namespace smtpdialog {

Step::Step() : action(ActSend), code(0), ms(0), method("login"), enabled(true),
	line(0) {
}

Problem::Problem() : code(PrNone), step(0), line(0) {
}

Vars::Vars() : size(0), eightBit(false), hasAccount(false), forceHelo(false) {
}

Options::Options() : tls(TlsIfOffered), fallbackPlain(true), alreadyTls(false) {
}

Result::Result() : outcome(OutSent), step(0), encrypted(false), dataSent(false),
	accepted(false) {
}

namespace {

// ---- a small JSON reader --------------------------------------------------

struct Value {
	enum Kind { Null, Bool, Number, Text, Array, Object };
	Kind kind;
	bool flag;
	double number;
	bool integral;
	std::string text;
	std::vector<Value> items;
	std::vector<std::pair<std::string, Value> > fields;
	int line;
	Value() : kind(Null), flag(false), number(0), integral(false), line(0) {
	}
};

class Reader {
public:
	explicit Reader(const std::string &s) : s_(s), pos_(0), line_(1) {
	}

	bool Read(Value &v, std::string &error, int &line) {
		if (s_.size() >= 3 && (unsigned char)s_[0] == 0xEF &&
			(unsigned char)s_[1] == 0xBB && (unsigned char)s_[2] == 0xBF)
			pos_ = 3; // UTF-8 BOM
		if (!Parse(v, 0))
			return Fail(error, line);
		Skip();
		if (pos_ < s_.size()) {
			error_ = "trailing";
			return Fail(error, line);
		}
		return true;
	}

private:
	const std::string &s_;
	size_t pos_;
	int line_;
	std::string error_;

	bool Fail(std::string &error, int &line) {
		error = error_;
		line = line_;
		return false;
	}

	void Skip() {
		while (pos_ < s_.size()) {
			char c = s_[pos_];
			if (c == '\n')
				line_++;
			else if (c != ' ' && c != '\t' && c != '\r')
				break;
			pos_++;
		}
	}

	bool Error(const char *what) {
		error_ = what;
		return false;
	}

	bool Parse(Value &v, int depth) {
		Skip();
		if (depth > 32)
			return Error("value");
		if (pos_ >= s_.size())
			return Error("value");
		v.line = line_;
		char c = s_[pos_];
		if (c == '[') {
			v.kind = Value::Array;
			pos_++;
			Skip();
			if (pos_ < s_.size() && s_[pos_] == ']') {
				pos_++;
				return true;
			}
			for (;;) {
				Value item;
				if (!Parse(item, depth + 1))
					return false;
				v.items.push_back(item);
				int itemLine = line_; // a missing "," is reported on this line
				Skip();
				if (pos_ < s_.size() && s_[pos_] == ',') {
					pos_++;
					continue;
				}
				if (pos_ < s_.size() && s_[pos_] == ']') {
					pos_++;
					return true;
				}
				line_ = itemLine;
				return Error("comma-array");
			}
		}
		if (c == '{') {
			v.kind = Value::Object;
			pos_++;
			Skip();
			if (pos_ < s_.size() && s_[pos_] == '}') {
				pos_++;
				return true;
			}
			for (;;) {
				int keyLine = line_;
				Skip();
				if (pos_ >= s_.size() || s_[pos_] != '"') {
					line_ = keyLine;
					return Error("key");
				}
				std::string key;
				if (!String(key))
					return false;
				Skip();
				if (pos_ >= s_.size() || s_[pos_] != ':')
					return Error("colon");
				pos_++;
				Value item;
				if (!Parse(item, depth + 1))
					return false;
				v.fields.push_back(std::make_pair(key, item));
				int itemLine = line_;
				Skip();
				if (pos_ < s_.size() && s_[pos_] == ',') {
					pos_++;
					continue;
				}
				if (pos_ < s_.size() && s_[pos_] == '}') {
					pos_++;
					return true;
				}
				line_ = itemLine;
				return Error("comma-object");
			}
		}
		if (c == '"') {
			v.kind = Value::Text;
			return String(v.text);
		}
		if (c == '-' || (c >= '0' && c <= '9'))
			return Number(v);
		if (Word("true")) {
			v.kind = Value::Bool;
			v.flag = true;
			return true;
		}
		if (Word("false")) {
			v.kind = Value::Bool;
			return true;
		}
		if (Word("null"))
			return true;
		return Error("value");
	}

	bool Word(const char *w) {
		size_t n = 0;
		while (w[n])
			n++;
		if (s_.compare(pos_, n, w) != 0)
			return false;
		pos_ += n;
		return true;
	}

	bool Number(Value &v) {
		size_t start = pos_;
		if (s_[pos_] == '-')
			pos_++;
		size_t digits = pos_;
		while (pos_ < s_.size() && isdigit((unsigned char)s_[pos_]))
			pos_++;
		if (pos_ == digits)
			return Error("number");
		bool integral = true;
		if (pos_ < s_.size() && s_[pos_] == '.') {
			integral = false;
			pos_++;
			size_t frac = pos_;
			while (pos_ < s_.size() && isdigit((unsigned char)s_[pos_]))
				pos_++;
			if (pos_ == frac)
				return Error("number");
		}
		if (pos_ < s_.size() && (s_[pos_] == 'e' || s_[pos_] == 'E')) {
			integral = false;
			pos_++;
			if (pos_ < s_.size() && (s_[pos_] == '+' || s_[pos_] == '-'))
				pos_++;
			size_t exp = pos_;
			while (pos_ < s_.size() && isdigit((unsigned char)s_[pos_]))
				pos_++;
			if (pos_ == exp)
				return Error("number");
		}
		v.kind = Value::Number;
		v.integral = integral;
		v.number = std::strtod(s_.substr(start, pos_ - start).c_str(), 0);
		return true;
	}

	static void Utf8(unsigned cp, std::string &out) {
		if (cp < 0x80)
			out += (char)cp;
		else if (cp < 0x800) {
			out += (char)(0xC0 | (cp >> 6));
			out += (char)(0x80 | (cp & 0x3F));
		}
		else if (cp < 0x10000) {
			out += (char)(0xE0 | (cp >> 12));
			out += (char)(0x80 | ((cp >> 6) & 0x3F));
			out += (char)(0x80 | (cp & 0x3F));
		}
		else {
			out += (char)(0xF0 | (cp >> 18));
			out += (char)(0x80 | ((cp >> 12) & 0x3F));
			out += (char)(0x80 | ((cp >> 6) & 0x3F));
			out += (char)(0x80 | (cp & 0x3F));
		}
	}

	bool Hex4(unsigned &cp) {
		if (pos_ + 4 > s_.size())
			return false;
		cp = 0;
		for (int i = 0; i < 4; i++) {
			char h = s_[pos_ + i];
			cp <<= 4;
			if (h >= '0' && h <= '9')
				cp |= h - '0';
			else if (h >= 'a' && h <= 'f')
				cp |= h - 'a' + 10;
			else if (h >= 'A' && h <= 'F')
				cp |= h - 'A' + 10;
			else
				return false;
		}
		pos_ += 4;
		return true;
	}

	bool String(std::string &out) {
		pos_++; // opening quote
		for (;;) {
			if (pos_ >= s_.size())
				return Error("string");
			unsigned char c = (unsigned char)s_[pos_];
			if (c == '"') {
				pos_++;
				return true;
			}
			if (c < 0x20)
				return Error(c == '\n' || c == '\r' ? "string" : "control");
			if (c != '\\') {
				out += (char)c;
				pos_++;
				continue;
			}
			pos_++;
			if (pos_ >= s_.size())
				return Error("string");
			char e = s_[pos_++];
			switch (e) {
			case '"': out += '"'; break;
			case '\\': out += '\\'; break;
			case '/': out += '/'; break;
			case 'b': out += '\b'; break;
			case 'f': out += '\f'; break;
			case 'n': out += '\n'; break;
			case 'r': out += '\r'; break;
			case 't': out += '\t'; break;
			case 'u': {
				unsigned cp;
				if (!Hex4(cp))
					return Error("escape");
				if (cp >= 0xD800 && cp <= 0xDBFF && pos_ + 6 <= s_.size() &&
					s_[pos_] == '\\' && s_[pos_ + 1] == 'u') {
					pos_ += 2;
					unsigned low;
					if (!Hex4(low) || low < 0xDC00 || low > 0xDFFF)
						return Error("escape");
					cp = 0x10000 + ((cp - 0xD800) << 10) + (low - 0xDC00);
				}
				Utf8(cp, out);
				break;
			}
			default:
				return Error("escape");
			}
		}
	}
};

// ---- steps ----------------------------------------------------------------

struct ActionName {
	const char *name;
	Action action;
	const char *field; // the field this action uses, "" = none
};

const ActionName kActions[] = {
	{"send", ActSend, "raw"},
	{"expect", ActExpect, "code"},
	{"starttls", ActStartTls, ""},
	{"auth", ActAuth, "method"},
	{"data", ActData, ""},
	{"sleep", ActSleep, "ms"},
};
const int kActionCount = sizeof(kActions) / sizeof(kActions[0]);

const char *const kMacros[] = {"{{HELO}}", "{{FROM}}", "{{TO}}", "{{SIZE}}",
	"{{SIZE_PLUS}}"};

bool SetProblem(Problem &p, ProblemCode code, int step, int line,
	const std::string &detail) {
	p.code = code;
	p.step = step;
	p.line = line;
	p.detail = detail;
	return false;
}

// The command word of a line: "mail from:<a>" -> "MAIL".
std::string Verb(const std::string &raw) {
	std::string v;
	for (size_t i = 0; i < raw.size(); i++) {
		char c = raw[i];
		if (c == ' ' || c == ':' || c == '\t')
			break;
		v += (char)toupper((unsigned char)c);
	}
	return v;
}

bool HasRecipient(const std::string &raw) {
	return raw.find("{{TO}}") != std::string::npos;
}

bool BadMacro(const std::string &raw, std::string &macro) {
	size_t at = 0;
	while ((at = raw.find("{{", at)) != std::string::npos) {
		size_t end = raw.find("}}", at);
		std::string m = end == std::string::npos ? raw.substr(at) :
			raw.substr(at, end + 2 - at);
		bool known = false;
		for (size_t k = 0; k < sizeof(kMacros) / sizeof(kMacros[0]); k++)
			known = known || m == kMacros[k];
		if (!known) {
			macro = m;
			return true;
		}
		at += m.size();
	}
	return false;
}

void Escape(const std::string &s, std::string &out) {
	static const char hex[] = "0123456789abcdef";
	out += '"';
	for (size_t i = 0; i < s.size(); i++) {
		unsigned char c = (unsigned char)s[i];
		if (c == '"')
			out += "\\\"";
		else if (c == '\\')
			out += "\\\\";
		else if (c == '\r')
			out += "\\r";
		else if (c == '\n')
			out += "\\n";
		else if (c == '\t')
			out += "\\t";
		else if (c < 0x20) {
			out += "\\u00";
			out += hex[c >> 4];
			out += hex[c & 15];
		}
		else
			out += (char)c;
	}
	out += '"';
}

// Preset builders.
Step S(const std::string &raw) {
	Step s;
	s.action = ActSend;
	s.raw = raw;
	return s;
}

Step E(int code) {
	Step s;
	s.action = ActExpect;
	s.code = code;
	return s;
}

Step A(Action action, const std::string &method = "login") {
	Step s;
	s.action = action;
	s.method = method;
	return s;
}

std::vector<Step> PostfixSteps() {
	std::vector<Step> v;
	v.push_back(E(220));
	v.push_back(S("EHLO {{HELO}}"));
	v.push_back(E(250));
	v.push_back(A(ActStartTls));
	v.push_back(A(ActAuth, "login"));
	v.push_back(S("MAIL FROM:<{{FROM}}> SIZE={{SIZE}} BODY=8BITMIME"));
	v.push_back(S("RCPT TO:<{{TO}}>"));
	v.push_back(S("DATA"));
	v.push_back(E(250));
	v.push_back(E(250));
	v.push_back(E(354));
	v.push_back(A(ActData));
	v.push_back(S("QUIT"));
	v.push_back(E(250));
	v.push_back(E(221));
	return v;
}

std::vector<Step> EximSteps() {
	std::vector<Step> v = PostfixSteps();
	v[4].method = "plain";
	v[5].raw = "MAIL FROM:<{{FROM}}> SIZE={{SIZE_PLUS}}";
	v.pop_back(); // Exim closes without waiting for 221
	return v;
}

std::vector<Step> ClassicSteps(int heloMode) {
	std::vector<Step> v;
	v.push_back(E(220));
	if (heloMode == 2 || heloMode == 1) {
		v.push_back(S(heloMode == 2 ? "EHLO {{HELO}}" : "HELO {{HELO}}"));
		v.push_back(E(250));
	}
	if (heloMode == 2)
		v.push_back(A(ActStartTls));
	v.push_back(A(ActAuth, "login"));
	v.push_back(S("MAIL FROM: <{{FROM}}> SIZE={{SIZE}}"));
	v.push_back(E(250));
	v.push_back(S("RCPT TO: <{{TO}}>"));
	v.push_back(E(250));
	v.push_back(S("DATA"));
	v.push_back(E(354));
	v.push_back(A(ActData));
	v.push_back(E(250));
	v.push_back(S("QUIT"));
	v.push_back(E(221));
	return v;
}

bool SameSteps(const std::vector<Step> &a, const std::vector<Step> &b) {
	if (a.size() != b.size())
		return false;
	for (size_t i = 0; i < a.size(); i++) {
		const Step &x = a[i], &y = b[i];
		if (x.action != y.action || x.raw != y.raw || x.code != y.code ||
			x.ms != y.ms || x.method != y.method || x.comment != y.comment ||
			x.enabled != y.enabled)
			return false;
	}
	return true;
}

} // namespace

bool Parse(const std::string &json, std::vector<Step> &steps, Problem &problem) {
	steps.clear();
	problem = Problem();
	Value root;
	std::string error;
	int line = 0;
	Reader reader(json);
	if (!reader.Read(root, error, line))
		return SetProblem(problem, PrJson, 0, line, error);
	if (root.kind != Value::Array)
		return SetProblem(problem, PrNotArray, 0, root.line, "");
	if (root.items.empty())
		return SetProblem(problem, PrEmpty, 0, root.line, "");
	for (size_t i = 0; i < root.items.size(); i++) {
		const Value &v = root.items[i];
		int n = (int)i + 1;
		if (v.kind != Value::Object)
			return SetProblem(problem, PrNotObject, n, v.line, "");
		Step step;
		step.line = v.line;
		const ActionName *action = 0;
		for (size_t f = 0; f < v.fields.size(); f++)
			if (v.fields[f].first == "action") {
				const Value &a = v.fields[f].second;
				if (a.kind != Value::Text)
					return SetProblem(problem, PrBadType, n, v.line, "action");
				for (int k = 0; k < kActionCount && !action; k++)
					if (a.text == kActions[k].name)
						action = &kActions[k];
				if (!action)
					return SetProblem(problem, PrUnknownAction, n, v.line, a.text);
			}
		if (!action)
			return SetProblem(problem, PrMissingField, n, v.line, "action");
		step.action = action->action;
		bool has = false;
		for (size_t f = 0; f < v.fields.size(); f++) {
			const std::string &name = v.fields[f].first;
			const Value &x = v.fields[f].second;
			if (name == "action")
				continue;
			bool text = name == "raw" || name == "method" || name == "comment";
			bool number = name == "code" || name == "ms";
			bool flag = name == "enabled";
			bool allowed = name == "comment" || name == "enabled" ||
				name == action->field;
			if (!allowed)
				return SetProblem(problem, PrUnknownField, n, v.line, name);
			if ((text && x.kind != Value::Text) || (flag && x.kind != Value::Bool) ||
				(number && (x.kind != Value::Number || !x.integral ||
				x.number < -2147483647.0 || x.number > 2147483647.0)))
				return SetProblem(problem, PrBadType, n, v.line, name);
			if (name == action->field)
				has = true;
			if (name == "raw") {
				step.raw = x.text;
				if (step.raw.size() >= 2 &&
					step.raw.compare(step.raw.size() - 2, 2, "\r\n") == 0)
					step.raw.erase(step.raw.size() - 2);
			}
			else if (name == "code")
				step.code = (int)x.number;
			else if (name == "ms")
				step.ms = (int)x.number;
			else if (name == "method")
				step.method = x.text;
			else if (name == "comment")
				step.comment = x.text;
			else if (name == "enabled")
				step.enabled = x.flag;
		}
		bool required = step.action == ActSend || step.action == ActExpect ||
			step.action == ActSleep;
		if (required && !has && step.enabled)
			return SetProblem(problem, PrMissingField, n, v.line, action->field);
		steps.push_back(step);
	}
	return true;
}

bool Validate(const std::vector<Step> &steps, Problem &problem,
	std::vector<int> *consumers) {
	problem = Problem();
	struct Pending {
		int step;       // -1: the greeting
		std::string verb;
	};
	std::deque<Pending> queue;
	Pending greeting = {-1, "CONNECT"};
	queue.push_back(greeting);
	std::vector<int> consumer(steps.size(), -1);
	std::string lastChecked;
	bool sawEhlo = false, sawRcpt = false;
	int dataSteps = 0;
	for (size_t i = 0; i < steps.size(); i++) {
		const Step &s = steps[i];
		int n = (int)i + 1;
		if (!s.enabled)
			continue;
		switch (s.action) {
		case ActSend: {
			std::string macro;
			if (s.raw.empty())
				return SetProblem(problem, PrRawEmpty, n, s.line, "");
			if (s.raw.find('\r') != std::string::npos ||
				s.raw.find('\n') != std::string::npos)
				return SetProblem(problem, PrRawNewline, n, s.line, "");
			if (BadMacro(s.raw, macro))
				return SetProblem(problem, PrUnknownMacro, n, s.line, macro);
			Pending p = {(int)i, Verb(s.raw)};
			if (p.verb == "EHLO")
				sawEhlo = true;
			if (HasRecipient(s.raw))
				sawRcpt = true;
			queue.push_back(p);
			break;
		}
		case ActExpect:
			if (s.code < 100 || s.code > 599)
				return SetProblem(problem, PrBadCode, n, s.line, "");
			if (queue.empty())
				return SetProblem(problem, PrExpectWithoutCommand, n, s.line, "");
			if (queue.front().step >= 0)
				consumer[queue.front().step] = (int)i;
			lastChecked = queue.front().verb;
			queue.pop_front();
			break;
		case ActStartTls:
			if (!queue.empty())
				return SetProblem(problem, PrPendingBeforeTls, n, s.line,
					queue.front().verb);
			if (!sawEhlo)
				return SetProblem(problem, PrTlsWithoutEhlo, n, s.line, "");
			break;
		case ActAuth:
			if (s.method != "login" && s.method != "plain")
				return SetProblem(problem, PrBadMethod, n, s.line, s.method);
			if (!queue.empty())
				return SetProblem(problem, PrPendingBeforeAuth, n, s.line,
					queue.front().verb);
			break;
		case ActData: {
			if (dataSteps > 0)
				return SetProblem(problem, PrManyData, n, s.line, "");
			if (!queue.empty())
				return SetProblem(problem, PrRepliesBeforeData, n, s.line,
					queue.front().verb);
			if (!sawRcpt)
				return SetProblem(problem, PrNoRcpt, n, s.line, "");
			if (lastChecked != "DATA")
				return SetProblem(problem, PrNoDataCommand, n, s.line, "");
			dataSteps++;
			Pending p = {(int)i, "."};
			queue.push_back(p);
			break;
		}
		case ActSleep:
			if (s.ms < 1 || s.ms > 600000)
				return SetProblem(problem, PrBadMs, n, s.line, "");
			break;
		}
	}
	if (dataSteps == 0)
		return SetProblem(problem, PrNoData, 0, 0, "");
	for (size_t q = 0; q < queue.size(); q++)
		if (queue[q].verb != "QUIT") {
			int step = queue[q].step;
			return SetProblem(problem, PrUnanswered, step + 1,
				step >= 0 ? steps[step].line : 0, queue[q].verb);
		}
	if (consumers)
		*consumers = consumer;
	return true;
}

bool Load(const std::string &json, std::vector<Step> &steps, Problem &problem) {
	return Parse(json, steps, problem) && Validate(steps, problem);
}

std::string ToJson(const std::vector<Step> &steps) {
	std::string out = "[\r\n";
	for (size_t i = 0; i < steps.size(); i++) {
		const Step &s = steps[i];
		const char *name = "send";
		for (int k = 0; k < kActionCount; k++)
			if (kActions[k].action == s.action)
				name = kActions[k].name;
		out += "  {\"action\": \"";
		out += name;
		out += "\"";
		switch (s.action) {
		case ActSend:
			out += ", \"raw\": ";
			Escape(s.raw, out);
			break;
		case ActExpect:
			out += ", \"code\": " + std::to_string(s.code);
			break;
		case ActSleep:
			out += ", \"ms\": " + std::to_string(s.ms);
			break;
		case ActAuth:
			out += ", \"method\": ";
			Escape(s.method, out);
			break;
		default:
			break;
		}
		if (!s.comment.empty()) {
			out += ", \"comment\": ";
			Escape(s.comment, out);
		}
		if (!s.enabled)
			out += ", \"enabled\": false";
		out += i + 1 < steps.size() ? "},\r\n" : "}\r\n";
	}
	return out + "]\r\n";
}

const std::vector<Preset> &Presets() {
	static std::vector<Preset> presets;
	if (presets.empty()) {
		Preset p;
		p.id = "postfix";
		p.json = ToJson(PostfixSteps());
		presets.push_back(p);
		p.id = "exim";
		p.json = ToJson(EximSteps());
		presets.push_back(p);
		p.id = "classic";
		p.json = ToJson(ClassicSteps(2));
		presets.push_back(p);
	}
	return presets;
}

bool PresetJson(const std::string &id, std::string &json) {
	const std::vector<Preset> &all = Presets();
	for (size_t i = 0; i < all.size(); i++)
		if (all[i].id == id) {
			json = all[i].json;
			return true;
		}
	return false;
}

std::string ClassicJson(int heloMode) {
	return ToJson(ClassicSteps(heloMode));
}

bool SameDialog(const std::string &a, const std::string &b) {
	std::vector<Step> x, y;
	Problem p;
	if (Parse(a, x, p) && Parse(b, y, p))
		return SameSteps(x, y);
	return a == b;
}

// ---- running a dialog -----------------------------------------------------

namespace {

std::string Upper(const std::string &s) {
	std::string u;
	for (size_t i = 0; i < s.size(); i++)
		u += (char)toupper((unsigned char)s[i]);
	return u;
}

int ReplyCode(const std::string &r) {
	if (r.size() < 3 || !isdigit((unsigned char)r[0]) ||
		!isdigit((unsigned char)r[1]) || !isdigit((unsigned char)r[2]))
		return 0;
	return (r[0] - '0') * 100 + (r[1] - '0') * 10 + (r[2] - '0');
}

void Replace(std::string &s, const std::string &from, const std::string &to) {
	size_t at = 0;
	while ((at = s.find(from, at)) != std::string::npos) {
		s.replace(at, from.size(), to);
		at += to.size();
	}
}

// What the server said in its reply to EHLO.
struct Caps {
	bool known;
	std::set<std::string> words;
	std::vector<std::string> auth;
	Caps() : known(false) {
	}
	void Clear() {
		known = false;
		words.clear();
		auth.clear();
	}
	void FromEhlo(const std::string &reply) {
		Clear();
		known = true;
		size_t start = 0;
		int n = 0;
		while (start <= reply.size()) {
			size_t end = reply.find("\r\n", start);
			std::string line = reply.substr(start, end == std::string::npos ?
				std::string::npos : end - start);
			if (n++ > 0 && line.size() > 4) {
				std::string text = Upper(line.substr(4));
				for (size_t i = 0; i < text.size(); i++)
					if (text[i] == '=')
						text[i] = ' ';
				std::vector<std::string> parts;
				std::string w;
				for (size_t i = 0; i <= text.size(); i++)
					if (i == text.size() || text[i] == ' ') {
						if (!w.empty())
							parts.push_back(w);
						w.clear();
					}
					else
						w += text[i];
				if (!parts.empty()) {
					words.insert(parts[0]);
					if (parts[0] == "AUTH")
						auth.insert(auth.end(), parts.begin() + 1, parts.end());
				}
			}
			if (end == std::string::npos)
				break;
			start = end + 2;
		}
	}
	bool Has(const char *w) const {
		return known && words.count(w) > 0;
	}
	bool HasAuth(const std::string &m) const {
		for (size_t i = 0; i < auth.size(); i++)
			if (auth[i] == m)
				return true;
		return false;
	}
};

class Runner {
public:
	Runner(const std::vector<Step> &steps, const Vars &v, const Options &o,
		Transport &t) : steps_(steps), v_(v), o_(o), t_(t), stopped_(false),
		payloadPending_(false) {
	}

	Result Go() {
		r_.encrypted = o_.alreadyTls;
		r_.rcptCodes.assign(v_.to.size(), 0);
		r_.rcptReplies.assign(v_.to.size(), std::string());
		r_.rcptAccepted.assign(v_.to.size(), false);
		Problem problem;
		if (!Validate(steps_, problem, &consumers_)) {
			r_.outcome = OutRejected;
			r_.step = problem.step;
			r_.reply = "invalid dialog";
			return r_;
		}
		Entry greeting;
		greeting.step = -1;
		greeting.consumer = -1;
		for (size_t i = 0; i < steps_.size(); i++)
			if (steps_[i].enabled && steps_[i].action == ActExpect) {
				greeting.consumer = (int)i; // the first expect checks the greeting
				break;
			}
		queue_.push_back(greeting);
		for (size_t i = 0; i < steps_.size() && !stopped_; i++)
			if (steps_[i].enabled)
				DoStep((int)i);
		if (!stopped_ && Flush((int)steps_.size() - 1))
			r_.outcome = OutSent;
		if (r_.accepted)
			r_.outcome = OutSent; // whatever happened after the 250 to "."
		return r_;
	}

private:
	struct Entry {
		int step;         // the command step, -1 for the greeting
		int consumer;     // the expect step that checks the reply, -1 = none
		std::string verb;
		bool group;       // one line per recipient
		int greet;        // 1 = EHLO, 2 = HELO
		bool read;
		std::vector<std::string> replies;
		Entry() : step(-1), consumer(-1), group(false), greet(0), read(false) {
		}
	};

	const std::vector<Step> &steps_;
	const Vars &v_;
	const Options &o_;
	Transport &t_;
	std::vector<int> consumers_;
	std::deque<Entry> queue_;
	std::string out_;
	Caps caps_;
	std::string lastEhlo_;
	Result r_;
	bool stopped_;
	bool payloadPending_;

	bool Stop(Outcome outcome, int step, const std::string &reply) {
		r_.outcome = outcome;
		r_.step = step + 1;
		r_.reply = reply;
		stopped_ = true;
		return false;
	}

	bool Pipelining() const {
		return caps_.Has("PIPELINING");
	}

	bool TlsMissing() const {
		return o_.tls == TlsRequired && !r_.encrypted;
	}

	bool Flush(int step) {
		if (out_.empty())
			return true;
		bool ok = t_.Write(out_);
		out_.clear();
		if (payloadPending_)
			r_.dataSent = true;
		payloadPending_ = false;
		return ok || Stop(OutNetwork, step, "");
	}

	bool ReadOne(int step, std::string &reply) {
		if (!t_.ReadReply(reply))
			return Stop(OutNetwork, step, "");
		t_.Log(false, reply);
		return true;
	}

	// Reads the replies of one command and checks them against its expect.
	bool ReadEntry(Entry &e, int step) {
		size_t count = e.group ? v_.to.size() : 1;
		while (e.replies.size() < count) {
			std::string reply;
			if (!ReadOne(step, reply))
				return false;
			e.replies.push_back(reply);
		}
		e.read = true;
		return Check(e);
	}

	bool Check(const Entry &e) {
		if (e.greet == 1 && !e.replies.empty() && ReplyCode(e.replies[0]) == 250)
			caps_.FromEhlo(e.replies[0]);
		if (e.greet == 2)
			caps_.Clear();
		if (e.consumer < 0)
			return true;
		int want = steps_[e.consumer].code;
		if (e.group) {
			int ok = 0;
			for (size_t k = 0; k < e.replies.size() && k < r_.rcptCodes.size(); k++) {
				r_.rcptCodes[k] = ReplyCode(e.replies[k]);
				r_.rcptReplies[k] = e.replies[k];
				r_.rcptAccepted[k] = r_.rcptCodes[k] == want;
				ok += r_.rcptAccepted[k] ? 1 : 0;
			}
			if (ok == 0)
				return Stop(OutAllRcptRejected, e.consumer,
					e.replies.empty() ? std::string() : e.replies.back());
			return true;
		}
		const std::string &reply = e.replies[0];
		if (ReplyCode(reply) != want)
			return Stop(OutRejected, e.consumer, reply);
		if (e.verb == ".")
			r_.accepted = true;
		return true;
	}

	// Without PIPELINING every reply is read before the next command.
	bool ReadPending(int step) {
		for (size_t q = 0; q < queue_.size(); q++)
			if (!queue_[q].read && queue_[q].consumer >= 0 &&
				!ReadEntry(queue_[q], step))
				return false;
		return true;
	}

	std::string MailLine(const std::string &line) {
		size_t gt = line.find('>');
		if (gt == std::string::npos)
			return line;
		std::string out = line.substr(0, gt + 1), w;
		std::string rest = line.substr(gt + 1);
		for (size_t i = 0; i <= rest.size(); i++) {
			if (i < rest.size() && rest[i] != ' ') {
				w += rest[i];
				continue;
			}
			if (w.empty())
				continue;
			std::string u = Upper(w);
			bool keep = caps_.known;
			if (keep && u.compare(0, 5, "SIZE=") == 0)
				keep = caps_.Has("SIZE");
			else if (keep && u == "BODY=8BITMIME")
				keep = caps_.Has("8BITMIME") && v_.eightBit;
			else if (keep && u == "SMTPUTF8")
				keep = caps_.Has("SMTPUTF8");
			if (keep)
				out += " " + w;
			w.clear();
		}
		return out;
	}

	std::string Line(const std::string &raw, const std::string &to) {
		std::string line = ExpandMacros(raw, v_, to);
		if (v_.forceHelo && Upper(line.substr(0, 5)) == "EHLO ")
			line = "HELO " + line.substr(5);
		if (Verb(line) == "MAIL")
			line = MailLine(line);
		return line;
	}

	void DoSend(int i) {
		const Step &s = steps_[i];
		Entry e;
		e.step = i;
		e.consumer = consumers_[i];
		e.group = HasRecipient(s.raw);
		std::string first = Line(s.raw, v_.to.empty() ? "" : v_.to[0]);
		e.verb = Verb(first);
		e.greet = e.verb == "EHLO" ? 1 : e.verb == "HELO" ? 2 : 0;
		if (e.greet == 1)
			lastEhlo_ = first;
		// "Encryption only": not even the envelope goes in plain text, also
		// when the dialog has no starttls step (as 3.6 refused after HELO).
		if (TlsMissing() && (e.verb == "MAIL" || e.verb == "RCPT" ||
			e.verb == "DATA" || e.verb == "BDAT")) {
			r_.tlsWhy = "not-encrypted";
			Stop(OutTlsRefused, i, "");
			return;
		}
		bool pipe = Pipelining();
		if (!pipe && !ReadPending(i))
			return;
		queue_.push_back(e);
		Entry &q = queue_.back();
		size_t count = e.group ? v_.to.size() : 1;
		for (size_t k = 0; k < count; k++) {
			std::string line = k == 0 ? first : Line(s.raw, v_.to[k]);
			t_.Log(true, line);
			out_ += line + "\r\n";
			if (pipe)
				continue;
			if (!Flush(i))
				return;
			if (q.consumer >= 0) {
				std::string reply;
				if (!ReadOne(i, reply))
					return;
				q.replies.push_back(reply);
			}
		}
		if (!pipe && q.consumer >= 0) {
			q.read = true;
			if (!Check(q))
				return;
		}
	}

	bool Exchange(int i, const std::string &line, const std::string &shown,
		int want, std::string *got = 0) {
		t_.Log(true, shown);
		if (!t_.Write(line + "\r\n"))
			return Stop(OutNetwork, i, "");
		std::string reply;
		if (!ReadOne(i, reply))
			return false;
		if (got)
			*got = reply;
		if (ReplyCode(reply) != want)
			return Stop(OutRejected, i, reply);
		return true;
	}

	void DoStartTls(int i) {
		if (!Flush(i) || o_.alreadyTls || o_.tls == TlsNever)
			return;
		if (!caps_.Has("STARTTLS")) {
			if (o_.tls == TlsRequired) {
				r_.tlsWhy = "no-starttls";
				Stop(OutTlsRefused, i, "");
			}
			return;
		}
		t_.Log(true, "STARTTLS");
		std::string reply, why;
		TlsOutcome tls = t_.StartTls(reply, why); // the transport logs the reply
		if (tls != TlsOk) {
			r_.tlsWhy = why.empty() ? reply : why;
			Stop(o_.tls == TlsIfOffered && o_.fallbackPlain ? OutNeedPlainRetry :
				OutTlsRefused, i, reply);
			return;
		}
		r_.encrypted = true;
		caps_.Clear();
		std::string ehlo;
		if (Exchange(i, lastEhlo_, lastEhlo_, 250, &ehlo))
			caps_.FromEhlo(ehlo);
	}

	void DoAuth(int i) {
		if (!v_.hasAccount || !Flush(i))
			return;
		if (TlsMissing()) {
			r_.tlsWhy = "not-encrypted";
			Stop(OutTlsRefused, i, "");
			return;
		}
		std::string want = Upper(steps_[i].method);
		std::string other = want == "LOGIN" ? "PLAIN" : "LOGIN";
		if (!caps_.auth.empty() && !caps_.HasAuth(want) && caps_.HasAuth(other))
			want = other;
		if (want == "PLAIN") {
			std::string token = Base64(std::string(1, '\0') + v_.login +
				std::string(1, '\0') + v_.password);
			Exchange(i, "AUTH PLAIN " + token, "AUTH PLAIN ***", 235);
			return;
		}
		if (Exchange(i, "AUTH LOGIN", "AUTH LOGIN", 334) &&
			Exchange(i, Base64(v_.login), "***", 334))
			Exchange(i, Base64(v_.password), "***", 235);
	}

	void DoData(int i) {
		if (TlsMissing()) {
			r_.tlsWhy = "not-encrypted";
			Stop(OutTlsRefused, i, "");
			return;
		}
		bool pipe = Pipelining();
		if (!pipe && !ReadPending(i))
			return;
		Entry e;
		e.step = i;
		e.consumer = consumers_[i];
		e.verb = ".";
		queue_.push_back(e);
		t_.Log(true, v_.payload);
		out_ += v_.payload;
		payloadPending_ = true;
		if (pipe)
			return;
		if (Flush(i) && queue_.back().consumer >= 0)
			ReadEntry(queue_.back(), i);
	}

	void DoExpect(int i) {
		if (!Flush(i))
			return;
		Entry &e = queue_.front();
		if (!e.read && !ReadEntry(e, i))
			return;
		queue_.pop_front();
	}

	void DoStep(int i) {
		switch (steps_[i].action) {
		case ActSend:
			DoSend(i);
			break;
		case ActExpect:
			DoExpect(i);
			break;
		case ActStartTls:
			DoStartTls(i);
			break;
		case ActAuth:
			DoAuth(i);
			break;
		case ActData:
			DoData(i);
			break;
		case ActSleep:
			if (!Flush(i))
				return;
			t_.Pause(steps_[i].ms);
			if (t_.Cancelled())
				Stop(OutCancelled, i, "");
			break;
		}
	}
};

} // namespace

Result Run(const std::vector<Step> &steps, const Vars &v, const Options &o,
	Transport &t) {
	Runner runner(steps, v, o, t);
	return runner.Go();
}

std::string ExpandMacros(const std::string &raw, const Vars &v,
	const std::string &to) {
	std::string s = raw;
	Replace(s, "{{HELO}}", v.helo);
	Replace(s, "{{FROM}}", v.from);
	Replace(s, "{{TO}}", to);
	Replace(s, "{{SIZE_PLUS}}", std::to_string(v.size + 1024));
	Replace(s, "{{SIZE}}", std::to_string(v.size));
	return s;
}

std::string Base64(const std::string &bytes) {
	static const char abc[] =
		"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
	std::string out;
	size_t i = 0;
	for (; i + 2 < bytes.size(); i += 3) {
		unsigned n = ((unsigned char)bytes[i] << 16) |
			((unsigned char)bytes[i + 1] << 8) | (unsigned char)bytes[i + 2];
		out += abc[n >> 18];
		out += abc[(n >> 12) & 63];
		out += abc[(n >> 6) & 63];
		out += abc[n & 63];
	}
	if (i + 1 == bytes.size()) {
		unsigned n = (unsigned char)bytes[i] << 16;
		out += abc[n >> 18];
		out += abc[(n >> 12) & 63];
		out += "==";
	}
	else if (i + 2 == bytes.size()) {
		unsigned n = ((unsigned char)bytes[i] << 16) |
			((unsigned char)bytes[i + 1] << 8);
		out += abc[n >> 18];
		out += abc[(n >> 12) & 63];
		out += abc[(n >> 6) & 63];
		out += '=';
	}
	return out;
}

} // namespace smtpdialog
