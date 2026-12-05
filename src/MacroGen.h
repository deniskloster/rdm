// ---------------------------------------------------------------------------
// MacroGen - values of the macros added in 3.8: Message-ID and MIME boundary
// in the formats of popular mail programs, UUID, DATE with an offset, plus
// RND_SYMBOLS and the exact lookup of user macros. Pure C++, no VCL; every
// random value comes from the Rng the caller passes (tests are repeatable).
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#ifndef MacroGenH
#define MacroGenH

#include <functional>
#include <string>
#include <vector>

namespace macrogen {

// Returns a number whose low 15 bits are random (rand() is enough).
typedef std::function<unsigned()> Rng;

// Local date and time of the computer plus the Unix time.
struct Moment {
	int year, month, day, hour, minute, second, millisecond;
	long long unixMs, unixNs;
	Moment();
};

// key: the macro argument ("outlook"); name: the brand shown in the window.
struct Client {
	const char *key;
	const char *name;
};

// random thebat postfix apple outlook gmail thunderbird yahoo yandex exim
// exchange evolution claws
const std::vector<Client> &MessageIdClients();
// random outlook thunderbird apple gmail thebat sendmail postfix yahoo yandex
// exchange zoho
const std::vector<Client> &BoundaryClients();

// "<...@domain>"; domain from the sender address, empty -> localhost;
// unknown client -> random.
std::string MessageId(const std::string &client, const std::string &fromAddress,
	Rng rng, const Moment &now);
// Unknown client -> random.
std::string Boundary(const std::string &client, Rng rng, const Moment &now);
// Version 4, lowercase.
std::string Uuid(Rng rng);

// "format;offset": empty format -> dd.mm.yyyy, empty offset -> 0.
// false when the offset is not a number or is beyond +-3650 days.
bool ParseDateArgs(const std::wstring &args, std::wstring &format,
	int &offsetDays);
// Tokens: yyyy yy mmmm (month in the genitive, Russian) mm m dd d hh nn ss;
// everything else is copied.
std::wstring FormatDate(const std::wstring &format, const Moment &now,
	int offsetDays);

// RND_SYMBOLS: `same` repeats one symbol of the set, otherwise every symbol
// is random. Length from..to (from > to -> to).
std::wstring RndSymbols(const std::wstring &charset, bool same, int from,
	int to, Rng rng);

// Index of the user macro named exactly in `macro` ("USER_NAME(1;1)" or
// "USER_NAME"), -1 if none.
int MatchUserMacro(const std::wstring &macro,
	const std::vector<std::wstring> &names);

// ---- 1.0.10: header presets ----
// MESSAGE_TEXT: the letter as plain text, as a mail program makes the
// text/plain part of an HTML letter (head, style, script and comments out;
// br, p, div, li, tr, headings -> line breaks; links "text (address)";
// entities decoded; at most one empty line). Text without tags is returned
// as it is.
std::wstring HtmlToText(const std::wstring &html);
// Quoted-printable (RFC 2045) of bytes: CRLF line breaks, lines <= 76 with
// soft breaks, =XX upper case, space or tab at a line end encoded.
std::string QuotedPrintable(const std::string &bytes);
// RFC 2047 for a header: ASCII as it is (phrase: quoted when it has
// specials); otherwise "=?charset?B?...?=" words of at most 75 characters,
// joined by CRLF SP; UTF-8 letters are not cut between words. column: the
// characters already on the line ("Subject: "), so it stays within 76.
std::string EncodedWords(const std::string &bytes, const std::string &charset,
	bool phrase, int column = 0);
// "+0300" for 180 minutes east of UTC.
std::string TimeZoneText(int minutesEast);
// Windows code page of a MIME charset name (case-insensitive), 0 if unknown.
unsigned CodePageFor(const std::string &charset);
// The MIME name of a code page ("windows-1251"), "" if unknown.
std::string CharsetForCodePage(unsigned codePage);
// The charset= value of the first Content-Type field (folded lines too) that
// has one, lower case; "" when none or when it is still a macro. A charset
// elsewhere (an HTML meta tag, a subject) does not count.
std::string FindCharset(const std::wstring &text);
// The same for the last such Content-Type field (the part nearest the end).
std::string LastCharset(const std::wstring &text);
// True when the line (from its start up to a macro) is an address field:
// From, To, Cc, Bcc, Reply-To, Sender, Resent-From, Resent-To.
bool AddressHeaderLine(const std::wstring &lineStart);

} // namespace macrogen

#endif
