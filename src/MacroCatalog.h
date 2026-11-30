// ---------------------------------------------------------------------------
// MacroCatalog - the system macros as the "Macros" window shows them: groups,
// constructor fields, building the macro code from the fields and reading the
// fields back from a macro selected in the letter; names and samples of user
// macros. Pure C++, no VCL: the window translates ids and error codes.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#ifndef MacroCatalogH
#define MacroCatalogH

#include <string>
#include <vector>
#include "MacroGen.h"

namespace macrocat {

enum Group { GLetter, GRecipient, GRandom, GDate, GText, GEncode, GNet };

// KFlag "0"/"1"; KInt a number in min..max; KChoice one of `choices`;
// KEditChoice free text with suggestions; KText one line; KLines several
// lines ("\n"); KOctet 0-255 or "*".
enum Kind { KFlag, KInt, KChoice, KEditChoice, KText, KLines, KOctet };

struct Param {
	std::string id;                    // the window shows a text for it
	Kind kind;
	int min, max;
	std::vector<std::string> choices;
	std::wstring def;
	bool sameRow;                      // on the row of the previous field
};

struct Def {
	std::string name;                  // "RND_ALL"; pairs: "TAG" (TAG_OPEN/TAG_CLOSE)
	Group group;
	bool pair;                         // wraps text; params[0] is the sample text
	bool lineStart;                    // inserted at the start of the line
	bool headerOnly;                   // works only in the header
	std::string settings;              // "", "boundary", "encoding"
	std::vector<Param> params;
};

enum Err {
	ErrNone, ErrRequired, ErrNotNumber, ErrRange, ErrFromTo, ErrNoFlags,
	ErrPipe, ErrFewVariants, ErrOctet, ErrUrl, ErrBadChar,
	ErrMacroBraces,           // a "{%" or "%}" without its pair in the text
	ErrPercentEdge,           // a "%" next to the macro's own brace: "{%OR{a|50%}%}"
	ErrMacroInUrl             // a macro in the GET address: it is not expanded
};

struct Problem {
	Err err;
	int param;                         // index in Def::params, -1 for none
	Problem();
};

const std::vector<Def> &Catalog();
int Find(const std::string &name);
std::vector<std::wstring> Defaults(const Def &d);

// code: the macro (a pair: its OPEN); close: "" or the CLOSE of a pair.
bool Build(const Def &d, const std::vector<std::wstring> &values,
	std::wstring &code, std::wstring &close, Problem &problem);

// text: exactly one balanced macro (nothing around it) that Build writes
// back byte for byte, or OPEN...CLOSE
// of one pair (values[0] = the text between them).
bool Parse(const std::wstring &text, int &index, std::vector<std::wstring> &values);

struct Completion {
	std::string name;
	std::wstring code;
};
// Every macro with its default code (pairs as OPEN and CLOSE) and the USER_
// template, for Ctrl+Space in the letter editors.
std::vector<Completion> Completions();

// {%USER_NAME(mode;repeat)%}: mode 0 in order, 1 random, 2 in order deleting
// the used line; repeat - letters per line.
std::wstring BuildUser(const std::wstring &name, int mode, int repeat);
bool ParseUser(const std::wstring &text, std::wstring &name, int &mode,
	int &repeat);
// New names: 1-64 of A-Z a-z, Cyrillic letters, 0-9, '_'.
bool ValidUserName(const std::wstring &name);
std::wstring CleanUserName(const std::wstring &raw);
// The first `count` values the macro gives, without changing its file.
std::vector<std::wstring> UserSamples(const std::vector<std::wstring> &lines,
	int mode, int repeat, int count, macrogen::Rng rng);

// ---- highlighting (1.0.9) ----
// inner: the text between "{%" and "%}". True when DecodingMacros has a
// handler for it (the same names and prefixes, case-sensitive); USER_ only
// for a user macro of the campaign (userNames, the file names). An unknown
// macro loses its braces and goes into the letter as text.
bool KnownMacro(const std::wstring &inner,
	const std::vector<std::wstring> &userNames);

enum SpanKind { SpanMacro, SpanUnknown };
struct Span {
	int start, end;                    // characters [start, end) of the line
	int depth;                         // 0 the outermost
	SpanKind kind;
};
// Every whole macro of one line, nested ones too, counted like the engine
// counts "{%" and "%}"; outer macros first. A "{%" left open at the end of
// the line or a lone "%}" gives nothing: a macro may go on to the next line.
std::vector<Span> ScanLine(const std::wstring &line,
	const std::vector<std::wstring> &userNames);
// The outermost whole macro that covers character `pos` of the line.
bool MacroAt(const std::wstring &line, int pos, int &start, int &end);

} // namespace macrocat

#endif
