// ---------------------------------------------------------------------------
// MacroGen - see MacroGen.h.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#include "MacroGen.h"
#include <algorithm>

#include <cstdio>

namespace macrogen {

Moment::Moment() : year(1970), month(1), day(1), hour(0), minute(0), second(0),
	millisecond(0), unixMs(0), unixNs(0) {
}

namespace {

const char kHexLower[] = "0123456789abcdef";
const char kHexUpper[] = "0123456789ABCDEF";
const char kAlnum[] =
	"0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
const char kAlnumUpper[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";

// `bits` random bits (up to 63) from 15-bit pieces.
unsigned long long Bits(Rng &rng, int bits) {
	unsigned long long v = 0;
	for (int got = 0; got < bits; got += 15)
		v = (v << 15) | (rng() & 0x7FFF);
	if (bits < 64)
		v &= (1ULL << bits) - 1;
	return v;
}

// 0..n-1.
unsigned long long Below(Rng &rng, unsigned long long n) {
	return n ? Bits(rng, 62) % n : 0;
}

std::string FromSet(Rng &rng, const char *set, size_t setSize, int length) {
	std::string out;
	for (int i = 0; i < length; i++)
		out += set[Below(rng, setSize)];
	return out;
}

std::string HexLower(Rng &rng, int n) {
	return FromSet(rng, kHexLower, 16, n);
}

std::string HexUpper(Rng &rng, int n) {
	return FromSet(rng, kHexUpper, 16, n);
}

std::string Alnum(Rng &rng, int n) {
	return FromSet(rng, kAlnum, 62, n);
}

std::string AlnumUpper(Rng &rng, int n) {
	return FromSet(rng, kAlnumUpper, 36, n);
}

std::string Digits(Rng &rng, int n) {
	return FromSet(rng, kHexLower, 10, n);
}

std::string Num(unsigned long long v) {
	char buf[32];
	std::snprintf(buf, sizeof(buf), "%llu", v);
	return buf;
}

std::string Padded(unsigned long long v, int width) {
	std::string s = Num(v);
	while ((int)s.size() < width)
		s = "0" + s;
	return s;
}

std::string Hex(unsigned long long v) {
	char buf[32];
	std::snprintf(buf, sizeof(buf), "%llx", v);
	return buf;
}

std::string UuidText(Rng &rng, bool upper) {
	unsigned char b[16];
	for (int i = 0; i < 16; i++)
		b[i] = (unsigned char)Below(rng, 256);
	b[6] = (unsigned char)((b[6] & 0x0F) | 0x40);
	b[8] = (unsigned char)((b[8] & 0x3F) | 0x80);
	const char *digits = upper ? kHexUpper : kHexLower;
	std::string out;
	for (int i = 0; i < 16; i++) {
		if (i == 4 || i == 6 || i == 8 || i == 10)
			out += '-';
		out += digits[b[i] >> 4];
		out += digits[b[i] & 0x0F];
	}
	return out;
}

std::string Guid32(Rng &rng) {
	std::string u = UuidText(rng, true), out;
	for (size_t i = 0; i < u.size(); i++)
		if (u[i] != '-')
			out += u[i];
	return out;
}

// yyyymmddhhnnss
std::string Stamp(const Moment &now) {
	return Padded(now.year, 4) + Padded(now.month, 2) + Padded(now.day, 2) +
		Padded(now.hour, 2) + Padded(now.minute, 2) + Padded(now.second, 2);
}

std::string Domain(const std::string &from) {
	size_t at = from.rfind('@');
	if (at == std::string::npos)
		return "localhost";
	std::string d;
	for (size_t i = at + 1; i < from.size(); i++) {
		char c = from[i];
		if (c == '>' || c == ' ' || c == '\t' || c == '\r' || c == '\n')
			break;
		if ((unsigned char)c >= 0x80) // a Message-ID is ASCII only
			return "localhost";
		d += c;
	}
	return d.empty() ? std::string("localhost") : d;
}

bool Known(const std::vector<Client> &list, const std::string &key) {
	for (size_t i = 0; i < list.size(); i++)
		if (key == list[i].key)
			return true;
	return false;
}

// Days since 1970-01-01 for a civil date and back (proleptic Gregorian).
long long DaysFromCivil(long long y, unsigned m, unsigned d) {
	y -= m <= 2;
	long long era = (y >= 0 ? y : y - 399) / 400;
	unsigned yoe = (unsigned)(y - era * 400);
	unsigned doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
	unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
	return era * 146097 + (long long)doe - 719468;
}

void CivilFromDays(long long z, int &y, int &m, int &d) {
	z += 719468;
	long long era = (z >= 0 ? z : z - 146096) / 146097;
	unsigned doe = (unsigned)(z - era * 146097);
	unsigned yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
	long long yy = (long long)yoe + era * 400;
	unsigned doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
	unsigned mp = (5 * doy + 2) / 153;
	d = (int)(doy - (153 * mp + 2) / 5 + 1);
	m = (int)(mp < 10 ? mp + 3 : mp - 9);
	y = (int)(yy + (m <= 2));
}

const wchar_t *const kMonths[12] = {
	L"\u044F\u043D\u0432\u0430\u0440\u044F",
	L"\u0444\u0435\u0432\u0440\u0430\u043B\u044F",
	L"\u043C\u0430\u0440\u0442\u0430",
	L"\u0430\u043F\u0440\u0435\u043B\u044F",
	L"\u043C\u0430\u044F",
	L"\u0438\u044E\u043D\u044F",
	L"\u0438\u044E\u043B\u044F",
	L"\u0430\u0432\u0433\u0443\u0441\u0442\u0430",
	L"\u0441\u0435\u043D\u0442\u044F\u0431\u0440\u044F",
	L"\u043E\u043A\u0442\u044F\u0431\u0440\u044F",
	L"\u043D\u043E\u044F\u0431\u0440\u044F",
	L"\u0434\u0435\u043A\u0430\u0431\u0440\u044F",
};

std::wstring W(const std::string &s) {
	return std::wstring(s.begin(), s.end());
}

std::wstring Trim(const std::wstring &s) {
	size_t a = s.find_first_not_of(L" \t");
	if (a == std::wstring::npos)
		return std::wstring();
	size_t b = s.find_last_not_of(L" \t");
	return s.substr(a, b - a + 1);
}

} // namespace

const std::vector<Client> &MessageIdClients() {
	static const std::vector<Client> list = {
		{"random", "Random"}, {"thebat", "The Bat!"}, {"postfix", "Postfix"},
		{"apple", "Apple Mail"}, {"outlook", "Outlook"}, {"gmail", "Gmail"},
		{"thunderbird", "Thunderbird"}, {"yahoo", "Yahoo"},
		{"yandex", "Yandex"}, {"exim", "Exim"},
		{"exchange", "Exchange Online"}, {"evolution", "Evolution"},
		{"claws", "Claws Mail"},
	};
	return list;
}

const std::vector<Client> &BoundaryClients() {
	static const std::vector<Client> list = {
		{"random", "Random"}, {"outlook", "Outlook"},
		{"thunderbird", "Thunderbird"}, {"apple", "Apple Mail"},
		{"gmail", "Gmail"}, {"thebat", "The Bat!"}, {"sendmail", "Sendmail"},
		{"postfix", "Postfix"}, {"yahoo", "Yahoo"}, {"yandex", "Yandex"},
		{"exchange", "Exchange Online"}, {"zoho", "Zoho"},
	};
	return list;
}

std::string MessageId(const std::string &client, const std::string &fromAddress,
	Rng rng, const Moment &now) {
	std::string domain = Domain(fromAddress);
	std::string key = Known(MessageIdClients(), client) ? client : "random";
	std::string id;
	if (key == "thebat")
		id = Num(1000000000ULL + Below(rng, 9000000000ULL)) + "." + Stamp(now) +
			"@" + domain;
	else if (key == "postfix")
		id = Stamp(now) + "." + HexUpper(rng, 6) + "@" + domain;
	else if (key == "apple")
		id = UuidText(rng, true) + "@" + domain;
	else if (key == "outlook")
		id = AlnumUpper(rng, 32) + "." + AlnumUpper(rng, 16) + "@" + domain;
	else if (key == "gmail")
		id = "CAD" + Alnum(rng, 32) + "@mail." + domain;
	else if (key == "thunderbird")
		id = UuidText(rng, false) + "@" + domain;
	else if (key == "yahoo")
		id = Num(Bits(rng, 63)) + "." + Num(Bits(rng, 63)) + "@" + domain;
	else if (key == "yandex")
		id = Alnum(rng, 20) + "@" + domain;
	else if (key == "exim")
		id = "E1" + Alnum(rng, 5) + "-" + Alnum(rng, 6) + "-" +
			AlnumUpper(rng, 2) + "@" + domain;
	else if (key == "exchange") {
		static const char *const prefixes[] = {"DM6PR", "BL0PR", "BY5PR",
			"SN6PR", "MWHPR", "AM6PR", "HK2PR"};
		static const char *const regions[] = {"namprd05", "namprd08",
			"namprd14", "eurprd02", "eurprd09", "apcprd06"};
		id = Guid32(rng) + "@" + prefixes[Below(rng, 7)] +
			Padded(1 + Below(rng, 20), 2) + "MB" + Padded(1 + Below(rng, 9999), 4) +
			"." + regions[Below(rng, 6)] + ".prod.outlook.com";
	}
	else if (key == "evolution")
		id = Num((unsigned long long)(now.unixMs / 1000)) + "." +
			Num(1 + Below(rng, 9999)) + "." + Num(1 + Below(rng, 9)) + ".camel@" +
			domain;
	else if (key == "claws")
		id = Stamp(now) + "." + HexLower(rng, 8) + "@" + domain;
	else
		id = Num((unsigned long long)now.unixNs) + "." + HexLower(rng, 16) + "@" +
			domain;
	return "<" + id + ">";
}

std::string Boundary(const std::string &client, Rng rng, const Moment &now) {
	std::string key = Known(BoundaryClients(), client) ? client : "random";
	if (key == "outlook")
		return "----_=_NextPart_" + Padded(Below(rng, 999), 3) + "_" +
			HexUpper(rng, 8) + "." + HexUpper(rng, 8);
	if (key == "thunderbird")
		return "------------" + HexLower(rng, 24);
	if (key == "apple")
		return "Apple-Mail=_" + UuidText(rng, true);
	if (key == "gmail")
		return "000000000000" + HexLower(rng, 16);
	if (key == "thebat")
		return "----------" + HexUpper(rng, 14); // 1.0.10: as real The Bat!
	if (key == "sendmail")
		return "===============" + HexLower(rng, 10) + "==";
	if (key == "postfix")
		return "=_" + UuidText(rng, false);
	if (key == "yahoo")
		return Digits(rng, 10) + "-" + Digits(rng, 10) + "-=:" + Digits(rng, 5);
	if (key == "yandex")
		return "----==_mimepart_" + Hex((unsigned long long)now.unixNs) +
			HexLower(rng, 5);
	if (key == "exchange")
		return "_00" + Num(Below(rng, 10)) + "_" + Guid32(rng) + "_";
	if (key == "zoho")
		return "----=_Part_" + Num(1 + Below(rng, 999)) + "_" + Digits(rng, 10) +
			"." + Num((unsigned long long)now.unixMs);
	return "----=_Part_" + Alnum(rng, 8) + "." + Num((unsigned long long)now.unixNs);
}

std::string Uuid(Rng rng) {
	return UuidText(rng, false);
}

bool ParseDateArgs(const std::wstring &args, std::wstring &format,
	int &offsetDays) {
	std::wstring f = args, o;
	size_t semi = args.find(L';');
	if (semi != std::wstring::npos) {
		f = args.substr(0, semi);
		o = Trim(args.substr(semi + 1));
	}
	f = Trim(f);
	int offset = 0;
	if (!o.empty()) {
		size_t i = 0;
		bool negative = false;
		if (o[0] == L'+' || o[0] == L'-') {
			negative = o[0] == L'-';
			i = 1;
		}
		if (i >= o.size() || o.size() - i > 5)
			return false;
		for (; i < o.size(); i++) {
			if (o[i] < L'0' || o[i] > L'9')
				return false;
			offset = offset * 10 + (o[i] - L'0');
		}
		if (offset > 3650)
			return false;
		if (negative)
			offset = -offset;
	}
	format = f.empty() ? std::wstring(L"dd.mm.yyyy") : f;
	offsetDays = offset;
	return true;
}

std::wstring FormatDate(const std::wstring &format, const Moment &now,
	int offsetDays) {
	int y = now.year, m = now.month, d = now.day;
	if (offsetDays)
		CivilFromDays(DaysFromCivil(now.year, (unsigned)now.month,
			(unsigned)now.day) + offsetDays, y, m, d);
	std::wstring out;
	for (size_t i = 0; i < format.size();) {
		std::wstring rest = format.substr(i);
		if (rest.compare(0, 4, L"yyyy") == 0) {
			out += W(Padded(y, 4));
			i += 4;
		}
		else if (rest.compare(0, 2, L"yy") == 0) {
			out += W(Padded(y % 100, 2));
			i += 2;
		}
		else if (rest.compare(0, 4, L"mmmm") == 0) {
			out += kMonths[(m - 1) % 12];
			i += 4;
		}
		else if (rest.compare(0, 2, L"mm") == 0) {
			out += W(Padded(m, 2));
			i += 2;
		}
		else if (rest[0] == L'm') {
			out += W(Num(m));
			i += 1;
		}
		else if (rest.compare(0, 2, L"dd") == 0) {
			out += W(Padded(d, 2));
			i += 2;
		}
		else if (rest[0] == L'd') {
			out += W(Num(d));
			i += 1;
		}
		else if (rest.compare(0, 2, L"hh") == 0) {
			out += W(Padded(now.hour, 2));
			i += 2;
		}
		else if (rest.compare(0, 2, L"nn") == 0) {
			out += W(Padded(now.minute, 2));
			i += 2;
		}
		else if (rest.compare(0, 2, L"ss") == 0) {
			out += W(Padded(now.second, 2));
			i += 2;
		}
		else {
			out += rest[0];
			i += 1;
		}
	}
	return out;
}

std::wstring RndSymbols(const std::wstring &charset, bool same, int from,
	int to, Rng rng) {
	if (charset.empty())
		return std::wstring();
	if (to < 0)
		to = 0;
	if (from > to)
		from = to;
	if (from < 0)
		from = 0;
	int length = from + (int)Below(rng, (unsigned long long)(to - from + 1));
	std::wstring out;
	wchar_t one = charset[Below(rng, charset.size())];
	for (int i = 0; i < length; i++)
		out += same ? one : charset[Below(rng, charset.size())];
	return out;
}

int MatchUserMacro(const std::wstring &macro,
	const std::vector<std::wstring> &names) {
	for (size_t i = 0; i < names.size(); i++) {
		std::wstring prefix = L"USER_" + names[i];
		if (macro.compare(0, prefix.size(), prefix) != 0)
			continue;
		if (macro.size() == prefix.size() || macro[prefix.size()] == L'(')
			return (int)i;
	}
	return -1;
}

// ---- 1.0.10: header presets ----
namespace {

bool IsLetter(wchar_t c) {
	return (c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z');
}

bool TagStart(const std::wstring &s, size_t i) {
	if (i + 1 >= s.size() || s[i] != L'<')
		return false;
	wchar_t c = s[i + 1];
	if (IsLetter(c) || c == L'!' || c == L'?')
		return true;
	return c == L'/' && i + 2 < s.size() && IsLetter(s[i + 2]);
}

std::wstring LowerAscii(const std::wstring &s) {
	std::wstring out(s);
	for (size_t i = 0; i < out.size(); i++)
		if (out[i] >= L'A' && out[i] <= L'Z')
			out[i] = (wchar_t)(out[i] + 32);
	return out;
}

std::string LowerAscii(const std::string &s) {
	std::string out(s);
	for (size_t i = 0; i < out.size(); i++)
		if (out[i] >= 'A' && out[i] <= 'Z')
			out[i] = (char)(out[i] + 32);
	return out;
}

// the value of attribute `name` in the attributes text of a tag
std::wstring Attribute(const std::wstring &attrs, const std::wstring &name) {
	std::wstring low = LowerAscii(attrs);
	size_t p = 0;
	while ((p = low.find(name, p)) != std::wstring::npos) {
		bool startOk = p == 0 || low[p - 1] == L' ' || low[p - 1] == L'\t' ||
			low[p - 1] == L'\r' || low[p - 1] == L'\n';
		size_t q = p + name.size();
		while (q < low.size() && (low[q] == L' ' || low[q] == L'\t'))
			q++;
		if (!startOk || q >= low.size() || low[q] != L'=') {
			p++;
			continue;
		}
		q++;
		while (q < low.size() && (low[q] == L' ' || low[q] == L'\t'))
			q++;
		if (q < attrs.size() && (attrs[q] == L'"' || attrs[q] == L'\'')) {
			wchar_t quote = attrs[q];
			size_t e = attrs.find(quote, q + 1);
			return attrs.substr(q + 1, e == std::wstring::npos ? std::wstring::npos :
				e - q - 1);
		}
		size_t e = q;
		while (e < attrs.size() && attrs[e] != L' ' && attrs[e] != L'\t' &&
			attrs[e] != L'>')
			e++;
		return attrs.substr(q, e - q);
	}
	return std::wstring();
}

struct Entity {
	const wchar_t *name;
	wchar_t ch;
};

const Entity kEntities[] = {{L"nbsp", L' '}, {L"amp", L'&'}, {L"lt", L'<'},
	{L"gt", L'>'}, {L"quot", L'"'}, {L"apos", L'\''}, {L"laquo", 0x00AB},
	{L"raquo", 0x00BB}, {L"mdash", 0x2014}, {L"ndash", 0x2013},
	{L"hellip", 0x2026}, {L"copy", 0x00A9}, {L"reg", 0x00AE},
	{L"trade", 0x2122}, {L"euro", 0x20AC}, {L"bull", 0x2022},
	{L"middot", 0x00B7}, {L"ldquo", 0x201C}, {L"rdquo", 0x201D},
	{L"lsquo", 0x2018}, {L"rsquo", 0x2019}, {L"bdquo", 0x201E},
	{L"times", 0x00D7}, {L"deg", 0x00B0}, {L"shy", 0}};

// &...; at i: the text it gives (may be empty) and its length; false when it
// is no entity
bool DecodeEntity(const std::wstring &s, size_t i, std::wstring &text,
	size_t &length) {
	size_t semi = s.find(L';', i);
	if (semi == std::wstring::npos || semi - i > 10 || semi == i + 1)
		return false;
	std::wstring body = s.substr(i + 1, semi - i - 1);
	length = semi - i + 1;
	if (body[0] == L'#') {
		unsigned long v = 0;
		bool hex = body.size() > 1 && (body[1] == L'x' || body[1] == L'X');
		size_t k = hex ? 2 : 1;
		if (k >= body.size())
			return false;
		for (; k < body.size(); k++) {
			wchar_t c = body[k];
			int d = c >= L'0' && c <= L'9' ? c - L'0' : hex && c >= L'a' &&
				c <= L'f' ? c - L'a' + 10 : hex && c >= L'A' && c <= L'F' ?
				c - L'A' + 10 : -1;
			if (d < 0)
				return false;
			v = v * (hex ? 16 : 10) + (unsigned long)d;
			if (v > 0x10FFFF)
				return false;
		}
		text.clear();
		if (v >= 0x10000 && sizeof(wchar_t) == 2) {
			v -= 0x10000;
			text += (wchar_t)(0xD800 + (v >> 10));
			text += (wchar_t)(0xDC00 + (v & 0x3FF));
		}
		else if (v != 0)
			text += (wchar_t)v;
		return true;
	}
	for (size_t k = 0; k < sizeof(kEntities) / sizeof(kEntities[0]); k++)
		if (body == kEntities[k].name) {
			text = kEntities[k].ch ? std::wstring(1, kEntities[k].ch) :
				std::wstring();
			return true;
		}
	return false;
}

std::wstring DecodeEntities(const std::wstring &s) {
	std::wstring out;
	for (size_t i = 0; i < s.size();) {
		std::wstring text;
		size_t length = 0;
		if (s[i] == L'&' && DecodeEntity(s, i, text, length)) {
			out += text;
			i += length;
		}
		else
			out += s[i++];
	}
	return out;
}

class TextOut {
public:
	std::wstring s;
	void TrimSpaces() {
		while (!s.empty() && s[s.size() - 1] == L' ')
			s.erase(s.size() - 1);
	}
	// at least n line breaks at the end (none at the very start)
	void Breaks(int n) {
		TrimSpaces();
		if (s.empty())
			return;
		int have = 0;
		for (size_t i = s.size(); i > 0 && s[i - 1] == L'\n'; i--)
			have++;
		for (; have < n; have++)
			s += L'\n';
	}
	void HardBreak() {
		TrimSpaces();
		s += L'\n';
	}
	void Space() {
		if (!s.empty() && s[s.size() - 1] != L' ' && s[s.size() - 1] != L'\n')
			s += L' ';
	}
	void Text(const std::wstring &t) {
		s += t;
	}
};

bool InList(const std::wstring &name, const wchar_t *const *list, size_t n) {
	for (size_t i = 0; i < n; i++)
		if (name == list[i])
			return true;
	return false;
}

} // namespace

std::wstring HtmlToText(const std::wstring &html) {
	bool tags = false;
	for (size_t i = 0; i < html.size() && !tags; i++)
		tags = TagStart(html, i);
	if (!tags)
		return html;
	static const wchar_t *const skipTags[] = {L"head", L"style", L"script",
		L"title", L"xml", L"noscript", L"template"};
	static const wchar_t *const blocks[] = {L"div", L"tr", L"ul", L"ol",
		L"table", L"blockquote", L"section", L"article", L"header", L"footer",
		L"center", L"form", L"dl", L"dt", L"dd", L"address", L"tbody",
		L"thead", L"tfoot", L"nav", L"aside", L"main", L"figure"};
	static const wchar_t *const paragraphs[] = {L"p", L"h1", L"h2", L"h3",
		L"h4", L"h5", L"h6"};
	TextOut out;
	bool pre = false;
	std::wstring href;
	size_t linkStart = 0;
	bool inLink = false;
	for (size_t i = 0; i < html.size();) {
		wchar_t c = html[i];
		if (c == L'<' && html.compare(i, 4, L"<!--") == 0) {
			size_t e = html.find(L"-->", i + 4);
			i = e == std::wstring::npos ? html.size() : e + 3;
			continue;
		}
		if (c == L'<' && TagStart(html, i)) {
			// the tag up to its '>', quotes respected
			size_t e = i + 1;
			wchar_t quote = 0, prev = 0;
			while (e < html.size()) {
				wchar_t ch = html[e];
				if (quote) {
					if (ch == quote)
						quote = 0;
				}
				else if ((ch == L'"' || ch == L'\'') && prev == L'=')
					quote = ch; // a quoted value; an apostrophe in a word is text
				else if (ch == L'>')
					break;
				if (ch != L' ' && ch != L'\t' && ch != L'\r' && ch != L'\n')
					prev = ch;
				e++;
			}
			std::wstring tag = html.substr(i + 1, e - i - 1);
			i = e < html.size() ? e + 1 : html.size();
			bool closing = !tag.empty() && tag[0] == L'/';
			size_t n0 = closing ? 1 : 0, n1 = n0;
			while (n1 < tag.size() && (IsLetter(tag[n1]) ||
				(tag[n1] >= L'0' && tag[n1] <= L'9')))
				n1++;
			std::wstring name = LowerAscii(tag.substr(n0, n1 - n0));
			std::wstring attrs = tag.substr(n1);
			bool selfClosed = !tag.empty() && tag[tag.size() - 1] == L'/';
			if (!closing && !selfClosed && InList(name, skipTags,
				sizeof(skipTags) / sizeof(skipTags[0]))) {
				std::wstring low = LowerAscii(html);
				size_t end = low.find(L"</" + name, i);
				if (name == L"head") { // </head> may be left out: <body> ends it
					size_t body = low.find(L"<body", i);
					if (body != std::wstring::npos && (end == std::wstring::npos ||
						body < end)) {
						i = body;
						continue;
					}
				}
				if (end != std::wstring::npos) {
					size_t gt = html.find(L'>', end);
					i = gt == std::wstring::npos ? html.size() : gt + 1;
				}
				// no end tag: only the tag itself goes
				continue;
			}
			if (name == L"br")
				out.HardBreak();
			else if (InList(name, paragraphs,
				sizeof(paragraphs) / sizeof(paragraphs[0])))
				out.Breaks(2);
			else if (InList(name, blocks, sizeof(blocks) / sizeof(blocks[0])) ||
				name == L"hr")
				out.Breaks(1);
			else if (name == L"li") {
				out.Breaks(1);
				if (!closing)
					out.Text(L"- ");
			}
			else if (name == L"td" || name == L"th") {
				if (closing)
					out.Space();
			}
			else if (name == L"pre") {
				out.Breaks(1);
				pre = !closing;
			}
			else if (name == L"a") {
				if (!closing) {
					href = DecodeEntities(Attribute(attrs, L"href"));
					linkStart = out.s.size();
					inLink = true;
				}
				else if (inLink) {
					inLink = false;
					std::wstring text = out.s.substr(linkStart);
					size_t a = text.find_first_not_of(L" \n");
					size_t b = text.find_last_not_of(L" \n");
					text = a == std::wstring::npos ? std::wstring() :
						text.substr(a, b - a + 1);
					std::wstring low = LowerAscii(href);
					if ((low.compare(0, 7, L"http://") == 0 ||
						low.compare(0, 8, L"https://") == 0) && text != href) {
						// after the text, before the line breaks a block made
						size_t end = out.s.size();
						while (end > linkStart && (out.s[end - 1] == L' ' ||
							out.s[end - 1] == L'\n'))
							end--;
						std::wstring tail = out.s.substr(end);
						out.s.erase(end);
						if (text.empty()) {
							out.Space();
							out.Text(href);
						}
						else
							out.Text(L" (" + href + L")");
						for (size_t k = 0; k < tail.size(); k++)
							if (tail[k] == L'\n')
								out.s += L'\n';
					}
				}
			}
			continue;
		}
		if (c == L'&') {
			std::wstring text;
			size_t length = 0;
			if (DecodeEntity(html, i, text, length)) {
				out.Text(text);
				i += length;
				continue;
			}
		}
		if (pre) {
			if (c == L'\r') {
				i++;
				continue;
			}
			out.Text(std::wstring(1, c));
		}
		else if (c == L' ' || c == L'\t' || c == L'\r' || c == L'\n')
			out.Space();
		else
			out.Text(std::wstring(1, c));
		i++;
	}
	// at most one empty line, no spaces at line ends, nothing around
	std::wstring s;
	int breaks = 0;
	for (size_t i = 0; i < out.s.size(); i++) {
		if (out.s[i] == L'\n') {
			while (!s.empty() && s[s.size() - 1] == L' ')
				s.erase(s.size() - 1);
			if (++breaks <= 2)
				s += L"\r\n";
			continue;
		}
		breaks = 0;
		s += out.s[i];
	}
	size_t a = s.find_first_not_of(L" \r\n");
	if (a == std::wstring::npos)
		return std::wstring();
	size_t b = s.find_last_not_of(L" \r\n");
	return s.substr(a, b - a + 1);
}

std::string QuotedPrintable(const std::string &bytes) {
	static const char hex[] = "0123456789ABCDEF";
	std::string out;
	size_t i = 0;
	while (i <= bytes.size()) {
		size_t end = i;
		while (end < bytes.size() && bytes[end] != '\r' && bytes[end] != '\n')
			end++;
		size_t len = 0;
		for (size_t k = i; k < end; k++) {
			unsigned char b = (unsigned char)bytes[k];
			bool last = k + 1 == end;
			std::string enc;
			if ((b == ' ' || b == '\t') && last)
				enc = b == ' ' ? "=20" : "=09";
			else if ((b >= 33 && b <= 126 && b != '=') || b == ' ' || b == '\t')
				enc = std::string(1, (char)b);
			else {
				enc = "=";
				enc += hex[b >> 4];
				enc += hex[b & 15];
			}
			if (len + enc.size() > 75 && !(last && len + enc.size() <= 76)) {
				out += "=\r\n";
				len = 0;
			}
			out += enc;
			len += enc.size();
		}
		if (end >= bytes.size())
			break;
		out += "\r\n";
		i = end + (bytes[end] == '\r' && end + 1 < bytes.size() &&
			bytes[end + 1] == '\n' ? 2 : 1);
	}
	return out;
}

std::string EncodedWords(const std::string &bytes, const std::string &charset,
	bool phrase, int column) {
	bool ascii = true;
	for (size_t i = 0; i < bytes.size() && ascii; i++) {
		unsigned char b = (unsigned char)bytes[i];
		ascii = b >= 0x20 && b < 0x7F;
	}
	if (ascii) {
		if (!phrase || bytes.find_first_of("()<>[]:;@\\,.\"") == std::string::npos)
			return bytes;
		std::string q = "\"";
		for (size_t i = 0; i < bytes.size(); i++) {
			if (bytes[i] == '"' || bytes[i] == '\\')
				q += '\\';
			q += bytes[i];
		}
		return q + "\"";
	}
	static const char abc[] =
		"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
	std::string prefix = "=?" + charset + "?B?";
	size_t room = 75 - prefix.size() - 2;
	size_t chunk = room / 4 * 3;
	if (chunk < 3)
		chunk = 3;
	bool utf8 = CodePageFor(charset) == 65001;
	std::string out;
	bool first = true, fold = false;
	if (column > 0) { // the first word shares its line with "Subject: "
		int left = 76 - column - (int)prefix.size() - 2;
		fold = left < 8; // no room: it starts on the next line
	}
	for (size_t i = 0; i < bytes.size();) {
		size_t take = chunk;
		if (first && column > 0 && !fold) {
			int left = 76 - column - (int)prefix.size() - 2;
			take = (size_t)(left / 4 * 3);
			if (take > chunk)
				take = chunk;
		}
		size_t end = std::min(bytes.size(), i + take);
		if (utf8)
			while (end < bytes.size() && end > i + 1 &&
				((unsigned char)bytes[end] & 0xC0) == 0x80)
				end--;
		std::string word = prefix;
		for (size_t k = i; k < end; k += 3) {
			unsigned v = (unsigned char)bytes[k] << 16;
			if (k + 1 < end)
				v |= (unsigned char)bytes[k + 1] << 8;
			if (k + 2 < end)
				v |= (unsigned char)bytes[k + 2];
			word += abc[(v >> 18) & 63];
			word += abc[(v >> 12) & 63];
			word += k + 1 < end ? abc[(v >> 6) & 63] : '=';
			word += k + 2 < end ? abc[v & 63] : '=';
		}
		word += "?=";
		if (!first || fold)
			out += "\r\n ";
		first = false;
		out += word;
		i = end;
	}
	return out;
}

std::string TimeZoneText(int minutesEast) {
	char sign = minutesEast < 0 ? '-' : '+';
	int m = minutesEast < 0 ? -minutesEast : minutesEast;
	char buf[16];
	std::snprintf(buf, sizeof(buf), "%c%02d%02d", sign, m / 60 % 100, m % 60);
	return buf;
}

namespace {

struct Charset {
	const char *name;
	unsigned cp;
};

const Charset kCharsets[] = {{"utf-8", 65001}, {"utf8", 65001},
	{"windows-1251", 1251}, {"cp1251", 1251}, {"windows-1252", 1252},
	{"cp1252", 1252}, {"windows-1250", 1250}, {"cp1250", 1250},
	{"koi8-r", 20866}, {"koi8-u", 21866}, {"iso-8859-5", 28595},
	{"iso-8859-1", 28591}, {"latin1", 28591}, {"iso-8859-2", 28592},
	{"us-ascii", 20127}, {"ibm866", 866}, {"cp866", 866}};

} // namespace

unsigned CodePageFor(const std::string &charset) {
	std::string low = LowerAscii(charset);
	for (size_t i = 0; i < sizeof(kCharsets) / sizeof(kCharsets[0]); i++)
		if (low == kCharsets[i].name)
			return kCharsets[i].cp;
	return 0;
}

std::string CharsetForCodePage(unsigned codePage) {
	for (size_t i = 0; i < sizeof(kCharsets) / sizeof(kCharsets[0]); i++)
		if (kCharsets[i].cp == codePage)
			return kCharsets[i].name;
	return std::string();
}

namespace {

// the charset= values of the Content-Type fields, in order
std::vector<std::string> Charsets(const std::wstring &text) {
	std::vector<std::string> out;
	std::wstring low = LowerAscii(text);
	size_t pos = 0;
	while (pos < low.size()) {
		size_t eol = low.find(L'\n', pos);
		size_t lineEnd = eol == std::wstring::npos ? low.size() : eol;
		if (low.compare(pos, 13, L"content-type:") == 0) {
			// the field with its folded lines
			size_t fieldEnd = lineEnd;
			while (fieldEnd < low.size() && fieldEnd + 1 < low.size() &&
				(low[fieldEnd + 1] == L' ' || low[fieldEnd + 1] == L'\t')) {
				size_t next = low.find(L'\n', fieldEnd + 1);
				fieldEnd = next == std::wstring::npos ? low.size() : next;
			}
			std::wstring field = low.substr(pos, fieldEnd - pos);
			// "charset" as a parameter name (not "x-charset"), spaces around =
			size_t p = std::wstring::npos;
			for (size_t at = field.find(L"charset"); at != std::wstring::npos;
				at = field.find(L"charset", at + 1)) {
				wchar_t before = at ? field[at - 1] : L';';
				if (before != L';' && before != L' ' && before != L'\t' &&
					before != L'\n' && before != L'\r' && before != L':')
					continue;
				size_t q = at + 7;
				while (q < field.size() && (field[q] == L' ' || field[q] == L'\t'))
					q++;
				if (q >= field.size() || field[q] != L'=')
					continue;
				q++;
				while (q < field.size() && (field[q] == L' ' || field[q] == L'\t'))
					q++;
				p = q;
				break;
			}
			if (p != std::wstring::npos) {
				std::wstring v;
				if (p < field.size() && field[p] == L'"') {
					size_t e = field.find(L'"', p + 1);
					v = field.substr(p + 1, e == std::wstring::npos ?
						std::wstring::npos : e - p - 1);
				}
				else {
					size_t e = p;
					while (e < field.size() && field[e] != L';' && field[e] != L' ' &&
						field[e] != L'\t' && field[e] != L'\r' && field[e] != L'\n' &&
						field[e] != L'"')
						e++;
					v = field.substr(p, e - p);
				}
				std::string cs;
				if (v.find(L"{%") == std::wstring::npos)
					for (size_t i = 0; i < v.size(); i++)
						if (v[i] < 0x80)
							cs += (char)v[i];
				out.push_back(cs);
			}
			lineEnd = fieldEnd;
		}
		pos = lineEnd + 1;
	}
	return out;
}

} // namespace

std::string FindCharset(const std::wstring &text) {
	std::vector<std::string> all = Charsets(text);
	return all.empty() ? std::string() : all[0];
}

std::string LastCharset(const std::wstring &text) {
	std::vector<std::string> all = Charsets(text);
	return all.empty() ? std::string() : all[all.size() - 1];
}

bool AddressHeaderLine(const std::wstring &lineStart) {
	size_t colon = lineStart.find(L':');
	if (colon == std::wstring::npos || colon == 0)
		return false;
	std::wstring name = LowerAscii(lineStart.substr(0, colon));
	static const wchar_t *const fields[] = {L"from", L"to", L"cc", L"bcc",
		L"reply-to", L"sender", L"resent-from", L"resent-to"};
	return InList(name, fields, sizeof(fields) / sizeof(fields[0]));
}

} // namespace macrogen
