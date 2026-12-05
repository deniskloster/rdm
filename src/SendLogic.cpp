// ---------------------------------------------------------------------------
// SendLogic - see SendLogic.h.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#include "SendLogic.h"
#include <cstdlib>

namespace sendlogic {

PauseGate::PauseGate() : enabled_(false), every_(0), minutes_(0), nextAt_(0),
	until_(0), notice_(false) {
}

void PauseGate::Configure(bool enabled, int everyN, int minutes) {
	std::lock_guard<std::mutex> lock(m_);
	enabled_ = enabled && everyN > 0 && minutes > 0;
	every_ = everyN;
	minutes_ = minutes;
	nextAt_ = everyN;
	until_ = 0;
	notice_ = false;
}

int PauseGate::OnProcessed(long long processed, unsigned long long nowMs) {
	std::lock_guard<std::mutex> lock(m_);
	if (!enabled_ || processed < nextAt_)
		return 0;
	if (nowMs < until_) {
		// Letters that were already on their way when the pause began count
		// for the next block; they do not start a pause of their own.
		while (nextAt_ <= processed)
			nextAt_ += every_;
		return 0;
	}
	unsigned long long end = nowMs + (unsigned long long)minutes_ * 60000ULL;
	if (end > until_)
		until_ = end;
	while (nextAt_ <= processed)
		nextAt_ += every_;
	notice_ = true;
	return minutes_;
}

void PauseGate::Freeze(int minutes, unsigned long long nowMs) {
	std::lock_guard<std::mutex> lock(m_);
	if (minutes <= 0)
		return;
	unsigned long long end = nowMs + (unsigned long long)minutes * 60000ULL;
	if (end > until_)
		until_ = end;
	notice_ = true;
}

long long PauseGate::RemainingMs(unsigned long long nowMs) const {
	std::lock_guard<std::mutex> lock(m_);
	return until_ > nowMs ? (long long)(until_ - nowMs) : 0;
}

bool PauseGate::TakeEndNotice(unsigned long long nowMs) {
	std::lock_guard<std::mutex> lock(m_);
	if (!notice_ || nowMs < until_)
		return false;
	notice_ = false;
	return true;
}

namespace {

std::wstring Trim(const std::wstring &s) {
	size_t a = 0, b = s.size();
	while (a < b && (s[a] == L' ' || s[a] == L'\t'))
		a++;
	while (b > a && (s[b - 1] == L' ' || s[b - 1] == L'\t'))
		b--;
	return s.substr(a, b - a);
}

std::string Trim(const std::string &s) {
	size_t a = 0, b = s.size();
	while (a < b && (s[a] == ' ' || s[a] == '\t'))
		a++;
	while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t'))
		b--;
	return s.substr(a, b - a);
}

bool Number(const std::wstring &text, long long &value) {
	std::wstring s = Trim(text);
	if (s.empty() || s.size() > 12)
		return false;
	value = 0;
	for (size_t i = 0; i < s.size(); i++) {
		if (s[i] < L'0' || s[i] > L'9')
			return false;
		value = value * 10 + (s[i] - L'0');
	}
	return true;
}

bool InRange(const std::wstring &text, long long lo, long long hi) {
	long long v;
	return Number(text, v) && v >= lo && v <= hi;
}

} // namespace

std::wstring RecipientDomain(const std::wstring &line) {
	std::wstring address = line.substr(0, line.find(L';'));
	address = Trim(address);
	size_t at = address.rfind(L'@');
	if (at == std::wstring::npos)
		return std::wstring();
	std::wstring d = address.substr(at + 1);
	for (size_t i = 0; i < d.size(); i++)
		if (d[i] >= L'A' && d[i] <= L'Z')
			d[i] = (wchar_t)(d[i] - L'A' + L'a');
	return d;
}

std::vector<std::wstring> TakeBatch(int max, bool sameDomain,
	std::wstring &carry, const std::function<std::wstring()> &next) {
	std::vector<std::wstring> batch;
	if (!carry.empty()) {
		batch.push_back(carry);
		carry.clear();
	}
	while ((int)batch.size() < max) {
		std::wstring r = next();
		if (r.empty())
			break;
		if (sameDomain && !batch.empty() &&
			RecipientDomain(r) != RecipientDomain(batch[0])) {
			carry = r;
			break;
		}
		batch.push_back(r);
	}
	return batch;
}

unsigned ThreadSeed(unsigned long long tick, int threadNo,
	unsigned long threadId) {
	unsigned long long x = tick ^ ((unsigned long long)threadNo *
		0x9E3779B97F4A7C15ULL) ^ ((unsigned long long)threadId *
		0xBF58476D1CE4E5B9ULL);
	x ^= x >> 30;
	x *= 0xBF58476D1CE4E5B9ULL;
	x ^= x >> 27;
	x *= 0x94D049BB133111EBULL;
	x ^= x >> 31;
	return (unsigned)(x ^ (x >> 32));
}

std::wstring OneLine(const std::wstring &text) {
	std::wstring out;
	for (size_t i = 0; i < text.size(); i++) {
		wchar_t c = text[i];
		if (c == L'\r' || c == L'\n') {
			if (c == L'\r' && i + 1 < text.size() && text[i + 1] == L'\n')
				i++;
			out += L" | ";
		}
		else
			out += c;
	}
	return out;
}

std::string HeloOrDefault(const std::string &helo, const std::string &from) {
	std::string h = Trim(helo);
	if (!h.empty())
		return h;
	size_t at = from.rfind('@');
	if (at != std::string::npos) {
		std::string d = Trim(from.substr(at + 1));
		while (!d.empty() && (d[d.size() - 1] == '>' || d[d.size() - 1] == ' '))
			d.erase(d.size() - 1);
		if (!d.empty())
			return d;
	}
	return "localhost";
}

CampaignInput::CampaignInput() : pause(false), mxMode(false), autoMx(false),
	fromNames(0), fromAddresses(0), subjects(0), encodings(0), mxSelected(-1),
	headersChecked(0), messagesChecked(0), accounts(0), testRecipient(-1),
	encodingUsed(true) {
}

bool UsesMacro(const std::wstring &text, const std::wstring &name) {
	return !name.empty() && text.find(L"{%" + name + L"%}") != std::wstring::npos;
}

std::vector<Issue> CheckCampaign(const CampaignInput &in, CheckKind kind) {
	std::vector<Issue> out;
	bool send = kind != KindPreview;
	if (send && !InRange(in.timeout, 1000, 600000))
		out.push_back(IssTimeout);
	if (kind == KindStart) {
		if (!InRange(in.threads, 1, 1000))
			out.push_back(IssThreads);
		long long from = 0, to = 0;
		if (!Number(in.rcptFrom, from) || !Number(in.rcptTo, to) || from < 1 ||
			from > to || to > 1000)
			out.push_back(IssRecipients);
		if (in.pause && (!InRange(in.pauseEvery, 1, 100000000) ||
			!InRange(in.pauseMinutes, 1, 100000)))
			out.push_back(IssPause);
	}
	if (in.fromNames < 1)
		out.push_back(IssFromNames);
	if (in.fromAddresses < 1)
		out.push_back(IssFromAddresses);
	if (in.subjects < 1)
		out.push_back(IssSubjects);
	if (in.encodingUsed && in.encodings < 1)
		out.push_back(IssEncodings);
	if (send) {
		if (in.mxMode && !in.autoMx && in.mxSelected < 0)
			out.push_back(IssMx);
		if (!in.mxMode && in.accounts < 1)
			out.push_back(IssAccounts);
		for (size_t i = 0; i < in.helo.size(); i++)
			if (in.helo[i] < 32 || in.helo[i] > 126) {
				out.push_back(IssHelo);
				break;
			}
	}
	if (kind == KindTest && in.testRecipient < 0)
		out.push_back(IssTestRecipient);
	if (in.headersChecked < 1 || in.headersChecked > 9)
		out.push_back(IssHeaders);
	if (in.messagesChecked > 9)
		out.push_back(IssMessages);
	return out;
}

// ---- 1.0.9 ----
bool ProxyLineValid(const std::string &line) {
	size_t a = line.find_first_not_of(" \t");
	if (a == std::string::npos)
		return false;
	size_t b = line.find_last_not_of(" \t\r");
	std::string s = line.substr(a, b - a + 1);
	size_t colon = s.find(':');
	if (colon == std::string::npos || colon == 0)
		return false;
	std::string host = s.substr(0, colon);
	if (host.find_first_of(" \t<>\"") != std::string::npos)
		return false;
	size_t end = s.find(':', colon + 1);
	std::string port = s.substr(colon + 1, end == std::string::npos ?
		std::string::npos : end - colon - 1);
	if (port.empty() || port.size() > 5 ||
		port.find_first_not_of("0123456789") != std::string::npos)
		return false;
	long p = std::atol(port.c_str());
	return p >= 1 && p <= 65535;
}

int ReplyCode(const std::string &reply) {
	size_t i = reply.find_first_not_of(" \t");
	if (i == std::string::npos || i + 3 > reply.size())
		return 0;
	for (size_t k = i; k < i + 3; k++)
		if (reply[k] < '0' || reply[k] > '9')
			return 0;
	return (reply[i] - '0') * 100 + (reply[i + 1] - '0') * 10 + (reply[i + 2] - '0');
}

bool IsTemporary(bool network, bool dataSent, int rcptCode,
	const std::string &reply) {
	if (rcptCode >= 400 && rcptCode < 500)
		return true;
	if (rcptCode >= 500)
		return false;
	int code = ReplyCode(reply);
	if (code >= 400 && code < 500)
		return true;
	if (code >= 500)
		return false;
	return network && !dataSent;
}

} // namespace sendlogic
