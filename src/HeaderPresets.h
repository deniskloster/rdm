// ---------------------------------------------------------------------------
// HeaderPresets (1.0.10) - the built-in header presets (whole letter
// templates: headers and body through {%MESSAGE%}) and the rule for preset
// names. Pure C++, no VCL; the store and the settings tab are VCL.
//
// The The Bat! presets follow real letters of The Bat! Professional: field
// order Date, From, X-Mailer, Reply-To, X-Priority, Message-ID, To, Subject,
// MIME-Version, Content-Type; multipart/alternative without a preamble,
// text/plain before text/html, quoted-printable parts.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#ifndef HeaderPresetsH
#define HeaderPresetsH

#include <string>
#include <vector>

namespace headerpresets {

struct Builtin {
	std::string name;       // also the file name: "The Bat! - HTML"
	std::string boundary;   // the boundary format it gives the campaign
	std::wstring text;      // CRLF
};

const std::vector<Builtin> &Builtins();

// 1-64 characters; no \ / : * ? " < > | [ ] or control characters; no
// space or dot at the ends; not "Store" (the store's own section) and not a
// Windows device name (CON, NUL, COM1...).
bool ValidName(const std::wstring &name);

} // namespace headerpresets

#endif
