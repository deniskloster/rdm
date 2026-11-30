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

} // namespace macrogen

#endif
