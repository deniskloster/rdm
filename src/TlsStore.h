// ---------------------------------------------------------------------------
// TlsStore - TLS profiles on disk and which profile a campaign uses.
//
//   <exe>\Tls\<id>.ini          one profile (UTF-8 text of tlsprofile::Save)
//   <exe>\Tls\certs\            self-signed client certificates
//   <exe>\Options.ini [TLS] Default=<id>
//   Categories\<c>\Options\Options.ini [TLS] Profile=<id> (empty = default)
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#ifndef TlsStoreH
#define TlsStoreH

#include <System.hpp>
#include <memory>
#include <string>
#include <vector>
#include "TlsProfile.h"
#include "TlsCore.h"

namespace tlsstore {

String Folder();
String CertFolder();

// All profiles sorted by name; creates the default profile on first use.
std::vector<tlsprofile::Profile> List();
bool Get(const String &id, tlsprofile::Profile &p);
// Checks (tlsprofile::Validate, unique name), gives a new profile an id and
// writes it. error is English.
bool Save(tlsprofile::Profile &p, String &error);
bool Remove(const String &id);

String DefaultId();
void SetDefaultId(const String &id);
// First start: creates "Postfix 3.10 (Debian 13)" and makes it the default;
// repairs a default that points to a missing profile.
void EnsureDefault();

String CampaignProfileId(const String &campaign);
void SetCampaignProfileId(const String &campaign, const String &id);
// Campaigns that send with profile id (counting "default" campaigns when id
// is the default profile).
std::vector<String> CampaignsUsing(const String &id);

// The OpenSSL context of profile id ("" = default). An unknown or broken
// profile falls back to the default one with a reason in error; NULL only
// when no profile works. usedName: the profile actually used.
std::shared_ptr<tlscore::Context> ContextFor(const String &id,
	String &usedName, String &error);

// UTF-8 <-> String for names kept in profiles.
std::string U8(const String &s);
String FromU8(const std::string &s);

} // namespace tlsstore

#endif
