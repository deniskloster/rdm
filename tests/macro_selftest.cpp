// ---------------------------------------------------------------------------
// Macro self-test: generators of the new macros (Message-ID and boundary in
// the formats of mail programs, UUID, DATE, RND_SYMBOLS, user macro lookup)
// and the catalog of system macros used by the "Macros" window.
//
//   macro_selftest           (Mac: clang++ -std=c++17; VM: tests\build-tests.cmd)
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <regex>
#include <set>
#include <string>
#include <vector>
#include "MacroGen.h"
#include "MacroCatalog.h"

using namespace macrogen;

static int failures = 0;

static void Expect(bool ok, const std::string &what) {
	std::printf("%s %s\n", ok ? "PASS" : "FAIL", what.c_str());
	if (!ok)
		failures++;
}

static std::string Utf8(const std::wstring &w) {
	std::string out;
	for (size_t i = 0; i < w.size(); i++) {
		unsigned c = (unsigned)w[i];
		if (c < 0x80)
			out += (char)c;
		else if (c < 0x800) {
			out += (char)(0xC0 | (c >> 6));
			out += (char)(0x80 | (c & 0x3F));
		}
		else {
			out += (char)(0xE0 | (c >> 12));
			out += (char)(0x80 | ((c >> 6) & 0x3F));
			out += (char)(0x80 | (c & 0x3F));
		}
	}
	return out;
}

static void ExpectEq(const std::string &got, const std::string &want,
	const std::string &what) {
	Expect(got == want, what);
	if (got != want)
		std::printf("     got  %s\n     want %s\n", got.c_str(), want.c_str());
}

static void ExpectEqW(const std::wstring &got, const std::wstring &want,
	const std::string &what) {
	ExpectEq(Utf8(got), Utf8(want), what);
}

static void ExpectMatch(const std::string &got, const std::string &re,
	const std::string &what) {
	bool ok = std::regex_match(got, std::regex(re));
	Expect(ok, what);
	if (!ok)
		std::printf("     got  %s\n     want /%s/\n", got.c_str(), re.c_str());
}

// Deterministic generator: 15 random bits per call, like rand().
static unsigned g_seed = 12345;
static unsigned Lcg() {
	g_seed = g_seed * 1103515245u + 12345u;
	return (g_seed >> 16) & 0x7FFF;
}

static Moment Fixed(int y, int m, int d) {
	Moment now;
	now.year = y;
	now.month = m;
	now.day = d;
	now.hour = 14;
	now.minute = 5;
	now.second = 9;
	now.millisecond = 123;
	now.unixMs = 1796047509123LL;
	now.unixNs = 1796047509123456789LL;
	return now;
}

static bool BoundaryChars(const std::string &s) {
	const std::string ok = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ"
		"abcdefghijklmnopqrstuvwxyz'()+_,-./:=?";
	for (size_t i = 0; i < s.size(); i++)
		if (ok.find(s[i]) == std::string::npos)
			return false;
	return true;
}

static const char *const kUuidUpper =
	"[0-9A-F]{8}-[0-9A-F]{4}-4[0-9A-F]{3}-[89AB][0-9A-F]{3}-[0-9A-F]{12}";
static const char *const kUuidLower =
	"[0-9a-f]{8}-[0-9a-f]{4}-4[0-9a-f]{3}-[89ab][0-9a-f]{3}-[0-9a-f]{12}";

static void TestMessageId() {
	Moment now = Fixed(2026, 11, 30);
	const char *keys[] = {"random", "thebat", "postfix", "apple", "outlook",
		"gmail", "thunderbird", "yahoo", "yandex", "exim", "exchange",
		"evolution", "claws"};
	const std::vector<Client> &clients = MessageIdClients();
	bool order = clients.size() == 13;
	for (size_t i = 0; order && i < clients.size(); i++)
		order = std::string(clients[i].key) == keys[i];
	Expect(order, "MessageIdClients: 13 keys in the order of the spec");

	struct Case {
		const char *key;
		std::string re;
	};
	std::string dom = "@example\\.com>$";
	Case cases[] = {
		{"random", "^<\\d+\\.[0-9a-f]{16}" + dom},
		{"thebat", "^<\\d{10}\\.20261130140509" + dom},
		{"postfix", "^<20261130140509\\.[0-9A-F]{6}" + dom},
		{"apple", std::string("^<") + kUuidUpper + dom},
		{"outlook", "^<[A-Z0-9]{32}\\.[A-Z0-9]{16}" + dom},
		{"gmail", "^<CAD[A-Za-z0-9]{32}@mail\\.example\\.com>$"},
		{"thunderbird", std::string("^<") + kUuidLower + dom},
		{"yahoo", "^<\\d{1,19}\\.\\d{1,19}" + dom},
		{"yandex", "^<[A-Za-z0-9]{20}" + dom},
		{"exim", "^<E1[A-Za-z0-9]{5}-[A-Za-z0-9]{6}-[A-Z0-9]{2}" + dom},
		{"exchange", "^<[0-9A-F]{32}@[A-Z0-9]+[0-9]{2}MB[0-9]{4}\\.[a-z]+[0-9]{2}"
			"\\.prod\\.outlook\\.com>$"},
		{"evolution", "^<\\d+\\.\\d{1,4}\\.[1-9]\\.camel" + dom},
		{"claws", "^<20261130140509\\.[0-9a-f]{8}" + dom},
	};
	for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); i++)
		ExpectMatch(MessageId(cases[i].key, "news@example.com", Lcg, now),
			cases[i].re, std::string("MessageId ") + cases[i].key);
	ExpectMatch(MessageId("x", "", Lcg, now),
		"^<\\d+\\.[0-9a-f]{16}@localhost>$",
		"MessageId: unknown client and no sender -> random @localhost");
	ExpectMatch(MessageId("outlook", "Ivan <ivan@mail.test> ", Lcg, now),
		"^<[A-Z0-9]{32}\\.[A-Z0-9]{16}@mail\\.test>$",
		"MessageId: domain of a sender with a display name");
	ExpectMatch(MessageId("outlook", "a@\xD0\xBF\xD0\xBE.\xD1\x80\xD1\x84", Lcg, now),
		"^<[A-Z0-9]{32}\\.[A-Z0-9]{16}@localhost>$",
		"MessageId: a non-ASCII domain -> localhost");
	Expect(MessageId("outlook", "a@b.test", Lcg, now) !=
		MessageId("outlook", "a@b.test", Lcg, now), "MessageId: two calls differ");
}

static void TestBoundary() {
	Moment now = Fixed(2026, 11, 30);
	const char *keys[] = {"random", "outlook", "thunderbird", "apple", "gmail",
		"thebat", "sendmail", "postfix", "yahoo", "yandex", "exchange", "zoho"};
	const std::vector<Client> &clients = BoundaryClients();
	bool order = clients.size() == 12;
	for (size_t i = 0; order && i < clients.size(); i++)
		order = std::string(clients[i].key) == keys[i];
	Expect(order, "BoundaryClients: 12 keys in the order of the spec");

	struct Case {
		const char *key;
		std::string re;
	};
	Case cases[] = {
		{"random", "^----=_Part_[A-Za-z0-9]{8}\\.\\d+$"},
		{"outlook", "^----_=_NextPart_\\d{3}_[0-9A-F]{8}\\.[0-9A-F]{8}$"},
		{"thunderbird", "^-{12}[0-9a-f]{24}$"},
		{"apple", std::string("^Apple-Mail=_") + kUuidUpper + "$"},
		{"gmail", "^0{12}[0-9a-f]{16}$"},
		{"thebat", "^-{10}[0-9a-f]{16}$"},
		{"sendmail", "^={15}[0-9a-f]{10}==$"},
		{"postfix", std::string("^=_") + kUuidLower + "$"},
		{"yahoo", "^\\d{10}-\\d{10}-=:\\d{5}$"},
		{"yandex", "^----==_mimepart_[0-9a-f]{6,}$"},
		{"exchange", "^_\\d{3}_[0-9A-F]{32}_$"},
		{"zoho", "^----=_Part_\\d{1,3}_\\d{10}\\.\\d+$"},
	};
	for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
		std::string b = Boundary(cases[i].key, Lcg, now);
		ExpectMatch(b, cases[i].re, std::string("Boundary ") + cases[i].key);
		Expect(BoundaryChars(b) && b.size() >= 1 && b.size() <= 70,
			std::string("Boundary chars and length (RFC 2046) ") + cases[i].key);
	}
	ExpectMatch(Boundary("nope", Lcg, now), "^----=_Part_[A-Za-z0-9]{8}\\.\\d+$",
		"Boundary: unknown client -> random");
}

static void TestUuid() {
	std::string a = Uuid(Lcg), b = Uuid(Lcg);
	ExpectMatch(a, std::string("^") + kUuidLower + "$", "Uuid: v4, lowercase");
	Expect(a.size() == 36 && a[14] == '4', "Uuid: 36 chars, version 4");
	Expect(a != b, "Uuid: two calls differ");
}

static void TestDate() {
	Moment now = Fixed(2026, 11, 30);
	ExpectEqW(FormatDate(L"dd.mm.yyyy", now, 0), L"30.11.2026", "DATE dd.mm.yyyy");
	ExpectEqW(FormatDate(L"dd.mm.yyyy", now, 3), L"03.12.2026", "DATE +3 crosses the month");
	ExpectEqW(FormatDate(L"d mmmm yyyy", now, 3),
		L"3 \u0434\u0435\u043A\u0430\u0431\u0440\u044F 2026", "DATE d mmmm yyyy (genitive)");
	ExpectEqW(FormatDate(L"yyyy-mm-dd hh:nn:ss", now, 0), L"2026-11-30 14:05:09",
		"DATE yyyy-mm-dd hh:nn:ss");
	ExpectEqW(FormatDate(L"yy/m/d", now, 0), L"26/11/30", "DATE yy m d");
	ExpectEqW(FormatDate(L"dd.mm.yyyy", Fixed(2026, 1, 1), -1), L"31.12.2025",
		"DATE -1 crosses the year");
	ExpectEqW(FormatDate(L"dd.mm.yyyy", Fixed(2028, 2, 28), 1), L"29.02.2028",
		"DATE leap year");
	ExpectEqW(FormatDate(L"dd.mm.yyyy", Fixed(2027, 2, 28), 1), L"01.03.2027",
		"DATE not a leap year");
	ExpectEqW(FormatDate(L"mmmm", Fixed(2026, 1, 5), 0),
		L"\u044F\u043D\u0432\u0430\u0440\u044F", "DATE mmmm January");
	ExpectEqW(FormatDate(L"dd.mm.yyyy", now, 3650), L"27.11.2036", "DATE +3650");

	std::wstring format;
	int offset = 99;
	Expect(ParseDateArgs(L"", format, offset) && format == L"dd.mm.yyyy" &&
		offset == 0, "DateArgs: empty -> dd.mm.yyyy, 0");
	Expect(ParseDateArgs(L"dd.mm.yyyy;+3", format, offset) &&
		format == L"dd.mm.yyyy" && offset == 3, "DateArgs: format;+3");
	Expect(ParseDateArgs(L";-2", format, offset) && format == L"dd.mm.yyyy" &&
		offset == -2, "DateArgs: ;-2");
	Expect(ParseDateArgs(L"d mmmm", format, offset) && format == L"d mmmm" &&
		offset == 0, "DateArgs: format only");
	Expect(!ParseDateArgs(L"x;abc", format, offset), "DateArgs: bad offset");
	Expect(!ParseDateArgs(L"x;+5000", format, offset), "DateArgs: offset over 3650");
}

static void TestRndSymbols() {
	std::wstring set = L"\u273D\u273E\u273F\u2740\u2741";
	bool same = true, noDigits = true, length = true;
	for (int k = 0; k < 50; k++) {
		std::wstring s = RndSymbols(set, true, 5, 10, Lcg);
		length = length && s.size() >= 5 && s.size() <= 10;
		for (size_t i = 0; i < s.size(); i++) {
			same = same && s[i] == s[0];
			noDigits = noDigits && !(s[i] >= L'0' && s[i] <= L'9');
		}
	}
	Expect(length, "RND_SYMBOLS same: length 5-10");
	Expect(same && noDigits, "RND_SYMBOLS same: one symbol repeated, no digits (E6)");
	bool inSet = true;
	std::set<wchar_t> seen;
	for (int k = 0; k < 50; k++) {
		std::wstring s = RndSymbols(set, false, 5, 10, Lcg);
		for (size_t i = 0; i < s.size(); i++) {
			inSet = inSet && set.find(s[i]) != std::wstring::npos;
			seen.insert(s[i]);
		}
	}
	Expect(inSet && seen.size() > 1, "RND_SYMBOLS mixed: symbols of the set");
	Expect(RndSymbols(set, false, 9, 4, Lcg).size() == 4,
		"RND_SYMBOLS: from > to -> length to");
	Expect(RndSymbols(L"", false, 1, 3, Lcg).empty(), "RND_SYMBOLS: empty set");
}

static void TestUserMatch() {
	std::vector<std::wstring> names;
	names.push_back(L"COLOR");
	names.push_back(L"COLORS");
	Expect(MatchUserMacro(L"USER_COLORS(0;1)", names) == 1, "USER_ exact: COLORS (E5)");
	Expect(MatchUserMacro(L"USER_COLOR(1;1)", names) == 0, "USER_ exact: COLOR");
	Expect(MatchUserMacro(L"USER_COLOR", names) == 0, "USER_ exact: no brackets");
	Expect(MatchUserMacro(L"USER_COLO(1;1)", names) == -1, "USER_ exact: shorter");
	Expect(MatchUserMacro(L"USER_COLORSX(0;1)", names) == -1, "USER_ exact: longer");
	std::vector<std::wstring> reversed(names.rbegin(), names.rend());
	Expect(MatchUserMacro(L"USER_COLORS(0;1)", reversed) == 0 &&
		MatchUserMacro(L"USER_COLOR(1;1)", reversed) == 1,
		"USER_ exact: order of names does not matter");
	names.push_back(L"my list");
	Expect(MatchUserMacro(L"USER_my list(1;1)", names) == 2,
		"USER_ exact: an old name with a space");
}

// ---- Catalog (Task 2) -------------------------------------------------------

using namespace macrocat;

static std::vector<std::wstring> V(std::initializer_list<const wchar_t *> list) {
	std::vector<std::wstring> v;
	for (const wchar_t *s : list)
		v.push_back(s);
	return v;
}

static std::wstring BuildOk(const char *name, const std::vector<std::wstring> &values,
	std::wstring *closeOut = 0) {
	std::wstring code, close;
	Problem problem;
	int i = Find(name);
	if (i < 0 || !Build(Catalog()[i], values, code, close, problem))
		return L"<error " + std::to_wstring(problem.err) + L" param " +
			std::to_wstring(problem.param) + L">";
	if (closeOut)
		*closeOut = close;
	return code;
}

static Problem BuildErr(const char *name, const std::vector<std::wstring> &values) {
	std::wstring code, close;
	Problem problem;
	int i = Find(name);
	if (i >= 0)
		Build(Catalog()[i], values, code, close, problem);
	return problem;
}

static std::vector<std::wstring> DefaultsWith(const char *name, int param,
	const wchar_t *value) {
	std::vector<std::wstring> v = Defaults(Catalog()[Find(name)]);
	v[param] = value;
	return v;
}

static void TestCatalogBasics() {
	const char *names[] = {"FROM_NAME", "FROM_ADDRESS", "SUBJECT", "MESSAGE",
		"ENCODING", "BOUNDARY", "MESSAGE_ID", "EMAIL", "LOGIN", "DOMAIN",
		"RECIPIENT_NAME", "RECIPIENTS", "RND_ALL", "RANGE", "OR", "RND_IP",
		"RND_SYMBOLS", "UUID", "MULTI", "DATE", "DATE_TIME", "TAG", "STR",
		"STR_INVIS", "RESYM", "URL", "BASE64", "HEX", "PROXY", "GET"};
	const std::vector<Def> &all = Catalog();
	bool order = all.size() == sizeof(names) / sizeof(names[0]);
	for (size_t i = 0; order && i < all.size(); i++)
		order = all[i].name == names[i];
	Expect(order, "Catalog: names and order of the spec");
	bool groups = true;
	for (size_t i = 1; i < all.size(); i++)
		groups = groups && all[i].group >= all[i - 1].group;
	Expect(groups && all.front().group == GLetter && all.back().group == GNet,
		"Catalog: 7 groups in order");
	Expect(Find("USER_") < 0 && Find("TAG") >= 0 && Catalog()[Find("TAG")].pair,
		"Catalog: no USER_, TAG is a pair");
	Expect(Catalog()[Find("STR_INVIS")].lineStart &&
		Catalog()[Find("MESSAGE")].headerOnly,
		"Catalog: STR_INVIS line start, MESSAGE header only");
	Expect(Catalog()[Find("BOUNDARY")].settings == "boundary" &&
		Catalog()[Find("ENCODING")].settings == "encoding", "Catalog: campaign settings");

	bool roundTrip = true;
	for (size_t i = 0; i < all.size(); i++) {
		std::vector<std::wstring> values = Defaults(all[i]), parsed;
		std::wstring code, close;
		Problem problem;
		if (!Build(all[i], values, code, close, problem)) {
			std::printf("     default of %s does not build (%d)\n",
				all[i].name.c_str(), problem.err);
			roundTrip = false;
			continue;
		}
		if (all[i].pair)
			values[0] = L"x";
		int index = -1;
		std::wstring text = all[i].pair ? code + L"x" + close : code;
		if (!Parse(text, index, parsed) || index != (int)i || parsed != values) {
			std::printf("     round trip of %s fails: %s\n", all[i].name.c_str(),
				Utf8(text).c_str());
			roundTrip = false;
		}
	}
	Expect(roundTrip, "Catalog: Build(Defaults) and Parse round trip for every macro");
}

static void TestCatalogBuild() {
	ExpectEqW(BuildOk("RND_ALL", Defaults(Catalog()[Find("RND_ALL")])),
		L"{%RND_ALL(1;1;1;0;0;10-15)%}", "Build RND_ALL default");
	Expect(BuildErr("RND_ALL", V({L"0", L"0", L"0", L"0", L"0", L"10", L"15"})).err ==
		ErrNoFlags, "Build RND_ALL: no symbol set");
	Expect(BuildErr("RND_ALL", DefaultsWith("RND_ALL", 5, L"0")).err == ErrRange,
		"Build RND_ALL: length 0");
	std::vector<std::wstring> v = DefaultsWith("RND_ALL", 5, L"15");
	v[6] = L"10";
	Problem p = BuildErr("RND_ALL", v);
	Expect(p.err == ErrFromTo && p.param == 6, "Build RND_ALL: from > to");
	Expect(BuildErr("RND_ALL", DefaultsWith("RND_ALL", 5, L"a")).err == ErrNotNumber,
		"Build RND_ALL: not a number");
	ExpectEqW(BuildOk("MULTI", V({L"text", L"5", L"10"})), L"{%MULTI{text;5-10}%}",
		"Build MULTI with ';' (E1)");
	ExpectEqW(BuildOk("OR", V({L"a\r\nb\n\n"})), L"{%OR{a|b}%}",
		"Build OR: empty lines dropped");
	Expect(BuildErr("OR", V({L"a|b\nc"})).err == ErrPipe, "Build OR: '|' in a variant");
	Expect(BuildErr("OR", V({L"a"})).err == ErrFewVariants, "Build OR: one variant");
	ExpectEqW(BuildOk("RND_IP", V({L"192", L"168", L"*", L"*"})),
		L"{%RND_IP(192.168.*.*)%}", "Build RND_IP");
	p = BuildErr("RND_IP", V({L"256", L"1", L"1", L"1"}));
	Expect(p.err == ErrOctet && p.param == 0, "Build RND_IP: 256");
	ExpectEqW(BuildOk("RND_SYMBOLS", V({L"same", L"5", L"10"})),
		L"{%RND_SYMBOLS(0;5-10)%}", "Build RND_SYMBOLS same -> 0");
	ExpectEqW(BuildOk("DATE", V({L"dd.mm.yyyy", L"3"})), L"{%DATE(dd.mm.yyyy;+3)%}",
		"Build DATE +3");
	ExpectEqW(BuildOk("DATE", V({L"dd.mm.yyyy", L"0"})), L"{%DATE(dd.mm.yyyy)%}",
		"Build DATE without offset");
	ExpectEqW(BuildOk("DATE", V({L"d mmmm", L"-2"})), L"{%DATE(d mmmm;-2)%}",
		"Build DATE -2");
	Expect(BuildErr("DATE", V({L"dd", L"5000"})).err == ErrRange, "Build DATE: offset 5000");
	Expect(BuildErr("DATE", V({L"dd;mm", L"0"})).err == ErrBadChar,
		"Build DATE: ';' in format");
	ExpectEqW(BuildOk("DATE_TIME", V({L"random"})), L"{%DATE_TIME(1)%}",
		"Build DATE_TIME random");
	ExpectEqW(BuildOk("MESSAGE_ID", V({L"outlook"})), L"{%MESSAGE_ID(outlook)%}",
		"Build MESSAGE_ID");
	Expect(BuildErr("MESSAGE_ID", V({L"nope"})).err == ErrRange,
		"Build MESSAGE_ID: unknown client");
	ExpectEqW(BuildOk("BOUNDARY", V({L"1"})), L"{%BOUNDARY%}", "Build BOUNDARY 1");
	ExpectEqW(BuildOk("BOUNDARY", V({L"2"})), L"{%BOUNDARY2%}", "Build BOUNDARY 2");
	ExpectEqW(BuildOk("RECIPIENT_NAME", V({L""})), L"{%RECIPIENT_NAME%}",
		"Build RECIPIENT_NAME without default");
	ExpectEqW(BuildOk("RECIPIENT_NAME", V({L"\u0434\u0440\u0443\u0433"})),
		L"{%RECIPIENT_NAME(\u0434\u0440\u0443\u0433)%}", "Build RECIPIENT_NAME(default)");
	Expect(BuildErr("RECIPIENT_NAME", V({L"a)b"})).err == ErrBadChar,
		"Build RECIPIENT_NAME: ')' refused");
	Expect(BuildErr("HEX", V({L"0"})).err == ErrRange, "Build HEX 0");
	Expect(BuildErr("GET", V({L"ftp://x"})).err == ErrUrl, "Build GET ftp");
	ExpectEqW(BuildOk("GET", V({L"https://example.com/a?b=1"})),
		L"{%GET(https://example.com/a?b=1)%}", "Build GET");
	std::wstring close;
	ExpectEqW(BuildOk("TAG", V({L"abc"}), &close), L"{%TAG_OPEN%}", "Build TAG open");
	ExpectEqW(close, L"{%TAG_CLOSE%}", "Build TAG close");
	ExpectEqW(BuildOk("UUID", V({})), L"{%UUID%}", "Build UUID");
	ExpectEqW(BuildOk("RANGE", V({L"1800", L"2500"})), L"{%RANGE(1800-2500)%}",
		"Build RANGE");
	Expect(BuildErr("RANGE", V({L"0", L"1000000000"})).err == ErrRange,
		"Build RANGE: to over 999999999 (plan review C2)");
	// review #7: a macro inside the text must be whole
	Expect(BuildErr("MULTI", V({L"a %} b", L"1", L"2"})).err == ErrMacroBraces,
		"Build MULTI: a lone '%}' in the text");
	Expect(BuildErr("MULTI", V({L"a {%EMAIL b", L"1", L"2"})).err == ErrMacroBraces,
		"Build MULTI: a macro not closed in the text");
	ExpectEqW(BuildOk("MULTI", V({L"a {%EMAIL%} b", L"1", L"2"})),
		L"{%MULTI{a {%EMAIL%} b;1-2}%}", "Build MULTI: a whole macro in the text");
	Expect(BuildErr("OR", V({L"a {%EMAIL\nb%}"})).err == ErrMacroBraces,
		"Build OR: a macro split between two variants");
	ExpectEqW(BuildOk("OR", V({L"{%EMAIL%}\nb"})), L"{%OR{{%EMAIL%}|b}%}",
		"Build OR: a whole macro in a variant");
	Expect(BuildErr("GET", V({L"https://e.test/?a=%}"})).err == ErrMacroInUrl,
		"Build GET: a lone '%}' in the address");
	// fix review: the GET handler sends the address as it is, a macro in it
	// would reach the server as text
	Expect(BuildErr("GET", V({L"https://e.test/?a={%EMAIL%}"})).err == ErrMacroInUrl,
		"Build GET: a macro in the address is refused");
	ExpectEqW(BuildOk("GET", V({L"https://e.test/a%20b"})), L"{%GET(https://e.test/a%20b)%}",
		"Build GET: %20 in the address");
	// fix review: a '%' at the edge joins the brace of the macro itself
	Expect(BuildErr("OR", V({L"a\nsale 50%"})).err == ErrPercentEdge,
		"Build OR: '%' at the end of the last variant");
	Expect(BuildErr("OR", V({L"%a\nb"})).err == ErrPercentEdge,
		"Build OR: '%' at the start of the first variant");
	Expect(BuildErr("MULTI", V({L"%off", L"1", L"2"})).err == ErrPercentEdge,
		"Build MULTI: '%' at the start of the text");
	ExpectEqW(BuildOk("OR", V({L"50% off\nb"})), L"{%OR{50% off|b}%}",
		"Build OR: '%' inside a variant");
	ExpectEqW(BuildOk("MULTI", V({L"a%", L"1", L"2"})), L"{%MULTI{a%;1-2}%}",
		"Build MULTI: '%' at the end of the text");
}

static void TestCatalogParse() {
	int index = -1;
	std::vector<std::wstring> values;
	Expect(Parse(L"{%OR{a|{%RND_ALL(1;0;0;0;0;3-3)%}}%}", index, values) &&
		index == Find("OR") && values.size() == 1 &&
		values[0] == L"a\n{%RND_ALL(1;0;0;0;0;3-3)%}", "Parse OR with a nested macro");
	Expect(!Parse(L"{%FROM_NAME%}{%SUBJECT%}", index, values),
		"Parse: two macros -> false");
	Expect(!Parse(L"{%OR{a|b}", index, values), "Parse: not closed -> false");
	// final review #1: Replace writes back only the code, so text with spaces
	// or a line break around it must not be offered for Replace
	Expect(!Parse(L"  {%UUID%} \r\n", index, values),
		"Parse: spaces or a line break around -> false");
	Expect(!Parse(L"{%OR{a|b}%}\r\n", index, values),
		"Parse: a trailing line break -> false");
	Expect(Parse(L"{%UUID%}", index, values) && index == Find("UUID"), "Parse UUID");
	Expect(!Parse(L"{%TAG_OPEN%}x{%RESYM_CLOSE%}", index, values),
		"Parse: mixed pair -> false");
	Expect(!Parse(L"{%TAG_OPEN%}", index, values), "Parse: a lone OPEN -> false");
	Expect(!Parse(L"{%UNKNOWN%}", index, values), "Parse: unknown -> false");
	// Parse is true only when Build gives back the same text (plan review I8).
	Expect(!Parse(L"{%MESSAGE_ID%}", index, values), "Parse: MESSAGE_ID without client -> false");
	Expect(!Parse(L"{%OR{a||b}%}", index, values), "Parse: OR with an empty variant -> false");
	Expect(!Parse(L"{%BOUNDARY1%}", index, values), "Parse: BOUNDARY1 -> false");
	Expect(!Parse(L"{%DATE_TIME%}", index, values), "Parse: DATE_TIME without argument -> false");
	Expect(!Parse(L"{%RND_ALL(2;1;1;0;0;3-4)%}", index, values), "Parse: RND_ALL flag 2 -> false");
	Expect(!Parse(L"{%RND_ALL(1;1;1;0;0;010-15)%}", index, values),
		"Parse: a number Build would write otherwise -> false");
	Expect(Parse(L"{%OR{ a | b }%}", index, values) && values[0] == L" a \n b ",
		"Parse: OR keeps spaces inside variants");
	Expect(Parse(L"{%TAG_OPEN%}a\r\nb{%TAG_CLOSE%}", index, values) &&
		values[0] == L"a\r\nb", "Parse: multi-line text of a pair");
	Expect(Parse(L"{%BOUNDARY5%}", index, values) && index == Find("BOUNDARY") &&
		values[0] == L"5", "Parse BOUNDARY5");
	Expect(!Parse(L"{%DATE%}", index, values), "Parse: DATE without arguments -> false");
	Expect(Parse(L"{%DATE(d mmmm;-2)%}", index, values) && values[0] == L"d mmmm" &&
		values[1] == L"-2", "Parse DATE(d mmmm;-2)");
	Expect(Parse(L"{%RND_ALL(1;1;1;0;0;25-60)%}", index, values) &&
		index == Find("RND_ALL") && values[5] == L"25" && values[6] == L"60",
		"Parse the old boundary template");
	Expect(Parse(L"{%MULTI{a;b;2-3}%}", index, values) && values[0] == L"a;b" &&
		values[1] == L"2" && values[2] == L"3", "Parse MULTI: text with ';'");
	Expect(Parse(L"{%TAG_OPEN%}hello{%TAG_CLOSE%}", index, values) &&
		index == Find("TAG") && values[0] == L"hello", "Parse a full pair");
	Expect(!Parse(L"{%RND_ALL(1;x;1;0;0;2-3)%}", index, values),
		"Parse: bad RND_ALL -> false");
	Expect(!Parse(L"{%MESSAGE_ID(nope)%}", index, values),
		"Parse: unknown client -> false");
	Expect(!Parse(L"{%USER_COLOR(1;1)%}", index, values),
		"Parse: USER_ is not a system macro");
	// review #6: two pairs in a row are not one pair
	Expect(!Parse(L"{%TAG_OPEN%}a{%TAG_CLOSE%} b {%TAG_OPEN%}c{%TAG_CLOSE%}", index, values),
		"Parse: two pairs in a row -> false");
	Expect(Parse(L"{%TAG_OPEN%}a{%TAG_OPEN%}b{%TAG_CLOSE%}{%TAG_CLOSE%}", index, values) &&
		values[0] == L"a{%TAG_OPEN%}b{%TAG_CLOSE%}", "Parse: the same pair inside a pair");
}

static void TestCatalogCompletions() {
	std::vector<Completion> list = Completions();
	bool multi = false, open = false, closeFound = false, user = false;
	for (size_t i = 0; i < list.size(); i++) {
		if (list[i].name == "MULTI")
			multi = list[i].code.find(L"{%MULTI{") == 0 &&
				list[i].code.find(L';') != std::wstring::npos &&
				list[i].code.find(L'/') == std::wstring::npos;
		open = open || (list[i].name == "TAG_OPEN" && list[i].code == L"{%TAG_OPEN%}");
		closeFound = closeFound ||
			(list[i].name == "TAG_CLOSE" && list[i].code == L"{%TAG_CLOSE%}");
		user = user || list[i].code == L"{%USER_MACROSNAME(1;1)%}";
	}
	Expect(multi, "Completions: MULTI with ';' (E1)");
	Expect(open && closeFound, "Completions: pairs as OPEN and CLOSE");
	Expect(user, "Completions: USER_ template");
}

static void TestUserMacros() {
	ExpectEqW(BuildUser(L"COLOR", 0, 1), L"{%USER_COLOR(0;1)%}", "BuildUser");
	ExpectEqW(BuildUser(L"my list", 1, 1), L"{%USER_my list(1;1)%}",
		"BuildUser: an old name as is");
	std::wstring name;
	int mode = -1, repeat = -1;
	Expect(ParseUser(L"{%USER_COLOR(2;5)%}", name, mode, repeat) && name == L"COLOR" &&
		mode == 2 && repeat == 5, "ParseUser");
	Expect(ParseUser(L"{%USER_my list(1;1)%}", name, mode, repeat) &&
		name == L"my list", "ParseUser: an old name with a space");
	Expect(!ParseUser(L" {%USER_my list(1;1)%}\r\n", name, mode, repeat),
		"ParseUser: spaces or a line break around -> false");
	Expect(!ParseUser(L"{%USER_COLOR%}", name, mode, repeat), "ParseUser: no arguments");
	Expect(!ParseUser(L"{%USER_COLOR(3;1)%}", name, mode, repeat), "ParseUser: mode 3");
	Expect(!ParseUser(L"{%UUID%}", name, mode, repeat), "ParseUser: not a user macro");
	Expect(ValidUserName(L"COLOR_2") && ValidUserName(L"\u0426\u0432\u0435\u0442"),
		"ValidUserName: Latin, Cyrillic, digits, _");
	Expect(!ValidUserName(L"a b") && !ValidUserName(L"a.b") && !ValidUserName(L"") &&
		!ValidUserName(std::wstring(65, L'a')) && ValidUserName(std::wstring(64, L'a')),
		"ValidUserName: space, dot, empty, 65 chars refused");
	ExpectEqW(CleanUserName(L"my list.txt"), L"my_list_txt", "CleanUserName");
	ExpectEqW(CleanUserName(L"..."), L"___", "CleanUserName: dots");
	ExpectEqW(CleanUserName(L""), L"MACRO", "CleanUserName: empty");

	std::vector<std::wstring> lines = V({L"a", L"b", L"c"});
	std::vector<std::wstring> s = UserSamples(lines, 0, 2, 3, Lcg);
	Expect(s == V({L"a", L"a", L"b"}), "UserSamples: order, repeat 2");
	Expect(UserSamples(lines, 2, 1, 4, Lcg) == V({L"a", L"b", L"c", L"a"}),
		"UserSamples: mode 2 like order (file untouched)");
	s = UserSamples(lines, 1, 2, 4, Lcg);
	Expect(s.size() == 4 && s[0] == s[1] && s[2] == s[3],
		"UserSamples: random, repeat 2");
	Expect(UserSamples(std::vector<std::wstring>(), 0, 1, 3, Lcg).empty(),
		"UserSamples: no lines");
}

// 1.0.9: highlighting. KnownMacro mirrors the DecodingMacros dispatch.
static bool HasSpan(const std::vector<Span> &v, int start, int end, SpanKind kind) {
	for (size_t i = 0; i < v.size(); i++)
		if (v[i].start == start && v[i].end == end && v[i].kind == kind)
			return true;
	return false;
}

static void TestHighlight() {
	std::vector<std::wstring> users = V({L"MACROSNAME", L"COLORS"});
	std::vector<Completion> list = Completions();
	bool all = true;
	for (size_t i = 0; i < list.size(); i++) {
		const std::wstring &c = list[i].code;
		std::wstring inner = c.size() > 4 ? c.substr(2, c.size() - 4) : L"";
		if (!KnownMacro(inner, users)) {
			all = false;
			std::printf("  unknown completion: %s\n", list[i].name.c_str());
		}
	}
	Expect(all, "KnownMacro: every Ctrl+Space code is known");
	for (const char *n : {"BOUNDARY2", "BOUNDARY9", "TAG_CLOSE", "STR_CLOSE",
		"URL_CLOSE", "BASE64_CLOSE", "RESYM_CLOSE", "RECIPIENT_NAME",
		"RECIPIENT_NAME(friend)", "DATE", "DATE(dd.mm.yyyy;0)", "MESSAGE_ID",
		"RND_BOUNDARY(outlook)", "GET(https://e.test/)", "OR{a|b}",
		"USER_COLORS(1;1)", "HEX(65)"}) {
		std::wstring w(n, n + std::strlen(n));
		Expect(KnownMacro(w, users), std::string("KnownMacro: ") + n);
	}
	for (const char *n : {"", "EMAL", "email", "USER_NOPE(1;1)", "MESSAGES",
		"TAG", "OR(a|b)", " EMAIL"}) {
		std::wstring w(n, n + std::strlen(n));
		Expect(!KnownMacro(w, users), std::string("KnownMacro: not ") + n);
	}

	std::vector<Span> v = ScanLine(L"Hi {%EMAIL%}!", users);
	Expect(v.size() == 1 && HasSpan(v, 3, 12, SpanMacro), "ScanLine: one macro");
	v = ScanLine(L"{%OR{a|{%EMAIL%}}%} x", users);
	Expect(v.size() == 2 && v[0].start == 0 && v[0].end == 19 &&
		v[0].kind == SpanMacro && v[1].start == 7 && v[1].end == 16 &&
		v[1].kind == SpanMacro, "ScanLine: nested, outer first");
	v = ScanLine(L"{%OR{a|{%EMAL%}}%}", users);
	Expect(v.size() == 2 && HasSpan(v, 0, 18, SpanMacro) &&
		HasSpan(v, 7, 15, SpanUnknown), "ScanLine: a typo inside a known macro");
	v = ScanLine(L"{%EMAL%}", users);
	Expect(v.size() == 1 && HasSpan(v, 0, 8, SpanUnknown), "ScanLine: a typo");
	Expect(ScanLine(L"a {%EMAIL", users).empty(), "ScanLine: open at the end - no mark");
	Expect(ScanLine(L"x %} y", users).empty(), "ScanLine: a lone close - no mark");
	Expect(ScanLine(L"{%}", users).empty(), "ScanLine: {%} is not a macro");
	v = ScanLine(L"{%A%}{%EMAIL%}", users);
	Expect(v.size() == 2 && HasSpan(v, 0, 5, SpanUnknown) &&
		HasSpan(v, 5, 14, SpanMacro), "ScanLine: two macros side by side");
	v = ScanLine(L"{%USER_NOPE(1;1)%} {%USER_COLORS(1;1)%}", users);
	Expect(v.size() == 2 && v[0].kind == SpanUnknown && v[1].kind == SpanMacro,
		"ScanLine: user macro without a file is unknown");

	int s = -1, e = -1;
	Expect(MacroAt(L"Hi {%EMAIL%}!", 5, s, e) && s == 3 && e == 12, "MacroAt: inside");
	Expect(MacroAt(L"Hi {%EMAIL%}!", 3, s, e) && s == 3, "MacroAt: on the first brace");
	Expect(MacroAt(L"Hi {%EMAIL%}!", 11, s, e) && e == 12, "MacroAt: on the last brace");
	Expect(!MacroAt(L"Hi {%EMAIL%}!", 12, s, e), "MacroAt: after the macro");
	Expect(!MacroAt(L"Hi {%EMAIL%}!", 1, s, e), "MacroAt: before the macro");
	Expect(MacroAt(L"{%OR{a|{%EMAIL%}}%}", 9, s, e) && s == 0 && e == 19,
		"MacroAt: the outermost macro");
	Expect(!MacroAt(L"a {%EMAIL", 4, s, e), "MacroAt: open macro is not one");
}

int main() {
	TestMessageId();
	TestBoundary();
	TestUuid();
	TestDate();
	TestRndSymbols();
	TestUserMatch();
	TestCatalogBasics();
	TestCatalogBuild();
	TestCatalogParse();
	TestCatalogCompletions();
	TestUserMacros();
	TestHighlight();
	std::printf("%s (%d failed)\n", failures ? "SOME FAILED" : "ALL PASS", failures);
	return failures ? 1 : 0;
}
