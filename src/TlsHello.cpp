// ---------------------------------------------------------------------------
// TlsHello - see TlsHello.h.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#include "TlsHello.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>

namespace tlshello {

namespace {

// Bounds-checked reader over a byte range.
class Reader {
public:
	Reader(const uint8_t *p, size_t n) : p_(p), n_(n), pos_(0), ok_(true) {
	}
	bool Ok() const { return ok_; }
	size_t Left() const { return ok_ ? n_ - pos_ : 0; }
	uint32_t U8() { return Need(1) ? p_[pos_++] : 0; }
	uint32_t U16() {
		if (!Need(2))
			return 0;
		uint32_t v = (p_[pos_] << 8) | p_[pos_ + 1];
		pos_ += 2;
		return v;
	}
	uint32_t U24() {
		if (!Need(3))
			return 0;
		uint32_t v = (p_[pos_] << 16) | (p_[pos_ + 1] << 8) | p_[pos_ + 2];
		pos_ += 3;
		return v;
	}
	// A sub-reader over the next n bytes.
	Reader Sub(size_t n) {
		if (!Need(n))
			return Reader(p_, 0, false);
		Reader r(p_ + pos_, n);
		pos_ += n;
		return r;
	}
	void Skip(size_t n) {
		if (Need(n))
			pos_ += n;
	}
	std::string Str(size_t n) {
		if (!Need(n))
			return std::string();
		std::string s(reinterpret_cast<const char*>(p_ + pos_), n);
		pos_ += n;
		return s;
	}

private:
	Reader(const uint8_t *p, size_t n, bool ok) : p_(p), n_(n), pos_(0), ok_(ok) {
	}
	bool Need(size_t n) {
		if (!ok_ || n_ - pos_ < n) {
			ok_ = false;
			return false;
		}
		return true;
	}
	const uint8_t *p_;
	size_t n_;
	size_t pos_;
	bool ok_;
};

std::string Hex4(uint16_t v) {
	char buf[8];
	std::snprintf(buf, sizeof(buf), "%04x", v);
	return buf;
}

std::string JoinDec(const std::vector<uint16_t> &v) {
	std::string s;
	for (size_t i = 0; i < v.size(); i++) {
		if (IsGrease(v[i]))
			continue;
		if (!s.empty())
			s += "-";
		s += std::to_string(v[i]);
	}
	return s;
}

std::vector<uint16_t> NoGrease(const std::vector<uint16_t> &v) {
	std::vector<uint16_t> out;
	for (size_t i = 0; i < v.size(); i++)
		if (!IsGrease(v[i]))
			out.push_back(v[i]);
	return out;
}

std::string JoinHex(const std::vector<uint16_t> &v) {
	std::string s;
	for (size_t i = 0; i < v.size(); i++) {
		if (i)
			s += ",";
		s += Hex4(v[i]);
	}
	return s;
}

bool ParseExtension(uint16_t type, Reader body, Hello &out) {
	switch (type) {
	case 0: { // server_name
		Reader list = body.Sub(body.U16());
		while (list.Ok() && list.Left() > 0) {
			uint32_t kind = list.U8();
			std::string name = list.Str(list.U16());
			if (kind == 0 && out.sni.empty())
				out.sni = name;
		}
		return list.Ok() && body.Ok();
	}
	case 10: { // supported_groups
		Reader list = body.Sub(body.U16());
		while (list.Ok() && list.Left() >= 2)
			out.groups.push_back(list.U16());
		return list.Ok() && list.Left() == 0 && body.Ok();
	}
	case 11: { // ec_point_formats
		Reader list = body.Sub(body.U8());
		while (list.Ok() && list.Left() > 0)
			out.pointFormats.push_back(list.U8());
		return list.Ok() && body.Ok();
	}
	case 13: { // signature_algorithms
		Reader list = body.Sub(body.U16());
		while (list.Ok() && list.Left() >= 2)
			out.sigalgs.push_back(list.U16());
		return list.Ok() && list.Left() == 0 && body.Ok();
	}
	case 16: { // ALPN
		Reader list = body.Sub(body.U16());
		while (list.Ok() && list.Left() > 0)
			out.alpn.push_back(list.Str(list.U8()));
		return list.Ok() && body.Ok();
	}
	case 43: { // supported_versions
		Reader list = body.Sub(body.U8());
		while (list.Ok() && list.Left() >= 2)
			out.versions.push_back(list.U16());
		return list.Ok() && list.Left() == 0 && body.Ok();
	}
	case 51: { // key_share
		Reader list = body.Sub(body.U16());
		while (list.Ok() && list.Left() > 0) {
			uint16_t group = list.U16();
			list.Skip(list.U16());
			if (list.Ok())
				out.keyShares.push_back(group);
		}
		return list.Ok() && body.Ok();
	}
	default:
		return true;
	}
}

// ---- MD5 (RFC 1321) ------------------------------------------------------
uint32_t Rol(uint32_t x, int c) {
	return (x << c) | (x >> (32 - c));
}

std::string ToHex(const uint8_t *p, size_t n) {
	static const char digits[] = "0123456789abcdef";
	std::string s;
	for (size_t i = 0; i < n; i++) {
		s += digits[p[i] >> 4];
		s += digits[p[i] & 15];
	}
	return s;
}

} // namespace

bool IsGrease(uint16_t v) {
	return (v & 0x0f0f) == 0x0a0a && (v >> 8) == (v & 0xff);
}

bool Parse(const std::vector<uint8_t> &data, Hello &out, std::string &error) {
	out = Hello();
	if (data.empty()) {
		error = "empty";
		return false;
	}
	Reader all(data.data(), data.size());
	Reader msg(NULL, 0);
	if (data[0] == 0x16) {
		all.U8();
		all.U16();
		msg = all.Sub(all.U16());
		if (!all.Ok()) {
			error = "record is cut";
			return false;
		}
	}
	else
		msg = all;
	if (msg.U8() != 1) {
		error = "not a ClientHello";
		return false;
	}
	Reader hello = msg.Sub(msg.U24());
	if (!msg.Ok()) {
		error = "ClientHello is cut";
		return false;
	}
	out.legacyVersion = hello.U16();
	hello.Skip(32);
	hello.Skip(hello.U8());
	Reader ciphers = hello.Sub(hello.U16());
	while (ciphers.Ok() && ciphers.Left() >= 2)
		out.ciphers.push_back(ciphers.U16());
	hello.Skip(hello.U8());
	if (!hello.Ok() || !ciphers.Ok() || ciphers.Left() != 0) {
		error = "ClientHello body is cut";
		return false;
	}
	if (hello.Left() > 0) {
		Reader exts = hello.Sub(hello.U16());
		while (exts.Ok() && exts.Left() > 0) {
			uint16_t type = exts.U16();
			Reader body = exts.Sub(exts.U16());
			if (!exts.Ok())
				break;
			out.extensions.push_back(type);
			if (!ParseExtension(type, body, out)) {
				error = "extension " + std::to_string(type) + " is malformed";
				return false;
			}
		}
		if (!exts.Ok() || !hello.Ok()) {
			error = "extensions are cut";
			return false;
		}
	}
	return true;
}

std::string Ja3String(const Hello &h) {
	std::string s = std::to_string(h.legacyVersion) + ",";
	s += JoinDec(h.ciphers) + ",";
	s += JoinDec(h.extensions) + ",";
	s += JoinDec(h.groups) + ",";
	for (size_t i = 0; i < h.pointFormats.size(); i++) {
		if (i)
			s += "-";
		s += std::to_string(h.pointFormats[i]);
	}
	return s;
}

std::string Ja3(const Hello &h) {
	return Md5Hex(Ja3String(h));
}

namespace {

std::string Ja4Prefix(const Hello &h) {
	int top = 0;
	std::vector<uint16_t> versions = NoGrease(h.versions);
	for (size_t i = 0; i < versions.size(); i++)
		top = std::max(top, (int)versions[i]);
	if (versions.empty())
		top = h.legacyVersion;
	std::string ver = "00";
	switch (top) {
	case 0x0304: ver = "13"; break;
	case 0x0303: ver = "12"; break;
	case 0x0302: ver = "11"; break;
	case 0x0301: ver = "10"; break;
	case 0x0300: ver = "s3"; break;
	case 0x0002: ver = "s2"; break;
	}
	std::string s = "t" + ver;
	bool hasSni = std::find(h.extensions.begin(), h.extensions.end(), 0) !=
		h.extensions.end();
	s += hasSni ? "d" : "i";
	char buf[8];
	std::snprintf(buf, sizeof(buf), "%02d",
		std::min(99, (int)NoGrease(h.ciphers).size()));
	s += buf;
	std::snprintf(buf, sizeof(buf), "%02d",
		std::min(99, (int)NoGrease(h.extensions).size()));
	s += buf;
	std::string alpn = "00";
	if (!h.alpn.empty() && !h.alpn[0].empty()) {
		const std::string &a = h.alpn[0];
		unsigned char first = a[0], last = a[a.size() - 1];
		bool alnum = isalnum(first) && isalnum(last) && first < 128 && last < 128;
		if (alnum)
			alpn = std::string(1, (char)first) + std::string(1, (char)last);
		else {
			std::string hex = ToHex(reinterpret_cast<const uint8_t*>(a.data()),
				a.size());
			alpn = std::string(1, hex[0]) + std::string(1, hex[hex.size() - 1]);
		}
	}
	return s + alpn;
}

std::string Ja4Ciphers(const Hello &h) {
	std::vector<uint16_t> c = NoGrease(h.ciphers);
	std::sort(c.begin(), c.end());
	return JoinHex(c);
}

std::string Ja4Extensions(const Hello &h) {
	std::vector<uint16_t> e;
	for (size_t i = 0; i < h.extensions.size(); i++) {
		uint16_t t = h.extensions[i];
		if (!IsGrease(t) && t != 0 && t != 16)
			e.push_back(t);
	}
	std::sort(e.begin(), e.end());
	std::string s = JoinHex(e);
	std::vector<uint16_t> sig = NoGrease(h.sigalgs);
	if (!sig.empty())
		s += "_" + JoinHex(sig);
	return s;
}

} // namespace

std::string Ja4(const Hello &h) {
	std::string c = Ja4Ciphers(h), e = Ja4Extensions(h);
	std::string hc = c.empty() ? "000000000000" : Sha256Hex(c).substr(0, 12);
	bool noExt = true;
	for (size_t i = 0; i < h.extensions.size(); i++) {
		uint16_t t = h.extensions[i];
		if (!IsGrease(t) && t != 0 && t != 16)
			noExt = false;
	}
	std::string he = noExt ? "000000000000" : Sha256Hex(e).substr(0, 12);
	return Ja4Prefix(h) + "_" + hc + "_" + he;
}

std::string Ja4Raw(const Hello &h) {
	return Ja4Prefix(h) + "_" + Ja4Ciphers(h) + "_" + Ja4Extensions(h);
}

std::string Md5Hex(const std::string &data) {
	static const uint32_t K[64] = {
		0xd76aa478, 0xe8c7b756, 0x242070db, 0xc1bdceee, 0xf57c0faf, 0x4787c62a,
		0xa8304613, 0xfd469501, 0x698098d8, 0x8b44f7af, 0xffff5bb1, 0x895cd7be,
		0x6b901122, 0xfd987193, 0xa679438e, 0x49b40821, 0xf61e2562, 0xc040b340,
		0x265e5a51, 0xe9b6c7aa, 0xd62f105d, 0x02441453, 0xd8a1e681, 0xe7d3fbc8,
		0x21e1cde6, 0xc33707d6, 0xf4d50d87, 0x455a14ed, 0xa9e3e905, 0xfcefa3f8,
		0x676f02d9, 0x8d2a4c8a, 0xfffa3942, 0x8771f681, 0x6d9d6122, 0xfde5380c,
		0xa4beea44, 0x4bdecfa9, 0xf6bb4b60, 0xbebfbc70, 0x289b7ec6, 0xeaa127fa,
		0xd4ef3085, 0x04881d05, 0xd9d4d039, 0xe6db99e5, 0x1fa27cf8, 0xc4ac5665,
		0xf4292244, 0x432aff97, 0xab9423a7, 0xfc93a039, 0x655b59c3, 0x8f0ccc92,
		0xffeff47d, 0x85845dd1, 0x6fa87e4f, 0xfe2ce6e0, 0xa3014314, 0x4e0811a1,
		0xf7537e82, 0xbd3af235, 0x2ad7d2bb, 0xeb86d391};
	static const int R[64] = {7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22, 7,
		12, 17, 22, 5, 9, 14, 20, 5, 9, 14, 20, 5, 9, 14, 20, 5, 9, 14, 20, 4,
		11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23, 6, 10, 15, 21,
		6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21};
	std::vector<uint8_t> m(data.begin(), data.end());
	uint64_t bits = (uint64_t)m.size() * 8;
	m.push_back(0x80);
	while (m.size() % 64 != 56)
		m.push_back(0);
	for (int i = 0; i < 8; i++)
		m.push_back((uint8_t)(bits >> (8 * i)));
	uint32_t h0 = 0x67452301, h1 = 0xefcdab89, h2 = 0x98badcfe, h3 = 0x10325476;
	for (size_t off = 0; off < m.size(); off += 64) {
		uint32_t w[16];
		for (int i = 0; i < 16; i++)
			w[i] = m[off + i * 4] | (m[off + i * 4 + 1] << 8) |
				(m[off + i * 4 + 2] << 16) | ((uint32_t)m[off + i * 4 + 3] << 24);
		uint32_t a = h0, b = h1, c = h2, d = h3;
		for (int i = 0; i < 64; i++) {
			uint32_t f;
			int g;
			if (i < 16) { f = (b & c) | (~b & d); g = i; }
			else if (i < 32) { f = (d & b) | (~d & c); g = (5 * i + 1) % 16; }
			else if (i < 48) { f = b ^ c ^ d; g = (3 * i + 5) % 16; }
			else { f = c ^ (b | ~d); g = (7 * i) % 16; }
			uint32_t tmp = d;
			d = c;
			c = b;
			b = b + Rol(a + f + K[i] + w[g], R[i]);
			a = tmp;
		}
		h0 += a; h1 += b; h2 += c; h3 += d;
	}
	uint8_t out[16];
	uint32_t hs[4] = {h0, h1, h2, h3};
	for (int i = 0; i < 4; i++)
		for (int j = 0; j < 4; j++)
			out[i * 4 + j] = (uint8_t)(hs[i] >> (8 * j));
	return ToHex(out, 16);
}

std::string Sha256Hex(const std::string &data) {
	static const uint32_t K[64] = {
		0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1,
		0x923f82a4, 0xab1c5ed5, 0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3,
		0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174, 0xe49b69c1, 0xefbe4786,
		0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
		0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147,
		0x06ca6351, 0x14292967, 0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13,
		0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85, 0xa2bfe8a1, 0xa81a664b,
		0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
		0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a,
		0x5b9cca4f, 0x682e6ff3, 0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208,
		0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2};
	std::vector<uint8_t> m(data.begin(), data.end());
	uint64_t bits = (uint64_t)m.size() * 8;
	m.push_back(0x80);
	while (m.size() % 64 != 56)
		m.push_back(0);
	for (int i = 7; i >= 0; i--)
		m.push_back((uint8_t)(bits >> (8 * i)));
	uint32_t hs[8] = {0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a,
		0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19};
	for (size_t off = 0; off < m.size(); off += 64) {
		uint32_t w[64];
		for (int i = 0; i < 16; i++)
			w[i] = ((uint32_t)m[off + i * 4] << 24) | (m[off + i * 4 + 1] << 16) |
				(m[off + i * 4 + 2] << 8) | m[off + i * 4 + 3];
		for (int i = 16; i < 64; i++) {
			uint32_t s0 = Rol(w[i - 15], 25) ^ Rol(w[i - 15], 14) ^ (w[i - 15] >> 3);
			uint32_t s1 = Rol(w[i - 2], 15) ^ Rol(w[i - 2], 13) ^ (w[i - 2] >> 10);
			w[i] = w[i - 16] + s0 + w[i - 7] + s1;
		}
		uint32_t a = hs[0], b = hs[1], c = hs[2], d = hs[3], e = hs[4],
			f = hs[5], g = hs[6], h = hs[7];
		for (int i = 0; i < 64; i++) {
			uint32_t S1 = Rol(e, 26) ^ Rol(e, 21) ^ Rol(e, 7);
			uint32_t ch = (e & f) ^ (~e & g);
			uint32_t t1 = h + S1 + ch + K[i] + w[i];
			uint32_t S0 = Rol(a, 30) ^ Rol(a, 19) ^ Rol(a, 10);
			uint32_t mj = (a & b) ^ (a & c) ^ (b & c);
			uint32_t t2 = S0 + mj;
			h = g; g = f; f = e; e = d + t1; d = c; c = b; b = a; a = t1 + t2;
		}
		hs[0] += a; hs[1] += b; hs[2] += c; hs[3] += d;
		hs[4] += e; hs[5] += f; hs[6] += g; hs[7] += h;
	}
	uint8_t out[32];
	for (int i = 0; i < 8; i++)
		for (int j = 0; j < 4; j++)
			out[i * 4 + j] = (uint8_t)(hs[i] >> (24 - 8 * j));
	return ToHex(out, 32);
}

} // namespace tlshello
