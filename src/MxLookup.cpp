// ---------------------------------------------------------------------------
// MxLookup - see MxLookup.h.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#include "MxLookup.h"

#include <winsock2.h>
#include <windows.h>
#include <windns.h>
#include <algorithm>
#include <cstdlib>
#include <utility>

namespace mx {

Answer Lookup(const std::string &domain) {
	Answer a;
	PDNS_RECORD list = NULL;
	DNS_STATUS rc = DnsQuery_A(domain.c_str(), DNS_TYPE_MX, DNS_QUERY_STANDARD,
		NULL, &list, NULL);
	if (rc != ERROR_SUCCESS) {
		// The list may hold SOA records even when the query failed.
		if (list)
			DnsRecordListFree(list, DnsFreeRecordList);
		a.error = rc;
		a.status = rc == DNS_ERROR_RCODE_NAME_ERROR ? MxNoDomain :
			rc == DNS_INFO_NO_RECORDS ? MxImplicit : MxDnsError;
		if (a.status == MxImplicit)
			a.error = 0;
		return a;
	}
	std::vector<std::pair<unsigned, std::string> > found;
	bool nullMx = false;
	for (PDNS_RECORD r = list; r; r = r->pNext) {
		if (r->wType != DNS_TYPE_MX || r->Flags.S.Section != DnsSectionAnswer)
			continue;
		const char *name = (const char*)r->Data.MX.pNameExchange;
		std::string host = name ? name : "";
		while (!host.empty() && host[host.size() - 1] == '.')
			host.erase(host.size() - 1);
		if (host.empty())
			nullMx = true;
		else
			found.push_back(std::make_pair((unsigned)r->Data.MX.wPreference, host));
	}
	DnsRecordListFree(list, DnsFreeRecordList);
	if (nullMx && found.empty()) {
		a.status = MxNull;
		return a;
	}
	if (found.empty()) {
		a.status = MxImplicit;
		return a;
	}
	// Random order first, then a stable sort by preference: equal preferences
	// stay shuffled (RFC 5321, 5.1).
	for (size_t i = found.size(); i > 1; i--)
		std::swap(found[i - 1], found[(size_t)rand() % i]);
	std::stable_sort(found.begin(), found.end(),
		[](const std::pair<unsigned, std::string> &x,
		const std::pair<unsigned, std::string> &y) {
			return x.first < y.first;
		});
	for (size_t i = 0; i < found.size(); i++)
		a.hosts.push_back(found[i].second);
	a.status = MxFound;
	return a;
}

std::string Host(const Answer &a, const std::string &domain) {
	if (a.status == MxFound && !a.hosts.empty())
		return a.hosts[0];
	if (a.status == MxImplicit)
		return domain;
	return std::string();
}

} // namespace mx
