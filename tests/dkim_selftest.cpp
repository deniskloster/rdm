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
#include <vector>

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

// Pure helpers behind the DKIM keys tab: domains from pasted text, selector
// check and the DNS record states.
static int Expect(bool ok, const char *name) {
	printf("%-28s %s\n", name, ok ? "PASS" : "FAIL");
	return ok ? 0 : 1;
}

static std::string Join(const std::vector<std::string> &items) {
	std::string out;
	for (size_t i = 0; i < items.size(); i++)
		out += (i ? "," : "") + items[i];
	return out;
}

static int RunHelpers() {
	int failures = 0;
	std::string got = Join(dkim::ExtractDomains(
		"Example.COM\r\nuser@Shop.ru; <news@mail.example.net>\n"
		"login@acc.org:secret:Sender@Acc.org\nhttps://www.site.io/path?q=1\n"
		"example.com, bad_domain.com, -x.com, a.b, 1.2.3.4, localhost, "
		"pass.word123, xn--80ak6aa92e.xn--p1ai."));
	failures += Expect(got == "example.com,shop.ru,mail.example.net,acc.org,"
		"www.site.io,xn--80ak6aa92e.xn--p1ai", "extract domains");
	if (got != "example.com,shop.ru,mail.example.net,acc.org,www.site.io,"
		"xn--80ak6aa92e.xn--p1ai")
		printf("  got: %s\n", got.c_str());
	failures += Expect(dkim::ExtractDomains("").empty() &&
		dkim::ExtractDomains("no domains here").empty(), "extract nothing");
	failures += Expect(dkim::IsValidDomain("a-b.example.co.uk") &&
		!dkim::IsValidDomain("example") && !dkim::IsValidDomain("-a.com") &&
		!dkim::IsValidDomain("a-.com") && !dkim::IsValidDomain("a..com") &&
		!dkim::IsValidDomain("a.c") && !dkim::IsValidDomain("a.123") &&
		!dkim::IsValidDomain(std::string(64, 'a') + ".com"), "valid domain");
	failures += Expect(dkim::IsValidSelector("rdm202611") &&
		dkim::IsValidSelector("s1.mail_2-b") && !dkim::IsValidSelector("") &&
		!dkim::IsValidSelector("bad selector") &&
		!dkim::IsValidSelector(std::string(64, 's')), "valid selector");

	const std::string key = "MIIBIjANBgkq";
	std::vector<std::string> none, same, spaced, other, revoked, dmarc, spf;
	same.push_back("v=DKIM1; k=rsa; p=MIIBIjANBgkq");
	spaced.push_back("v=DKIM1; k=rsa; p=MIIB IjAN Bgkq");
	other.push_back("v=DKIM1; k=rsa; p=AAAA");
	revoked.push_back("v=DKIM1; p=");
	dmarc.push_back("google-site-verification=x");
	dmarc.push_back("v=DMARC1; p=none");
	spf.push_back("v=spf1 include:_spf.example.com ~all");
	failures += Expect(dkim::DkimRecordState(none, key) == dkim::RecordMissing &&
		dkim::DkimRecordState(same, key) == dkim::RecordOk &&
		dkim::DkimRecordState(spaced, key) == dkim::RecordOk &&
		dkim::DkimRecordState(other, key) == dkim::RecordMismatch &&
		dkim::DkimRecordState(revoked, key) == dkim::RecordMismatch,
		"dkim record state");
	failures += Expect(dkim::DmarcRecordState(dmarc) == dkim::RecordOk &&
		dkim::DmarcRecordState(spf) == dkim::RecordMissing &&
		dkim::SpfRecordState(spf) == dkim::RecordOk &&
		dkim::SpfRecordState(dmarc) == dkim::RecordMissing, "dmarc and spf state");
	// RDM saves some lists (SMTP accounts) through a rich edit, as RTF.
	std::string rtf =
		"{\\rtf1\\ansi\\ansicpg1251\\deff0\\nouicompat{\\fonttbl{\\f0\\fnil\\fcharset204 "
		"Segoe UI;}}\r\n{\\colortbl ;\\red0\\green0\\blue0;}\r\n{\\*\\generator Riched20 "
		"10.0.26100}\\viewkind4\\uc1 \r\n\\pard\\cf1\\f0\\fs18\\lang1049 a@shop.example.net:"
		"pass1\\par\r\nb@news.example.org:p2:sender@news.example.org\\par\r\n"
		"caf\\'e9 \\{x\\}\\\\y\\par\r\n}\r\n";
	failures += Expect(dkim::RtfPlainText(rtf) == "a@shop.example.net:pass1\n"
		"b@news.example.org:p2:sender@news.example.org\ncaf\xe9 {x}\\y\n",
		"rtf to plain text");
	if (dkim::RtfPlainText(rtf) != "a@shop.example.net:pass1\nb@news.example.org:"
		"p2:sender@news.example.org\ncaf\xe9 {x}\\y\n")
		printf("  got: [%s]\n", dkim::RtfPlainText(rtf).c_str());
	failures += Expect(dkim::RtfPlainText("a@b.com:x\r\nplain {text}\r\n") ==
		"a@b.com:x\r\nplain {text}\r\n", "plain text unchanged");
	return failures;
}

int main(int argc, char **argv) {
	if (argc < 2) {
		printf("usage: dkim_selftest <out-dir> [key.pem ...]\n");
		return 2;
	}
	std::string dir = argv[1];
	int failures = 0;
	failures += RunHelpers();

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
