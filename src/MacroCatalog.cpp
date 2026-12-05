// ---------------------------------------------------------------------------
// MacroCatalog - see MacroCatalog.h.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#include "MacroCatalog.h"
#include <cwchar>
#include <algorithm>

namespace macrocat {

Problem::Problem() : err(ErrNone), param(-1) {
}

namespace {

std::wstring Widen(const std::string &s) {
	return std::wstring(s.begin(), s.end());
}

std::wstring Trim(const std::wstring &s) {
	size_t a = s.find_first_not_of(L" \t\r\n");
	if (a == std::wstring::npos)
		return std::wstring();
	size_t b = s.find_last_not_of(L" \t\r\n");
	return s.substr(a, b - a + 1);
}

bool StartsWith(const std::wstring &s, const std::wstring &p) {
	return s.size() >= p.size() && s.compare(0, p.size(), p) == 0;
}

bool EndsWith(const std::wstring &s, const std::wstring &p) {
	return s.size() >= p.size() && s.compare(s.size() - p.size(), p.size(), p) == 0;
}

bool ToInt(const std::wstring &raw, long long &out) {
	std::wstring s = Trim(raw);
	size_t i = 0;
	bool negative = false;
	if (!s.empty() && (s[0] == L'+' || s[0] == L'-')) {
		negative = s[0] == L'-';
		i = 1;
	}
	if (i >= s.size() || s.size() - i > 12)
		return false;
	long long v = 0;
	for (; i < s.size(); i++) {
		if (s[i] < L'0' || s[i] > L'9')
			return false;
		v = v * 10 + (s[i] - L'0');
	}
	out = negative ? -v : v;
	return true;
}

std::wstring Num(long long v) {
	return std::to_wstring(v);
}

std::vector<std::wstring> Split(const std::wstring &s, wchar_t sep) {
	std::vector<std::wstring> parts;
	size_t start = 0;
	for (;;) {
		size_t p = s.find(sep, start);
		if (p == std::wstring::npos) {
			parts.push_back(s.substr(start));
			return parts;
		}
		parts.push_back(s.substr(start, p - start));
		start = p + 1;
	}
}

// "a-b" with two numbers.
bool Range(const std::wstring &s, std::wstring &from, std::wstring &to) {
	size_t dash = s.find(L'-');
	if (dash == std::wstring::npos)
		return false;
	long long a, b;
	if (!ToInt(s.substr(0, dash), a) || !ToInt(s.substr(dash + 1), b))
		return false;
	from = Num(a);
	to = Num(b);
	return true;
}

std::vector<std::wstring> Lines(const std::wstring &text) {
	std::vector<std::wstring> out, parts = Split(text, L'\n');
	for (size_t i = 0; i < parts.size(); i++) {
		std::wstring line = parts[i];
		if (!line.empty() && line[line.size() - 1] == L'\r')
			line.erase(line.size() - 1);
		if (!Trim(line).empty())
			out.push_back(line);
	}
	return out;
}

Param P(const char *id, Kind kind, std::wstring def, int min = 0, int max = 0,
	bool sameRow = false) {
	Param p;
	p.id = id;
	p.kind = kind;
	p.min = min;
	p.max = max;
	p.def = def;
	p.sameRow = sameRow;
	return p;
}

Param Choice(const char *id, std::vector<std::string> choices, std::wstring def) {
	Param p = P(id, KChoice, def);
	p.choices = choices;
	return p;
}

Def D(const char *name, Group group, std::vector<Param> params = std::vector<Param>()) {
	Def d;
	d.name = name;
	d.group = group;
	d.pair = false;
	d.lineStart = false;
	d.headerOnly = false;
	d.params = params;
	return d;
}

Def Pair(const char *name, Group group, Kind sampleKind, std::wstring sample) {
	Def d = D(name, group);
	d.pair = true;
	d.params.push_back(P("sample", sampleKind, sample));
	return d;
}

std::vector<std::string> Keys(const std::vector<macrogen::Client> &list) {
	std::vector<std::string> keys;
	for (size_t i = 0; i < list.size(); i++)
		keys.push_back(list[i].key);
	return keys;
}

std::vector<Def> MakeCatalog() {
	std::vector<Def> c;
	c.push_back(D("FROM_NAME", GLetter));
	c.push_back(D("FROM_ADDRESS", GLetter));
	c.push_back(D("SUBJECT", GLetter));
	Def message = D("MESSAGE", GLetter);
	message.headerOnly = true;
	c.push_back(message);
	// 1.0.10: the letter without HTML, for the text/plain part
	Def messageText = D("MESSAGE_TEXT", GLetter);
	messageText.headerOnly = true;
	c.push_back(messageText);
	Def encoding = D("ENCODING", GLetter);
	encoding.settings = "encoding";
	c.push_back(encoding);
	Def boundary = D("BOUNDARY", GLetter, {P("number", KInt, L"1", 1, 9)});
	boundary.settings = "boundary";
	c.push_back(boundary);
	Def messageId = D("MESSAGE_ID", GLetter,
		{Choice("client", Keys(macrogen::MessageIdClients()), L"outlook")});
	messageId.headerOnly = true;
	c.push_back(messageId);

	c.push_back(D("EMAIL", GRecipient));
	c.push_back(D("LOGIN", GRecipient));
	c.push_back(D("DOMAIN", GRecipient));
	c.push_back(D("RECIPIENT_NAME", GRecipient, {P("default", KText, L"")}));
	c.push_back(D("RECIPIENTS", GRecipient));

	c.push_back(D("RND_ALL", GRandom, {
		P("digits", KFlag, L"1"), P("latin_lower", KFlag, L"1", 0, 0, true),
		P("latin_upper", KFlag, L"1", 0, 0, true),
		P("cyr_lower", KFlag, L"0", 0, 0, true),
		P("cyr_upper", KFlag, L"0", 0, 0, true),
		P("from", KInt, L"10", 1, 1000), P("to", KInt, L"15", 1, 1000, true)}));
	// RANGE() of the engine cannot count spans over 2^31 (plan review C2).
	c.push_back(D("RANGE", GRandom, {P("from", KInt, L"1800", 0, 999999999),
		P("to", KInt, L"2500", 0, 999999999, true)}));
	c.push_back(D("OR", GRandom, {P("variants", KLines, L"1\n2\n3")}));
	c.push_back(D("RND_IP", GRandom, {P("a", KOctet, L"192"),
		P("b", KOctet, L"168", 0, 0, true), P("c", KOctet, L"*", 0, 0, true),
		P("d", KOctet, L"*", 0, 0, true)}));
	c.push_back(D("RND_SYMBOLS", GRandom, {
		Choice("kind", {"same", "mixed"}, L"mixed"),
		P("from", KInt, L"5", 1, 1000), P("to", KInt, L"10", 1, 1000, true)}));
	c.push_back(D("UUID", GRandom));
	c.push_back(D("MULTI", GRandom, {P("text", KText, L"text"),
		P("from", KInt, L"5", 0, 1000), P("to", KInt, L"10", 0, 1000, true)}));

	Param format = P("format", KEditChoice, L"dd.mm.yyyy");
	format.choices = {"dd.mm.yyyy", "d mmmm yyyy", "yyyy-mm-dd", "dd.mm.yyyy hh:nn"};
	c.push_back(D("DATE", GDate, {format, P("offset", KInt, L"0", -3650, 3650)}));
	c.push_back(D("DATE_TIME", GDate, {Choice("time", {"now", "random"}, L"now")}));
	c.push_back(D("TIMEZONE", GDate)); // 1.0.10: "+0300" for Date

	c.push_back(Pair("TAG", GText, KText, L"Hello, world"));
	c.push_back(Pair("STR", GText, KLines, L"1\n2\n3"));
	Def invis = D("STR_INVIS", GText);
	invis.lineStart = true;
	c.push_back(invis);
	c.push_back(Pair("RESYM", GText, KText,
		L"\u041F\u0440\u0438\u0432\u0435\u0442, \u043C\u0438\u0440"));

	c.push_back(Pair("URL", GEncode, KText, L"a b&c=1"));
	c.push_back(Pair("BASE64", GEncode, KText, L"Hello"));
	// 1.0.10: quoted-printable for a body part, RFC 2047 for a header
	c.push_back(Pair("QP", GEncode, KText, L"Hello, world = 1"));
	c.push_back(Pair("MIMEWORD", GEncode, KText,
		L"\u041f\u0440\u0438\u0432\u0435\u0442, \u043c\u0438\u0440"));
	c.push_back(D("HEX", GEncode, {P("code", KInt, L"189", 1, 255)}));

	c.push_back(D("PROXY", GNet));
	c.push_back(D("GET", GNet, {P("url", KText, L"https://example.com/")}));
	return c;
}

int ParamIndex(const Def &d, const char *id) {
	for (size_t i = 0; i < d.params.size(); i++)
		if (d.params[i].id == id)
			return (int)i;
	return -1;
}

bool Fail(Problem &problem, Err err, int param) {
	problem.err = err;
	problem.param = param;
	return false;
}

bool HasAny(const std::wstring &s, const wchar_t *chars) {
	return s.find_first_of(chars) != std::wstring::npos;
}

// Checks of one field; the macro-specific rules are in Build.
bool CheckParam(const Param &p, const std::wstring &v, int index, Problem &problem) {
	long long n;
	switch (p.kind) {
	case KFlag:
		if (v != L"0" && v != L"1")
			return Fail(problem, ErrRange, index);
		break;
	case KInt:
		if (!ToInt(v, n))
			return Fail(problem, ErrNotNumber, index);
		if (n < p.min || n > p.max)
			return Fail(problem, ErrRange, index);
		break;
	case KChoice: {
		bool known = false;
		for (size_t i = 0; i < p.choices.size(); i++)
			known = known || Widen(p.choices[i]) == v;
		if (!known)
			return Fail(problem, ErrRange, index);
		break;
	}
	case KOctet:
		if (Trim(v) != L"*" && (!ToInt(v, n) || n < 0 || n > 255))
			return Fail(problem, ErrOctet, index);
		break;
	default:
		break;
	}
	return true;
}

std::wstring Int(const std::wstring &v) {
	long long n = 0;
	ToInt(v, n);
	return Num(n);
}

const std::wstring kOpen = L"{%";
const std::wstring kClose = L"%}";

std::wstring Wrap(const std::wstring &body) {
	return kOpen + body + kClose;
}

// Length of the balanced macro at the start of `s`, 0 if none.
size_t MacroLength(const std::wstring &s) {
	if (!StartsWith(s, kOpen))
		return 0;
	int depth = 0;
	size_t i = 0;
	while (i + 1 < s.size()) {
		if (s.compare(i, 2, kOpen) == 0) {
			depth++;
			i += 2;
		}
		else if (s.compare(i, 2, kClose) == 0) {
			depth--;
			i += 2;
			if (depth == 0)
				return i;
		}
		else
			i++;
	}
	return 0;
}

// Every "{%" in `s` has its "%}" after it, and every "%}" its "{%" before:
// a text with a broken macro would break the macro it is put into.
bool Balanced(const std::wstring &s) {
	int depth = 0;
	size_t i = 0;
	while (i < s.size()) {
		if (s.compare(i, 2, kOpen) == 0) {
			depth++;
			i += 2;
		}
		else if (s.compare(i, 2, kClose) == 0) {
			if (--depth < 0)
				return false;
			i += 2;
		}
		else
			i++;
	}
	return depth == 0;
}

// The text between OPEN and CLOSE of one pair has no CLOSE of that pair
// before its OPEN: "{%TAG_OPEN%}a{%TAG_CLOSE%} b {%TAG_OPEN%}c{%TAG_CLOSE%}"
// is two pairs, not one.
bool PairInside(const std::wstring &inner, const std::wstring &open,
	const std::wstring &close) {
	int depth = 0;
	size_t i = 0;
	while (i < inner.size()) {
		if (inner.compare(i, open.size(), open) == 0) {
			depth++;
			i += open.size();
		}
		else if (inner.compare(i, close.size(), close) == 0) {
			if (--depth < 0)
				return false;
			i += close.size();
		}
		else
			i++;
	}
	return depth == 0;
}

// "NAME(args)" -> args.
bool Call(const std::wstring &body, const char *name, std::wstring &args) {
	std::wstring prefix = Widen(name) + L"(";
	if (!StartsWith(body, prefix) || !EndsWith(body, L")"))
		return false;
	args = body.substr(prefix.size(), body.size() - prefix.size() - 1);
	return true;
}

// "NAME{args}" -> args.
bool Block(const std::wstring &body, const char *name, std::wstring &args) {
	std::wstring prefix = Widen(name) + L"{";
	if (!StartsWith(body, prefix) || !EndsWith(body, L"}"))
		return false;
	args = body.substr(prefix.size(), body.size() - prefix.size() - 1);
	return true;
}

bool ParseBody(const Def &d, const std::wstring &body, std::vector<std::wstring> &v) {
	const std::string &n = d.name;
	std::wstring args;
	long long x;
	if (d.params.empty())
		return body == Widen(n);
	if (n == "BOUNDARY") {
		if (body == L"BOUNDARY") {
			v[0] = L"1";
			return true;
		}
		if (body.size() == 9 && StartsWith(body, L"BOUNDARY") && body[8] >= L'1' &&
			body[8] <= L'9') {
			v[0] = body.substr(8);
			return true;
		}
		return false;
	}
	if (n == "MESSAGE_ID") {
		if (body == L"MESSAGE_ID") {
			v[0] = L"random";
			return true;
		}
		if (!Call(body, "MESSAGE_ID", args))
			return false;
		const std::vector<std::string> &keys = d.params[0].choices;
		for (size_t i = 0; i < keys.size(); i++)
			if (Widen(keys[i]) == args) {
				v[0] = args;
				return true;
			}
		return false;
	}
	if (n == "RECIPIENT_NAME") {
		if (body == L"RECIPIENT_NAME") {
			v[0] = L"";
			return true;
		}
		if (!Call(body, "RECIPIENT_NAME", args))
			return false;
		v[0] = args;
		return true;
	}
	if (n == "RND_ALL") {
		if (!Call(body, "RND_ALL", args))
			return false;
		std::vector<std::wstring> parts = Split(args, L';');
		if (parts.size() != 6)
			return false;
		for (int i = 0; i < 5; i++) {
			if (parts[i] != L"0" && parts[i] != L"1")
				return false;
			v[i] = parts[i];
		}
		return Range(parts[5], v[5], v[6]);
	}
	if (n == "RANGE")
		return Call(body, "RANGE", args) && Range(args, v[0], v[1]);
	if (n == "OR") {
		if (!Block(body, "OR", args))
			return false;
		std::vector<std::wstring> parts = Split(args, L'|');
		std::wstring joined;
		for (size_t i = 0; i < parts.size(); i++)
			joined += (i ? L"\n" : L"") + parts[i];
		v[0] = joined;
		return true;
	}
	if (n == "RND_IP") {
		if (!Call(body, "RND_IP", args))
			return false;
		std::vector<std::wstring> parts = Split(args, L'.');
		if (parts.size() != 4)
			return false;
		for (int i = 0; i < 4; i++) {
			if (parts[i] == L"*")
				v[i] = parts[i];
			else if (ToInt(parts[i], x))
				v[i] = Num(x);
			else
				return false;
		}
		return true;
	}
	if (n == "RND_SYMBOLS") {
		if (!Call(body, "RND_SYMBOLS", args))
			return false;
		size_t semi = args.find(L';');
		if (semi == std::wstring::npos)
			return false;
		std::wstring key = args.substr(0, semi);
		if (key != L"0" && key != L"1")
			return false;
		v[0] = key == L"0" ? L"same" : L"mixed";
		return Range(args.substr(semi + 1), v[1], v[2]);
	}
	if (n == "MULTI") {
		if (!Block(body, "MULTI", args))
			return false;
		size_t semi = args.rfind(L';');
		if (semi == std::wstring::npos)
			return false;
		v[0] = args.substr(0, semi);
		return Range(args.substr(semi + 1), v[1], v[2]);
	}
	if (n == "DATE") {
		if (body == L"DATE")
			args.clear();
		else if (!Call(body, "DATE", args))
			return false;
		std::wstring format;
		int offset = 0;
		if (!macrogen::ParseDateArgs(args, format, offset))
			return false;
		v[0] = format;
		v[1] = Num(offset);
		return true;
	}
	if (n == "DATE_TIME") {
		if (!Call(body, "DATE_TIME", args) || (args != L"0" && args != L"1"))
			return false;
		v[0] = args == L"0" ? L"now" : L"random";
		return true;
	}
	if (n == "HEX") {
		if (!Call(body, "HEX", args) || !ToInt(args, x))
			return false;
		v[0] = Num(x);
		return true;
	}
	if (n == "GET") {
		if (!Call(body, "GET", args))
			return false;
		v[0] = args;
		return true;
	}
	return false;
}

bool IsCyrillic(wchar_t c) {
	return (c >= 0x0410 && c <= 0x044F) || c == 0x0401 || c == 0x0451;
}

bool NameChar(wchar_t c) {
	return (c >= L'A' && c <= L'Z') || (c >= L'a' && c <= L'z') ||
		(c >= L'0' && c <= L'9') || c == L'_' || IsCyrillic(c);
}

} // namespace

const std::vector<Def> &Catalog() {
	static const std::vector<Def> catalog = MakeCatalog();
	return catalog;
}

int Find(const std::string &name) {
	const std::vector<Def> &c = Catalog();
	for (size_t i = 0; i < c.size(); i++)
		if (c[i].name == name)
			return (int)i;
	return -1;
}

std::vector<std::wstring> Defaults(const Def &d) {
	std::vector<std::wstring> v;
	for (size_t i = 0; i < d.params.size(); i++)
		v.push_back(d.params[i].def);
	return v;
}

bool Build(const Def &d, const std::vector<std::wstring> &values,
	std::wstring &code, std::wstring &close, Problem &problem) {
	problem = Problem();
	code.clear();
	close.clear();
	if (values.size() != d.params.size())
		return Fail(problem, ErrRequired, -1);
	for (size_t i = 0; i < d.params.size(); i++)
		if (!CheckParam(d.params[i], values[i], (int)i, problem))
			return false;
	int from = ParamIndex(d, "from"), to = ParamIndex(d, "to");
	if (from >= 0 && to >= 0) {
		long long a = 0, b = 0;
		ToInt(values[from], a);
		ToInt(values[to], b);
		if (b < a)
			return Fail(problem, ErrFromTo, to);
	}
	const std::string &n = d.name;
	const std::vector<std::wstring> &v = values;
	if (d.pair) {
		code = Wrap(Widen(n) + L"_OPEN");
		close = Wrap(Widen(n) + L"_CLOSE");
		return true;
	}
	if (d.params.empty()) {
		code = Wrap(Widen(n));
		return true;
	}
	if (n == "BOUNDARY")
		code = Int(v[0]) == L"1" ? Wrap(L"BOUNDARY") : Wrap(L"BOUNDARY" + Int(v[0]));
	else if (n == "MESSAGE_ID")
		code = Wrap(L"MESSAGE_ID(" + v[0] + L")");
	else if (n == "RECIPIENT_NAME") {
		if (HasAny(v[0], L"();%{}|\r\n"))
			return Fail(problem, ErrBadChar, 0);
		code = v[0].empty() ? Wrap(L"RECIPIENT_NAME") :
			Wrap(L"RECIPIENT_NAME(" + v[0] + L")");
	}
	else if (n == "RND_ALL") {
		if (v[0] == L"0" && v[1] == L"0" && v[2] == L"0" && v[3] == L"0" && v[4] == L"0")
			return Fail(problem, ErrNoFlags, 0);
		code = Wrap(L"RND_ALL(" + v[0] + L";" + v[1] + L";" + v[2] + L";" + v[3] +
			L";" + v[4] + L";" + Int(v[5]) + L"-" + Int(v[6]) + L")");
	}
	else if (n == "RANGE")
		code = Wrap(L"RANGE(" + Int(v[0]) + L"-" + Int(v[1]) + L")");
	else if (n == "OR") {
		std::vector<std::wstring> variants = Lines(v[0]);
		std::wstring joined;
		for (size_t i = 0; i < variants.size(); i++) {
			if (variants[i].find(L'|') != std::wstring::npos)
				return Fail(problem, ErrPipe, 0);
			if (!Balanced(variants[i]))
				return Fail(problem, ErrMacroBraces, 0);
			joined += (i ? L"|" : L"") + variants[i];
		}
		if (variants.size() < 2)
			return Fail(problem, ErrFewVariants, 0);
		code = Wrap(L"OR{" + joined + L"}");
	}
	else if (n == "RND_IP") {
		std::wstring ip;
		for (int i = 0; i < 4; i++)
			ip += (i ? L"." : L"") + (Trim(v[i]) == L"*" ? std::wstring(L"*") : Int(v[i]));
		code = Wrap(L"RND_IP(" + ip + L")");
	}
	else if (n == "RND_SYMBOLS")
		code = Wrap(L"RND_SYMBOLS(" + std::wstring(v[0] == L"same" ? L"0" : L"1") + L";" +
			Int(v[1]) + L"-" + Int(v[2]) + L")");
	else if (n == "MULTI") {
		if (v[0].empty())
			return Fail(problem, ErrRequired, 0);
		if (HasAny(v[0], L"\r\n"))
			return Fail(problem, ErrBadChar, 0);
		if (!Balanced(v[0]))
			return Fail(problem, ErrMacroBraces, 0);
		code = Wrap(L"MULTI{" + v[0] + L";" + Int(v[1]) + L"-" + Int(v[2]) + L"}");
	}
	else if (n == "DATE") {
		std::wstring format = Trim(v[0]);
		if (HasAny(format, L"();%{}|\r\n"))
			return Fail(problem, ErrBadChar, 0);
		if (format.empty())
			format = L"dd.mm.yyyy";
		long long offset = 0;
		ToInt(v[1], offset);
		std::wstring shift = offset > 0 ? L";+" + Num(offset) :
			offset < 0 ? L";" + Num(offset) : L"";
		code = Wrap(L"DATE(" + format + shift + L")");
	}
	else if (n == "DATE_TIME")
		code = Wrap(std::wstring(L"DATE_TIME(") + (v[0] == L"now" ? L"0" : L"1") + L")");
	else if (n == "HEX")
		code = Wrap(L"HEX(" + Int(v[0]) + L")");
	else if (n == "GET") {
		std::wstring url = Trim(v[0]), lower;
		for (size_t i = 0; i < url.size(); i++)
			lower += (url[i] >= L'A' && url[i] <= L'Z') ? (wchar_t)(url[i] + 32) : url[i];
		if (!StartsWith(lower, L"http://") && !StartsWith(lower, L"https://"))
			return Fail(problem, ErrUrl, 0);
		if (HasAny(url, L"() \t\r\n"))
			return Fail(problem, ErrBadChar, 0);
		// the GET handler sends the address as it is: a macro in it would
		// reach the server as text
		if (url.find(kOpen) != std::wstring::npos ||
			url.find(kClose) != std::wstring::npos)
			return Fail(problem, ErrMacroInUrl, 0);
		code = Wrap(L"GET(" + url + L")");
	}
	else
		return Fail(problem, ErrRequired, -1);
	// The engine finds the end of a macro the same way: a "%" at the edge of
	// the text joins the macro's own brace ("{%OR{a|50%}%}" ends at "50%}").
	if (MacroLength(code) != code.size())
		return Fail(problem, ErrPercentEdge, 0);
	return true;
}

bool Parse(const std::wstring &raw, int &index, std::vector<std::wstring> &values) {
	// Replace writes back only the macro: spaces or line breaks around it
	// would be lost (final review #1).
	std::wstring text = Trim(raw);
	if (text != raw)
		return false;
	const std::vector<Def> &c = Catalog();
	for (size_t i = 0; i < c.size(); i++) {
		if (!c[i].pair)
			continue;
		std::wstring open = Wrap(Widen(c[i].name) + L"_OPEN");
		std::wstring close = Wrap(Widen(c[i].name) + L"_CLOSE");
		if (StartsWith(text, open) && EndsWith(text, close) &&
			text.size() >= open.size() + close.size()) {
			std::wstring inner = text.substr(open.size(),
				text.size() - open.size() - close.size());
			if (!PairInside(inner, open, close))
				return false;
			values = Defaults(c[i]);
			values[0] = inner;
			index = (int)i;
			return true;
		}
	}
	size_t length = MacroLength(text);
	if (length == 0 || length != text.size())
		return false;
	std::wstring body = text.substr(2, text.size() - 4);
	for (size_t i = 0; i < c.size(); i++) {
		if (c[i].pair)
			continue;
		std::vector<std::wstring> v = Defaults(c[i]);
		if (ParseBody(c[i], body, v)) {
			// Only when the constructor writes the very same text: otherwise
			// "Replace" would change the macro without the user knowing.
			std::wstring code, close;
			Problem problem;
			if (!Build(c[i], v, code, close, problem) || code != text)
				return false;
			index = (int)i;
			values = v;
			return true;
		}
	}
	return false;
}

std::vector<Completion> Completions() {
	std::vector<Completion> list;
	const std::vector<Def> &c = Catalog();
	for (size_t i = 0; i < c.size(); i++) {
		std::wstring code, close;
		Problem problem;
		Build(c[i], Defaults(c[i]), code, close, problem);
		Completion item;
		if (c[i].pair) {
			item.name = c[i].name + "_OPEN";
			item.code = code;
			list.push_back(item);
			item.name = c[i].name + "_CLOSE";
			item.code = close;
		}
		else {
			item.name = c[i].name;
			item.code = code;
		}
		list.push_back(item);
	}
	Completion user;
	user.name = "USER_";
	user.code = L"{%USER_MACROSNAME(1;1)%}";
	list.push_back(user);
	return list;
}

std::wstring BuildUser(const std::wstring &name, int mode, int repeat) {
	return Wrap(L"USER_" + name + L"(" + Num(mode) + L";" + Num(repeat) + L")");
}

bool ParseUser(const std::wstring &raw, std::wstring &name, int &mode, int &repeat) {
	std::wstring text = Trim(raw);
	if (text != raw)
		return false;
	if (!StartsWith(text, L"{%USER_") || !EndsWith(text, L")%}"))
		return false;
	std::wstring body = text.substr(7, text.size() - 10);
	size_t open = body.rfind(L'(');
	if (open == std::wstring::npos || open == 0)
		return false;
	std::vector<std::wstring> parts = Split(body.substr(open + 1), L';');
	long long m, r;
	if (parts.size() != 2 || !ToInt(parts[0], m) || !ToInt(parts[1], r) || m < 0 ||
		m > 2 || r < 0 || r > 1000000)
		return false;
	name = body.substr(0, open);
	mode = (int)m;
	repeat = (int)r;
	return true;
}

bool ValidUserName(const std::wstring &name) {
	if (name.empty() || name.size() > 64)
		return false;
	for (size_t i = 0; i < name.size(); i++)
		if (!NameChar(name[i]))
			return false;
	return true;
}

std::wstring CleanUserName(const std::wstring &raw) {
	std::wstring out;
	for (size_t i = 0; i < raw.size() && out.size() < 64; i++)
		out += NameChar(raw[i]) ? raw[i] : L'_';
	return out.empty() ? std::wstring(L"MACRO") : out;
}

std::vector<std::wstring> UserSamples(const std::vector<std::wstring> &lines,
	int mode, int repeat, int count, macrogen::Rng rng) {
	std::vector<std::wstring> out;
	if (lines.empty())
		return out;
	if (repeat < 1)
		repeat = 1;
	size_t pick = 0;
	int lastBlock = -1;
	for (int k = 0; k < count; k++) {
		int block = k / repeat;
		if (block != lastBlock) {
			if (mode == 1) {
				unsigned long long r = ((unsigned long long)(rng() & 0x7FFF) << 15) |
					(rng() & 0x7FFF);
				pick = (size_t)(r % lines.size());
			}
			else
				pick = (size_t)block % lines.size();
			lastBlock = block;
		}
		out.push_back(lines[pick]);
	}
	return out;
}

// ---- highlighting (1.0.9) ----
bool KnownMacro(const std::wstring &inner,
	const std::vector<std::wstring> &userNames) {
	static const wchar_t *exact[] = {L"STR_INVIS", L"STR_OPEN", L"STR_CLOSE",
		L"RECIPIENTS", L"FROM_NAME", L"MESSAGE", L"RECIPIENT_NAME", L"EMAIL",
		L"MESSAGE_TEXT", L"TIMEZONE", L"QP_OPEN", L"QP_CLOSE", L"MIMEWORD_OPEN",
		L"MIMEWORD_CLOSE",
		L"DATE", L"MESSAGE_ID", L"UUID", L"FROM_ADDRESS", L"SUBJECT",
		L"ENCODING", L"PROXY", L"LOGIN", L"DOMAIN", L"RESYM_OPEN",
		L"RESYM_CLOSE", L"TAG_OPEN", L"TAG_CLOSE", L"URL_OPEN", L"URL_CLOSE",
		L"BASE64_OPEN", L"BASE64_CLOSE"};
	static const wchar_t *prefix[] = {L"OR{", L"GET(", L"MULTI{",
		L"RECIPIENT_NAME(", L"DATE(", L"MESSAGE_ID(", L"RND_BOUNDARY(",
		L"BOUNDARY", L"RND_ALL", L"RND_SYMBOLS", L"RND_IP", L"DATE_TIME",
		L"RANGE", L"HEX"};
	if (inner.empty())
		return false;
	for (size_t i = 0; i < sizeof(exact) / sizeof(exact[0]); i++)
		if (inner == exact[i])
			return true;
	for (size_t i = 0; i < sizeof(prefix) / sizeof(prefix[0]); i++)
		if (inner.compare(0, std::wcslen(prefix[i]), prefix[i]) == 0)
			return true;
	if (inner.compare(0, 5, L"USER_") == 0)
		return macrogen::MatchUserMacro(inner, userNames) >= 0;
	return false;
}

std::vector<Span> ScanLine(const std::wstring &line,
	const std::vector<std::wstring> &userNames) {
	std::vector<Span> spans;
	std::vector<int> open;
	for (size_t i = 0; i + 1 < line.size();) {
		if (line.compare(i, 2, kOpen) == 0) {
			open.push_back((int)i);
			i += 2;
		}
		else if (line.compare(i, 2, kClose) == 0 && !open.empty()) {
			Span s;
			s.start = open.back();
			open.pop_back();
			s.end = (int)i + 2;
			s.depth = (int)open.size();
			s.kind = KnownMacro(line.substr(s.start + 2, s.end - s.start - 4),
				userNames) ? SpanMacro : SpanUnknown;
			spans.push_back(s);
			i += 2;
		}
		else
			i++;
	}
	// outer first: a later indicator paints over an earlier one
	std::stable_sort(spans.begin(), spans.end(), [](const Span &a, const Span &b) {
		return a.depth != b.depth ? a.depth < b.depth : a.start < b.start;
	});
	return spans;
}

bool MacroAt(const std::wstring &line, int pos, int &start, int &end) {
	std::vector<Span> spans = ScanLine(line, std::vector<std::wstring>());
	for (size_t i = 0; i < spans.size(); i++)
		if (pos >= spans[i].start && pos < spans[i].end) {
			start = spans[i].start;
			end = spans[i].end;
			return true;
		}
	return false;
}

} // namespace macrocat
