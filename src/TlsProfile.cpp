// ---------------------------------------------------------------------------
// TlsProfile - see TlsProfile.h.
//
// The Postfix presets are the ClientHello of a stock Postfix in the
// distribution (apt install postfix, TLS settings untouched), captured on
// 2026-11-30: Debian 13 (Postfix 3.10.13, OpenSSL 3.5.9), Ubuntu 24.04
// (Postfix 3.8.6, OpenSSL 3.0.13), Debian 12 (Postfix 3.7.11, OpenSSL 3.0.22).
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#include "TlsProfile.h"

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <random>
#include <sstream>

namespace tlsprofile {

namespace {

const char *const kD13Ciphers13[] = {
	"TLS_AES_256_GCM_SHA384",
	"TLS_CHACHA20_POLY1305_SHA256",
	"TLS_AES_128_GCM_SHA256",
	NULL};
const char *const kD13Ciphers12[] = {
	"ADH-AES256-GCM-SHA384",
	"ADH-AES256-SHA256",
	"ADH-CAMELLIA256-SHA256",
	"AECDH-AES256-SHA",
	"ADH-AES256-SHA",
	"ADH-CAMELLIA256-SHA",
	"ECDHE-ECDSA-AES256-GCM-SHA384",
	"ECDHE-RSA-AES256-GCM-SHA384",
	"DHE-RSA-AES256-GCM-SHA384",
	"ECDHE-ECDSA-CHACHA20-POLY1305",
	"ECDHE-RSA-CHACHA20-POLY1305",
	"DHE-RSA-CHACHA20-POLY1305",
	"ECDHE-ECDSA-AES256-CCM",
	"DHE-RSA-AES256-CCM",
	"ECDHE-ECDSA-ARIA256-GCM-SHA384",
	"ECDHE-ARIA256-GCM-SHA384",
	"DHE-RSA-ARIA256-GCM-SHA384",
	"ECDHE-ECDSA-AES256-SHA384",
	"ECDHE-RSA-AES256-SHA384",
	"DHE-RSA-AES256-SHA256",
	"ECDHE-ECDSA-CAMELLIA256-SHA384",
	"ECDHE-RSA-CAMELLIA256-SHA384",
	"DHE-RSA-CAMELLIA256-SHA256",
	"ECDHE-ECDSA-AES256-SHA",
	"ECDHE-RSA-AES256-SHA",
	"DHE-RSA-AES256-SHA",
	"DHE-RSA-CAMELLIA256-SHA",
	"AES256-GCM-SHA384",
	"AES256-CCM",
	"ARIA256-GCM-SHA384",
	"AES256-SHA256",
	"CAMELLIA256-SHA256",
	"AES256-SHA",
	"CAMELLIA256-SHA",
	"ADH-AES128-GCM-SHA256",
	"ADH-AES128-SHA256",
	"ADH-CAMELLIA128-SHA256",
	"AECDH-AES128-SHA",
	"ADH-AES128-SHA",
	"ADH-CAMELLIA128-SHA",
	"ECDHE-ECDSA-AES128-GCM-SHA256",
	"ECDHE-RSA-AES128-GCM-SHA256",
	"DHE-RSA-AES128-GCM-SHA256",
	"ECDHE-ECDSA-AES128-CCM",
	"DHE-RSA-AES128-CCM",
	"ECDHE-ECDSA-ARIA128-GCM-SHA256",
	"ECDHE-ARIA128-GCM-SHA256",
	"DHE-RSA-ARIA128-GCM-SHA256",
	"ECDHE-ECDSA-AES128-SHA256",
	"ECDHE-RSA-AES128-SHA256",
	"DHE-RSA-AES128-SHA256",
	"ECDHE-ECDSA-CAMELLIA128-SHA256",
	"ECDHE-RSA-CAMELLIA128-SHA256",
	"DHE-RSA-CAMELLIA128-SHA256",
	"ECDHE-ECDSA-AES128-SHA",
	"ECDHE-RSA-AES128-SHA",
	"DHE-RSA-AES128-SHA",
	"DHE-RSA-CAMELLIA128-SHA",
	"AES128-GCM-SHA256",
	"AES128-CCM",
	"ARIA128-GCM-SHA256",
	"AES128-SHA256",
	"CAMELLIA128-SHA256",
	"AES128-SHA",
	"CAMELLIA128-SHA",
	"ECDHE-ECDSA-AES256-CCM8",
	"ECDHE-ECDSA-AES128-CCM8",
	"DHE-RSA-AES256-CCM8",
	"DHE-RSA-AES128-CCM8",
	"AES256-CCM8",
	"AES128-CCM8",
	NULL};
const char *const kD13Groups[] = {
	"*x25519",
	"x448",
	"secp256r1",
	"secp384r1",
	"secp521r1",
	"ffdhe2048",
	"ffdhe3072",
	NULL};
const char *const kD13Sigalgs[] = {
	"mldsa65",
	"mldsa87",
	"mldsa44",
	"ecdsa_secp256r1_sha256",
	"ecdsa_secp384r1_sha384",
	"ecdsa_secp521r1_sha512",
	"ed25519",
	"ed448",
	"ecdsa_brainpoolP256r1tls13_sha256",
	"ecdsa_brainpoolP384r1tls13_sha384",
	"ecdsa_brainpoolP512r1tls13_sha512",
	"rsa_pss_pss_sha256",
	"rsa_pss_pss_sha384",
	"rsa_pss_pss_sha512",
	"rsa_pss_rsae_sha256",
	"rsa_pss_rsae_sha384",
	"rsa_pss_rsae_sha512",
	"rsa_pkcs1_sha256",
	"rsa_pkcs1_sha384",
	"rsa_pkcs1_sha512",
	"ecdsa_sha224",
	"ecdsa_sha1",
	"rsa_pkcs1_sha224",
	"rsa_pkcs1_sha1",
	"dsa_sha224",
	"dsa_sha1",
	"dsa_sha256",
	"dsa_sha384",
	"dsa_sha512",
	NULL};
const char *const kU24Ciphers13[] = {
	"TLS_AES_256_GCM_SHA384",
	"TLS_CHACHA20_POLY1305_SHA256",
	"TLS_AES_128_GCM_SHA256",
	NULL};
const char *const kU24Ciphers12[] = {
	"ADH-AES256-GCM-SHA384",
	"ADH-AES256-SHA256",
	"ADH-CAMELLIA256-SHA256",
	"AECDH-AES256-SHA",
	"ADH-AES256-SHA",
	"ADH-CAMELLIA256-SHA",
	"ECDHE-ECDSA-AES256-GCM-SHA384",
	"ECDHE-RSA-AES256-GCM-SHA384",
	"DHE-RSA-AES256-GCM-SHA384",
	"ECDHE-ECDSA-CHACHA20-POLY1305",
	"ECDHE-RSA-CHACHA20-POLY1305",
	"DHE-RSA-CHACHA20-POLY1305",
	"ECDHE-ECDSA-AES256-CCM8",
	"ECDHE-ECDSA-AES256-CCM",
	"DHE-RSA-AES256-CCM8",
	"DHE-RSA-AES256-CCM",
	"ECDHE-ECDSA-ARIA256-GCM-SHA384",
	"ECDHE-ARIA256-GCM-SHA384",
	"DHE-RSA-ARIA256-GCM-SHA384",
	"ECDHE-ECDSA-AES256-SHA384",
	"ECDHE-RSA-AES256-SHA384",
	"DHE-RSA-AES256-SHA256",
	"ECDHE-ECDSA-CAMELLIA256-SHA384",
	"ECDHE-RSA-CAMELLIA256-SHA384",
	"DHE-RSA-CAMELLIA256-SHA256",
	"ECDHE-ECDSA-AES256-SHA",
	"ECDHE-RSA-AES256-SHA",
	"DHE-RSA-AES256-SHA",
	"DHE-RSA-CAMELLIA256-SHA",
	"AES256-GCM-SHA384",
	"AES256-CCM8",
	"AES256-CCM",
	"ARIA256-GCM-SHA384",
	"AES256-SHA256",
	"CAMELLIA256-SHA256",
	"AES256-SHA",
	"CAMELLIA256-SHA",
	"ADH-AES128-GCM-SHA256",
	"ADH-AES128-SHA256",
	"ADH-CAMELLIA128-SHA256",
	"AECDH-AES128-SHA",
	"ADH-AES128-SHA",
	"ADH-CAMELLIA128-SHA",
	"ECDHE-ECDSA-AES128-GCM-SHA256",
	"ECDHE-RSA-AES128-GCM-SHA256",
	"DHE-RSA-AES128-GCM-SHA256",
	"ECDHE-ECDSA-AES128-CCM8",
	"ECDHE-ECDSA-AES128-CCM",
	"DHE-RSA-AES128-CCM8",
	"DHE-RSA-AES128-CCM",
	"ECDHE-ECDSA-ARIA128-GCM-SHA256",
	"ECDHE-ARIA128-GCM-SHA256",
	"DHE-RSA-ARIA128-GCM-SHA256",
	"ECDHE-ECDSA-AES128-SHA256",
	"ECDHE-RSA-AES128-SHA256",
	"DHE-RSA-AES128-SHA256",
	"ECDHE-ECDSA-CAMELLIA128-SHA256",
	"ECDHE-RSA-CAMELLIA128-SHA256",
	"DHE-RSA-CAMELLIA128-SHA256",
	"ECDHE-ECDSA-AES128-SHA",
	"ECDHE-RSA-AES128-SHA",
	"DHE-RSA-AES128-SHA",
	"DHE-RSA-CAMELLIA128-SHA",
	"AES128-GCM-SHA256",
	"AES128-CCM8",
	"AES128-CCM",
	"ARIA128-GCM-SHA256",
	"AES128-SHA256",
	"CAMELLIA128-SHA256",
	"AES128-SHA",
	"CAMELLIA128-SHA",
	NULL};
const char *const kU24Groups[] = {
	"*x25519",
	"x448",
	"secp256r1",
	"secp521r1",
	"secp384r1",
	"ffdhe2048",
	"ffdhe3072",
	NULL};
const char *const kU24Sigalgs[] = {
	"ecdsa_secp256r1_sha256",
	"ecdsa_secp384r1_sha384",
	"ecdsa_secp521r1_sha512",
	"ed25519",
	"ed448",
	"rsa_pss_pss_sha256",
	"rsa_pss_pss_sha384",
	"rsa_pss_pss_sha512",
	"rsa_pss_rsae_sha256",
	"rsa_pss_rsae_sha384",
	"rsa_pss_rsae_sha512",
	"rsa_pkcs1_sha256",
	"rsa_pkcs1_sha384",
	"rsa_pkcs1_sha512",
	"ecdsa_sha224",
	"ecdsa_sha1",
	"rsa_pkcs1_sha224",
	"rsa_pkcs1_sha1",
	"dsa_sha224",
	"dsa_sha1",
	"dsa_sha256",
	"dsa_sha384",
	"dsa_sha512",
	NULL};
const char *const kD12Ciphers13[] = {
	"TLS_AES_256_GCM_SHA384",
	"TLS_CHACHA20_POLY1305_SHA256",
	"TLS_AES_128_GCM_SHA256",
	NULL};
const char *const kD12Ciphers12[] = {
	"ADH-AES256-GCM-SHA384",
	"ADH-AES256-SHA256",
	"ADH-CAMELLIA256-SHA256",
	"AECDH-AES256-SHA",
	"ADH-AES256-SHA",
	"ADH-CAMELLIA256-SHA",
	"ECDHE-ECDSA-AES256-GCM-SHA384",
	"ECDHE-RSA-AES256-GCM-SHA384",
	"DHE-DSS-AES256-GCM-SHA384",
	"DHE-RSA-AES256-GCM-SHA384",
	"ECDHE-ECDSA-CHACHA20-POLY1305",
	"ECDHE-RSA-CHACHA20-POLY1305",
	"DHE-RSA-CHACHA20-POLY1305",
	"ECDHE-ECDSA-AES256-CCM8",
	"ECDHE-ECDSA-AES256-CCM",
	"DHE-RSA-AES256-CCM8",
	"DHE-RSA-AES256-CCM",
	"ECDHE-ECDSA-ARIA256-GCM-SHA384",
	"ECDHE-ARIA256-GCM-SHA384",
	"DHE-DSS-ARIA256-GCM-SHA384",
	"DHE-RSA-ARIA256-GCM-SHA384",
	"ECDHE-ECDSA-AES256-SHA384",
	"ECDHE-RSA-AES256-SHA384",
	"DHE-RSA-AES256-SHA256",
	"DHE-DSS-AES256-SHA256",
	"ECDHE-ECDSA-CAMELLIA256-SHA384",
	"ECDHE-RSA-CAMELLIA256-SHA384",
	"DHE-RSA-CAMELLIA256-SHA256",
	"DHE-DSS-CAMELLIA256-SHA256",
	"ECDHE-ECDSA-AES256-SHA",
	"ECDHE-RSA-AES256-SHA",
	"DHE-RSA-AES256-SHA",
	"DHE-DSS-AES256-SHA",
	"DHE-RSA-CAMELLIA256-SHA",
	"DHE-DSS-CAMELLIA256-SHA",
	"AES256-GCM-SHA384",
	"AES256-CCM8",
	"AES256-CCM",
	"ARIA256-GCM-SHA384",
	"AES256-SHA256",
	"CAMELLIA256-SHA256",
	"AES256-SHA",
	"CAMELLIA256-SHA",
	"ADH-AES128-GCM-SHA256",
	"ADH-AES128-SHA256",
	"ADH-CAMELLIA128-SHA256",
	"AECDH-AES128-SHA",
	"ADH-AES128-SHA",
	"ADH-CAMELLIA128-SHA",
	"ECDHE-ECDSA-AES128-GCM-SHA256",
	"ECDHE-RSA-AES128-GCM-SHA256",
	"DHE-DSS-AES128-GCM-SHA256",
	"DHE-RSA-AES128-GCM-SHA256",
	"ECDHE-ECDSA-AES128-CCM8",
	"ECDHE-ECDSA-AES128-CCM",
	"DHE-RSA-AES128-CCM8",
	"DHE-RSA-AES128-CCM",
	"ECDHE-ECDSA-ARIA128-GCM-SHA256",
	"ECDHE-ARIA128-GCM-SHA256",
	"DHE-DSS-ARIA128-GCM-SHA256",
	"DHE-RSA-ARIA128-GCM-SHA256",
	"ECDHE-ECDSA-AES128-SHA256",
	"ECDHE-RSA-AES128-SHA256",
	"DHE-RSA-AES128-SHA256",
	"DHE-DSS-AES128-SHA256",
	"ECDHE-ECDSA-CAMELLIA128-SHA256",
	"ECDHE-RSA-CAMELLIA128-SHA256",
	"DHE-RSA-CAMELLIA128-SHA256",
	"DHE-DSS-CAMELLIA128-SHA256",
	"ECDHE-ECDSA-AES128-SHA",
	"ECDHE-RSA-AES128-SHA",
	"DHE-RSA-AES128-SHA",
	"DHE-DSS-AES128-SHA",
	"DHE-RSA-CAMELLIA128-SHA",
	"DHE-DSS-CAMELLIA128-SHA",
	"AES128-GCM-SHA256",
	"AES128-CCM8",
	"AES128-CCM",
	"ARIA128-GCM-SHA256",
	"AES128-SHA256",
	"CAMELLIA128-SHA256",
	"AES128-SHA",
	"CAMELLIA128-SHA",
	NULL};
const char *const kD12Groups[] = {
	"*x25519",
	"x448",
	"secp256r1",
	"secp521r1",
	"secp384r1",
	NULL};
const char *const kD12Sigalgs[] = {
	"ecdsa_secp256r1_sha256",
	"ecdsa_secp384r1_sha384",
	"ecdsa_secp521r1_sha512",
	"ed25519",
	"ed448",
	"rsa_pss_pss_sha256",
	"rsa_pss_pss_sha384",
	"rsa_pss_pss_sha512",
	"rsa_pss_rsae_sha256",
	"rsa_pss_rsae_sha384",
	"rsa_pss_rsae_sha512",
	"rsa_pkcs1_sha256",
	"rsa_pkcs1_sha384",
	"rsa_pkcs1_sha512",
	"ecdsa_sha224",
	"ecdsa_sha1",
	"rsa_pkcs1_sha224",
	"rsa_pkcs1_sha1",
	"dsa_sha224",
	"dsa_sha1",
	"dsa_sha256",
	"dsa_sha384",
	"dsa_sha512",
	NULL};
const char *const kKnownGroups[] = {
	"X25519MLKEM768",
	"SecP256r1MLKEM768",
	"SecP384r1MLKEM1024",
	"x25519",
	"secp256r1",
	"x448",
	"secp384r1",
	"secp521r1",
	"ffdhe2048",
	"ffdhe3072",
	"ffdhe4096",
	"ffdhe6144",
	"ffdhe8192",
	"brainpoolP256r1tls13",
	"brainpoolP384r1tls13",
	"brainpoolP512r1tls13",
	NULL};
const char *const kKnownSigalgs[] = {
	"mldsa65",
	"mldsa87",
	"mldsa44",
	"ecdsa_secp256r1_sha256",
	"ecdsa_secp384r1_sha384",
	"ecdsa_secp521r1_sha512",
	"ed25519",
	"ed448",
	"ecdsa_brainpoolP256r1tls13_sha256",
	"ecdsa_brainpoolP384r1tls13_sha384",
	"ecdsa_brainpoolP512r1tls13_sha512",
	"rsa_pss_pss_sha256",
	"rsa_pss_pss_sha384",
	"rsa_pss_pss_sha512",
	"rsa_pss_rsae_sha256",
	"rsa_pss_rsae_sha384",
	"rsa_pss_rsae_sha512",
	"rsa_pkcs1_sha256",
	"rsa_pkcs1_sha384",
	"rsa_pkcs1_sha512",
	"ecdsa_sha224",
	"ecdsa_sha1",
	"rsa_pkcs1_sha224",
	"rsa_pkcs1_sha1",
	"dsa_sha224",
	"dsa_sha1",
	"dsa_sha256",
	"dsa_sha384",
	"dsa_sha512",
	NULL};
const char *const kCiphers13[] = {"TLS_AES_256_GCM_SHA384",
	"TLS_CHACHA20_POLY1305_SHA256", "TLS_AES_128_GCM_SHA256",
	"TLS_AES_128_CCM_SHA256", "TLS_AES_128_CCM_8_SHA256", NULL};

const char *const kStrictCiphers12[] = {"ECDHE-ECDSA-AES256-GCM-SHA384",
	"ECDHE-RSA-AES256-GCM-SHA384", "ECDHE-ECDSA-CHACHA20-POLY1305",
	"ECDHE-RSA-CHACHA20-POLY1305", "ECDHE-ECDSA-AES128-GCM-SHA256",
	"ECDHE-RSA-AES128-GCM-SHA256", NULL};
const char *const kStrictGroups[] = {"*X25519MLKEM768", "*x25519",
	"secp256r1", "secp384r1", NULL};
const char *const kStrictSigalgs[] = {"ecdsa_secp256r1_sha256",
	"ecdsa_secp384r1_sha384", "ecdsa_secp521r1_sha512", "ed25519", "ed448",
	"rsa_pss_pss_sha256", "rsa_pss_pss_sha384", "rsa_pss_pss_sha512",
	"rsa_pss_rsae_sha256", "rsa_pss_rsae_sha384", "rsa_pss_rsae_sha512",
	"rsa_pkcs1_sha256", "rsa_pkcs1_sha384", "rsa_pkcs1_sha512", NULL};
const char *const kCompatibleGroups[] = {"*x25519", "secp256r1", "x448",
	"secp384r1", "secp521r1", "ffdhe2048", "ffdhe3072", "ffdhe4096", NULL};

std::vector<std::string> ToVector(const char *const *list) {
	std::vector<std::string> v;
	for (; *list; list++)
		v.push_back(*list);
	return v;
}

// "*name" marks a key share.
std::vector<Item> Items(const char *const *list) {
	std::vector<Item> v;
	for (; *list; list++) {
		std::string n = *list;
		bool share = !n.empty() && n[0] == '*';
		v.push_back(Item(share ? n.substr(1) : n, true, share));
	}
	return v;
}

void SetPostfix(Profile &p) {
	p.startTls = StartTlsIfOffered;
	p.fallbackPlain = true;
	p.minVersion = 0x0301;
	p.maxVersion = 0x0304;
	p.securityLevel = 0;
	p.sni = SniOff;
	p.sessionTicket = true;
	p.encryptThenMac = true;
	p.extendedMasterSecret = true;
	p.statusRequest = false;
	p.postHandshakeAuth = false;
	p.padding = true;
	p.maxFragment = 0;
	p.alpn.clear();
	p.resume = true;
	p.verify = VerifyNone;
	p.clientCert = ClientCertNone;
}

const char *StartTlsName(int v) {
	switch (v) {
	case StartTlsRequired: return "required";
	case StartTlsNever: return "never";
	}
	return "if-offered";
}

const char *SniName(int v) {
	switch (v) {
	case SniCustom: return "custom";
	case SniOff: return "off";
	}
	return "auto";
}

const char *CertName(int v) {
	switch (v) {
	case ClientCertSelfSigned: return "self-signed";
	case ClientCertFile: return "file";
	}
	return "none";
}

std::string Bool(bool b) {
	return b ? "1" : "0";
}

std::string ItemsText(const std::vector<Item> &v) {
	std::string s;
	for (size_t i = 0; i < v.size(); i++) {
		if (i)
			s += ":";
		s += v[i].on ? "+" : "-";
		if (v[i].keyShare)
			s += "*";
		s += v[i].name;
	}
	return s;
}

bool ParseItems(const std::string &text, std::vector<Item> &out) {
	out.clear();
	std::stringstream ss(text);
	std::string part;
	while (std::getline(ss, part, ':')) {
		if (part.empty())
			continue;
		Item it;
		size_t pos = 0;
		if (part[pos] == '+' || part[pos] == '-') {
			it.on = part[pos] == '+';
			pos++;
		}
		if (pos < part.size() && part[pos] == '*') {
			it.keyShare = true;
			pos++;
		}
		it.name = part.substr(pos);
		if (it.name.empty())
			return false;
		out.push_back(it);
	}
	return true;
}

std::string JoinList(const std::vector<std::string> &v, char sep) {
	std::string s;
	for (size_t i = 0; i < v.size(); i++) {
		if (i)
			s += sep;
		s += v[i];
	}
	return s;
}

std::vector<std::string> SplitList(const std::string &text, char sep) {
	std::vector<std::string> v;
	std::stringstream ss(text);
	std::string part;
	while (std::getline(ss, part, sep))
		if (!part.empty())
			v.push_back(part);
	return v;
}

std::string Trim(const std::string &s) {
	size_t a = s.find_first_not_of(" \t\r\n");
	if (a == std::string::npos)
		return std::string();
	size_t b = s.find_last_not_of(" \t\r\n");
	return s.substr(a, b - a + 1);
}

int ToInt(const std::string &s, int fallback) {
	if (s.empty())
		return fallback;
	char *end = NULL;
	long v = std::strtol(s.c_str(), &end, 10);
	return (end && *end == 0) ? (int)v : fallback;
}

// std::random_device is weak in some runtimes: mix in the clock and an
// address so every run shuffles differently.
std::mt19937 &Rng() {
	// One generator per thread: every send thread shuffles at the same time.
	thread_local std::mt19937 rng = [] {
		std::random_device rd;
		int local = 0;
		std::seed_seq seq{(unsigned)rd(), (unsigned)rd(),
			(unsigned)std::chrono::high_resolution_clock::now().time_since_epoch().count(),
			(unsigned)(reinterpret_cast<uintptr_t>(&local) >> 4)};
		return std::mt19937(seq);
	}();
	return rng;
}

std::string JoinItems(const std::vector<Item> &v, bool shuffle, bool marks) {
	std::vector<const Item*> on;
	for (size_t i = 0; i < v.size(); i++)
		if (v[i].on)
			on.push_back(&v[i]);
	if (shuffle)
		std::shuffle(on.begin(), on.end(), Rng());
	std::string s;
	for (size_t i = 0; i < on.size(); i++) {
		if (i)
			s += ":";
		if (marks && on[i]->keyShare)
			s += "*";
		s += on[i]->name;
	}
	return s;
}

bool Contains(const std::vector<std::string> &v, const std::string &s) {
	return std::find(v.begin(), v.end(), s) != v.end();
}

bool AnyOn(const std::vector<Item> &v) {
	for (size_t i = 0; i < v.size(); i++)
		if (v[i].on)
			return true;
	return false;
}

} // namespace

Profile::Profile()
	: engine("openssl"), startTls(StartTlsIfOffered), fallbackPlain(true),
	minVersion(0x0303), maxVersion(0x0304), securityLevel(-1), sni(SniAuto),
	sessionTicket(true), encryptThenMac(true), extendedMasterSecret(true),
	statusRequest(false), postHandshakeAuth(false), padding(false),
	certCompression(false), maxFragment(0), resume(true),
	resumeCacheSize(1000), resumeMinutes(60), shuffleCiphers13(false),
	shuffleCiphers12(false), shuffleGroups(false), shuffleSigalgs(false),
	verify(VerifyNone), clientCert(ClientCertNone), certKeyType("ecdsa-p256"),
	certDays(365) {
}

std::vector<PresetInfo> Presets() {
	std::vector<PresetInfo> v;
	PresetInfo p;
	p.id = "postfix-3.10-debian13";
	p.accuracy = "exact";
	p.note = "Same JA3 and JA4 as the captured hello of the real server (with the bundled OpenSSL 3.5.9).";
	p.name = "Postfix 3.10 (Debian 13)";
	v.push_back(p);
	p.id = "postfix-3.8-ubuntu2404";
	p.accuracy = "exact";
	p.note = "Same JA3 and JA4 as the captured hello of the real server (with the bundled OpenSSL 3.5.9).";
	p.name = "Postfix 3.8 (Ubuntu 24.04)";
	v.push_back(p);
	p.id = "postfix-3.7-debian12";
	p.accuracy = "exact";
	p.note = "Same JA3 and JA4 as the captured hello of the real server (with the bundled OpenSSL 3.5.9).";
	p.name = "Postfix 3.7 (Debian 12)";
	v.push_back(p);
	p.id = "compatible";
	p.accuracy = "";
	p.note = "";
	p.name = "Compatible";
	v.push_back(p);
	p.id = "strict";
	p.name = "Strict";
	v.push_back(p);
	return v;
}

bool FromPreset(const std::string &id, Profile &out) {
	Profile p;
	if (id == "postfix-3.10-debian13") {
		SetPostfix(p);
		p.name = "Postfix 3.10 (Debian 13)";
		p.ciphers13 = Items(kD13Ciphers13);
		p.ciphers12 = Items(kD13Ciphers12);
		p.groups = Items(kD13Groups);
		p.sigalgs = Items(kD13Sigalgs);
		p.certCompression = true;
	}
	else if (id == "postfix-3.8-ubuntu2404") {
		SetPostfix(p);
		p.name = "Postfix 3.8 (Ubuntu 24.04)";
		p.ciphers13 = Items(kU24Ciphers13);
		p.ciphers12 = Items(kU24Ciphers12);
		p.groups = Items(kU24Groups);
		p.sigalgs = Items(kU24Sigalgs);
		p.certCompression = false;
	}
	else if (id == "postfix-3.7-debian12") {
		SetPostfix(p);
		p.name = "Postfix 3.7 (Debian 12)";
		p.ciphers13 = Items(kD12Ciphers13);
		p.ciphers12 = Items(kD12Ciphers12);
		p.groups = Items(kD12Groups);
		p.sigalgs = Items(kD12Sigalgs);
		p.certCompression = false;
	}
	else if (id == "compatible") {
		p.name = "Compatible";
		p.startTls = StartTlsIfOffered;
		p.fallbackPlain = true;
		p.minVersion = 0x0301;
		p.maxVersion = 0x0304;
		p.securityLevel = 0;
		p.ciphers13 = Items(kD12Ciphers13);
		p.ciphers12 = Items(kD12Ciphers12);
		p.groups = Items(kCompatibleGroups);
		p.sigalgs = Items(kD12Sigalgs);
		p.sni = SniAuto;
		p.verify = VerifyNone;
	}
	else if (id == "strict") {
		p.name = "Strict";
		p.startTls = StartTlsRequired;
		p.fallbackPlain = false;
		p.minVersion = 0x0303;
		p.maxVersion = 0x0304;
		p.securityLevel = 2;
		p.ciphers13 = Items(kD13Ciphers13);
		p.ciphers12 = Items(kStrictCiphers12);
		p.groups = Items(kStrictGroups);
		p.sigalgs = Items(kStrictSigalgs);
		p.sni = SniAuto;
		p.verify = VerifyChainAndName;
	}
	else
		return false;
	p.preset = id;
	out = p;
	return true;
}

std::string Save(const Profile &p) {
	std::ostringstream s;
	s << "[Profile]\r\n";
	s << "Id=" << p.id << "\r\n";
	s << "Name=" << p.name << "\r\n";
	s << "Preset=" << p.preset << "\r\n";
	s << "Engine=" << p.engine << "\r\n";
	s << "StartTls=" << StartTlsName(p.startTls) << "\r\n";
	s << "FallbackPlain=" << Bool(p.fallbackPlain) << "\r\n";
	s << "MinVersion=" << VersionName(p.minVersion) << "\r\n";
	s << "MaxVersion=" << VersionName(p.maxVersion) << "\r\n";
	s << "SecurityLevel=" << p.securityLevel << "\r\n";
	s << "Ciphers13=" << ItemsText(p.ciphers13) << "\r\n";
	s << "Ciphers12=" << ItemsText(p.ciphers12) << "\r\n";
	s << "Groups=" << ItemsText(p.groups) << "\r\n";
	s << "Sigalgs=" << ItemsText(p.sigalgs) << "\r\n";
	s << "Sni=" << SniName(p.sni) << "\r\n";
	s << "SniValue=" << p.sniValue << "\r\n";
	s << "SessionTicket=" << Bool(p.sessionTicket) << "\r\n";
	s << "EncryptThenMac=" << Bool(p.encryptThenMac) << "\r\n";
	s << "ExtendedMasterSecret=" << Bool(p.extendedMasterSecret) << "\r\n";
	s << "StatusRequest=" << Bool(p.statusRequest) << "\r\n";
	s << "PostHandshakeAuth=" << Bool(p.postHandshakeAuth) << "\r\n";
	s << "Padding=" << Bool(p.padding) << "\r\n";
	s << "CertCompression=" << Bool(p.certCompression) << "\r\n";
	s << "MaxFragment=" << p.maxFragment << "\r\n";
	s << "Alpn=" << JoinList(p.alpn, ',') << "\r\n";
	s << "Resume=" << Bool(p.resume) << "\r\n";
	s << "ResumeCacheSize=" << p.resumeCacheSize << "\r\n";
	s << "ResumeMinutes=" << p.resumeMinutes << "\r\n";
	s << "ShuffleCiphers13=" << Bool(p.shuffleCiphers13) << "\r\n";
	s << "ShuffleCiphers12=" << Bool(p.shuffleCiphers12) << "\r\n";
	s << "ShuffleGroups=" << Bool(p.shuffleGroups) << "\r\n";
	s << "ShuffleSigalgs=" << Bool(p.shuffleSigalgs) << "\r\n";
	s << "Verify=" << (p.verify == VerifyChainAndName ? "chain" : "none") << "\r\n";
	s << "ClientCert=" << CertName(p.clientCert) << "\r\n";
	s << "CertKeyType=" << p.certKeyType << "\r\n";
	s << "CertDays=" << p.certDays << "\r\n";
	s << "CertOrg=" << p.certOrg << "\r\n";
	s << "CertCountry=" << p.certCountry << "\r\n";
	s << "CertFile=" << p.certFile << "\r\n";
	for (size_t i = 0; i < p.unknown.size(); i++)
		s << p.unknown[i].first << "=" << p.unknown[i].second << "\r\n";
	return s.str();
}

bool Load(const std::string &text, Profile &out, std::string &error) {
	Profile p;
	bool section = false;
	std::stringstream ss(text);
	std::string line;
	while (std::getline(ss, line)) {
		line = Trim(line);
		if (line.empty() || line[0] == ';' || line[0] == '#')
			continue;
		if (line[0] == '[') {
			section = line == "[Profile]";
			continue;
		}
		if (!section)
			continue;
		size_t eq = line.find('=');
		if (eq == std::string::npos)
			continue;
		std::string k = Trim(line.substr(0, eq)), v = Trim(line.substr(eq + 1));
		bool b = v == "1";
		bool ok = true;
		if (k == "Id") p.id = v;
		else if (k == "Name") p.name = v;
		else if (k == "Preset") p.preset = v;
		else if (k == "Engine") p.engine = v.empty() ? "openssl" : v;
		else if (k == "StartTls")
			p.startTls = v == "required" ? StartTlsRequired :
				v == "never" ? StartTlsNever : StartTlsIfOffered;
		else if (k == "FallbackPlain") p.fallbackPlain = b;
		else if (k == "MinVersion") p.minVersion = VersionFromName(v);
		else if (k == "MaxVersion") p.maxVersion = VersionFromName(v);
		else if (k == "SecurityLevel") p.securityLevel = ToInt(v, -1);
		else if (k == "Ciphers13") ok = ParseItems(v, p.ciphers13);
		else if (k == "Ciphers12") ok = ParseItems(v, p.ciphers12);
		else if (k == "Groups") ok = ParseItems(v, p.groups);
		else if (k == "Sigalgs") ok = ParseItems(v, p.sigalgs);
		else if (k == "Sni")
			p.sni = v == "custom" ? SniCustom : v == "off" ? SniOff : SniAuto;
		else if (k == "SniValue") p.sniValue = v;
		else if (k == "SessionTicket") p.sessionTicket = b;
		else if (k == "EncryptThenMac") p.encryptThenMac = b;
		else if (k == "ExtendedMasterSecret") p.extendedMasterSecret = b;
		else if (k == "StatusRequest") p.statusRequest = b;
		else if (k == "PostHandshakeAuth") p.postHandshakeAuth = b;
		else if (k == "Padding") p.padding = b;
		else if (k == "CertCompression") p.certCompression = b;
		else if (k == "MaxFragment") p.maxFragment = ToInt(v, 0);
		else if (k == "Alpn") p.alpn = SplitList(v, ',');
		else if (k == "Resume") p.resume = b;
		else if (k == "ResumeCacheSize") p.resumeCacheSize = ToInt(v, 1000);
		else if (k == "ResumeMinutes") p.resumeMinutes = ToInt(v, 60);
		else if (k == "ShuffleCiphers13") p.shuffleCiphers13 = b;
		else if (k == "ShuffleCiphers12") p.shuffleCiphers12 = b;
		else if (k == "ShuffleGroups") p.shuffleGroups = b;
		else if (k == "ShuffleSigalgs") p.shuffleSigalgs = b;
		else if (k == "Verify") p.verify = v == "chain" ? VerifyChainAndName : VerifyNone;
		else if (k == "ClientCert")
			p.clientCert = v == "self-signed" ? ClientCertSelfSigned :
				v == "file" ? ClientCertFile : ClientCertNone;
		else if (k == "CertKeyType") p.certKeyType = v;
		else if (k == "CertDays") p.certDays = ToInt(v, 365);
		else if (k == "CertOrg") p.certOrg = v;
		else if (k == "CertCountry") p.certCountry = v;
		else if (k == "CertFile") p.certFile = v;
		else p.unknown.push_back(std::make_pair(k, v));
		if (!ok) {
			error = "bad list in " + k;
			return false;
		}
	}
	if (!section) {
		error = "no [Profile] section";
		return false;
	}
	out = p;
	return true;
}

std::vector<std::string> Validate(const Profile &p) {
	std::vector<std::string> e;
	if (Trim(p.name).empty())
		e.push_back("name is empty");
	if (p.minVersion < 0x0301 || p.minVersion > 0x0304 ||
		p.maxVersion < 0x0301 || p.maxVersion > 0x0304)
		e.push_back("unknown TLS version");
	else if (p.minVersion > p.maxVersion)
		e.push_back("minimum version is above the maximum");
	if (p.maxVersion >= 0x0304 && !AnyOn(p.ciphers13))
		e.push_back("no TLS 1.3 cipher is on");
	if (p.minVersion <= 0x0303 && !AnyOn(p.ciphers12))
		e.push_back("no TLS 1.2 cipher is on");
	if (!AnyOn(p.groups))
		e.push_back("no group is on");
	if (!AnyOn(p.sigalgs))
		e.push_back("no signature algorithm is on");
	for (size_t i = 0; i < p.ciphers13.size(); i++)
		if (!Contains(KnownCiphers13(), p.ciphers13[i].name))
			e.push_back("unknown TLS 1.3 cipher " + p.ciphers13[i].name);
	for (size_t i = 0; i < p.groups.size(); i++) {
		if (!Contains(KnownGroups(), p.groups[i].name))
			e.push_back("unknown group " + p.groups[i].name);
		if (p.groups[i].keyShare && !p.groups[i].on)
			e.push_back("key share for a group that is off: " + p.groups[i].name);
	}
	for (size_t i = 0; i < p.sigalgs.size(); i++)
		if (!Contains(KnownSigalgs(), p.sigalgs[i].name))
			e.push_back("unknown signature algorithm " + p.sigalgs[i].name);
	if (p.sni == SniCustom && Trim(p.sniValue).empty())
		e.push_back("SNI value is empty");
	if (p.securityLevel < -1 || p.securityLevel > 5)
		e.push_back("security level must be 0..5");
	if (p.maxFragment != 0 && p.maxFragment != 512 && p.maxFragment != 1024 &&
		p.maxFragment != 2048 && p.maxFragment != 4096)
		e.push_back("max fragment length must be 512, 1024, 2048 or 4096");
	if (p.resumeCacheSize < 1 || p.resumeCacheSize > 100000)
		e.push_back("session cache size must be 1..100000");
	if (p.resumeMinutes < 1 || p.resumeMinutes > 10080)
		e.push_back("session time must be 1..10080 minutes");
	if (p.clientCert == ClientCertFile && Trim(p.certFile).empty())
		e.push_back("client certificate file is empty");
	if (p.clientCert == ClientCertSelfSigned) {
		if (p.certKeyType != "ecdsa-p256" && p.certKeyType != "ecdsa-p384" &&
			p.certKeyType != "rsa-2048" && p.certKeyType != "rsa-4096")
			e.push_back("unknown key type " + p.certKeyType);
		if (p.certDays < 1 || p.certDays > 3650)
			e.push_back("certificate days must be 1..3650");
	}
	for (size_t i = 0; i < p.alpn.size(); i++)
		if (p.alpn[i].empty() || p.alpn[i].size() > 255)
			e.push_back("bad ALPN protocol name");
	return e;
}

std::string CipherList12(const Profile &p, bool shuffle) {
	std::string s = JoinItems(p.ciphers12, shuffle, false);
	int level = p.securityLevel;
	// "Automatic": OpenSSL 3 allows TLS 1.0/1.1 only at level 0.
	if (level < 0 && p.minVersion > 0 && p.minVersion < 0x0303)
		level = 0;
	if (level >= 0 && !s.empty())
		s += ":@SECLEVEL=" + std::to_string(level);
	return s;
}

std::string CipherSuites13(const Profile &p, bool shuffle) {
	return JoinItems(p.ciphers13, shuffle, false);
}

std::string GroupsList(const Profile &p, bool shuffle) {
	return JoinItems(p.groups, shuffle, true);
}

std::string SigalgsList(const Profile &p, bool shuffle) {
	return JoinItems(p.sigalgs, shuffle, false);
}

std::string VersionName(int v) {
	switch (v) {
	case 0x0301: return "1.0";
	case 0x0302: return "1.1";
	case 0x0303: return "1.2";
	case 0x0304: return "1.3";
	}
	return "";
}

int VersionFromName(const std::string &n) {
	if (n == "1.0") return 0x0301;
	if (n == "1.1") return 0x0302;
	if (n == "1.2") return 0x0303;
	if (n == "1.3") return 0x0304;
	return 0;
}

const std::vector<std::string> &KnownCiphers13() {
	static const std::vector<std::string> v = ToVector(kCiphers13);
	return v;
}

const std::vector<std::string> &KnownGroups() {
	static const std::vector<std::string> v = ToVector(kKnownGroups);
	return v;
}

const std::vector<std::string> &KnownSigalgs() {
	static const std::vector<std::string> v = ToVector(kKnownSigalgs);
	return v;
}

} // namespace tlsprofile
