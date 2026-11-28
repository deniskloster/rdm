// DKIM self-test for the Windows (CNG) implementation in src/Dkim.cpp.
//
// Signs sample messages with a freshly generated key and with every PEM key
// given on the command line, checks each signature with dkim::Verify and
// writes the signed .eml files plus the DNS TXT values, so that an
// independent verifier (tests/verify_dkim.py, dkimpy) can check them too.
//
//   dkim_selftest.exe <out-dir> [key.pem ...]
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
#include "Dkim.h"

#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>

static const char *kMessages[] = {
	"From: \"Test\" <a@example.com>\nTo: b@example.org\nSubject:  Hello   world \n"
	"Date: Sat, 29 Nov 2026 03:00:00 +0300\nMessage-ID: <1@example.com>\n"
	"MIME-Version: 1.0\nContent-Type: text/plain; charset=utf-8\n\n"
	"Hello  there \n.dot line\n..two dots\n\n\n",

	"From: a@example.com\nSubject: =?utf-8?B?0J/RgNC40LLQtdGC?=\n"
	"X-Long: aaaa\n bbbb\n\tcccc\nTo: x@y.z\nTo: second@y.z\n"
	"Content-Type: multipart/alternative; boundary=\"b1\"\n\n--b1\n"
	"Content-Type: text/html; charset=windows-1251\n\n"
	"<p>\xcf\xf0\xe8\xe2\xe5\xf2</p>\n--b1--",

	"From: a@example.com\nSubject: empty body\n\n",

	"From: a@example.com\nSubject: no body",
};

static bool Write(const std::string &path, const std::string &data) {
	std::ofstream f(path.c_str(), std::ios::binary);
	f << data;
	return f.good();
}

static bool Read(const std::string &path, std::string &data) {
	std::ifstream f(path.c_str(), std::ios::binary);
	if (!f)
		return false;
	std::stringstream s;
	s << f.rdbuf();
	data = s.str();
	return true;
}

static int RunKey(const dkim::Key &key, const std::string &name,
	const std::string &dir) {
	int failures = 0;
	std::string txt = dkim::DkimTxtValue(key.PublicKeyBase64());
	Write(dir + "/" + name + ".txt", txt);
	for (size_t i = 0; i < sizeof(kMessages) / sizeof(kMessages[0]); i++) {
		std::string message = dkim::NormalizeCrlf(kMessages[i]);
		dkim::SignOptions options;
		options.domain = "example.com";
		options.selector = name;
		std::string header, error;
		bool ok = dkim::Sign(key, options, message, header, error) &&
			dkim::Verify(key, header + message, error);
		// What goes on the wire must decode back to the signed message.
		std::string stuffed = dkim::DotStuff(header + message);
		ok = ok && stuffed.find("\r\n.\r\n") == std::string::npos;
		char file[64];
		sprintf(file, "%s_%u.eml", name.c_str(), (unsigned)i);
		Write(dir + "/" + file, header + message);
		printf("%-28s %s %s\n", file, ok ? "PASS" : "FAIL", error.c_str());
		if (!ok)
			failures++;
	}
	return failures;
}

int main(int argc, char **argv) {
	if (argc < 2) {
		printf("usage: dkim_selftest <out-dir> [key.pem ...]\n");
		return 2;
	}
	std::string dir = argv[1];
	int failures = 0;

	dkim::Key generated;
	std::string error;
	if (!generated.Generate(2048, error)) {
		printf("generate: FAIL %s\n", error.c_str());
		return 1;
	}
	Write(dir + "/gen.pem", generated.PrivatePem());
	dkim::Key reloaded;
	if (!reloaded.LoadPem(generated.PrivatePem(), error) ||
		reloaded.PublicKeyBase64() != generated.PublicKeyBase64()) {
		printf("reload generated key: FAIL %s\n", error.c_str());
		failures++;
	}
	printf("generated key: %d bits\n", reloaded.Bits());
	failures += RunKey(reloaded, "gen", dir);

	for (int i = 2; i < argc; i++) {
		std::string pem;
		dkim::Key key;
		std::string name = "key" + std::to_string(i - 1);
		if (!Read(argv[i], pem) || !key.LoadPem(pem, error)) {
			printf("%s: load FAIL %s\n", argv[i], error.c_str());
			failures++;
			continue;
		}
		printf("%s: %d bits\n", argv[i], key.Bits());
		failures += RunKey(key, name, dir);
	}

	// DNS: a live 2048-bit DKIM key (more than 255 characters, so the TXT
	// record comes in several strings) and a DMARC record.
	std::vector<std::string> records;
	if (dkim::LookupTxt("google._domainkey.github.com", records, error)) {
		std::string p = dkim::TxtTag(records[0], "p");
		std::string der;
		bool ok = p.size() > 300 && dkim::Base64Decode(p, der) && der.size() > 250;
		printf("dns dkim: %s (p has %u chars)\n", ok ? "PASS" : "FAIL",
			(unsigned)p.size());
		if (!ok)
			failures++;
	}
	else
		printf("dns dkim: no answer (%s), skipped\n", error.c_str());
	if (dkim::LookupTxt("_dmarc.gmail.com", records, error))
		printf("dns dmarc: %s\n", records[0].c_str());
	else
		printf("dns dmarc: no answer (%s), skipped\n", error.c_str());

	printf(failures ? "FAILED: %d\n" : "ALL PASS\n", failures);
	return failures ? 1 : 0;
}
