// ---------------------------------------------------------------------------
// TlsHello - parses a TLS ClientHello and computes its JA3 and JA4
// fingerprints. Pure C++ (no VCL, no OpenSSL), also built on the Mac for tests.
//
// JA3: https://github.com/salesforce/ja3 (MD5 of
//   "version,ciphers,extensions,groups,point formats", GREASE removed).
// JA4: https://github.com/FoxIO-LLC/ja4 (t13d1516h2_<ciphers>_<extensions>).
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#ifndef TlsHelloH
#define TlsHelloH

#include <stdint.h>
#include <string>
#include <vector>

namespace tlshello {

struct Hello {
	int legacyVersion;                // ClientHello.legacy_version, 0x0303
	std::vector<uint16_t> ciphers;    // in order, GREASE included
	std::vector<uint16_t> extensions; // extension types in order
	std::vector<uint16_t> groups;     // supported_groups
	std::vector<uint16_t> sigalgs;    // signature_algorithms
	std::vector<uint16_t> versions;   // supported_versions
	std::vector<uint16_t> keyShares;  // groups of the key_share entries
	std::vector<uint8_t> pointFormats;
	std::vector<std::string> alpn;    // ALPN protocol names
	std::string sni;                  // empty without server_name
	Hello() : legacyVersion(0) {
	}
};

// data: a TLS record (0x16 ...) or a bare handshake message (0x01 ...).
// false with a short English reason for anything else or a cut hello.
bool Parse(const std::vector<uint8_t> &data, Hello &out, std::string &error);

bool IsGrease(uint16_t value);
std::string Ja3String(const Hello &h);
std::string Ja3(const Hello &h);       // MD5 hex of Ja3String
std::string Ja4(const Hello &h);       // t13d1516h2_8daaf6152771_e5627efa2ab1
std::string Ja4Raw(const Hello &h);    // the same with the lists unhashed

std::string Md5Hex(const std::string &data);
std::string Sha256Hex(const std::string &data);

} // namespace tlshello

#endif
