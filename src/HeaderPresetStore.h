// ---------------------------------------------------------------------------
// HeaderPresetStore (1.0.10) - header presets on disk: HeaderPresets\<name>.txt
// next to the exe (UTF-16, as the campaign templates) and
// HeaderPresets\Presets.ini ([<name>] Boundary=<client>, [Store] Seeded=1).
// The built-ins (HeaderPresets.h) are written on the first start and by
// "Restore built-ins"; after that they are ordinary presets.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#ifndef HeaderPresetStoreH
#define HeaderPresetStoreH

#include <System.Classes.hpp>
#include <vector>

namespace presetstore {

String Dir();
// The built-ins when the folder is new (or was never seeded).
void SeedIfNeeded();
// Names, sorted, case-insensitive.
std::vector<String> Names();
bool Exists(const String &name);
bool Load(const String &name, String &text);
bool Save(const String &name, const String &text);
bool Remove(const String &name);
// false when `to` exists (other than `from` in another case) or cannot be
// written.
bool Rename(const String &from, const String &to);
// The boundary format the preset gives the campaign ("thebat"), "" = keep.
String Boundary(const String &name);
void SetBoundary(const String &name, const String &client);
// Writes the built-ins again (text and boundary); returns how many.
int RestoreBuiltins();
// "base", or "base (2)", "base (3)"... - the first free name.
String FreeName(const String &base);
bool ValidName(const String &name);

} // namespace presetstore

#endif
