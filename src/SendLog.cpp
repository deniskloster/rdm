// ---------------------------------------------------------------------------
// SendLog - see SendLog.h.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#include "SendLog.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cwchar>

namespace sendlog {

Record::Record() : seq(0), time(0), thread(0), kind(KInfo) {
}

Filter::Filter() : kinds(KindsAll) {
}

Store::Store(size_t cap, size_t unsavedCap) : cap_(cap ? cap : 1),
	unsavedCap_(unsavedCap ? unsavedCap : 1), lost_(0), first_(1), next_(1) {
}

unsigned long long Store::Add(const Record &r) {
	std::lock_guard<std::mutex> lock(m_);
	Record x = r;
	x.seq = next_++;
	ring_.push_back(x);
	while (ring_.size() > cap_) {
		ring_.pop_front();
		first_++;
	}
	unsaved_.push_back(x);
	while (unsaved_.size() > unsavedCap_) {
		unsaved_.pop_front();
		lost_++;
	}
	return x.seq;
}

unsigned long long Store::First() const {
	std::lock_guard<std::mutex> lock(m_);
	return first_;
}

unsigned long long Store::Next() const {
	std::lock_guard<std::mutex> lock(m_);
	return next_;
}

bool Store::Get(unsigned long long seq, Record &r) const {
	std::lock_guard<std::mutex> lock(m_);
	if (seq < first_ || seq >= next_)
		return false;
	r = ring_[(size_t)(seq - first_)];
	return true;
}

void Store::Clear() {
	std::lock_guard<std::mutex> lock(m_);
	ring_.clear();
	first_ = next_;
}

size_t Store::TakeUnsaved(std::vector<Record> &out) {
	std::lock_guard<std::mutex> lock(m_);
	out.insert(out.end(), unsaved_.begin(), unsaved_.end());
	unsaved_.clear();
	size_t lost = lost_;
	lost_ = 0;
	return lost;
}

// ---- filters ----
std::wstring Lower(const std::wstring &s) {
	std::wstring out(s);
	for (size_t i = 0; i < out.size(); i++) {
		wchar_t c = out[i];
		if (c >= L'A' && c <= L'Z')
			out[i] = (wchar_t)(c + 32);
		else if (c >= 0x0410 && c <= 0x042F) // Cyrillic A..YA
			out[i] = (wchar_t)(c + 0x20);
		else if (c >= 0x0400 && c <= 0x040F) // YO and the others
			out[i] = (wchar_t)(c + 0x50);
	}
	return out;
}

namespace {

std::wstring Trim(const std::wstring &s) {
	size_t a = s.find_first_not_of(L" \t");
	if (a == std::wstring::npos)
		return std::wstring();
	size_t b = s.find_last_not_of(L" \t");
	return s.substr(a, b - a + 1);
}

bool Has(const std::wstring &field, const std::wstring &lowNeedle) {
	return !field.empty() && Lower(field).find(lowNeedle) != std::wstring::npos;
}

} // namespace

bool Matches(const Record &r, const Filter &f) {
	if (!(f.kinds & KindBit(r.kind)))
		return false;
	if (!f.bucket.empty() && r.bucket != f.bucket)
		return false;
	std::wstring t = Lower(Trim(f.text));
	if (t.empty())
		return true;
	return Has(r.recipient, t) || Has(r.text, t) || Has(r.server, t) ||
		Has(r.via, t) || Has(r.from, t) || Has(r.bucket, t);
}

// ---- UTF-8 ----
std::string Utf8(const std::wstring &s) {
	std::string out;
	for (size_t i = 0; i < s.size(); i++) {
		unsigned long c = (unsigned long)(unsigned)s[i];
		if (c >= 0xD800 && c <= 0xDBFF && i + 1 < s.size()) {
			unsigned long lo = (unsigned long)(unsigned)s[i + 1];
			if (lo >= 0xDC00 && lo <= 0xDFFF) {
				c = 0x10000 + ((c - 0xD800) << 10) + (lo - 0xDC00);
				i++;
			}
		}
		if (c < 0x80)
			out += (char)c;
		else if (c < 0x800) {
			out += (char)(0xC0 | (c >> 6));
			out += (char)(0x80 | (c & 0x3F));
		}
		else if (c < 0x10000) {
			out += (char)(0xE0 | (c >> 12));
			out += (char)(0x80 | ((c >> 6) & 0x3F));
			out += (char)(0x80 | (c & 0x3F));
		}
		else {
			out += (char)(0xF0 | (c >> 18));
			out += (char)(0x80 | ((c >> 12) & 0x3F));
			out += (char)(0x80 | ((c >> 6) & 0x3F));
			out += (char)(0x80 | (c & 0x3F));
		}
	}
	return out;
}

std::wstring FromUtf8(const std::string &s) {
	std::wstring out;
	size_t i = 0;
	while (i < s.size()) {
		unsigned char b = (unsigned char)s[i];
		unsigned long c;
		size_t extra;
		if (b < 0x80) {
			c = b;
			extra = 0;
		}
		else if ((b & 0xE0) == 0xC0) {
			c = b & 0x1F;
			extra = 1;
		}
		else if ((b & 0xF0) == 0xE0) {
			c = b & 0x0F;
			extra = 2;
		}
		else if ((b & 0xF8) == 0xF0) {
			c = b & 0x07;
			extra = 3;
		}
		else {
			out += (wchar_t)0xFFFD;
			i++;
			continue;
		}
		bool bad = i + extra >= s.size() + (extra ? 0 : 1);
		for (size_t k = 1; !bad && k <= extra; k++) {
			unsigned char n = (unsigned char)s[i + k];
			if ((n & 0xC0) != 0x80)
				bad = true;
			else
				c = (c << 6) | (n & 0x3F);
		}
		if (bad) {
			out += (wchar_t)0xFFFD;
			i++;
			continue;
		}
		i += extra + 1;
		if (c >= 0x10000 && sizeof(wchar_t) == 2) {
			c -= 0x10000;
			out += (wchar_t)(0xD800 + (c >> 10));
			out += (wchar_t)(0xDC00 + (c & 0x3FF));
		}
		else
			out += (wchar_t)c;
	}
	return out;
}

// ---- time ----
namespace {

const double kUnixDay = 25569.0; // 1970-01-01 as TDateTime

// days since 1970-01-01 <-> civil date (H. Hinnant's algorithms)
void CivilFromDays(long long z, int &y, int &m, int &d) {
	z += 719468;
	long long era = (z >= 0 ? z : z - 146096) / 146097;
	long long doe = z - era * 146097;
	long long yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
	long long yy = yoe + era * 400;
	long long doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
	long long mp = (5 * doy + 2) / 153;
	d = (int)(doy - (153 * mp + 2) / 5 + 1);
	m = (int)(mp < 10 ? mp + 3 : mp - 9);
	y = (int)(yy + (m <= 2 ? 1 : 0));
}

long long DaysFromCivil(int y, int m, int d) {
	y -= m <= 2 ? 1 : 0;
	long long era = (y >= 0 ? y : y - 399) / 400;
	long long yoe = y - era * 400;
	long long doy = (153 * (m > 2 ? m - 3 : m + 9) + 2) / 5 + d - 1;
	long long doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
	return era * 146097 + doe - 719468;
}

} // namespace

std::string TimeText(double time) {
	long long ms = (long long)std::llround((time - kUnixDay) * 86400000.0);
	long long days = ms >= 0 ? ms / 86400000 : -((-ms + 86399999) / 86400000);
	long long rest = ms - days * 86400000;
	int y, m, d;
	CivilFromDays(days, y, m, d);
	char buf[48];
	std::snprintf(buf, sizeof(buf), "%04d-%02d-%02d %02d:%02d:%02d.%03d", y, m, d,
		(int)(rest / 3600000), (int)(rest / 60000 % 60), (int)(rest / 1000 % 60),
		(int)(rest % 1000));
	return buf;
}

bool ParseTime(const std::string &text, double &time) {
	int y = 0, mo = 0, d = 0, h = 0, mi = 0, s = 0, ms = 0;
	if (std::sscanf(text.c_str(), "%4d-%2d-%2d %2d:%2d:%2d.%3d", &y, &mo, &d, &h,
		&mi, &s, &ms) < 6)
		return false;
	if (mo < 1 || mo > 12 || d < 1 || d > 31 || h > 23 || mi > 59 || s > 60)
		return false;
	time = kUnixDay + (double)DaysFromCivil(y, mo, d) +
		(h * 3600000.0 + mi * 60000.0 + s * 1000.0 + ms) / 86400000.0;
	return true;
}

// ---- the .tsv file ----
const char *const kTsvHeader =
	"#RDM-LOG 1\ttime\tkind\tthread\tfrom\trecipient\tserver\tvia\tfilter\ttext";

const char *KindName(Kind k) {
	switch (k) {
	case KSent:
		return "sent";
	case KError:
		return "error";
	case KWarn:
		return "warning";
	default:
		return "info";
	}
}

namespace {

std::string Escape(const std::wstring &w) {
	std::string s = Utf8(w), out;
	for (size_t i = 0; i < s.size(); i++) {
		char c = s[i];
		if (c == '\\')
			out += "\\\\";
		else if (c == '\t')
			out += "\\t";
		else if (c == '\n')
			out += "\\n";
		else if (c == '\r')
			out += "\\r";
		else
			out += c;
	}
	return out;
}

std::wstring Unescape(const std::string &s) {
	std::string out;
	for (size_t i = 0; i < s.size(); i++) {
		if (s[i] == '\\' && i + 1 < s.size()) {
			char n = s[++i];
			out += n == 't' ? '\t' : n == 'n' ? '\n' : n == 'r' ? '\r' : n;
		}
		else
			out += s[i];
	}
	return FromUtf8(out);
}

} // namespace

std::string ToTsv(const Record &r) {
	char thread[16];
	std::snprintf(thread, sizeof(thread), "%d", r.thread);
	return TimeText(r.time) + "\t" + KindName(r.kind) + "\t" + thread + "\t" +
		Escape(r.from) + "\t" + Escape(r.recipient) + "\t" + Escape(r.server) +
		"\t" + Escape(r.via) + "\t" + Escape(r.bucket) + "\t" + Escape(r.text);
}

bool FromTsv(const std::string &line, Record &r) {
	if (line.empty() || line[0] == '#')
		return false;
	std::string l = line;
	if (!l.empty() && l[l.size() - 1] == '\r')
		l.erase(l.size() - 1);
	std::vector<std::string> f;
	size_t start = 0;
	while (true) {
		size_t tab = l.find('\t', start);
		f.push_back(l.substr(start, tab == std::string::npos ? std::string::npos :
			tab - start));
		if (tab == std::string::npos)
			break;
		start = tab + 1;
	}
	if (f.size() != 9)
		return false;
	Record x;
	if (!ParseTime(f[0], x.time))
		return false;
	if (f[1] == "sent")
		x.kind = KSent;
	else if (f[1] == "error")
		x.kind = KError;
	else if (f[1] == "warning")
		x.kind = KWarn;
	else if (f[1] == "info")
		x.kind = KInfo;
	else
		return false;
	x.thread = std::atoi(f[2].c_str());
	x.from = Unescape(f[3]);
	x.recipient = Unescape(f[4]);
	x.server = Unescape(f[5]);
	x.via = Unescape(f[6]);
	x.bucket = Unescape(f[7]);
	x.text = Unescape(f[8]);
	r = x;
	return true;
}

bool FromOldLine(const std::wstring &line, Record &r) {
	std::vector<std::wstring> f;
	size_t start = 0;
	while (f.size() < 5) {
		size_t semi = line.find(L';', start);
		if (semi == std::wstring::npos)
			break;
		f.push_back(line.substr(start, semi - start));
		start = semi + 1;
	}
	if (f.size() < 5)
		return false;
	f.push_back(line.substr(start));
	Record x;
	x.thread = (int)std::wcstol(f[0].c_str(), NULL, 10);
	int h = 0, m = 0, s = 0;
	if (std::swscanf(f[1].c_str(), L"%d:%d:%d", &h, &m, &s) == 3)
		x.time = (h * 3600.0 + m * 60.0 + s) / 86400.0;
	x.from = f[2];
	x.recipient = f[3];
	x.via = f[4];
	std::wstring reply = Trim(f[5]);
	// "sent successfully" in English or Russian, as 3.x wrote it
	bool sent = reply == L"sent successfully" || reply == L"\u0443\u0441\u043f\u0435\u0448\u043d\u043e \u043e\u0442\u043f\u0440\u0430\u0432\u043b\u0435\u043d\u043e";
	x.kind = sent ? KSent : KError;
	x.text = sent ? std::wstring() : f[5];
	r = x;
	return true;
}

} // namespace sendlog
