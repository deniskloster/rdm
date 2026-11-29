// ---------------------------------------------------------------------------
// TlsStore - see TlsStore.h.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "TlsStore.h"
#include "DkimStore.h"
#include <System.IniFiles.hpp>
#include <algorithm>
#include <map>
#include <mutex>
#include <random>

#pragma package(smart_init)

namespace tlsstore {

namespace {

std::mutex cacheLock;
struct Cached {
	std::string text; // the profile the context was built from
	std::shared_ptr<tlscore::Context> ctx;
};
std::map<String, Cached> cache;

String AppDir() {
	return ExtractFileDir(ParamStr(0));
}

String PathOf(const String &id) {
	return Folder() + "\\" + id + ".ini";
}

bool ValidId(const String &id) {
	if (id.IsEmpty() || id.Length() > 32)
		return false;
	for (int i = 1; i <= id.Length(); i++) {
		wchar_t c = id[i];
		if (!((c >= L'a' && c <= L'z') || (c >= L'0' && c <= L'9') || c == L'-'))
			return false;
	}
	return true;
}

String NewId() {
	std::random_device rd;
	static unsigned counter = 0;
	for (;;) {
		unsigned v = (unsigned)rd() ^ (unsigned)GetTickCount() * 2654435761u ^
			(++counter * 40503u) ^ ((unsigned)(Now().Val * 86400000.0) << 7);
		String id = IntToHex((int)(v & 0x7fffffff), 8).LowerCase();
		if (!FileExists(PathOf(id)))
			return id;
	}
}

bool ReadText(const String &path, std::string &out) {
	if (!FileExists(path))
		return false;
	try {
		std::unique_ptr<TFileStream> f(new TFileStream(path, fmOpenRead |
			fmShareDenyWrite));
		out.resize((size_t)f->Size);
		if (f->Size > 0)
			f->ReadBuffer(&out[0], (int)f->Size);
		return true;
	}
	catch (...) {
		return false;
	}
}

// Written to a temporary file and moved over the old one, so a crash while
// saving never leaves half a profile.
bool WriteText(const String &path, const std::string &text) {
	String tmp = path + ".tmp";
	try {
		ForceDirectories(ExtractFileDir(path));
		{
			std::unique_ptr<TFileStream> f(new TFileStream(tmp, fmCreate));
			if (!text.empty())
				f->WriteBuffer(text.data(), (int)text.size());
		}
		return MoveFileExW(tmp.c_str(), path.c_str(),
			MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
	}
	catch (...) {
		DeleteFile(tmp);
		return false;
	}
}

String CampaignIni(const String &campaign) {
	return AppDir() + "\\Categories\\" + campaign + "\\Options\\Options.ini";
}

String Lower(const std::string &s) {
	return FromU8(s).LowerCase();
}

} // namespace

std::string U8(const String &s) {
	UTF8String u(s);
	return std::string(u.c_str(), u.Length());
}

String FromU8(const std::string &s) {
	return String(UTF8String(s.c_str()));
}

String Folder() {
	return AppDir() + "\\Tls";
}

String CertFolder() {
	return Folder() + "\\certs";
}

bool Get(const String &id, tlsprofile::Profile &p) {
	if (!ValidId(id))
		return false;
	std::string text, error;
	if (!ReadText(PathOf(id), text) || !tlsprofile::Load(text, p, error))
		return false;
	p.id = U8(id);
	// A file cut while saving can still parse; it is not a profile then.
	return tlsprofile::Validate(p).empty();
}

std::vector<tlsprofile::Profile> List() {
	EnsureDefault();
	std::vector<tlsprofile::Profile> v;
	TSearchRec search;
	if (FindFirst(Folder() + "\\*.ini", faAnyFile, search) == 0) {
		do {
			String id = ChangeFileExt(search.Name, "");
			tlsprofile::Profile p;
			if (Get(id, p))
				v.push_back(p);
		}
		while (FindNext(search) == 0);
		FindClose(search);
	}
	std::sort(v.begin(), v.end(), [](const tlsprofile::Profile &a,
		const tlsprofile::Profile &b) {
		return CompareText(FromU8(a.name), FromU8(b.name)) < 0;
	});
	return v;
}

bool Save(tlsprofile::Profile &p, String &error) {
	std::vector<std::string> problems = tlsprofile::Validate(p);
	if (!problems.empty()) {
		error = FromU8(problems[0]);
		return false;
	}
	String id = FromU8(p.id);
	if (!id.IsEmpty() && !ValidId(id)) {
		error = "bad profile id";
		return false;
	}
	// Names are unique (case-insensitive).
	TSearchRec search;
	if (FindFirst(Folder() + "\\*.ini", faAnyFile, search) == 0) {
		do {
			String other = ChangeFileExt(search.Name, "");
			tlsprofile::Profile q;
			if (other != id && Get(other, q) && Lower(q.name) == Lower(p.name)) {
				FindClose(search);
				error = "a profile with this name already exists";
				return false;
			}
		}
		while (FindNext(search) == 0);
		FindClose(search);
	}
	if (id.IsEmpty()) {
		id = NewId();
		p.id = U8(id);
	}
	if (!WriteText(PathOf(id), tlsprofile::Save(p))) {
		error = "cannot write " + PathOf(id);
		return false;
	}
	return true;
}

bool Remove(const String &id) {
	if (!ValidId(id) || !FileExists(PathOf(id)))
		return false;
	if (!DeleteFile(PathOf(id)))
		return false;
	{
		std::lock_guard<std::mutex> guard(cacheLock);
		cache.erase(id);
	}
	if (DefaultId() == id)
		SetDefaultId("");
	EnsureDefault();
	return true;
}

String DefaultId() {
	std::unique_ptr<TIniFile> ini(new TIniFile(AppDir() + "\\Options.ini"));
	return ini->ReadString("TLS", "Default", "");
}

void SetDefaultId(const String &id) {
	std::unique_ptr<TIniFile> ini(new TIniFile(AppDir() + "\\Options.ini"));
	ini->WriteString("TLS", "Default", id);
}

void EnsureDefault() {
	String def = DefaultId();
	tlsprofile::Profile p;
	if (!def.IsEmpty() && Get(def, p))
		return;
	// Any existing profile becomes the default; otherwise create one.
	TSearchRec search;
	String first;
	if (FindFirst(Folder() + "\\*.ini", faAnyFile, search) == 0) {
		do {
			String id = ChangeFileExt(search.Name, "");
			if (Get(id, p) && (first.IsEmpty() || CompareText(id, first) < 0))
				first = id;
		}
		while (FindNext(search) == 0);
		FindClose(search);
	}
	if (first.IsEmpty()) {
		tlsprofile::Profile made;
		tlsprofile::FromPreset("postfix-3.10-debian13", made);
		String error;
		if (!Save(made, error))
			return;
		first = FromU8(made.id);
	}
	SetDefaultId(first);
}

String CampaignProfileId(const String &campaign) {
	std::unique_ptr<TIniFile> ini(new TIniFile(CampaignIni(campaign)));
	return ini->ReadString("TLS", "Profile", "");
}

void SetCampaignProfileId(const String &campaign, const String &id) {
	std::unique_ptr<TIniFile> ini(new TIniFile(CampaignIni(campaign)));
	ini->WriteString("TLS", "Profile", id);
}

std::vector<String> CampaignsUsing(const String &id) {
	std::vector<String> out;
	bool isDefault = id == DefaultId();
	std::vector<String> all = dkimstore::Campaigns();
	for (size_t i = 0; i < all.size(); i++) {
		String used = CampaignProfileId(all[i]);
		tlsprofile::Profile p;
		bool usesDefault = used.IsEmpty() || !Get(used, p);
		if (used == id || (isDefault && usesDefault))
			out.push_back(all[i]);
	}
	return out;
}

std::shared_ptr<tlscore::Context> ContextFor(const String &id, String &usedName,
	String &error) {
	error = "";
	EnsureDefault();
	std::string certDir = U8(CertFolder());
	// The asked profile, then the default one, then the built-in preset: a
	// campaign never goes without TLS because of a broken file.
	String tries[2] = {id.IsEmpty() ? DefaultId() : id, DefaultId()};
	for (int t = 0; t < 2; t++) {
		tlsprofile::Profile p;
		if (!Get(tries[t], p)) {
			if (t == 0 && !id.IsEmpty())
				error = "TLS profile " + id + " not found, the default profile is used";
			continue;
		}
		std::string text = tlsprofile::Save(p);
		{
			std::lock_guard<std::mutex> guard(cacheLock);
			std::map<String, Cached>::iterator it = cache.find(tries[t]);
			if (it != cache.end() && it->second.text == text && it->second.ctx) {
				usedName = FromU8(p.name);
				return it->second.ctx;
			}
		}
		std::string why;
		std::shared_ptr<tlscore::Context> ctx = tlscore::Context::Create(p,
			certDir, why);
		if (!ctx) {
			error = "TLS profile " + FromU8(p.name) + ": " + FromU8(why);
			continue;
		}
		ForceDirectories(CertFolder());
		std::lock_guard<std::mutex> guard(cacheLock);
		Cached c;
		c.text = text;
		c.ctx = ctx;
		cache[tries[t]] = c;
		usedName = FromU8(p.name);
		return ctx;
	}
	tlsprofile::Profile builtIn;
	tlsprofile::FromPreset("postfix-3.10-debian13", builtIn);
	std::string why;
	std::shared_ptr<tlscore::Context> ctx = tlscore::Context::Create(builtIn,
		certDir, why);
	usedName = FromU8(builtIn.name);
	if (error.IsEmpty())
		error = "no working TLS profile, the built-in preset is used";
	if (!ctx)
		error = "no TLS: " + FromU8(why);
	return ctx;
}

} // namespace tlsstore
