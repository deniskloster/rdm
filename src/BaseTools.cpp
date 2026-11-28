// ---------------------------------------------------------------------------
// BaseTools - fast operations on mailing bases. See BaseTools.h.
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#include "BaseTools.h"

#include <cstdio>
#include <cstring>
#include <ctime>
#include <new>
#include <random>
#include <stdint.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

namespace basetools {

namespace {

enum Encoding { EncAnsi, EncUtf8Bom, EncUtf16Le };

// ---- files -----------------------------------------------------------------

#ifdef _WIN32
FILE *OpenBinary(const std::wstring &path, const wchar_t *mode) {
	return _wfopen(path.c_str(), mode);
}

bool ReplaceWith(const std::wstring &from, const std::wstring &to) {
	return MoveFileExW(from.c_str(), to.c_str(),
		MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
}

void RemoveQuietly(const std::wstring &path) {
	DeleteFileW(path.c_str());
}
#else
std::string Narrow(const std::wstring &s) {
	std::string out;
	for (size_t i = 0; i < s.size(); i++)
		out += (char)s[i];
	return out;
}

FILE *OpenBinary(const std::wstring &path, const wchar_t *mode) {
	return fopen(Narrow(path).c_str(), Narrow(mode).c_str());
}

bool ReplaceWith(const std::wstring &from, const std::wstring &to) {
	return rename(Narrow(from).c_str(), Narrow(to).c_str()) == 0;
}

void RemoveQuietly(const std::wstring &path) {
	unlink(Narrow(path).c_str());
}
#endif

// ---- UTF-16 LE <-> UTF-8 ---------------------------------------------------

std::string Utf16LeToUtf8(const char *p, size_t n) {
	std::string out;
	out.reserve(n);
	size_t i = 0;
	while (i + 1 < n) {
		uint32_t c = (uint8_t)p[i] | ((uint32_t)(uint8_t)p[i + 1] << 8);
		i += 2;
		if (c >= 0xD800 && c <= 0xDBFF && i + 1 < n) {
			uint32_t c2 = (uint8_t)p[i] | ((uint32_t)(uint8_t)p[i + 1] << 8);
			if (c2 >= 0xDC00 && c2 <= 0xDFFF) {
				c = 0x10000 + ((c - 0xD800) << 10) + (c2 - 0xDC00);
				i += 2;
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

std::string Utf8ToUtf16Le(const std::string &s) {
	std::string out;
	out.reserve(s.size() * 2);
	size_t i = 0, n = s.size();
	while (i < n) {
		uint32_t c = (uint8_t)s[i];
		size_t extra = 0;
		if (c >= 0xF0) {
			c &= 0x07;
			extra = 3;
		}
		else if (c >= 0xE0) {
			c &= 0x0F;
			extra = 2;
		}
		else if (c >= 0xC0) {
			c &= 0x1F;
			extra = 1;
		}
		i++;
		for (size_t k = 0; k < extra && i < n; k++, i++)
			c = (c << 6) | ((uint8_t)s[i] & 0x3F);
		if (c >= 0x10000) {
			c -= 0x10000;
			uint32_t hi = 0xD800 + (c >> 10), lo = 0xDC00 + (c & 0x3FF);
			out += (char)(hi & 0xFF);
			out += (char)(hi >> 8);
			out += (char)(lo & 0xFF);
			out += (char)(lo >> 8);
		}
		else {
			out += (char)(c & 0xFF);
			out += (char)(c >> 8);
		}
	}
	return out;
}

// ---- text ------------------------------------------------------------------

inline bool IsBlank(char c) {
	return c == ' ' || c == '\t' || c == '\r';
}

inline unsigned char Lower(unsigned char c) {
	return (c >= 'A' && c <= 'Z') ? (unsigned char)(c + 32) : c;
}

struct Text {
	std::string data; // bytes without BOM; UTF-16 is converted to UTF-8
	Encoding encoding;
	Text() : encoding(EncAnsi) {}
};

struct Line {
	uint32_t offset;
	uint32_t length;
};

Result Fail(ErrorCode code, const std::wstring &path) {
	Result r;
	r.ok = false;
	r.error = code;
	r.path = path;
	return r;
}

bool LoadText(const std::wstring &path, Text &text, Result &error) {
	FILE *f = OpenBinary(path, L"rb");
	if (!f) {
		error = Fail(ErrOpen, path);
		return false;
	}
	std::string raw;
	try {
		char buffer[1 << 16];
		size_t got;
		while ((got = fread(buffer, 1, sizeof(buffer), f)) > 0)
			raw.append(buffer, got);
	}
	catch (const std::bad_alloc &) {
		fclose(f);
		error = Fail(ErrMemory, path);
		return false;
	}
	bool readError = ferror(f) != 0;
	fclose(f);
	if (readError) {
		error = Fail(ErrRead, path);
		return false;
	}
	if (raw.size() >= 2 && (uint8_t)raw[0] == 0xFF && (uint8_t)raw[1] == 0xFE) {
		text.encoding = EncUtf16Le;
		text.data = Utf16LeToUtf8(raw.data() + 2, raw.size() - 2);
	}
	else if (raw.size() >= 3 && (uint8_t)raw[0] == 0xEF &&
		(uint8_t)raw[1] == 0xBB && (uint8_t)raw[2] == 0xBF) {
		text.encoding = EncUtf8Bom;
		text.data.assign(raw, 3, std::string::npos);
	}
	else {
		text.encoding = EncAnsi;
		text.data.swap(raw);
	}
	if (text.data.size() > 0xFFFFFFF0u) {
		error = Fail(ErrTooBig, path);
		return false;
	}
	return true;
}

// Writes body (already joined with CRLF) to path through "<path>.tmp".
bool SaveText(const std::wstring &path, const std::string &body,
	Encoding encoding, Result &error) {
	std::wstring tmp = path + L".tmp";
	FILE *f = OpenBinary(tmp, L"wb");
	if (!f) {
		error = Fail(ErrWrite, path);
		return false;
	}
	bool ok = true;
	if (encoding == EncUtf16Le) {
		std::string wide = Utf8ToUtf16Le(body);
		ok = fwrite("\xFF\xFE", 1, 2, f) == 2 &&
			fwrite(wide.data(), 1, wide.size(), f) == wide.size();
	}
	else {
		if (encoding == EncUtf8Bom)
			ok = fwrite("\xEF\xBB\xBF", 1, 3, f) == 3;
		ok = ok && fwrite(body.data(), 1, body.size(), f) == body.size();
	}
	ok = (fclose(f) == 0) && ok;
	if (!ok || !ReplaceWith(tmp, path)) {
		RemoveQuietly(tmp);
		error = Fail(ErrWrite, path);
		return false;
	}
	return true;
}

// Splits text into trimmed, non-empty lines.
void SplitLines(const std::string &data, std::vector<Line> &lines,
	Progress *progress, int fromPercent, int toPercent) {
	lines.clear();
	const char *base = data.data();
	size_t n = data.size(), start = 0;
	size_t step = n / 50 + 1, nextReport = step;
	for (size_t i = 0; i <= n; i++) {
		if (i == n || base[i] == '\n') {
			size_t a = start, b = i;
			while (a < b && IsBlank(base[a]))
				a++;
			while (b > a && IsBlank(base[b - 1]))
				b--;
			if (b > a) {
				Line line;
				line.offset = (uint32_t)a;
				line.length = (uint32_t)(b - a);
				lines.push_back(line);
			}
			start = i + 1;
		}
		if (progress && i >= nextReport) {
			nextReport += step;
			progress->percent = fromPercent +
				(int)((long long)(toPercent - fromPercent) * (long long)i /
				(long long)(n ? n : 1));
		}
	}
}

// Open addressing hash set of case-insensitive keys that point into a buffer
// owned by the caller.
class KeySet {
public:
	void Build(const std::string &data, const std::vector<Line> &lines) {
		base_ = data.data();
		size_t capacity = 16;
		while (capacity < lines.size() * 2 + 1)
			capacity <<= 1;
		mask_ = capacity - 1;
		slots_.assign(capacity, Slot());
		for (size_t i = 0; i < lines.size(); i++)
			Insert(base_ + lines[i].offset, lines[i].length);
	}

	bool Contains(const char *p, uint32_t n) const {
		if (slots_.empty())
			return false;
		uint64_t h = Hash(p, n);
		for (size_t i = (size_t)h & mask_; ; i = (i + 1) & mask_) {
			const Slot &s = slots_[i];
			if (s.length == 0)
				return false;
			if (s.hash == h && s.length == n && Equal(base_ + s.offset, p, n))
				return true;
		}
	}

private:
	struct Slot {
		uint64_t hash;
		uint32_t offset;
		uint32_t length; // 0 means empty (keys are never empty)
		Slot() : hash(0), offset(0), length(0) {}
	};

	static uint64_t Hash(const char *p, uint32_t n) {
		uint64_t h = 1469598103934665603ULL; // FNV-1a
		for (uint32_t i = 0; i < n; i++) {
			h ^= Lower((unsigned char)p[i]);
			h *= 1099511628211ULL;
		}
		return h;
	}

	static bool Equal(const char *a, const char *b, uint32_t n) {
		for (uint32_t i = 0; i < n; i++)
			if (Lower((unsigned char)a[i]) != Lower((unsigned char)b[i]))
				return false;
		return true;
	}

	void Insert(const char *p, uint32_t n) {
		uint64_t h = Hash(p, n);
		for (size_t i = (size_t)h & mask_; ; i = (i + 1) & mask_) {
			Slot &s = slots_[i];
			if (s.length == 0) {
				s.hash = h;
				s.offset = (uint32_t)(p - base_);
				s.length = n;
				return;
			}
			if (s.hash == h && s.length == n && Equal(base_ + s.offset, p, n))
				return;
		}
	}

	const char *base_;
	size_t mask_;
	std::vector<Slot> slots_;
};

std::string Join(const std::string &data, const std::vector<Line> &lines,
	size_t from, size_t to) {
	std::string out;
	size_t total = 0;
	for (size_t i = from; i < to; i++)
		total += lines[i].length + 2;
	out.reserve(total);
	for (size_t i = from; i < to; i++) {
		out.append(data, lines[i].offset, lines[i].length);
		out += "\r\n";
	}
	return out;
}

bool Cancelled(Progress *progress) {
	return progress && progress->cancel;
}

Result SubtractKeys(const std::wstring &basePath, const std::string &blackData,
	Progress *progress) {
	Text base;
	Result r;
	if (!LoadText(basePath, base, r))
		return r;
	std::vector<Line> blackLines, baseLines;
	KeySet black;
	try {
		SplitLines(blackData, blackLines, progress, 0, 20);
		black.Build(blackData, blackLines);
		SplitLines(base.data, baseLines, progress, 20, 50);
	}
	catch (const std::bad_alloc &) {
		return Fail(ErrMemory, basePath);
	}
	if (Cancelled(progress))
		return Fail(ErrCancelled, basePath);
	std::string out;
	out.reserve(base.data.size());
	long long removed = 0, kept = 0;
	size_t step = baseLines.size() / 50 + 1;
	for (size_t i = 0; i < baseLines.size(); i++) {
		const Line &l = baseLines[i];
		if (black.Contains(base.data.data() + l.offset, l.length)) {
			removed++;
			continue;
		}
		out.append(base.data, l.offset, l.length);
		out += "\r\n";
		kept++;
		if (progress && i % step == 0)
			progress->percent = 50 + (int)(45 * i / baseLines.size());
	}
	if (Cancelled(progress))
		return Fail(ErrCancelled, basePath);
	if (!SaveText(basePath, out, base.encoding, r))
		return r;
	r.ok = true;
	r.lines = kept;
	r.removed = removed;
	if (progress)
		progress->percent = 100;
	return r;
}

} // namespace

// ---- public API ------------------------------------------------------------

std::string NormalizeKey(const std::string &line) {
	size_t a = 0, b = line.size();
	while (a < b && IsBlank(line[a]))
		a++;
	while (b > a && IsBlank(line[b - 1]))
		b--;
	std::string out = line.substr(a, b - a);
	for (size_t i = 0; i < out.size(); i++)
		out[i] = (char)Lower((unsigned char)out[i]);
	return out;
}

Result CountLines(const std::wstring &path, Progress *progress) {
	FILE *f = OpenBinary(path, L"rb");
	if (!f)
		return Fail(ErrOpen, path);
	long long total = 0;
#ifdef _WIN32
	_fseeki64(f, 0, SEEK_END);
	long long size = _ftelli64(f);
	_fseeki64(f, 0, SEEK_SET);
#else
	fseeko(f, 0, SEEK_END);
	long long size = (long long)ftello(f);
	fseeko(f, 0, SEEK_SET);
#endif
	unsigned char head[2] = {0, 0};
	size_t headRead = fread(head, 1, 2, f);
	fseek(f, 0, SEEK_SET);
	if (headRead == 2 && head[0] == 0xFF && head[1] == 0xFE) {
		// UTF-16: rare, load and count in memory.
		fclose(f);
		Text text;
		Result r;
		if (!LoadText(path, text, r))
			return r;
		std::vector<Line> lines;
		SplitLines(text.data, lines, progress, 0, 100);
		r.ok = true;
		r.lines = (long long)lines.size();
		return r;
	}
	std::vector<char> buffer(1 << 22);
	long long done = 0;
	bool nonBlank = false;
	size_t got;
	while ((got = fread(&buffer[0], 1, buffer.size(), f)) > 0) {
		const char *p = &buffer[0];
		for (size_t i = 0; i < got; i++) {
			char c = p[i];
			if (c == '\n') {
				if (nonBlank)
					total++;
				nonBlank = false;
			}
			else if (!IsBlank(c))
				nonBlank = true;
		}
		done += (long long)got;
		if (progress) {
			progress->percent = size > 0 ? (int)(done * 100 / size) : 100;
			if (progress->cancel) {
				fclose(f);
				return Fail(ErrCancelled, path);
			}
		}
	}
	bool readError = ferror(f) != 0;
	fclose(f);
	if (readError)
		return Fail(ErrRead, path);
	if (nonBlank)
		total++;
	// A UTF-8 BOM is not blank, but it never stands alone on a line in a
	// real base, so it does not change the count.
	Result r;
	r.ok = true;
	r.lines = total;
	if (progress)
		progress->percent = 100;
	return r;
}

Result CountRemaining(const std::wstring &basePath, const std::wstring &sentPath,
	Progress *progress) {
	Text sent, base;
	Result r;
	FILE *probe = OpenBinary(sentPath, L"rb");
	if (probe) {
		fclose(probe);
		if (!LoadText(sentPath, sent, r))
			return r;
	}
	if (!LoadText(basePath, base, r))
		return r;
	std::vector<Line> sentLines, baseLines;
	KeySet keys;
	try {
		SplitLines(sent.data, sentLines, progress, 0, 30);
		keys.Build(sent.data, sentLines);
		SplitLines(base.data, baseLines, progress, 30, 70);
	}
	catch (const std::bad_alloc &) {
		return Fail(ErrMemory, basePath);
	}
	long long remaining = 0, skipped = 0;
	for (size_t i = 0; i < baseLines.size(); i++) {
		if (keys.Contains(base.data.data() + baseLines[i].offset,
			baseLines[i].length))
			skipped++;
		else
			remaining++;
	}
	r.ok = true;
	r.lines = remaining;
	r.removed = skipped;
	if (progress)
		progress->percent = 100;
	return r;
}

Result SubtractFile(const std::wstring &basePath, const std::wstring &blackPath,
	Progress *progress) {
	Text black;
	Result r;
	if (!LoadText(blackPath, black, r))
		return r;
	return SubtractKeys(basePath, black.data, progress);
}

Result SubtractData(const std::wstring &basePath, const std::string &blackData,
	Progress *progress) {
	std::string data = blackData;
	if (data.size() >= 2 && (uint8_t)data[0] == 0xFF && (uint8_t)data[1] == 0xFE)
		data = Utf16LeToUtf8(blackData.data() + 2, blackData.size() - 2);
	else if (data.size() >= 3 && (uint8_t)data[0] == 0xEF &&
		(uint8_t)data[1] == 0xBB && (uint8_t)data[2] == 0xBF)
		data.erase(0, 3);
	return SubtractKeys(basePath, data, progress);
}

Result Shuffle(const std::wstring &path, Progress *progress) {
	Text text;
	Result r;
	if (!LoadText(path, text, r))
		return r;
	std::vector<Line> lines;
	try {
		SplitLines(text.data, lines, progress, 0, 40);
	}
	catch (const std::bad_alloc &) {
		return Fail(ErrMemory, path);
	}
	std::random_device device;
	std::seed_seq seed{(unsigned)device(), (unsigned)device(),
		(unsigned)time(NULL)};
	std::mt19937_64 rng(seed);
	for (size_t i = lines.size(); i > 1; i--) {
		size_t j = (size_t)(rng() % i);
		Line t = lines[i - 1];
		lines[i - 1] = lines[j];
		lines[j] = t;
	}
	if (progress)
		progress->percent = 60;
	if (Cancelled(progress))
		return Fail(ErrCancelled, path);
	std::string out;
	try {
		out = Join(text.data, lines, 0, lines.size());
	}
	catch (const std::bad_alloc &) {
		return Fail(ErrMemory, path);
	}
	if (!SaveText(path, out, text.encoding, r))
		return r;
	r.ok = true;
	r.lines = (long long)lines.size();
	if (progress)
		progress->percent = 100;
	return r;
}

Result Take(const std::wstring &basePath, long long count,
	const std::wstring &takenPath, Progress *progress) {
	Text text;
	Result r;
	if (!LoadText(basePath, text, r))
		return r;
	std::vector<Line> lines;
	try {
		SplitLines(text.data, lines, progress, 0, 40);
	}
	catch (const std::bad_alloc &) {
		return Fail(ErrMemory, basePath);
	}
	size_t take = count < 0 ? 0 : (size_t)count;
	if (take > lines.size())
		take = lines.size();
	std::string taken, rest;
	try {
		taken = Join(text.data, lines, 0, take);
		rest = Join(text.data, lines, take, lines.size());
	}
	catch (const std::bad_alloc &) {
		return Fail(ErrMemory, basePath);
	}
	if (progress)
		progress->percent = 70;
	// Write the taken part first: if that fails the base stays untouched.
	if (!SaveText(takenPath, taken, text.encoding, r))
		return r;
	if (!SaveText(basePath, rest, text.encoding, r))
		return r;
	r.ok = true;
	r.taken = (long long)take;
	r.lines = (long long)(lines.size() - take);
	if (progress)
		progress->percent = 100;
	return r;
}

} // namespace basetools
