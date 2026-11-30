// ---------------------------------------------------------------------------
// TLS self-test: ClientHello parsing, JA3/JA4, TLS profiles and (with OpenSSL
// next to the binary or given on the command line) the TLS core.
//
//   tls_selftest [vectors dir] [openssl lib dir] [live server host]
//   tls_selftest load <openssl lib dir> <host> <port> <threads> <count>
//
// Live tests expect scratch servers (capture_smtp.py) on the host:
//   44331 --implicit --tls 1.3    44332 --implicit --mute
//   44333 --implicit --tls 1.2    44334 --implicit --tls 1.3 --stall
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#else
#include <dirent.h>
#include <sys/stat.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#endif
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <thread>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>
#include "TlsHello.h"
#include "TlsProfile.h"
#include "TlsCore.h"
#include <algorithm>
#include <set>

static int failures = 0;

static void Expect(bool ok, const std::string &what) {
	std::printf("%s %s\n", ok ? "PASS" : "FAIL", what.c_str());
	if (!ok)
		failures++;
}

static void ExpectEq(const std::string &got, const std::string &want,
	const std::string &what) {
	Expect(got == want, what);
	if (got != want)
		std::printf("     got  %s\n     want %s\n", got.c_str(), want.c_str());
}

static int CountPem(const std::string &dir) {
	int n = 0;
#ifdef _WIN32
	WIN32_FIND_DATAA fd;
	HANDLE h = FindFirstFileA((dir + "\\*.pem").c_str(), &fd);
	if (h != INVALID_HANDLE_VALUE) {
		do
			n++;
		while (FindNextFileA(h, &fd));
		FindClose(h);
	}
#else
	DIR *d = opendir(dir.c_str());
	if (d) {
		for (struct dirent *e; (e = readdir(d)) != NULL;) {
			std::string name = e->d_name;
			if (name.size() > 4 && name.compare(name.size() - 4, 4, ".pem") == 0)
				n++;
		}
		closedir(d);
	}
#endif
	return n;
}

static void ExpectInt(long long got, long long want, const std::string &what) {
	Expect(got == want, what);
	if (got != want)
		std::printf("     got  %lld\n     want %lld\n", got, want);
}

static bool ReadFile(const std::string &path, std::vector<uint8_t> &out) {
	std::ifstream f(path.c_str(), std::ios::binary);
	if (!f)
		return false;
	out.assign(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
	return true;
}

// Values from tshark 4.4.9 (tls.handshake.ja3, ja3_full, ja4, ja4_r).
struct Vector {
	const char *file, *ja3, *ja3full, *ja4, *ja4r;
};
static const Vector kVectors[] = {
	{"openssl36-sni-alpn.bin",
		"85b0391709d93393ade5d31b0fdc5179",
		"771,4866-4867-4865-49196-49200-159-52393-52392-52394-49195-49199-158-49188-49192-107-49187-49191-103-49162-49172-57-49161-49171-51-157-156-61-60-53-47,65281-0-11-10-35-16-22-23-13-43-45-51,4588-29-23-30-24-25-256-257,0",
		"t13d3012h2_1d37bd780c83_8e6e362c5eac",
		"t13d3012h2_002f,0033,0035,0039,003c,003d,0067,006b,009c,009d,009e,009f,1301,1302,1303,c009,c00a,c013,c014,c023,c024,c027,c028,c02b,c02c,c02f,c030,cca8,cca9,ccaa_000a,000b,000d,0016,0017,0023,002b,002d,0033,ff01_0905,0906,0904,0403,0503,0603,0807,0808,081a,081b,081c,0809,080a,080b,0804,0805,0806,0401,0501,0601,0303,0301,0302,0402,0502,0602"},
	{"postfix-3.10-debian13.bin",
		"4dfde5e7594251aa827cad3818d831ea",
		"771,4866-4867-4865-167-109-197-49177-58-137-49196-49200-159-52393-52392-52394-49325-49311-49245-49249-49235-49188-49192-107-49267-49271-196-49162-49172-57-136-157-49309-49233-61-192-53-132-166-108-191-49176-52-70-49195-49199-158-49324-49310-49244-49248-49234-49187-49191-103-49266-49270-190-49161-49171-51-69-156-49308-49232-60-186-47-65-49327-49326-49315-49314-49313-49312-255,11-10-35-22-23-13-43-45-51-27-21,29-30-23-24-25-256-257,0-1-2",
		"t13i751100_52bf2443d8e6_d91a2f47e14e",
		"t13i751100_002f,0033,0034,0035,0039,003a,003c,003d,0041,0045,0046,0067,006b,006c,006d,0084,0088,0089,009c,009d,009e,009f,00a6,00a7,00ba,00be,00bf,00c0,00c4,00c5,00ff,1301,1302,1303,c009,c00a,c013,c014,c018,c019,c023,c024,c027,c028,c02b,c02c,c02f,c030,c050,c051,c052,c053,c05c,c05d,c060,c061,c072,c073,c076,c077,c09c,c09d,c09e,c09f,c0a0,c0a1,c0a2,c0a3,c0ac,c0ad,c0ae,c0af,cca8,cca9,ccaa_000a,000b,000d,0015,0016,0017,001b,0023,002b,002d,0033_0905,0906,0904,0403,0503,0603,0807,0808,081a,081b,081c,0809,080a,080b,0804,0805,0806,0401,0501,0601,0303,0203,0301,0201,0302,0202,0402,0502,0602"},
	{"postfix-3.7-debian12.bin",
		"4be56435b707090b38437799f974f7ef",
		"771,4866-4867-4865-167-109-197-49177-58-137-49196-49200-163-159-52393-52392-52394-49327-49325-49315-49311-49245-49249-49239-49235-49188-49192-107-106-49267-49271-196-195-49162-49172-57-56-136-135-157-49313-49309-49233-61-192-53-132-166-108-191-49176-52-70-49195-49199-162-158-49326-49324-49314-49310-49244-49248-49238-49234-49187-49191-103-64-49266-49270-190-189-49161-49171-51-50-69-68-156-49312-49308-49232-60-186-47-65-255,11-10-35-22-23-13-43-45-51-21,29-30-23-25-24,0-1-2",
		"t13i871000_c66346c74e42_24695f2957a7",
		"t13i871000_002f,0032,0033,0034,0035,0038,0039,003a,003c,003d,0040,0041,0044,0045,0046,0067,006a,006b,006c,006d,0084,0087,0088,0089,009c,009d,009e,009f,00a2,00a3,00a6,00a7,00ba,00bd,00be,00bf,00c0,00c3,00c4,00c5,00ff,1301,1302,1303,c009,c00a,c013,c014,c018,c019,c023,c024,c027,c028,c02b,c02c,c02f,c030,c050,c051,c052,c053,c056,c057,c05c,c05d,c060,c061,c072,c073,c076,c077,c09c,c09d,c09e,c09f,c0a0,c0a1,c0a2,c0a3,c0ac,c0ad,c0ae,c0af,cca8,cca9,ccaa_000a,000b,000d,0015,0016,0017,0023,002b,002d,0033_0403,0503,0603,0807,0808,0809,080a,080b,0804,0805,0806,0401,0501,0601,0303,0203,0301,0201,0302,0202,0402,0502,0602"},
	{"postfix-3.8-ubuntu2404.bin",
		"bf3b9bd22470429c9db1d18213d0343d",
		"771,4866-4867-4865-167-109-197-49177-58-137-49196-49200-159-52393-52392-52394-49327-49325-49315-49311-49245-49249-49235-49188-49192-107-49267-49271-196-49162-49172-57-136-157-49313-49309-49233-61-192-53-132-166-108-191-49176-52-70-49195-49199-158-49326-49324-49314-49310-49244-49248-49234-49187-49191-103-49266-49270-190-49161-49171-51-69-156-49312-49308-49232-60-186-47-65-255,11-10-35-22-23-13-43-45-51-21,29-30-23-25-24-256-257,0-1-2",
		"t13i751000_52bf2443d8e6_24695f2957a7",
		"t13i751000_002f,0033,0034,0035,0039,003a,003c,003d,0041,0045,0046,0067,006b,006c,006d,0084,0088,0089,009c,009d,009e,009f,00a6,00a7,00ba,00be,00bf,00c0,00c4,00c5,00ff,1301,1302,1303,c009,c00a,c013,c014,c018,c019,c023,c024,c027,c028,c02b,c02c,c02f,c030,c050,c051,c052,c053,c05c,c05d,c060,c061,c072,c073,c076,c077,c09c,c09d,c09e,c09f,c0a0,c0a1,c0a2,c0a3,c0ac,c0ad,c0ae,c0af,cca8,cca9,ccaa_000a,000b,000d,0015,0016,0017,0023,002b,002d,0033_0403,0503,0603,0807,0808,0809,080a,080b,0804,0805,0806,0401,0501,0601,0303,0203,0301,0201,0302,0202,0402,0502,0602"},
};

static void TestHashes() {
	ExpectEq(tlshello::Md5Hex(""), "d41d8cd98f00b204e9800998ecf8427e", "md5 empty");
	ExpectEq(tlshello::Md5Hex(
		"769,47-53-5-10-49161-49162-49171-49172-50-56-19-4,0-10-11,23-24-25,0"),
		"ada70206e40642a3e4461f35503241d5", "md5 of the salesforce/ja3 example");
	ExpectEq(tlshello::Sha256Hex("abc"),
		"ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad",
		"sha256 abc");
	ExpectEq(tlshello::Sha256Hex("002f,0035,009c,009d,1301,1302,1303,c013,c014,"
		"c02b,c02c,c02f,c030,cca8,cca9").substr(0, 12), "8daaf6152771",
		"sha256 of the FoxIO JA4 cipher example");
	std::string longText(1000, 'a');
	ExpectEq(tlshello::Sha256Hex(longText),
		"41edece42d63e8d9bf515a9ba6932e1c20cbc9f5a5d134645adb5db1b9737ea3",
		"sha256 of 1000 bytes");
}

static void TestGrease() {
	Expect(tlshello::IsGrease(0x0a0a) && tlshello::IsGrease(0xfafa),
		"grease values detected");
	Expect(!tlshello::IsGrease(0x1301) && !tlshello::IsGrease(0x0a0b),
		"normal values are not grease");
	tlshello::Hello h;
	h.legacyVersion = 0x0303;
	h.ciphers = {0x2a2a, 0x1301, 0x1302};
	h.extensions = {0x3a3a, 0x0000, 0x000a, 0x002b, 0x0010};
	h.groups = {0x4a4a, 0x001d};
	h.pointFormats = {0};
	h.sigalgs = {0x0403};
	h.versions = {0x5a5a, 0x0304, 0x0303};
	h.alpn = {"h2"};
	h.sni = "example.org";
	ExpectEq(tlshello::Ja3String(h), "771,4865-4866,0-10-43-16,29,0",
		"ja3 string skips grease");
	ExpectEq(tlshello::Ja4Raw(h), "t13d0204h2_1301,1302_000a,002b_0403",
		"ja4_r skips grease, sni and alpn");
}

static void TestVectors(const std::string &dir) {
	for (size_t i = 0; i < sizeof(kVectors) / sizeof(kVectors[0]); i++) {
		const Vector &v = kVectors[i];
		std::vector<uint8_t> data;
		std::string name = v.file;
		if (!ReadFile(dir + "/" + name, data)) {
			Expect(false, "read " + name);
			continue;
		}
		tlshello::Hello h;
		std::string error;
		Expect(tlshello::Parse(data, h, error), "parse " + name + " " + error);
		ExpectEq(tlshello::Ja3String(h), v.ja3full, name + " ja3 string");
		ExpectEq(tlshello::Ja3(h), v.ja3, name + " ja3");
		ExpectEq(tlshello::Ja4(h), v.ja4, name + " ja4");
		ExpectEq(tlshello::Ja4Raw(h), v.ja4r, name + " ja4_r");
		// Every shorter prefix must be rejected without reading past the end.
		bool allRejected = true;
		for (size_t n = 0; n + 1 < data.size(); n += 7) {
			std::vector<uint8_t> cut(data.begin(), data.begin() + n);
			tlshello::Hello tmp;
			std::string e;
			if (tlshello::Parse(cut, tmp, e))
				allRejected = false;
		}
		Expect(allRejected, name + " truncated input rejected");
		// The bare handshake message (without the record header) parses too.
		std::vector<uint8_t> bare(data.begin() + 5, data.end());
		tlshello::Hello h2;
		Expect(tlshello::Parse(bare, h2, error) && tlshello::Ja4(h2) == v.ja4,
			name + " bare handshake message");
	}
}

static std::multiset<std::string> Split(const std::string &s) {
	std::multiset<std::string> out;
	size_t start = 0;
	while (start <= s.size()) {
		size_t end = s.find(':', start);
		if (end == std::string::npos)
			end = s.size();
		if (end > start)
			out.insert(s.substr(start, end - start));
		start = end + 1;
	}
	return out;
}

static void TestProfiles() {
	using namespace tlsprofile;
	std::vector<PresetInfo> presets = Presets();
	Expect(presets.size() == 5, "five presets");
	const char *ids[] = {"postfix-3.10-debian13", "postfix-3.8-ubuntu2404",
		"postfix-3.7-debian12", "compatible", "strict"};
	for (size_t i = 0; i < 5; i++) {
		Profile p;
		bool ok = FromPreset(ids[i], p);
		Expect(ok && p.preset == ids[i] && !p.name.empty(),
			std::string("preset ") + ids[i]);
		Expect(Validate(p).empty(), std::string("preset valid ") + ids[i]);
		Profile back;
		std::string error;
		Expect(Load(Save(p), back, error) && Save(back) == Save(p),
			std::string("save/load round trip ") + ids[i]);
	}
	Profile unknownPreset;
	Expect(!FromPreset("no-such-preset", unknownPreset), "unknown preset rejected");

	Profile d13;
	FromPreset("postfix-3.10-debian13", d13);
	Expect(d13.ciphers13.size() == 3 && d13.ciphers12.size() == 71,
		"debian 13: 3 + 71 ciphers (75 with SCSV)");
	Expect(d13.sni == SniOff && d13.minVersion == 0x0301 &&
		d13.maxVersion == 0x0304 && d13.securityLevel == 0 && d13.certCompression,
		"debian 13: no SNI, TLS 1.0-1.3, level 0, cert compression");
	ExpectEq(GroupsList(d13, false),
		"*x25519:x448:secp256r1:secp384r1:secp521r1:ffdhe2048:ffdhe3072",
		"debian 13 groups with the key share");
	Profile u24;
	FromPreset("postfix-3.8-ubuntu2404", u24);
	Expect(!u24.certCompression && u24.sigalgs.size() == 23,
		"ubuntu 24.04: no cert compression, 23 sigalgs");
	Profile d12;
	FromPreset("postfix-3.7-debian12", d12);
	Expect(d12.ciphers12.size() == 83 && d12.groups.size() == 5,
		"debian 12: 83 TLS 1.2 ciphers, 5 groups");

	// Unknown keys survive a save.
	Profile p;
	FromPreset("strict", p);
	std::string text = Save(p) + "FutureKey=42\r\n";
	Profile q;
	std::string error;
	Expect(Load(text, q, error), "load with an unknown key");
	Expect(Save(q).find("FutureKey=42") != std::string::npos,
		"unknown key kept on save");
	Expect(!Load("garbage without a section", q, error), "garbage rejected");

	// Validation.
	Profile bad = p;
	bad.name = "";
	Expect(!Validate(bad).empty(), "empty name rejected");
	bad = p;
	bad.minVersion = 0x0304;
	bad.maxVersion = 0x0303;
	Expect(!Validate(bad).empty(), "min above max rejected");
	bad = p;
	for (size_t i = 0; i < bad.ciphers13.size(); i++)
		bad.ciphers13[i].on = false;
	Expect(!Validate(bad).empty(), "no TLS 1.3 cipher rejected");
	bad = p;
	bad.sni = SniCustom;
	bad.sniValue = "";
	Expect(!Validate(bad).empty(), "custom SNI without a value rejected");
	bad = p;
	bad.groups.push_back(Item("no-such-group", true, false));
	Expect(!Validate(bad).empty(), "unknown group rejected");
	bad = p;
	bad.clientCert = ClientCertFile;
	bad.certFile = "";
	Expect(!Validate(bad).empty(), "client certificate file without a path rejected");

	// Strings for OpenSSL: only enabled items, in order, '*' marks key shares.
	Profile g = p;
	g.groups.clear();
	g.groups.push_back(Item("X25519MLKEM768", true, true));
	g.groups.push_back(Item("x25519", true, true));
	g.groups.push_back(Item("secp256r1", false, false));
	g.groups.push_back(Item("secp384r1", true, false));
	ExpectEq(GroupsList(g, false), "*X25519MLKEM768:*x25519:secp384r1",
		"groups list");
	Profile c = d13;
	Expect(CipherList12(c, false).find("@SECLEVEL=0") != std::string::npos,
		"security level in the TLS 1.2 cipher list");
	// "Automatic" security level: OpenSSL 3 refuses TLS 1.0/1.1 above level 0.
	Profile old = d13;
	old.securityLevel = -1;
	old.minVersion = 0x0301;
	Expect(CipherList12(old, false).find("@SECLEVEL=0") != std::string::npos,
		"TLS 1.0 with the automatic level gets level 0");
	old.minVersion = 0x0303;
	Expect(CipherList12(old, false).find("@SECLEVEL") == std::string::npos,
		"TLS 1.2 keeps the OpenSSL default level");
	Expect(Split(CipherSuites13(c, false)) ==
		Split("TLS_AES_256_GCM_SHA384:TLS_CHACHA20_POLY1305_SHA256:TLS_AES_128_GCM_SHA256"),
		"TLS 1.3 suites");

	// Shuffle changes the order but never the set.
	std::string plain = CipherList12(c, false);
	bool changed = false, sameSet = true;
	for (int i = 0; i < 100; i++) {
		std::string mixed = CipherList12(c, true);
		if (mixed != plain)
			changed = true;
		if (Split(mixed) != Split(plain))
			sameSet = false;
	}
	Expect(changed && sameSet, "shuffle reorders the TLS 1.2 ciphers only");
	// Shuffling runs in every send thread at once.
	{
		std::vector<std::thread> pool;
		std::atomic<int> bad(0);
		for (int t = 0; t < 8; t++)
			pool.push_back(std::thread([&]() {
				for (int k = 0; k < 300; k++)
					if (Split(CipherList12(c, true)) != Split(plain))
						bad++;
			}));
		for (size_t t = 0; t < pool.size(); t++)
			pool[t].join();
		Expect(bad == 0, "shuffle from 8 threads keeps the set");
	}
	std::string gl = GroupsList(d13, false);
	bool groupsSame = true;
	for (int i = 0; i < 50; i++)
		if (Split(GroupsList(d13, true)) != Split(gl))
			groupsSame = false;
	Expect(groupsSame, "shuffled groups keep their key share marks");
}

// ---- TLS core --------------------------------------------------------------
static bool HelloOf(const tlsprofile::Profile &p, const std::string &host,
	tlshello::Hello &h, const std::string &what) {
	std::vector<uint8_t> bytes;
	std::string error;
	if (!tlscore::PreviewHello(p, host, bytes, error)) {
		Expect(false, what + " preview: " + error);
		return false;
	}
	if (!tlshello::Parse(bytes, h, error)) {
		Expect(false, what + " parse: " + error);
		return false;
	}
	return true;
}

static bool Has(const std::vector<uint16_t> &v, uint16_t x) {
	return std::find(v.begin(), v.end(), x) != v.end();
}

// Postfix presets against the captured hellos of the real servers.
static void TestPresetsAgainstCaptures(const std::string &dir) {
	struct Pair { const char *preset, *file; };
	const Pair pairs[] = {{"postfix-3.10-debian13", "postfix-3.10-debian13.bin"},
		{"postfix-3.8-ubuntu2404", "postfix-3.8-ubuntu2404.bin"},
		{"postfix-3.7-debian12", "postfix-3.7-debian12.bin"}};
	bool same35 = tlscore::Version().find("OpenSSL 3.5.9") == 0;
	std::vector<tlsprofile::PresetInfo> infos = tlsprofile::Presets();
	for (size_t i = 0; i < 3; i++) {
		tlsprofile::Profile p;
		tlsprofile::FromPreset(pairs[i].preset, p);
		tlshello::Hello mine, real;
		std::vector<uint8_t> data;
		std::string error;
		if (!HelloOf(p, "mx.example.org", mine, pairs[i].preset) ||
			!ReadFile(dir + "/" + pairs[i].file, data) ||
			!tlshello::Parse(data, real, error))
			continue;
		bool ja3 = tlshello::Ja3(mine) == tlshello::Ja3(real);
		bool ja4 = tlshello::Ja4(mine) == tlshello::Ja4(real);
		std::printf("INFO %s ja3 %s ja4 %s (mine %s / real %s)\n", pairs[i].preset,
			ja3 ? "same" : "differs", ja4 ? "same" : "differs",
			tlshello::Ja4(mine).c_str(), tlshello::Ja4(real).c_str());
		if (!ja3)
			std::printf("     mine %s\n     real %s\n", tlshello::Ja3String(mine).c_str(),
				tlshello::Ja3String(real).c_str());
		std::string accuracy;
		for (size_t k = 0; k < infos.size(); k++)
			if (infos[k].id == pairs[i].preset)
				accuracy = infos[k].accuracy;
		if (same35 && accuracy == "exact")
			Expect(ja3 && ja4, std::string(pairs[i].preset) + " is exact");
		if (same35 && accuracy == "close")
			Expect(!(ja3 && ja4), std::string(pairs[i].preset) + " is only close");
	}
}

static void TestCore(const std::string &libDir, const std::string &vectors) {
	std::string error;
	bool ok = tlscore::Load(libDir, error);
	Expect(ok, "load OpenSSL from " + libDir + " " + error);
	if (!ok)
		return;
	std::printf("INFO %s\n", tlscore::Version().c_str());
	using namespace tlsprofile;
	std::vector<std::string> available = tlscore::Ciphers12Available();
	Expect(available.size() > 30, "OpenSSL lists TLS 1.2 ciphers");
	bool nullCipher = false;
	for (size_t i = 0; i < available.size(); i++)
		if (available[i].find("NULL") != std::string::npos)
			nullCipher = true;
	Expect(!nullCipher, "no cipher without encryption (eNULL) is offered");
	const char *ids[] = {"postfix-3.10-debian13", "postfix-3.8-ubuntu2404",
		"postfix-3.7-debian12", "compatible", "strict"};
	for (size_t i = 0; i < 5; i++) {
		Profile p;
		FromPreset(ids[i], p);
		tlshello::Hello h;
		if (!HelloOf(p, "mx.example.org", h, ids[i]))
			continue;
		size_t on = 0;
		for (size_t k = 0; k < p.ciphers13.size(); k++)
			on += p.ciphers13[k].on;
		for (size_t k = 0; k < p.ciphers12.size(); k++)
			on += p.ciphers12[k].on;
		size_t sent = h.ciphers.size() - (Has(h.ciphers, 0x00ff) ? 1 : 0);
		Expect(sent == on, std::string(ids[i]) + " sends every enabled cipher");
		Expect(h.groups.size() == p.groups.size(),
			std::string(ids[i]) + " sends every group");
		Expect(h.sigalgs.size() == p.sigalgs.size(),
			std::string(ids[i]) + " sends every signature algorithm");
	}
	TestPresetsAgainstCaptures(vectors);

	Profile base;
	FromPreset("strict", base);
	tlshello::Hello h;
	// SNI modes.
	if (HelloOf(base, "mx.example.org", h, "sni auto"))
		ExpectEq(h.sni, "mx.example.org", "SNI auto sends the host");
	if (HelloOf(base, "192.0.2.7", h, "sni ip"))
		Expect(h.sni.empty(), "SNI auto sends nothing for an IP");
	Profile q = base;
	q.sni = SniCustom;
	q.sniValue = "mail.example.com";
	if (HelloOf(q, "mx.example.org", h, "sni custom"))
		ExpectEq(h.sni, "mail.example.com", "SNI custom value");
	q.sni = SniOff;
	if (HelloOf(q, "mx.example.org", h, "sni off"))
		Expect(h.sni.empty() && !Has(h.extensions, 0), "SNI off");
	// Extension switches.
	struct Toggle { const char *name; uint16_t ext; bool Profile::*flag; bool present; };
	const Toggle toggles[] = {
		{"session ticket off", 35, &Profile::sessionTicket, false},
		{"encrypt-then-mac off", 22, &Profile::encryptThenMac, false},
		{"extended master secret off", 23, &Profile::extendedMasterSecret, false},
		{"status request on", 5, &Profile::statusRequest, true},
		{"post-handshake auth on", 49, &Profile::postHandshakeAuth, true}};
	for (size_t i = 0; i < sizeof(toggles) / sizeof(toggles[0]); i++) {
		Profile t = base;
		t.*(toggles[i].flag) = toggles[i].present;
		tlshello::Hello before, after;
		if (HelloOf(base, "mx.example.org", before, toggles[i].name) &&
			HelloOf(t, "mx.example.org", after, toggles[i].name))
			Expect(Has(after.extensions, toggles[i].ext) == toggles[i].present &&
				Has(before.extensions, toggles[i].ext) != toggles[i].present,
				std::string("extension switch: ") + toggles[i].name);
	}
	q = base;
	q.maxFragment = 1024;
	if (HelloOf(q, "mx.example.org", h, "max fragment"))
		Expect(Has(h.extensions, 1), "max fragment length adds extension 1");
	q = base;
	q.alpn.push_back("smtp");
	if (HelloOf(q, "mx.example.org", h, "alpn"))
		Expect(Has(h.extensions, 16) && h.alpn.size() == 1 && h.alpn[0] == "smtp",
			"ALPN adds extension 16");
	Profile pad;
	FromPreset("postfix-3.7-debian12", pad);
	tlshello::Hello padded, unpadded;
	Profile nopad = pad;
	nopad.padding = false;
	if (HelloOf(pad, "mx.example.org", padded, "padding") &&
		HelloOf(nopad, "mx.example.org", unpadded, "no padding"))
		Expect(Has(padded.extensions, 21) && !Has(unpadded.extensions, 21),
			"padding switch (hello of 256..511 bytes)");
	Profile comp;
	FromPreset("postfix-3.10-debian13", comp);
	if (HelloOf(comp, "mx.example.org", h, "cert compression")) {
		bool has = Has(h.extensions, 27);
		std::printf("INFO certificate compression extension %s\n",
			has ? "sent" : "not sent (OpenSSL without zlib/zstd/brotli)");
		if (tlscore::Version().find("OpenSSL 3.5.9") == 0)
			Expect(has, "certificate compression with the bundled OpenSSL");
	}
	comp.certCompression = false;
	if (HelloOf(comp, "mx.example.org", h, "no cert compression"))
		Expect(!Has(h.extensions, 27), "certificate compression off");
	// Key shares and versions.
	q = base;
	q.groups.clear();
	q.groups.push_back(Item("X25519MLKEM768", true, true));
	q.groups.push_back(Item("x25519", true, true));
	q.groups.push_back(Item("secp256r1", true, false));
	if (HelloOf(q, "mx.example.org", h, "key shares"))
		Expect(h.keyShares.size() == 2 && h.keyShares[0] == 0x11ec &&
			h.keyShares[1] == 0x001d, "key shares follow the marks");
	if (HelloOf(base, "mx.example.org", h, "versions"))
		Expect(h.versions.size() == 2 && h.versions[0] == 0x0304 &&
			h.versions[1] == 0x0303, "TLS 1.2-1.3 in supported_versions");
	q = base;
	q.maxVersion = 0x0303;
	if (HelloOf(q, "mx.example.org", h, "tls 1.2 only"))
		Expect(!Has(h.extensions, 43) && h.legacyVersion == 0x0303,
			"TLS 1.2 only: no supported_versions");
	// Shuffle per connection.
	q = base;
	q.shuffleCiphers12 = true;
	q.shuffleSigalgs = true;
	tlshello::Hello a, b;
	bool differs = false;
	for (int i = 0; i < 5 && !differs; i++)
		if (HelloOf(q, "mx.example.org", a, "shuffle") &&
			HelloOf(q, "mx.example.org", b, "shuffle"))
			differs = a.ciphers != b.ciphers && a.sigalgs != b.sigalgs;
	Expect(differs, "shuffle changes the order per connection");
	// Invalid profiles are refused before OpenSSL sees them.
	q = base;
	q.groups.push_back(Item("no-such-group", true, false));
	std::vector<uint8_t> bytes;
	Expect(!tlscore::PreviewHello(q, "x", bytes, error), "invalid profile refused");
}

// ---- live tests ------------------------------------------------------------
static intptr_t Dial(const std::string &host, int port) {
	addrinfo hints, *res = NULL;
	std::memset(&hints, 0, sizeof(hints));
	hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_STREAM;
	if (getaddrinfo(host.c_str(), std::to_string(port).c_str(), &hints, &res) != 0)
		return -1;
	intptr_t s = (intptr_t)socket(res->ai_family, res->ai_socktype, res->ai_protocol);
	if (connect((int)s, res->ai_addr, (int)res->ai_addrlen) != 0) {
		freeaddrinfo(res);
		return -1;
	}
	freeaddrinfo(res);
	return s;
}

static void CloseSock(intptr_t s) {
#ifdef _WIN32
	closesocket((SOCKET)s);
#else
	close((int)s);
#endif
}

static std::string ReadLine(tlscore::Conn &c) {
	std::string s;
	char ch;
	while (s.size() < 1000) {
		if (c.Read(&ch, 1) != 1)
			break;
		s += ch;
		if (ch == '\n')
			break;
	}
	return s;
}

static double Since(std::chrono::steady_clock::time_point t) {
	return std::chrono::duration<double>(std::chrono::steady_clock::now() - t).count();
}

static void TestLive(const std::string &host, const std::string &certDir) {
	using namespace tlsprofile;
	Profile p;
	FromPreset("postfix-3.10-debian13", p);
	std::string error;
	std::shared_ptr<tlscore::Context> ctx = tlscore::Context::Create(p, certDir, error);
	Expect(ctx != NULL, "live context " + error);
	if (!ctx)
		return;
	for (int round = 0; round < 2; round++) {
		intptr_t s = Dial(host, 44331);
		Expect(s >= 0, "connect 44331");
		if (s < 0)
			return;
		tlscore::Conn c(ctx);
		bool ok = c.Handshake(s, host, "live:44331", "mail.example.org", 5000, error);
		Expect(ok, "handshake TLS 1.3 server " + error);
		if (ok) {
			std::string greeting = ReadLine(c);
			Expect(greeting.find("220") == 0, "greeting over TLS");
			c.Write("QUIT\r\n", 6);
			Expect(ReadLine(c).find("221") == 0, "QUIT over TLS");
			Expect(c.GetInfo().version == "TLSv1.3", "negotiated TLS 1.3");
			tlshello::Hello h;
			Expect(tlshello::Parse(c.GetInfo().clientHello, h, error),
				"the sent ClientHello is kept");
			if (round == 1)
				Expect(c.GetInfo().resumed, "second connection resumes the session");
			std::printf("INFO round %d: %s %s group=%s resumed=%d peer=%s\n", round,
				c.GetInfo().version.c_str(), c.GetInfo().cipher.c_str(),
				c.GetInfo().group.c_str(), (int)c.GetInfo().resumed,
				c.GetInfo().peerSubject.c_str());
		}
		c.Shutdown();
		CloseSock(s);
	}
	// A server that never answers: the handshake gives up on time.
	intptr_t s = Dial(host, 44332);
	if (s >= 0) {
		tlscore::Conn c(ctx);
		std::chrono::steady_clock::time_point t = std::chrono::steady_clock::now();
		bool ok = c.Handshake(s, host, "", "", 1500, error);
		double took = Since(t);
		Expect(!ok && took < 4.0 && error.find("timed out") != std::string::npos,
			"silent server: handshake times out (" + error + ")");
		CloseSock(s);
	}
	// TLS 1.3-only profile against a TLS 1.2-only server fails cleanly.
	Profile only13 = p;
	only13.minVersion = 0x0304;
	std::shared_ptr<tlscore::Context> c13 = tlscore::Context::Create(only13, "", error);
	s = Dial(host, 44333);
	if (s >= 0 && c13) {
		tlscore::Conn c(c13);
		Expect(!c.Handshake(s, host, "", "", 5000, error),
			"TLS 1.3-only profile vs TLS 1.2 server fails (" + error + ")");
		CloseSock(s);
	}
	s = Dial(host, 44333);
	if (s >= 0) {
		tlscore::Conn c(ctx);
		bool ok = c.Handshake(s, host, "", "", 5000, error);
		Expect(ok && c.GetInfo().version == "TLSv1.2",
			"default profile talks TLS 1.2 to a TLS 1.2 server " + error);
		c.Shutdown();
		CloseSock(s);
	}
	// TLS 1.2 sessions are resumed on every following connection.
	{
		std::shared_ptr<tlscore::Context> c12 = tlscore::Context::Create(p, "", error);
		int resumed = 0;
		for (int round = 0; round < 3 && c12; round++) {
			intptr_t r = Dial(host, 44333);
			if (r < 0)
				break;
			tlscore::Conn c(c12);
			if (c.Handshake(r, host, "live:44333", "", 5000, error)) {
				ReadLine(c);
				if (round > 0 && c.GetInfo().resumed)
					resumed++;
			}
			c.Shutdown();
			CloseSock(r);
		}
		Expect(resumed == 2, "TLS 1.2: rounds 2 and 3 resume (" +
			std::to_string(resumed) + "/2)");
	}
	// Half a record, then silence: the read gives up on time.
	s = Dial(host, 44334);
	if (s >= 0) {
		tlscore::Conn c(ctx);
		if (c.Handshake(s, host, "", "", 1500, error)) {
			char buf[64];
			std::chrono::steady_clock::time_point t = std::chrono::steady_clock::now();
			int n = c.Read(buf, sizeof(buf));
			Expect(n < 0 && Since(t) < 4.0, "half a record: read times out (" +
				c.ErrorText() + ")");
		}
		else
			Expect(false, "stall server handshake " + error);
		CloseSock(s);
	}
	// Self-signed client certificate: made once, kept on disk and in memory.
	Profile cert = p;
	cert.clientCert = ClientCertSelfSigned;
	std::shared_ptr<tlscore::Context> cc = tlscore::Context::Create(cert, certDir, error);
	void *x1 = NULL, *k1 = NULL, *x2 = NULL, *k2 = NULL;
	Expect(cc && cc->ClientCert("mail.example.org", &x1, &k1, error) &&
		cc->ClientCert("mail.example.org", &x2, &k2, error) && x1 == x2,
		"self-signed client certificate made and cached " + error);
	std::ifstream pem((certDir + "/mail.example.org.pem").c_str());
	Expect((bool)pem, "certificate file written");
	Expect(cc && !cc->ClientCert("../evil", &x1, &k1, error),
		"bad certificate names refused");
}

static int LoadTest(const std::string &lib, const std::string &host, int port,
	int threads, int count) {
	std::string error;
	if (!tlscore::Load(lib, error)) {
		std::printf("load: %s\n", error.c_str());
		return 2;
	}
	tlsprofile::Profile p;
	tlsprofile::FromPreset("postfix-3.10-debian13", p);
	std::shared_ptr<tlscore::Context> ctx = tlscore::Context::Create(p, "", error);
	if (!ctx) {
		std::printf("context: %s\n", error.c_str());
		return 2;
	}
	std::atomic<int> good(0), bad(0), resumed(0);
	std::vector<std::thread> pool;
	std::chrono::steady_clock::time_point t = std::chrono::steady_clock::now();
	for (int i = 0; i < threads; i++)
		pool.push_back(std::thread([&, i]() {
			for (int k = 0; k < count; k++) {
				intptr_t s = Dial(host, port);
				if (s < 0) {
					bad++;
					continue;
				}
				tlscore::Conn c(ctx);
				std::string e;
				if (c.Handshake(s, host, "load" + std::to_string(i % 5), "", 10000, e) &&
					ReadLine(c).find("220") == 0) {
					good++;
					if (c.GetInfo().resumed)
						resumed++;
					c.Write("QUIT\r\n", 6);
					ReadLine(c);
				}
				else
					bad++;
				c.Shutdown();
				CloseSock(s);
			}
		}));
	for (size_t i = 0; i < pool.size(); i++)
		pool[i].join();
	std::printf("load: %d ok, %d failed, %d resumed, %.1f s\n", good.load(), bad.load(),
		resumed.load(), Since(t));
	return bad.load() == 0 ? 0 : 1;
}

// One self-signed client certificate file per HELO name, but never more than
// 200 in the folder: the oldest go first. Uses its own temporary folder.
static void TestCertCap() {
#ifdef _WIN32
	char tmp[MAX_PATH];
	GetTempPathA(MAX_PATH, tmp);
	std::string dir = std::string(tmp) + "rdm-certcap";
	CreateDirectoryA(dir.c_str(), NULL);
#else
	std::string dir = "/tmp/rdm-certcap-" + std::to_string((long)getpid());
	mkdir(dir.c_str(), 0700);
#endif
	tlsprofile::Profile p;
	tlsprofile::FromPreset("postfix-3.10-debian13", p);
	p.clientCert = tlsprofile::ClientCertSelfSigned;
	p.certKeyType = "ecdsa-p256";
	std::string error;
	std::shared_ptr<tlscore::Context> cc = tlscore::Context::Create(p, dir, error);
	void *x = NULL, *k = NULL;
	for (int i = 0; i < 205 && cc; i++)
		cc->ClientCert("h" + std::to_string(i) + ".example.org", &x, &k, error);
	ExpectInt(CountPem(dir), 200, "client certificate files capped at 200");
	std::ifstream last((dir + "/h204.example.org.pem").c_str());
	Expect((bool)last, "the newest certificate file kept");
	last.close();
	for (int i = 0; i < 205; i++)
		std::remove((dir + "/h" + std::to_string(i) + ".example.org.pem").c_str());
#ifdef _WIN32
	RemoveDirectoryA(dir.c_str());
#else
	rmdir(dir.c_str());
#endif
}

int main(int argc, char **argv) {
#ifdef _WIN32
	WSADATA wsa;
	WSAStartup(MAKEWORD(2, 2), &wsa);
#endif
	if (argc == 7 && std::string(argv[1]) == "load")
		return LoadTest(argv[2], argv[3], std::atoi(argv[4]), std::atoi(argv[5]),
			std::atoi(argv[6]));
	std::string vectors = argc > 1 ? argv[1] : "tests/tls_vectors";
	TestHashes();
	TestGrease();
	TestVectors(vectors);
	TestProfiles();
	if (argc > 2)
		TestCore(argv[2], vectors);
	if (argc > 2 && tlscore::Loaded())
		TestCertCap();
	if (argc > 3 && tlscore::Loaded()) {
		std::string certDir = argc > 4 ? argv[4] : ".";
		TestLive(argv[3], certDir);
	}
	std::printf("%s (%d failed)\n", failures ? "SOME FAILED" : "ALL PASS", failures);
	return failures ? 1 : 0;
}
