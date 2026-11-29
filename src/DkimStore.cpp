// ---------------------------------------------------------------------------
// DkimStore - DKIM keys of all domains, campaign sender domains, DNS results.
// See DkimStore.h.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <System.IniFiles.hpp>
#include <System.DateUtils.hpp>
#include <algorithm>
#include <map>
#include "DkimStore.h"

#pragma package(smart_init)

namespace dkimstore {
namespace {

// Mail services whose domains never carry a key of ours.
const char *const kPublicDomains[] = {
	"gmail.com", "googlemail.com", "yahoo.com", "ymail.com", "outlook.com",
	"hotmail.com", "live.com", "msn.com", "icloud.com", "me.com", "mac.com",
	"aol.com", "gmx.com", "gmx.net", "gmx.de", "web.de", "mail.com",
	"protonmail.com", "proton.me", "zoho.com", "yandex.ru", "yandex.com",
	"yandex.by", "yandex.kz", "yandex.ua", "ya.ru", "mail.ru", "inbox.ru",
	"list.ru", "bk.ru", "internet.ru", "rambler.ru", "lenta.ru",
	"autorambler.ru", "myrambler.ru", "ro.ru", "rambler.ua", "qip.ru",
	"ukr.net", "i.ua", "meta.ua", "tut.by"};

String AppDir() {
	return ExtractFileDir(ParamStr(0));
}

std::string Ascii(const String &s) {
	return std::string(AnsiString(s).c_str());
}

bool IsPublic(const String &domain) {
	std::string d = Ascii(domain);
	for (size_t i = 0; i < sizeof(kPublicDomains) / sizeof(kPublicDomains[0]);
		i++)
		if (d == kPublicDomains[i])
			return true;
	return false;
}

void AddUnique(std::vector<String> &list, const String &value) {
	for (size_t i = 0; i < list.size(); i++)
		if (list[i] == value)
			return;
	list.push_back(value);
}

String DnsIniPath() {
	return Folder() + "\\dns.ini";
}

DnsStatus ReadDns(TCustomIniFile *ini, const String &domain,
	const String &selector) {
	DnsStatus s;
	if (!ini->SectionExists(domain) ||
		ini->ReadString(domain, "selector", "") != selector)
		return s;
	s.dkim = ini->ReadInteger(domain, "dkim", dkim::RecordUnknown);
	s.dmarc = ini->ReadInteger(domain, "dmarc", dkim::RecordUnknown);
	s.spf = ini->ReadInteger(domain, "spf", dkim::RecordUnknown);
	__int64 stamp = StrToInt64Def(ini->ReadString(domain, "checked", "0"), 0);
	if (stamp > 0)
		s.checked = UnixToDateTime(stamp, false);
	return s;
}

bool CompareRows(const Row &a, const Row &b) {
	return CompareText(a.domain, b.domain) < 0;
}

bool CompareKeys(const KeyInfo &a, const KeyInfo &b) {
	return CompareText(a.domain, b.domain) < 0;
}

dkim::RecordState Lookup(const String &name, int which,
	const std::string &publicKey) {
	std::vector<std::string> records;
	std::string error;
	if (!dkim::LookupTxt(Ascii(name), records, error))
		records.clear();
	if (which == 0)
		return dkim::DkimRecordState(records, publicKey);
	if (which == 1)
		return dkim::DmarcRecordState(records);
	return dkim::SpfRecordState(records);
}

} // namespace

String Folder() {
	return AppDir() + "\\PrivateKey";
}

String KeyPath(const String &domain) {
	return Folder() + "\\" + domain + ".txt";
}

String RecordsPath() {
	return AppDir() + "\\DnsRecords.txt";
}

bool ReadKeyFile(const String &path, String &pem, String &selector) {
	TStringList *lines = new TStringList;
	bool ok = false;
	pem = "";
	selector = "";
	try {
		lines->LoadFromFile(path);
		for (int i = 0; i < lines->Count; i++) {
			String line = lines->Strings[i].Trim();
			if (line.Pos("selector=") == 1)
				selector = line.SubString(10, line.Length() - 9).Trim();
			else if (line.Length() > 0)
				pem += line + "\r\n";
		}
		ok = pem.Length() > 0;
	}
	catch (...) {
		ok = false;
	}
	delete lines;
	return ok;
}

bool SaveKey(const String &domain, const String &pem, const String &selector,
	String &error) {
	String d = domain.Trim().LowerCase();
	if (!dkim::IsValidDomain(Ascii(d))) {
		error = "invalid domain " + d;
		return false;
	}
	if (!dkim::IsValidSelector(Ascii(selector))) {
		error = "invalid selector " + selector;
		return false;
	}
	dkim::Key key;
	std::string e;
	if (!key.LoadPem(Ascii(pem.Trim()), e)) {
		error = e.c_str();
		return false;
	}
	if (!DirectoryExists(Folder()) && !CreateDir(Folder())) {
		error = "cannot create " + Folder();
		return false;
	}
	TStringList *file = new TStringList;
	bool ok = true;
	try {
		file->Text = key.PrivatePem().c_str();
		file->Append("selector=" + selector);
		file->SaveToFile(KeyPath(d));
	}
	catch (Exception &ex) {
		error = ex.Message;
		ok = false;
	}
	delete file;
	if (ok) {
		TIniFile *ini = new TIniFile(DnsIniPath());
		try {
			ini->EraseSection(d);
		}
		catch (...) {
		}
		delete ini;
	}
	return ok;
}

bool CreateKey(const String &domain, const String &selector, int bits,
	String &error) {
	dkim::Key key;
	std::string e;
	if (!key.Generate(bits, e)) {
		error = e.c_str();
		return false;
	}
	return SaveKey(domain, key.PrivatePem().c_str(), selector, error);
}

bool DeleteKey(const String &domain) {
	bool ok = DeleteFile(KeyPath(domain));
	TIniFile *ini = new TIniFile(DnsIniPath());
	try {
		ini->EraseSection(domain);
	}
	catch (...) {
	}
	delete ini;
	return ok;
}

std::vector<KeyInfo> LoadKeys() {
	std::vector<KeyInfo> keys;
	TSearchRec search;
	if (FindFirst(Folder() + "\\*.txt", faAnyFile, search) == 0) {
		do {
			String domain = ChangeFileExt(search.Name, "").LowerCase();
			if (!dkim::IsValidDomain(Ascii(domain)))
				continue;
			KeyInfo info;
			info.domain = domain;
			info.bits = 0;
			String pem;
			dkim::Key key;
			std::string e;
			if (!ReadKeyFile(Folder() + "\\" + search.Name, pem, info.selector))
				info.error = "empty file";
			else if (!key.LoadPem(Ascii(pem), e))
				info.error = e.c_str();
			else {
				info.bits = key.Bits();
				info.publicKey = key.PublicKeyBase64().c_str();
			}
			keys.push_back(info);
		}
		while (FindNext(search) == 0);
		FindClose(search);
	}
	std::sort(keys.begin(), keys.end(), CompareKeys);
	return keys;
}

String KeyDomainFor(const String &domain, const std::vector<KeyInfo> &keys) {
	String d = domain.LowerCase();
	while (d.Pos(".") > 0) {
		for (size_t i = 0; i < keys.size(); i++)
			if (keys[i].domain == d)
				return d;
		d = d.SubString(d.Pos(".") + 1, d.Length());
	}
	return "";
}

std::vector<String> Campaigns() {
	std::vector<String> names;
	String root = AppDir() + "\\Categories\\";
	TSearchRec search;
	if (FindFirst(root + "*", faDirectory, search) == 0) {
		do {
			if ((search.Attr & faDirectory) && search.Name != "." &&
				search.Name != ".." &&
				DirectoryExists(root + search.Name + "\\Options"))
				names.push_back(search.Name);
		}
		while (FindNext(search) == 0);
		FindClose(search);
	}
	std::sort(names.begin(), names.end());
	return names;
}

std::vector<String> CampaignDomains(const String &campaign) {
	std::vector<String> domains;
	String dir = AppDir() + "\\Categories\\" + campaign + "\\Options\\";
	TMemIniFile *ini = new TMemIniFile(dir + "Options.ini");
	// [ComboBox] 22: 0 = SMTP accounts (the From address is the account's)
	bool accounts = ini->ReadInteger("ComboBox", "22", 0) == 0;
	delete ini;
	TStringList *lines = new TStringList;
	try {
		String file = dir + (accounts ? "LoginPass.txt" : "AddressSender.txt");
		if (FileExists(file)) {
			lines->LoadFromFile(file);
			// the accounts list is saved from a rich edit, as RTF
			std::string plain = dkim::RtfPlainText(std::string(
				AnsiString(lines->Text).c_str()));
			lines->Text = String(AnsiString(plain.c_str()));
		}
	}
	catch (...) {
		lines->Clear();
	}
	for (int i = 0; i < lines->Count; i++) {
		String line = lines->Strings[i].Trim();
		if (line.IsEmpty())
			continue;
		std::vector<std::string> found;
		if (accounts) {
			// login:password[:email]; the e-mail (or the login) is the sender
			String login = line, email;
			int p = line.Pos(":");
			if (p > 0) {
				login = line.SubString(1, p - 1);
				String rest = line.SubString(p + 1, line.Length());
				p = rest.Pos(":");
				if (p > 0)
					email = rest.SubString(p + 1, rest.Length());
			}
			String sender = email.Trim().IsEmpty() ? login : email.Trim();
			int at = sender.LastDelimiter("@");
			if (at > 0) {
				std::string d = Ascii(sender.SubString(at + 1,
					sender.Length()).LowerCase());
				if (dkim::IsValidDomain(d))
					found.push_back(d);
			}
		}
		else
			found = dkim::ExtractDomains(Ascii(line));
		for (size_t k = 0; k < found.size(); k++) {
			String d = found[k].c_str();
			if (!IsPublic(d))
				AddUnique(domains, d);
		}
	}
	delete lines;
	return domains;
}

DnsStatus LoadDns(const String &domain, const String &selector) {
	TMemIniFile *ini = new TMemIniFile(DnsIniPath());
	DnsStatus s = ReadDns(ini, domain, selector);
	delete ini;
	return s;
}

void SaveDns(const String &domain, const String &selector, const DnsStatus &s) {
	if (!DirectoryExists(Folder()))
		CreateDir(Folder());
	TIniFile *ini = new TIniFile(DnsIniPath());
	try {
		ini->WriteString(domain, "selector", selector);
		ini->WriteInteger(domain, "dkim", s.dkim);
		ini->WriteInteger(domain, "dmarc", s.dmarc);
		ini->WriteInteger(domain, "spf", s.spf);
		ini->WriteString(domain, "checked",
			IntToStr((__int64)DateTimeToUnix(s.checked, false)));
	}
	catch (...) {
	}
	delete ini;
}

DnsStatus CheckDns(const String &domain, const String &selector,
	const String &publicKey) {
	DnsStatus s;
	if (!selector.IsEmpty() && !publicKey.IsEmpty())
		s.dkim = Lookup(selector + "._domainkey." + domain, 0, Ascii(publicKey));
	s.dmarc = Lookup("_dmarc." + domain, 1, "");
	s.spf = Lookup(domain, 2, "");
	s.checked = Now();
	return s;
}

std::vector<Row> BuildRows() {
	std::vector<KeyInfo> keys = LoadKeys();
	std::map<String, Row> rows;
	for (size_t i = 0; i < keys.size(); i++) {
		Row r;
		r.domain = keys[i].domain;
		r.selector = keys[i].selector;
		r.publicKey = keys[i].publicKey;
		r.keyError = keys[i].error;
		r.bits = keys[i].bits;
		r.hasKey = true;
		rows[r.domain] = r;
	}
	std::vector<String> campaigns = Campaigns();
	for (size_t c = 0; c < campaigns.size(); c++) {
		std::vector<String> domains = CampaignDomains(campaigns[c]);
		for (size_t i = 0; i < domains.size(); i++) {
			String target = KeyDomainFor(domains[i], keys);
			if (target.IsEmpty())
				target = domains[i];
			std::map<String, Row>::iterator it = rows.find(target);
			if (it == rows.end()) {
				Row r;
				r.domain = target;
				r.bits = 0;
				r.hasKey = false;
				it = rows.insert(std::make_pair(target, r)).first;
			}
			AddUnique(it->second.campaigns, campaigns[c]);
		}
	}
	std::vector<Row> out;
	TMemIniFile *ini = new TMemIniFile(DnsIniPath());
	for (std::map<String, Row>::iterator it = rows.begin(); it != rows.end();
		++it) {
		it->second.dns = ReadDns(ini, it->second.domain, it->second.selector);
		out.push_back(it->second);
	}
	delete ini;
	std::sort(out.begin(), out.end(), CompareRows);
	return out;
}

String DefaultSelector() {
	return "rdm" + FormatDateTime("yyyymm", Now());
}

String NewSelector(const String &current) {
	String base = "rdm" + FormatDateTime("yyyymmdd", Now());
	String s = base;
	for (char c = 'b'; s == current && c <= 'z'; c++)
		s = base + String((System::WideChar)c);
	return s;
}

String RecordsText(const std::vector<Row> &rows,
	const dkim::DmarcOptions &dmarc) {
	TStringList *plain = new TStringList;
	TStringList *bind = new TStringList;
	std::string dmarcValue = dkim::DmarcTxtValue(dmarc);
	int count = 0;
	for (size_t i = 0; i < rows.size(); i++) {
		const Row &r = rows[i];
		if (!r.Working())
			continue;
		count++;
		String host = r.selector + "._domainkey." + r.domain;
		std::string value = dkim::DkimTxtValue(Ascii(r.publicKey));
		plain->Append("; " + r.domain);
		plain->Append(host + "  TXT  " + String(value.c_str()));
		plain->Append("_dmarc." + r.domain + "  TXT  " +
			String(dmarcValue.c_str()));
		plain->Append("");
		bind->Append(host + ". IN TXT ( " +
			String(dkim::QuoteTxt(value).c_str()) + " )");
		bind->Append("_dmarc." + r.domain + ". IN TXT " +
			String(dkim::QuoteTxt(dmarcValue).c_str()));
	}
	String text = "; DKIM and DMARC TXT records for " + IntToStr(count) +
		" domains, RDM " + FormatDateTime("yyyy-mm-dd hh:nn", Now()) +
		"\r\n\r\n" + plain->Text + "; The same records in BIND zone syntax\r\n" +
		bind->Text;
	delete plain;
	delete bind;
	return text;
}

} // namespace dkimstore
