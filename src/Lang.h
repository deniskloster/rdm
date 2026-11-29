// ---------------------------------------------------------------------------
// Lang - English and Russian interface for RDM.
//
// Russian is the source language: the forms (.dfm) and the code are written in
// Russian, and res/lang.en.tsv maps every Russian text to English. The table is
// linked into the exe as the RCDATA resource LANG_EN (RDMData.rc).
//
//   tr("...")  - a Russian text from the code, shown in the current language.
//                The literal is compiled as cp1251 bytes; tr() decodes it as
//                cp1251 explicitly, so the text is right on any Windows code page.
//   cp("...")  - the same decoding without translation, for Russian data values
//                (file contents, comparisons) that must not change with the language.
//   ApplyAll() - translates Caption, Hint and TextHint of every component on
//                every form, plus a few fixed item lists. The original texts are
//                remembered, so the language can be switched back and forth.
//
// The choice is stored in Options.ini, section [View]: Language=en|ru.
// Without the key the interface is English.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#ifndef LangH
#define LangH

#include <System.hpp>
#include <System.Classes.hpp>

namespace i18n {

enum Lang { En = 0, Ru = 1 };

// Loads the dictionary and reads [View] Language. Call before the forms are
// created: their constructors already use tr().
void Init();

Lang Current();

// "en" or "ru".
String Code();

// Switches the language, saves it and translates all forms.
void Set(Lang lang);

// Russian text -> current language. Unknown texts are returned as they are.
String Tr(const String &ru);

// cp1251 bytes of a string literal -> Unicode.
String Cp(const char *cp1251);

// A UTF-8 RCDATA resource of the exe as text ("" when missing).
String Resource(const String &name);

// Translates one form (or any component with owned components).
void ApplyForm(System::Classes::TComponent *root);

// Translates every form of the application.
void ApplyAll();

} // namespace i18n

inline String tr(const char *ru) { return i18n::Tr(i18n::Cp(ru)); }
inline String tr(const String &ru) { return i18n::Tr(ru); }
inline String cp(const char *ru) { return i18n::Cp(ru); }

#endif
