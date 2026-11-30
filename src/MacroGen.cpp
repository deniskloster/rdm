// ---------------------------------------------------------------------------
// MacroGen - see MacroGen.h.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#include "MacroGen.h"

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
		return "----------" + HexLower(rng, 16);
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

} // namespace macrogen
