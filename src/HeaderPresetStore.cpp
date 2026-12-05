// ---------------------------------------------------------------------------
// HeaderPresetStore - see HeaderPresetStore.h.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <System.IniFiles.hpp>
#include <System.IOUtils.hpp>
#include <memory>
#include "HeaderPresetStore.h"
#include "HeaderPresets.h"
#pragma package(smart_init)

namespace presetstore {

namespace {

String FileOf(const String &name) {
	return Dir() + "\\" + name + ".txt";
}

std::unique_ptr<TMemIniFile> Ini() {
	ForceDirectories(Dir());
	return std::unique_ptr<TMemIniFile>(new TMemIniFile(Dir() + "\\Presets.ini",
		TEncoding::Unicode));
}

void WriteBuiltin(const headerpresets::Builtin &b, TMemIniFile *ini) {
	String name = String(b.name.c_str());
	TFile::WriteAllText(FileOf(name), String(b.text.c_str()), TEncoding::Unicode);
	ini->WriteString(name, "Boundary", String(b.boundary.c_str()));
}

} // namespace

String Dir() {
	return ExtractFileDir(ParamStr(0)) + "\\HeaderPresets";
}

bool ValidName(const String &name) {
	return headerpresets::ValidName(std::wstring(name.c_str(), name.Length()));
}

void SeedIfNeeded() {
	try {
		std::unique_ptr<TMemIniFile> ini = Ini();
		if (ini->ReadBool("Store", "Seeded", false))
			return;
		const std::vector<headerpresets::Builtin> &b = headerpresets::Builtins();
		for (size_t i = 0; i < b.size(); i++)
			if (!FileExists(FileOf(String(b[i].name.c_str()))))
				WriteBuiltin(b[i], ini.get());
		ini->WriteBool("Store", "Seeded", true);
		ini->UpdateFile();
	}
	catch (Exception &) {
	}
}

std::vector<String> Names() {
	std::unique_ptr<TStringList> list(new TStringList);
	list->CaseSensitive = false;
	TSearchRec sr;
	if (FindFirst(Dir() + "\\*.txt", faAnyFile, sr) == 0) {
		do {
			if (!(sr.Attr & faDirectory))
				list->Add(sr.Name.SubString(1, sr.Name.Length() - 4));
		}
		while (FindNext(sr) == 0);
		FindClose(sr);
	}
	list->Sort();
	std::vector<String> out;
	for (int i = 0; i < list->Count; i++)
		out.push_back(list->Strings[i]);
	return out;
}

bool Exists(const String &name) {
	return ValidName(name) && FileExists(FileOf(name));
}

bool Load(const String &name, String &text) {
	if (!Exists(name))
		return false;
	try {
		text = TFile::ReadAllText(FileOf(name));
		return true;
	}
	catch (Exception &) {
		return false;
	}
}

bool Save(const String &name, const String &text) {
	if (!ValidName(name))
		return false;
	try {
		ForceDirectories(Dir());
		// through a temporary file: a failed write keeps the old preset
		String tmp = FileOf(name) + ".rdmtmp";
		TFile::WriteAllText(tmp, text, TEncoding::Unicode);
		return MoveFileExW(tmp.c_str(), FileOf(name).c_str(),
			MOVEFILE_REPLACE_EXISTING) != 0;
	}
	catch (Exception &) {
		return false;
	}
}

bool Remove(const String &name) {
	if (!Exists(name))
		return false;
	if (!DeleteFile(FileOf(name)))
		return false;
	try {
		std::unique_ptr<TMemIniFile> ini = Ini();
		ini->EraseSection(name);
		ini->UpdateFile();
	}
	catch (Exception &) {
	}
	return true;
}

bool Rename(const String &from, const String &to) {
	if (!Exists(from) || !ValidName(to))
		return false;
	if (Exists(to) && !SameText(from, to))
		return false;
	String boundary = Boundary(from);
	if (!MoveFileExW(FileOf(from).c_str(), FileOf(to).c_str(), 0))
		return false;
	try {
		std::unique_ptr<TMemIniFile> ini = Ini();
		ini->EraseSection(from);
		if (!boundary.IsEmpty())
			ini->WriteString(to, "Boundary", boundary);
		ini->UpdateFile();
	}
	catch (Exception &) {
	}
	return true;
}

String Boundary(const String &name) {
	try {
		return Ini()->ReadString(name, "Boundary", "");
	}
	catch (Exception &) {
		return String();
	}
}

void SetBoundary(const String &name, const String &client) {
	try {
		std::unique_ptr<TMemIniFile> ini = Ini();
		if (client.IsEmpty())
			ini->DeleteKey(name, "Boundary");
		else
			ini->WriteString(name, "Boundary", client);
		ini->UpdateFile();
	}
	catch (Exception &) {
	}
}

int RestoreBuiltins() {
	int n = 0;
	try {
		std::unique_ptr<TMemIniFile> ini = Ini();
		const std::vector<headerpresets::Builtin> &b = headerpresets::Builtins();
		for (size_t i = 0; i < b.size(); i++) {
			WriteBuiltin(b[i], ini.get());
			n++;
		}
		ini->WriteBool("Store", "Seeded", true);
		ini->UpdateFile();
	}
	catch (Exception &) {
	}
	return n;
}

String FreeName(const String &base) {
	if (!Exists(base))
		return base;
	for (int k = 2; k < 1000; k++) {
		String name = base + " (" + IntToStr(k) + ")";
		if (!Exists(name) && ValidName(name))
			return name;
	}
	return base + " " + IntToStr((int)GetTickCount());
}

} // namespace presetstore
