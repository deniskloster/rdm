// ---------------------------------------------------------------------------
// TlsProfile - a TLS profile: how RDM says hello to a mail server (versions,
// ciphers, groups, signature algorithms, extensions, SNI, sessions, server and
// client certificates) plus the built-in presets. Pure C++ (no VCL, no
// OpenSSL); TlsCore turns a profile into OpenSSL settings.
//
// Names are OpenSSL names: TLS 1.3 suites (TLS_AES_256_GCM_SHA384), TLS 1.2
// ciphers (ECDHE-RSA-AES256-GCM-SHA384), groups (x25519, X25519MLKEM768) and
// signature schemes (rsa_pss_rsae_sha256).
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#ifndef TlsProfileH
#define TlsProfileH

#include <string>
#include <utility>
#include <vector>

namespace tlsprofile {

enum StartTls { StartTlsIfOffered = 0, StartTlsRequired = 1, StartTlsNever = 2 };
enum SniMode { SniAuto = 0, SniCustom = 1, SniOff = 2 };
enum VerifyMode { VerifyNone = 0, VerifyChainAndName = 1 };
enum ClientCertMode { ClientCertNone = 0, ClientCertSelfSigned = 1, ClientCertFile = 2 };

// One entry of an ordered list; keyShare is used by groups only.
struct Item {
	std::string name;
	bool on;
	bool keyShare;
	Item() : on(true), keyShare(false) {
	}
	Item(const std::string &n, bool o, bool k) : name(n), on(o), keyShare(k) {
	}
};

struct Profile {
	std::string id;      // file name, never changes
	std::string name;    // shown to the user, unique
	std::string preset;  // preset it was made from, empty for none
	std::string engine;  // "openssl" (stage 2 adds "utls")
	int startTls;        // StartTls
	bool fallbackPlain;  // STARTTLS failed -> resend without encryption
	int minVersion;      // 0x0301 (TLS 1.0) .. 0x0304 (TLS 1.3)
	int maxVersion;
	int securityLevel;   // OpenSSL security level 0..5, -1 = OpenSSL default
	std::vector<Item> ciphers13, ciphers12, groups, sigalgs;
	int sni;             // SniMode
	std::string sniValue;
	bool sessionTicket, encryptThenMac, extendedMasterSecret, statusRequest,
		postHandshakeAuth, padding, certCompression;
	int maxFragment;     // 0 = off, 512, 1024, 2048, 4096
	std::vector<std::string> alpn;
	bool resume;         // reuse TLS sessions
	int resumeCacheSize; // sessions kept
	int resumeMinutes;   // how long a session is reused
	bool shuffleCiphers13, shuffleCiphers12, shuffleGroups, shuffleSigalgs;
	int verify;          // VerifyMode
	int clientCert;      // ClientCertMode
	std::string certKeyType; // ecdsa-p256, ecdsa-p384, rsa-2048, rsa-4096
	int certDays;
	std::string certOrg, certCountry, certFile;
	// Keys this version does not know; written back unchanged.
	std::vector<std::pair<std::string, std::string> > unknown;
	Profile();
};

struct PresetInfo {
	std::string id;
	std::string name;     // English; the UI may translate it
	std::string accuracy; // "exact", "close" or "" (not a copy of a server)
	std::string note;     // what differs from the real server, English
};

std::vector<PresetInfo> Presets();
bool FromPreset(const std::string &id, Profile &out);

// INI-style text ("[Profile]" + Key=Value lines).
std::string Save(const Profile &p);
bool Load(const std::string &text, Profile &out, std::string &error);
// Problems that block saving, in English; empty = fine.
std::vector<std::string> Validate(const Profile &p);

// OpenSSL strings; shuffle reorders the enabled items (key share marks stay
// with their groups).
std::string CipherList12(const Profile &p, bool shuffle);  // + ":@SECLEVEL=n"
std::string CipherSuites13(const Profile &p, bool shuffle);
std::string GroupsList(const Profile &p, bool shuffle);    // "*" = key share
std::string SigalgsList(const Profile &p, bool shuffle);
std::string VersionName(int version);                      // "1.2"
int VersionFromName(const std::string &name);              // 0 = unknown

const std::vector<std::string> &KnownCiphers13();
const std::vector<std::string> &KnownGroups();
const std::vector<std::string> &KnownSigalgs();

} // namespace tlsprofile

#endif
