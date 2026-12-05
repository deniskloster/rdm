// ---------------------------------------------------------------------------
// SendLogic - rules of the mass send that need no VCL: the campaign pause
// gate (pause after N letters, filter freeze), recipient batches, the seed of
// a send thread, the default HELO name and the checks before a start.
// Pure C++; texts for the user are made by Unit1 from the codes.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#ifndef SendLogicH
#define SendLogicH

#include <functional>
#include <mutex>
#include <string>
#include <vector>

namespace sendlogic {

// Connection attempts for one message (each with the next proxy).
const int kConnectTries = 5;

// One per campaign: every send thread waits while the gate is closed.
class PauseGate {
public:
	PauseGate();
	// Start of a campaign: pause after every `everyN` letters for `minutes`.
	void Configure(bool enabled, int everyN, int minutes);
	// processed: letters handled by the campaign so far (sent + errors).
	// Returns the minutes of a pause that starts now, 0 otherwise.
	int OnProcessed(long long processed, unsigned long long nowMs);
	// Filter freeze: closed for `minutes` (the longer of two wins).
	void Freeze(int minutes, unsigned long long nowMs);
	long long RemainingMs(unsigned long long nowMs) const;
	// True once when a pause or freeze is over (for one log line).
	bool TakeEndNotice(unsigned long long nowMs);

private:
	mutable std::mutex m_;
	bool enabled_;
	int every_, minutes_;
	long long nextAt_;
	unsigned long long until_;
	bool notice_;
};

// "Login@Domain.ru;Name" -> "domain.ru".
std::wstring RecipientDomain(const std::wstring &line);
// Up to `max` recipients from `next` ("" = end of the base). sameDomain (MX
// mode): stops before a recipient of another domain and keeps it in `carry`
// for the next batch.
std::vector<std::wstring> TakeBatch(int max, bool sameDomain,
	std::wstring &carry, const std::function<std::wstring()> &next);
unsigned ThreadSeed(unsigned long long tick, int threadNo,
	unsigned long threadId);
// A multi-line server reply as one line of the send log ("a | b | c").
std::wstring OneLine(const std::wstring &text);
// Empty HELO -> the domain of the sender, then "localhost".
std::string HeloOrDefault(const std::string &helo, const std::string &from);

// Counts are usable entries: a random list -> its size, else 1 when an item
// is selected.
struct CampaignInput {
	std::wstring timeout, threads, rcptFrom, rcptTo, pauseEvery, pauseMinutes;
	std::wstring helo;
	bool pause, mxMode, autoMx;
	int fromNames, fromAddresses, subjects, encodings, mxSelected;
	int headersChecked, messagesChecked, accounts, testRecipient;
	bool encodingUsed; // 1.0.11: a checked template has {%ENCODING%} (default true)
	CampaignInput();
};

enum Issue {
	IssTimeout, IssThreads, IssRecipients, IssPause, IssFromNames,
	IssFromAddresses, IssSubjects, IssEncodings, IssMx, IssHeaders,
	IssMessages, IssAccounts, IssTestRecipient, IssHelo
};

enum CheckKind { KindStart, KindTest, KindPreview };

std::vector<Issue> CheckCampaign(const CampaignInput &in, CheckKind kind);

// 1.0.11: the text has the macro {%name%} (exact name, as the engine reads it).
bool UsesMacro(const std::wstring &text, const std::wstring &name);

// 1.0.9: a line of the proxy list: "host:port" or "host:port:login:password"
// (spaces around allowed); no host, no port 1-65535, a space or a "<" in the
// host - not a proxy (an empty line or an HTML page is no list).
bool ProxyLineValid(const std::string &line);
// The first three digits of a reply ("421 ..." -> 421), 0 when none.
int ReplyCode(const std::string &reply);
// May the recipient be tried again later ("Resume")? A 4xx to RCPT or in the
// reply that stopped the dialog; a network failure before the body went. A
// 5xx or a break after the body went (the letter may have arrived) - no.
bool IsTemporary(bool network, bool dataSent, int rcptCode,
	const std::string &reply);

} // namespace sendlogic

#endif
