// ---------------------------------------------------------------------------
// DkimStore - DKIM keys of all domains, the sender domains of the campaigns
// and the saved DNS check results.
//
// Keys are shared by all campaigns: PrivateKey\<domain>.txt next to the exe
// holds the private key (PEM) and a line "selector=<name>". A message is
// signed with the key of its From domain or of the closest parent domain.
// DNS results live in PrivateKey\dns.ini, one section per domain.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#ifndef DkimStoreH
#define DkimStoreH

#include <System.hpp>
#include <vector>
#include "Dkim.h"

namespace dkimstore {

// <exe dir>\PrivateKey
String Folder();
// File of the domain's key.
String KeyPath(const String &domain);
// Where "DNS records" saves its text: <exe dir>\DnsRecords.txt (outside
// Folder(), whose *.txt files are keys).
String RecordsPath();

// One key file: PEM lines plus "selector=<name>". false when it holds no key.
bool ReadKeyFile(const String &path, String &pem, String &selector);
// Checks and writes the key file (the PEM is rewritten as PKCS#1). Clears the
// saved DNS result of the domain. error is technical English text.
bool SaveKey(const String &domain, const String &pem, const String &selector,
	String &error);
// New RSA key of `bits` bits, saved with SaveKey.
bool CreateKey(const String &domain, const String &selector, int bits,
	String &error);
// Removes the key file and the saved DNS result.
bool DeleteKey(const String &domain);

struct KeyInfo {
	String domain;
	String selector;
	String publicKey; // base64 SubjectPublicKeyInfo (p=)
	String error;     // why the key could not be read
	int bits;         // 0 when the key could not be read
};
// Every key file whose name is a domain, sorted by domain.
std::vector<KeyInfo> LoadKeys();
// The domain whose key signs mail from `domain`: itself or the closest parent
// domain with a key file; empty when there is none.
String KeyDomainFor(const String &domain, const std::vector<KeyInfo> &keys);

// Names of the campaign folders under Categories\, sorted.
std::vector<String> Campaigns();
// Domains a campaign sends from: account e-mails (Options\LoginPass.txt) in
// SMTP-account mode, otherwise the sender addresses (AddressSender.txt).
// Public mail services (gmail.com, mail.ru, ...) are left out: a DKIM key of
// our own is impossible for them.
std::vector<String> CampaignDomains(const String &campaign);

struct DnsStatus {
	int dkim, dmarc, spf; // dkim::RecordState
	TDateTime checked;    // 0 = never
	DnsStatus() : dkim(dkim::RecordUnknown), dmarc(dkim::RecordUnknown),
		spf(dkim::RecordUnknown), checked(0.0) {
	}
};
// Saved result; unknown when it was made for another selector.
DnsStatus LoadDns(const String &domain, const String &selector);
void SaveDns(const String &domain, const String &selector, const DnsStatus &s);
// Looks up the DKIM record (selector._domainkey.domain, compared with
// publicKey), DMARC and SPF. Blocks for up to several seconds: call it off the
// UI thread. Without a selector or key the DKIM state stays unknown.
DnsStatus CheckDns(const String &domain, const String &selector,
	const String &publicKey);

// One line of the DKIM keys table.
struct Row {
	String domain;
	String selector;
	String publicKey;
	String keyError;
	int bits;                      // 0 = no key or a key that cannot be read
	bool hasKey;                   // a key file exists
	DnsStatus dns;
	std::vector<String> campaigns; // campaigns that send from this domain
	bool Working() const { return hasKey && bits > 0; }
};
// All keys plus the campaign domains that have no key, sorted by domain. A
// campaign domain covered by a parent domain's key is counted on that row.
std::vector<Row> BuildRows();

// "rdm" + yyyymm: the selector for new keys.
String DefaultSelector();
// "rdm" + yyyymmdd for a replacement key; a letter is added when it equals
// `current`.
String NewSelector(const String &current);
// DKIM and DMARC TXT records of the rows with a working key: a plain list
// and the same records in BIND zone syntax.
String RecordsText(const std::vector<Row> &rows,
	const dkim::DmarcOptions &dmarc);

} // namespace dkimstore

#endif
