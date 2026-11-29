// ---------------------------------------------------------------------------
// Dkim - DKIM signing (RFC 6376), key generation and DNS records for DKIM and
// DMARC (RFC 7489).
//
// Signature: a=rsa-sha256, c=relaxed/relaxed, no l= tag. Crypto comes from
// Windows CNG (bcrypt.dll) and crypt32.dll, so no OpenSSL is needed.
// The message passed to Sign() must be the exact bytes that go into SMTP DATA
// (before dot-stuffing), with CRLF line endings: use NormalizeCrlf() first and
// DotStuff() when sending.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#ifndef DkimH
#define DkimH

#include <string>
#include <vector>

namespace dkim {

// Converts bare LF and bare CR to CRLF.
std::string NormalizeCrlf(const std::string &message);

// SMTP transparency (RFC 5321 4.5.2): doubles a dot at the start of a line.
std::string DotStuff(const std::string &message);

// Canonicalisation, exposed for tests.
std::string RelaxedBody(const std::string &body);
std::string RelaxedHeader(const std::string &field); // "Name: value" -> "name:value\r\n"

std::string Base64Encode(const std::string &data);
bool Base64Decode(const std::string &text, std::string &data);

// RSA private key. Accepts PEM "RSA PRIVATE KEY" (PKCS#1) and "PRIVATE KEY"
// (PKCS#8). One key may be used from several threads.
class Key {
public:
	Key();
	~Key();
	bool LoadPem(const std::string &pem, std::string &error);
	bool Generate(int bits, std::string &error);
	bool IsLoaded() const;
	int Bits() const;
	std::string PrivatePem() const;     // PKCS#1 PEM
	std::string PublicKeyBase64() const; // SubjectPublicKeyInfo, for p=
	bool SignSha256(const std::string &data, std::string &signature,
		std::string &error) const;
	bool VerifySha256(const std::string &data, const std::string &signature)
		const;

private:
	Key(const Key &);
	Key &operator = (const Key &);
	void Reset();
	void *key_;  // BCRYPT_KEY_HANDLE
	void *lock_; // CRITICAL_SECTION
	int bits_;
};

struct SignOptions {
	std::string domain;   // d=
	std::string selector; // s=
	long long timestamp;  // t=, 0 = now
	SignOptions() : timestamp(0) {}
};

// Builds the "DKIM-Signature: ...\r\n" header for message (headers, empty
// line, body; CRLF line endings). Prepend it to the message unchanged.
bool Sign(const Key &key, const SignOptions &options, const std::string &message,
	std::string &signatureHeader, std::string &error);

// Checks a signed message (first DKIM-Signature header) against the key.
// Used for the self-test in the UI.
bool Verify(const Key &key, const std::string &signedMessage, std::string &error);

// "v=DKIM1; k=rsa; p=<key>"
std::string DkimTxtValue(const std::string &publicKeyBase64);

// A TXT value split into quoted strings of at most 255 characters, for zone
// files: "v=DKIM1; k=rsa; p=MIIB..." "...rest"
std::string QuoteTxt(const std::string &value);

struct DmarcOptions {
	std::string policy;          // none | quarantine | reject
	std::string subdomainPolicy; // empty = same as policy
	int percent;                 // 1..100
	std::string rua;             // aggregate reports, comma separated e-mails
	std::string ruf;             // forensic reports, comma separated e-mails
	bool strictDkim;             // adkim=s
	bool strictSpf;              // aspf=s
	DmarcOptions() : policy("none"), percent(100), strictDkim(false),
		strictSpf(false) {}
};

// "v=DMARC1; p=none; rua=mailto:...; adkim=r; aspf=r"
std::string DmarcTxtValue(const DmarcOptions &options);

// Looks up TXT records (each record's strings joined). false + error when the
// name does not exist or DNS fails.
bool LookupTxt(const std::string &name, std::vector<std::string> &records,
	std::string &error);

// Domain of the address in the message's From header, lower case
// ("Name <User@Example.com>" -> "example.com"); empty when there is none.
std::string FromDomain(const std::string &message);

// Extracts the p= value from a DKIM TXT record (whitespace removed).
std::string TxtTag(const std::string &record, const std::string &tag);

// ---- Helpers for managing keys of many domains --------------------------

// Domain names found in pasted text: the part after '@' of e-mail addresses
// and bare names such as "example.com" (also inside URLs and lines like
// "login:password:email"). Lower case, valid names only, in the order of
// first appearance, without duplicates.
std::vector<std::string> ExtractDomains(const std::string &text);

// Host name with at least two labels: letters, digits and '-' (not at the
// ends of a label), labels up to 63 chars, a letter-only top-level label of
// two or more letters or an "xn--" one.
bool IsValidDomain(const std::string &domain);

// Text of an RTF document (RDM saves some lists through a rich edit, as
// RTF): \par becomes "\n", \'xx a byte, control words and the font,
// colour and \* groups are dropped. Text that is not RTF comes back as is.
std::string RtfPlainText(const std::string &text);

// DKIM selector: 1..63 chars of letters, digits, '-', '_' and '.'.
bool IsValidSelector(const std::string &selector);

enum RecordState {
	RecordUnknown = -1, // not checked
	RecordMissing = 0,  // no such record
	RecordOk = 1,       // present (DKIM: p= is our public key)
	RecordMismatch = 2  // DKIM only: a record with another or an empty p=
};

// TXT records of <selector>._domainkey.<domain> against our public key
// (PublicKeyBase64()).
RecordState DkimRecordState(const std::vector<std::string> &records,
	const std::string &publicKeyBase64);
// "v=DMARC1" among the TXT records of _dmarc.<domain>.
RecordState DmarcRecordState(const std::vector<std::string> &records);
// "v=spf1" among the TXT records of the domain.
RecordState SpfRecordState(const std::vector<std::string> &records);

} // namespace dkim

#endif
