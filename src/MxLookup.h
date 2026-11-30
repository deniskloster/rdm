// ---------------------------------------------------------------------------
// MxLookup - the mail servers of a domain (DNS MX records) for sending
// straight to the recipient's server. Win32 DnsQuery, no VCL.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#ifndef MxLookupH
#define MxLookupH

#include <string>
#include <vector>

namespace mx {

enum Status {
	MxFound,     // MX records: hosts, lowest preference first
	MxImplicit,  // the domain exists but has no MX: mail goes to the domain
	MxNull,      // "MX 0 ." (RFC 7505): the domain takes no mail
	MxNoDomain,  // no such domain
	MxDnsError   // the DNS query failed (error holds the code)
};

struct Answer {
	Status status;
	std::vector<std::string> hosts;  // equal preferences in random order
	unsigned long error;
	Answer() : status(MxDnsError), error(0) {
	}
};

Answer Lookup(const std::string &domain);
// The host to connect to: the first MX, the domain itself when it has no MX,
// "" when there is none.
std::string Host(const Answer &a, const std::string &domain);

} // namespace mx

#endif
