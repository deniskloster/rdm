// ---------------------------------------------------------------------------
// Lang - English and Russian interface for RDM. See Lang.h.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <System.TypInfo.hpp>
#include <System.IniFiles.hpp>
#include <Vcl.StdCtrls.hpp>
#include <map>
#include <utility>
#include "Lang.h"

#pragma package(smart_init)

namespace i18n {
namespace {

Lang g_lang = En;
std::map<String, String> g_en; // Russian -> English
std::map<String, String> g_ru; // English -> Russian (texts the code set in English)

// What ApplyForm put into a property, and the Russian text it came from.
struct Slot {
	String original;
	String applied;
};
std::map<std::pair<void *, int>, Slot> g_slots;

// Item lists from the .dfm files that are fixed texts, not user data.
const wchar_t *const kLists[] = {
	L"Form1.ComboBox5", L"Form1.ComboBox22", L"SettingsForm.DmarcPolicy",
	L"Form10.Memo1", L"Form6.CheckListBox1"
};

const char *const kProps[] = { "Caption", "Hint", "TextHint" };

String IniPath() {
	return ExtractFileDir(ParamStr(0)) + "\\Options.ini";
}

bool HasCyrillic(const String &s) {
	for (int i = 1; i <= s.Length(); i++) {
		wchar_t c = s[i];
		if (c >= 0x0400 && c <= 0x04FF)
			return true;
	}
	return false;
}

// \n, \t and \\ in the table.
String Unescape(const String &s) {
	if (s.Pos("\\") == 0)
		return s;
	String out;
	for (int i = 1; i <= s.Length(); i++) {
		wchar_t c = s[i];
		if (c == L'\\' && i < s.Length()) {
			wchar_t n = s[i + 1];
			if (n == L'n') { out += String(L"\n"); i++; continue; }
			if (n == L't') { out += String(L"\t"); i++; continue; }
			if (n == L'\\') { out += String(L"\\"); i++; continue; }
		}
		out += String(&c, 1);
	}
	return out;
}

void LoadDictionary() {
	g_en.clear();
	g_ru.clear();
	String text = Resource("LANG_EN");
	if (text.IsEmpty())
		return;
	TStringList *lines = new TStringList;
	try {
		lines->Text = text;
		for (int i = 0; i < lines->Count; i++) {
			String line = lines->Strings[i];
			if (line.IsEmpty() || line[1] == L'#')
				continue;
			int tab = line.Pos("\t");
			if (tab < 2)
				continue;
			String ru = Unescape(line.SubString(1, tab - 1));
			String en = Unescape(line.SubString(tab + 1, line.Length() - tab));
			if (en.IsEmpty())
				continue;
			g_en[ru] = en;
			if (g_ru.find(en) == g_ru.end())
				g_ru[en] = ru;
		}
	}
	__finally {
		delete lines;
	}
}

// Picks the Russian original for a slot: the remembered one while the
// property still holds what we put there; otherwise the current text (the
// code changed it), mapped back to Russian when the code wrote English.
bool Original(void *owner, int index, const String &current, String &original) {
	std::pair<void *, int> key(owner, index);
	std::map<std::pair<void *, int>, Slot>::iterator it = g_slots.find(key);
	if (it != g_slots.end() && current == it->second.applied) {
		original = it->second.original;
		return true;
	}
	if (HasCyrillic(current)) {
		original = current;
		return true;
	}
	std::map<String, String>::iterator back = g_ru.find(current);
	if (back != g_ru.end()) {
		original = back->second;
		return true;
	}
	if (it != g_slots.end())
		g_slots.erase(it);
	return false;
}

void Remember(void *owner, int index, const String &original, const String &applied) {
	Slot slot;
	slot.original = original;
	slot.applied = applied;
	g_slots[std::make_pair(owner, index)] = slot;
}

void ApplyProp(TComponent *c, int index, const char *prop) {
	String name = prop;
	if (!Typinfo::IsPublishedProp(c, name))
		return;
	if (!Typinfo::PropIsType(c, name, System::TTypeKind::tkUString))
		return;
	String current = Typinfo::GetStrProp(c, name);
	if (current.IsEmpty())
		return;
	String original;
	if (!Original(c, index, current, original))
		return;
	String wanted = Tr(original);
	if (wanted != current)
		Typinfo::SetStrProp(c, name, wanted);
	Remember(c, index, original, wanted);
}

bool IsFixedList(TComponent *c) {
	if (!c->Owner)
		return false;
	String full = c->Owner->Name + "." + c->Name;
	for (unsigned i = 0; i < sizeof(kLists) / sizeof(kLists[0]); i++)
		if (full == kLists[i])
			return true;
	return false;
}

void ApplyList(TComponent *c, int index) {
	String name = Typinfo::IsPublishedProp(c, "Items") ? "Items" : "Lines";
	if (!Typinfo::IsPublishedProp(c, name))
		return;
	TStrings *list = dynamic_cast<TStrings *>(Typinfo::GetObjectProp(c, name));
	if (!list)
		return;
	String current = list->Text;
	String original;
	if (!Original(c, index, current, original))
		return;
	TStringList *lines = new TStringList;
	String wanted;
	try {
		lines->Text = original;
		for (int i = 0; i < lines->Count; i++)
			lines->Strings[i] = Tr(lines->Strings[i]);
		wanted = lines->Text;
	}
	__finally {
		delete lines;
	}
	if (wanted != current) {
		TCustomComboBox *combo = dynamic_cast<TCustomComboBox *>(c);
		int selected = combo ? combo->ItemIndex : -1;
		list->Text = wanted;
		if (combo)
			combo->ItemIndex = selected;
	}
	Remember(c, index, original, wanted);
}

void ApplyComponent(TComponent *c) {
	for (int p = 0; p < 3; p++)
		ApplyProp(c, p, kProps[p]);
	if (IsFixedList(c))
		ApplyList(c, 3);
}

} // namespace

void Init() {
	g_lang = En;
	try {
		TIniFile *ini = new TIniFile(IniPath());
		try {
			if (ini->ReadString("View", "Language", "en").LowerCase() == "ru")
				g_lang = Ru;
		}
		__finally {
			delete ini;
		}
	}
	catch (...) {
		// unreadable Options.ini: English
	}
	LoadDictionary();
}

Lang Current() {
	return g_lang;
}

String Code() {
	return g_lang == Ru ? "ru" : "en";
}

void Set(Lang lang) {
	g_lang = lang;
	try {
		TIniFile *ini = new TIniFile(IniPath());
		try {
			ini->WriteString("View", "Language", Code());
		}
		__finally {
			delete ini;
		}
	}
	catch (...) {
		// read-only folder: the choice lives until exit
	}
	ApplyAll();
}

String Tr(const String &ru) {
	if (g_lang == Ru || ru.IsEmpty())
		return ru;
	std::map<String, String>::const_iterator it = g_en.find(ru);
	return it == g_en.end() ? ru : it->second;
}

String Cp(const char *s) {
	if (!s || !*s)
		return String();
	int len = (int)strlen(s);
	int n = MultiByteToWideChar(1251, 0, s, len, NULL, 0);
	if (n <= 0)
		return String(s);
	String out;
	out.SetLength(n);
	MultiByteToWideChar(1251, 0, s, len, out.c_str(), n);
	return out;
}

String Resource(const String &name) {
	HRSRC res = FindResourceW(HInstance, name.c_str(), MAKEINTRESOURCEW(10)); // RT_RCDATA
	if (!res)
		return String();
	HGLOBAL handle = LoadResource(HInstance, res);
	DWORD size = SizeofResource(HInstance, res);
	const char *data = handle ? (const char *)LockResource(handle) : NULL;
	if (!data || size == 0)
		return String();
	int skip = (size >= 3 && (unsigned char)data[0] == 0xEF &&
		(unsigned char)data[1] == 0xBB && (unsigned char)data[2] == 0xBF) ? 3 : 0;
	int n = MultiByteToWideChar(CP_UTF8, 0, data + skip, (int)size - skip, NULL, 0);
	if (n <= 0)
		return String();
	String out;
	out.SetLength(n);
	MultiByteToWideChar(CP_UTF8, 0, data + skip, (int)size - skip, out.c_str(), n);
	return out;
}

void ApplyForm(TComponent *root) {
	if (!root)
		return;
	ApplyComponent(root);
	for (int i = 0; i < root->ComponentCount; i++)
		ApplyComponent(root->Components[i]);
}

void ApplyAll() {
	for (int i = 0; i < Screen->FormCount; i++)
		ApplyForm(Screen->Forms[i]);
}

} // namespace i18n
