// ---------------------------------------------------------------------------
// Dkim - DKIM signing, keys and DNS records. See Dkim.h.
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#include "Dkim.h"

#include <cctype>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <stdint.h>

#ifdef _WIN32
#include <windows.h>
#include <bcrypt.h>
#include <wincrypt.h>
#include <windns.h>
#endif

namespace dkim {

namespace {

inline bool IsWsp(char c) {
	return c == ' ' || c == '\t';
}

std::string Lower(const std::string &s) {
	std::string out(s);
	for (size_t i = 0; i < out.size(); i++)
		out[i] = (char)tolower((unsigned char)out[i]);
	return out;
}

std::string Trim(const std::string &s) {
	size_t a = 0, b = s.size();
	while (a < b && (IsWsp(s[a]) || s[a] == '\r' || s[a] == '\n'))
		a++;
	while (b > a && (IsWsp(s[b - 1]) || s[b - 1] == '\r' || s[b - 1] == '\n'))
		b--;
	return s.substr(a, b - a);
}

// One header field, raw text without the final CRLF (may contain folding).
struct Field {
	std::string name; // lower case
	std::string raw;
};

void SplitMessage(const std::string &message, std::string &headers,
	std::string &body) {
	size_t pos = message.find("\r\n\r\n");
	if (pos == std::string::npos) {
		headers = message;
		body.clear();
	}
	else {
		headers = message.substr(0, pos + 2); // keep the last header's CRLF
		body = message.substr(pos + 4);
	}
}

std::vector<Field> ParseFields(const std::string &headers) {
	std::vector<Field> fields;
	size_t i = 0, n = headers.size();
	while (i < n) {
		size_t end = headers.find("\r\n", i);
		if (end == std::string::npos)
			end = n;
		std::string line = headers.substr(i, end - i);
		if (!line.empty() && IsWsp(line[0]) && !fields.empty())
			fields.back().raw += "\r\n" + line;
		else if (!line.empty()) {
			Field f;
			f.raw = line;
			size_t colon = line.find(':');
			f.name = Lower(Trim(colon == std::string::npos ? line :
				line.substr(0, colon)));
			fields.push_back(f);
		}
		i = end + 2;
	}
	return fields;
}

// Header fields signed when present, in this order.
const char *kSignedHeaders[] = {"from", "sender", "reply-to", "subject", "date",
	"message-id", "to", "cc", "mime-version", "content-type",
	"content-transfer-encoding", "in-reply-to", "references", "list-id",
	"list-unsubscribe", "list-unsubscribe-post", "feedback-id"};

// Removes the value of the b= tag (keeps "b=").
std::string StripB(const std::string &value) {
	size_t i = 0;
	while (i < value.size()) {
		// find a tag start: beginning or after ';'
		size_t tagStart = i;
		while (tagStart < value.size() && (IsWsp(value[tagStart]) ||
			value[tagStart] == '\r' || value[tagStart] == '\n'))
			tagStart++;
		size_t eq = value.find('=', tagStart);
		size_t semi = value.find(';', tagStart);
		if (eq == std::string::npos)
			break;
		if (semi != std::string::npos && semi < eq) {
			i = semi + 1;
			continue;
		}
		std::string tag = Trim(value.substr(tagStart, eq - tagStart));
		size_t valueEnd = semi == std::string::npos ? value.size() : semi;
		if (tag == "b")
			return value.substr(0, eq + 1) + value.substr(valueEnd);
		if (semi == std::string::npos)
			break;
		i = semi + 1;
	}
	return value;
}

std::string RemoveWsp(const std::string &s) {
	std::string out;
	for (size_t i = 0; i < s.size(); i++)
		if (!IsWsp(s[i]) && s[i] != '\r' && s[i] != '\n')
			out += s[i];
	return out;
}

std::string Fold(const std::string &data, size_t width) {
	std::string out;
	for (size_t i = 0; i < data.size(); i += width) {
		if (i)
			out += "\r\n\t";
		out += data.substr(i, width);
	}
	return out;
}

} // namespace

// ---- text helpers ----------------------------------------------------------

std::string NormalizeCrlf(const std::string &message) {
	std::string out;
	out.reserve(message.size() + message.size() / 50);
	for (size_t i = 0; i < message.size(); i++) {
		char c = message[i];
		if (c == '\r') {
			out += "\r\n";
			if (i + 1 < message.size() && message[i + 1] == '\n')
				i++;
		}
		else if (c == '\n')
			out += "\r\n";
		else
			out += c;
	}
	return out;
}

std::string DotStuff(const std::string &message) {
	std::string out;
	out.reserve(message.size() + 16);
	bool lineStart = true;
	for (size_t i = 0; i < message.size(); i++) {
		if (lineStart && message[i] == '.')
			out += '.';
		out += message[i];
		lineStart = message[i] == '\n';
	}
	return out;
}

std::string RelaxedBody(const std::string &body) {
	std::string out;
	out.reserve(body.size());
	size_t i = 0, n = body.size();
	while (i < n) {
		size_t end = body.find("\r\n", i);
		bool hasCrlf = end != std::string::npos;
		if (!hasCrlf)
			end = n;
		// reduce WSP runs to one SP, drop WSP at the end of the line
		std::string line;
		bool inWsp = false;
		for (size_t k = i; k < end; k++) {
			if (IsWsp(body[k]))
				inWsp = true;
			else {
				if (inWsp)
					line += ' ';
				inWsp = false;
				line += body[k];
			}
		}
		out += line;
		out += "\r\n";
		i = hasCrlf ? end + 2 : n;
	}
	// drop empty lines at the end of the body
	while (out.size() >= 4 && out.compare(out.size() - 4, 4, "\r\n\r\n") == 0)
		out.erase(out.size() - 2);
	if (out == "\r\n")
		out.clear();
	return out;
}

std::string RelaxedHeader(const std::string &field) {
	size_t colon = field.find(':');
	std::string name = colon == std::string::npos ? field : field.substr(0, colon);
	std::string value = colon == std::string::npos ? "" : field.substr(colon + 1);
	// unfold
	std::string unfolded;
	for (size_t i = 0; i < value.size(); i++) {
		if (value[i] == '\r' && i + 1 < value.size() && value[i + 1] == '\n') {
			i++;
			continue;
		}
		unfolded += value[i];
	}
	// WSP runs -> one SP, trim both ends
	std::string v;
	bool inWsp = false;
	for (size_t i = 0; i < unfolded.size(); i++) {
		if (IsWsp(unfolded[i]))
			inWsp = true;
		else {
			if (inWsp && !v.empty())
				v += ' ';
			inWsp = false;
			v += unfolded[i];
		}
	}
	std::string n = name;
	while (!n.empty() && IsWsp(n[n.size() - 1]))
		n.erase(n.size() - 1);
	return Lower(n) + ":" + v + "\r\n";
}

std::string Base64Encode(const std::string &data) {
	static const char *abc =
		"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
	std::string out;
	out.reserve((data.size() + 2) / 3 * 4);
	size_t i = 0;
	while (i + 2 < data.size()) {
		uint32_t v = ((uint8_t)data[i] << 16) | ((uint8_t)data[i + 1] << 8) |
			(uint8_t)data[i + 2];
		out += abc[(v >> 18) & 63];
		out += abc[(v >> 12) & 63];
		out += abc[(v >> 6) & 63];
		out += abc[v & 63];
		i += 3;
	}
	if (i + 1 == data.size()) {
		uint32_t v = (uint8_t)data[i] << 16;
		out += abc[(v >> 18) & 63];
		out += abc[(v >> 12) & 63];
		out += "==";
	}
	else if (i + 2 == data.size()) {
		uint32_t v = ((uint8_t)data[i] << 16) | ((uint8_t)data[i + 1] << 8);
		out += abc[(v >> 18) & 63];
		out += abc[(v >> 12) & 63];
		out += abc[(v >> 6) & 63];
		out += '=';
	}
	return out;
}

bool Base64Decode(const std::string &text, std::string &data) {
	data.clear();
	uint32_t acc = 0;
	int bits = 0;
	for (size_t i = 0; i < text.size(); i++) {
		char c = text[i];
		int v;
		if (c >= 'A' && c <= 'Z')
			v = c - 'A';
		else if (c >= 'a' && c <= 'z')
			v = c - 'a' + 26;
		else if (c >= '0' && c <= '9')
			v = c - '0' + 52;
		else if (c == '+')
			v = 62;
		else if (c == '/')
			v = 63;
		else if (c == '=' || c == ' ' || c == '\t' || c == '\r' || c == '\n')
			continue;
		else
			return false;
		acc = (acc << 6) | (uint32_t)v;
		bits += 6;
		if (bits >= 8) {
			bits -= 8;
			data += (char)((acc >> bits) & 0xFF);
		}
	}
	return true;
}

// ---- signing ---------------------------------------------------------------

// SHA-256 digest, platform specific (CNG on Windows).
bool Sha256(const std::string &data, std::string &digest);

namespace {

bool BuildHashInput(const std::vector<Field> &fields,
	const std::vector<std::string> &signedNames, const std::string &dkimField,
	std::string &input) {
	// Instances of a repeated header are used from the bottom up.
	std::vector<int> used(fields.size(), 0);
	input.clear();
	for (size_t k = 0; k < signedNames.size(); k++) {
		for (size_t j = fields.size(); j-- > 0;) {
			if (!used[j] && fields[j].name == signedNames[k]) {
				used[j] = 1;
				input += RelaxedHeader(fields[j].raw);
				break;
			}
		}
		// a name without an instance (over-signing) adds nothing
	}
	std::string canon = RelaxedHeader(dkimField);
	input += canon.substr(0, canon.size() - 2); // no CRLF after DKIM-Signature
	return true;
}

} // namespace

bool Sign(const Key &key, const SignOptions &options, const std::string &message,
	std::string &signatureHeader, std::string &error) {
	if (!key.IsLoaded()) {
		error = "private key is not loaded";
		return false;
	}
	if (options.domain.empty() || options.selector.empty()) {
		error = "domain or selector is empty";
		return false;
	}
	std::string headers, body;
	SplitMessage(message, headers, body);
	std::vector<Field> fields = ParseFields(headers);

	std::vector<std::string> names;
	for (size_t i = 0; i < sizeof(kSignedHeaders) / sizeof(kSignedHeaders[0]);
		i++) {
		for (size_t j = 0; j < fields.size(); j++)
			if (fields[j].name == kSignedHeaders[i])
				names.push_back(fields[j].name);
	}
	bool hasFrom = false;
	for (size_t i = 0; i < names.size(); i++)
		if (names[i] == "from")
			hasFrom = true;
	if (!hasFrom) {
		error = "message has no From header";
		return false;
	}
	names.push_back("from"); // over-sign From: nobody can add a second one

	std::string bodyHash;
	if (!Sha256(RelaxedBody(body), bodyHash)) {
		error = "SHA-256 failed";
		return false;
	}
	std::string h;
	for (size_t i = 0; i < names.size(); i++)
		h += (i ? ":" : "") + names[i];

	long long t = options.timestamp ? options.timestamp : (long long)time(NULL);
	char ts[32];
	snprintf(ts, sizeof(ts), "%lld", t);

	std::string value = " v=1; a=rsa-sha256; c=relaxed/relaxed; d=" +
		Lower(options.domain) + "; s=" + options.selector + ";\r\n\tt=" + ts +
		"; h=" + h + ";\r\n\tbh=" + Base64Encode(bodyHash) + ";\r\n\tb=";

	std::string input;
	BuildHashInput(fields, names, "DKIM-Signature:" + value, input);
	std::string signature;
	if (!key.SignSha256(input, signature, error))
		return false;
	signatureHeader = "DKIM-Signature:" + value +
		Fold(Base64Encode(signature), 72) + "\r\n";
	return true;
}

bool Verify(const Key &key, const std::string &signedMessage, std::string &error)
{
	std::string headers, body;
	SplitMessage(signedMessage, headers, body);
	std::vector<Field> fields = ParseFields(headers);
	size_t sig = fields.size();
	for (size_t i = 0; i < fields.size(); i++)
		if (fields[i].name == "dkim-signature") {
			sig = i;
			break;
		}
	if (sig == fields.size()) {
		error = "no DKIM-Signature header";
		return false;
	}
	std::string raw = fields[sig].raw;
	std::string value = raw.substr(raw.find(':') + 1);
	std::string bh = RemoveWsp(TxtTag(value, "bh"));
	std::string b = RemoveWsp(TxtTag(value, "b"));
	std::string hList = RemoveWsp(TxtTag(value, "h"));
	std::string bodyHash;
	if (!Sha256(RelaxedBody(body), bodyHash) || Base64Encode(bodyHash) != bh) {
		error = "body hash does not match";
		return false;
	}
	std::vector<std::string> names;
	size_t start = 0;
	while (start <= hList.size()) {
		size_t colon = hList.find(':', start);
		if (colon == std::string::npos)
			colon = hList.size();
		names.push_back(Lower(hList.substr(start, colon - start)));
		start = colon + 1;
	}
	std::vector<Field> others;
	for (size_t i = 0; i < fields.size(); i++)
		if (i != sig)
			others.push_back(fields[i]);
	std::string input;
	BuildHashInput(others, names, StripB(raw), input);
	std::string signature;
	if (!Base64Decode(b, signature) || !key.VerifySha256(input, signature)) {
		error = "signature does not match";
		return false;
	}
	return true;
}

// ---- DNS records -----------------------------------------------------------

std::string DkimTxtValue(const std::string &publicKeyBase64) {
	return "v=DKIM1; k=rsa; p=" + publicKeyBase64;
}

std::string QuoteTxt(const std::string &value) {
	std::string out;
	for (size_t i = 0; i < value.size(); i += 255) {
		if (i)
			out += " ";
		out += "\"" + value.substr(i, 255) + "\"";
	}
	return out;
}

std::string DmarcTxtValue(const DmarcOptions &o) {
	std::string policy = o.policy.empty() ? "none" : o.policy;
	std::string out = "v=DMARC1; p=" + policy;
	if (!o.subdomainPolicy.empty() && o.subdomainPolicy != policy)
		out += "; sp=" + o.subdomainPolicy;
	if (o.percent > 0 && o.percent < 100) {
		char buf[16];
		snprintf(buf, sizeof(buf), "%d", o.percent);
		out += std::string("; pct=") + buf;
	}
	struct Uri {
		static std::string List(const std::string &emails) {
			std::string out, item;
			for (size_t i = 0; i <= emails.size(); i++) {
				if (i == emails.size() || emails[i] == ',' || emails[i] == ';' ||
					emails[i] == ' ') {
					item = Trim(item);
					if (!item.empty()) {
						if (Lower(item).compare(0, 7, "mailto:") != 0)
							item = "mailto:" + item;
						out += (out.empty() ? "" : ",") + item;
					}
					item.clear();
				}
				else
					item += emails[i];
			}
			return out;
		}
	};
	std::string rua = Uri::List(o.rua), ruf = Uri::List(o.ruf);
	if (!rua.empty())
		out += "; rua=" + rua;
	if (!ruf.empty())
		out += "; ruf=" + ruf + "; fo=1";
	out += std::string("; adkim=") + (o.strictDkim ? "s" : "r");
	out += std::string("; aspf=") + (o.strictSpf ? "s" : "r");
	return out;
}

std::string FromDomain(const std::string &message) {
	std::string headers, body;
	SplitMessage(message, headers, body);
	std::vector<Field> fields = ParseFields(headers);
	for (size_t i = 0; i < fields.size(); i++) {
		if (fields[i].name != "from")
			continue;
		std::string value = fields[i].raw.substr(fields[i].raw.find(':') + 1);
		size_t open = value.rfind('<');
		std::string address;
		if (open != std::string::npos) {
			size_t close = value.find('>', open);
			address = value.substr(open + 1, close == std::string::npos ?
				std::string::npos : close - open - 1);
		}
		else {
			size_t at = value.find('@');
			if (at == std::string::npos)
				return "";
			size_t a = at, b = at;
			while (a > 0 && !IsWsp(value[a - 1]) && value[a - 1] != '\n' &&
				value[a - 1] != '\r' && value[a - 1] != ',')
				a--;
			while (b < value.size() && !IsWsp(value[b]) && value[b] != '\r' &&
				value[b] != '\n' && value[b] != ',' && value[b] != '(')
				b++;
			address = value.substr(a, b - a);
		}
		size_t at = address.rfind('@');
		if (at == std::string::npos)
			return "";
		return Lower(Trim(address.substr(at + 1)));
	}
	return "";
}

std::string TxtTag(const std::string &record, const std::string &tag) {
	size_t i = 0;
	while (i < record.size()) {
		size_t semi = record.find(';', i);
		if (semi == std::string::npos)
			semi = record.size();
		std::string part = record.substr(i, semi - i);
		size_t eq = part.find('=');
		if (eq != std::string::npos && Lower(Trim(part.substr(0, eq))) == tag)
			return Trim(part.substr(eq + 1));
		i = semi + 1;
	}
	return "";
}

// ---- Helpers for managing keys of many domains --------------------------

bool IsValidDomain(const std::string &domain) {
	if (domain.empty() || domain.size() > 253)
		return false;
	size_t start = 0;
	int labels = 0;
	std::string last;
	while (start <= domain.size()) {
		size_t dot = domain.find('.', start);
		if (dot == std::string::npos)
			dot = domain.size();
		std::string label = domain.substr(start, dot - start);
		if (label.empty() || label.size() > 63 || label[0] == '-' ||
			label[label.size() - 1] == '-')
			return false;
		for (size_t i = 0; i < label.size(); i++) {
			unsigned char c = (unsigned char)label[i];
			if (!(isalnum(c) || c == '-') || c > 127)
				return false;
		}
		last = label;
		labels++;
		start = dot + 1;
	}
	if (labels < 2)
		return false;
	if (last.compare(0, 4, "xn--") == 0)
		return last.size() > 4;
	if (last.size() < 2)
		return false;
	for (size_t i = 0; i < last.size(); i++)
		if (!isalpha((unsigned char)last[i]))
			return false;
	return true;
}

std::vector<std::string> ExtractDomains(const std::string &text) {
	static const char *kSeparators = " \t\r\n,;:<>\"'()[]{}|=/?#&!*\\";
	std::vector<std::string> found;
	size_t i = 0;
	while (i < text.size()) {
		size_t start = text.find_first_not_of(kSeparators, i);
		if (start == std::string::npos)
			break;
		size_t end = text.find_first_of(kSeparators, start);
		if (end == std::string::npos)
			end = text.size();
		std::string token = Lower(text.substr(start, end - start));
		i = end;
		size_t at = token.rfind('@');
		if (at != std::string::npos)
			token = token.substr(at + 1);
		while (!token.empty() && token[token.size() - 1] == '.')
			token.erase(token.size() - 1);
		if (!IsValidDomain(token))
			continue;
		bool seen = false;
		for (size_t k = 0; k < found.size() && !seen; k++)
			seen = found[k] == token;
		if (!seen)
			found.push_back(token);
	}
	return found;
}

std::string RtfPlainText(const std::string &text) {
	if (text.compare(0, 5, "{\\rtf") != 0)
		return text;
	std::string out;
	std::vector<bool> skip(1, false); // per open group: is it hidden?
	size_t i = 0, n = text.size();
	while (i < n) {
		char c = text[i];
		if (c == '{') {
			bool hidden = skip.back();
			if (!hidden && i + 1 < n && text[i + 1] == '\\') {
				size_t k = i + 2;
				while (k < n && isalpha((unsigned char)text[k]))
					k++;
				std::string word = text.substr(i + 2, k - i - 2);
				hidden = text[i + 2] == '*' || word == "fonttbl" ||
					word == "colortbl" || word == "stylesheet" || word == "info" ||
					word == "pict";
			}
			skip.push_back(hidden);
			i++;
		}
		else if (c == '}') {
			if (skip.size() > 1)
				skip.pop_back();
			i++;
		}
		else if (c == '\\' && i + 1 < n) {
			char d = text[i + 1];
			if (isalpha((unsigned char)d)) {
				size_t k = i + 1;
				while (k < n && isalpha((unsigned char)text[k]))
					k++;
				std::string word = text.substr(i + 1, k - i - 1);
				if (k < n && (text[k] == '-' || isdigit((unsigned char)text[k]))) {
					k++;
					while (k < n && isdigit((unsigned char)text[k]))
						k++;
				}
				if (k < n && text[k] == ' ')
					k++;
				if (!skip.back()) {
					if (word == "par" || word == "line")
						out += '\n';
					else if (word == "tab")
						out += '\t';
				}
				i = k;
			}
			else if (d == '\'' && i + 3 < n) {
				int value = 0;
				for (int h = 2; h < 4; h++) {
					char x = (char)tolower((unsigned char)text[i + h]);
					value = value * 16 + (isdigit((unsigned char)x) ? x - '0' :
						(x >= 'a' && x <= 'f' ? x - 'a' + 10 : 0));
				}
				if (!skip.back())
					out += (char)value;
				i += 4;
			}
			else {
				if (!skip.back() && (d == '\\' || d == '{' || d == '}'))
					out += d;
				else if (!skip.back() && d == '~')
					out += ' ';
				i += 2;
			}
		}
		else {
			if (!skip.back() && c != '\r' && c != '\n')
				out += c;
			i++;
		}
	}
	return out;
}

bool IsValidSelector(const std::string &selector) {
	if (selector.empty() || selector.size() > 63)
		return false;
	for (size_t i = 0; i < selector.size(); i++) {
		unsigned char c = (unsigned char)selector[i];
		if (!(isalnum(c) || c == '-' || c == '_' || c == '.') || c > 127)
			return false;
	}
	return true;
}

RecordState DkimRecordState(const std::vector<std::string> &records,
	const std::string &publicKeyBase64) {
	RecordState state = RecordMissing;
	for (size_t i = 0; i < records.size(); i++) {
		const std::string &r = records[i];
		bool dkim = Lower(Trim(TxtTag(r, "v"))) == "dkim1" ||
			r.find("p=") != std::string::npos;
		if (!dkim)
			continue;
		std::string p = TxtTag(r, "p");
		std::string compact;
		for (size_t k = 0; k < p.size(); k++)
			if (!isspace((unsigned char)p[k]))
				compact += p[k];
		if (!compact.empty() && compact == publicKeyBase64)
			return RecordOk;
		state = RecordMismatch;
	}
	return state;
}

RecordState DmarcRecordState(const std::vector<std::string> &records) {
	for (size_t i = 0; i < records.size(); i++)
		if (Lower(Trim(records[i])).compare(0, 8, "v=dmarc1") == 0)
			return RecordOk;
	return RecordMissing;
}

RecordState SpfRecordState(const std::vector<std::string> &records) {
	for (size_t i = 0; i < records.size(); i++) {
		std::string r = Lower(Trim(records[i]));
		if (r == "v=spf1" || r.compare(0, 7, "v=spf1 ") == 0)
			return RecordOk;
	}
	return RecordMissing;
}

// ---- Windows: CNG keys, SHA-256, DNS ---------------------------------------

#ifdef _WIN32

namespace {

BCRYPT_ALG_HANDLE g_rsa = NULL;
BCRYPT_ALG_HANDLE g_sha = NULL;
INIT_ONCE g_once = INIT_ONCE_STATIC_INIT;

BOOL CALLBACK OpenProviders(PINIT_ONCE, PVOID, PVOID *) {
	if (BCryptOpenAlgorithmProvider(&g_rsa, BCRYPT_RSA_ALGORITHM, NULL, 0) != 0)
		g_rsa = NULL;
	if (BCryptOpenAlgorithmProvider(&g_sha, BCRYPT_SHA256_ALGORITHM, NULL,
		0) != 0)
		g_sha = NULL;
	return TRUE;
}

bool Providers() {
	InitOnceExecuteOnce(&g_once, OpenProviders, NULL, NULL);
	return g_rsa != NULL && g_sha != NULL;
}

} // namespace

bool Sha256(const std::string &data, std::string &digest) {
	if (!Providers())
		return false;
	BCRYPT_HASH_HANDLE hash = NULL;
	if (BCryptCreateHash(g_sha, &hash, NULL, 0, NULL, 0, 0) != 0)
		return false;
	unsigned char out[32];
	bool ok = BCryptHashData(hash, (PUCHAR)data.data(), (ULONG)data.size(),
		0) == 0 && BCryptFinishHash(hash, out, sizeof(out), 0) == 0;
	BCryptDestroyHash(hash);
	if (ok)
		digest.assign((const char*)out, sizeof(out));
	return ok;
}

namespace {

bool PemToDer(const std::string &pem, std::string &der, std::string &label) {
	size_t begin = pem.find("-----BEGIN ");
	if (begin == std::string::npos)
		return Base64Decode(pem, der) && !der.empty();
	size_t labelEnd = pem.find("-----", begin + 11);
	if (labelEnd == std::string::npos)
		return false;
	label = pem.substr(begin + 11, labelEnd - begin - 11);
	size_t bodyStart = labelEnd + 5;
	size_t end = pem.find("-----END ", bodyStart);
	if (end == std::string::npos)
		return false;
	return Base64Decode(pem.substr(bodyStart, end - bodyStart), der) &&
		!der.empty();
}

std::string ToPem(const std::string &der, const char *label) {
	std::string out = std::string("-----BEGIN ") + label + "-----\r\n";
	std::string b64 = Base64Encode(der);
	for (size_t i = 0; i < b64.size(); i += 64)
		out += b64.substr(i, 64) + "\r\n";
	out += std::string("-----END ") + label + "-----\r\n";
	return out;
}

bool ExportBlob(BCRYPT_KEY_HANDLE key, LPCWSTR type, std::string &blob) {
	ULONG size = 0;
	if (BCryptExportKey(key, NULL, type, NULL, 0, &size, 0) != 0)
		return false;
	blob.resize(size);
	return BCryptExportKey(key, NULL, type, (PUCHAR)&blob[0], size, &size,
		0) == 0;
}

bool Encode(LPCSTR structType, const void *data, std::string &der) {
	BYTE *out = NULL;
	DWORD size = 0;
	if (!CryptEncodeObjectEx(X509_ASN_ENCODING | PKCS_7_ASN_ENCODING,
		structType, data, CRYPT_ENCODE_ALLOC_FLAG, NULL, &out, &size))
		return false;
	der.assign((const char*)out, size);
	LocalFree(out);
	return true;
}

bool Decode(LPCSTR structType, const std::string &der, std::string &out) {
	BYTE *buffer = NULL;
	DWORD size = 0;
	if (!CryptDecodeObjectEx(X509_ASN_ENCODING | PKCS_7_ASN_ENCODING,
		structType, (const BYTE*)der.data(), (DWORD)der.size(),
		CRYPT_DECODE_ALLOC_FLAG, NULL, &buffer, &size))
		return false;
	out.assign((const char*)buffer, size);
	LocalFree(buffer);
	return true;
}

} // namespace

Key::Key() : key_(NULL), lock_(new CRITICAL_SECTION), bits_(0) {
	InitializeCriticalSection((CRITICAL_SECTION*)lock_);
}

Key::~Key() {
	Reset();
	DeleteCriticalSection((CRITICAL_SECTION*)lock_);
	delete (CRITICAL_SECTION*)lock_;
}

void Key::Reset() {
	if (key_)
		BCryptDestroyKey((BCRYPT_KEY_HANDLE)key_);
	key_ = NULL;
	bits_ = 0;
}

bool Key::IsLoaded() const {
	return key_ != NULL;
}

int Key::Bits() const {
	return bits_;
}

bool Key::LoadPem(const std::string &pem, std::string &error) {
	Reset();
	if (!Providers()) {
		error = "CNG providers are not available";
		return false;
	}
	std::string der, label;
	if (!PemToDer(pem, der, label)) {
		error = "the key is not a PEM private key";
		return false;
	}
	std::string capiBlob;
	if (!Decode(PKCS_RSA_PRIVATE_KEY, der, capiBlob)) {
		// PKCS#8: unwrap PrivateKeyInfo
		std::string info;
		if (!Decode(PKCS_PRIVATE_KEY_INFO, der, info)) {
			error = "cannot decode the private key (PKCS#1 or PKCS#8 RSA)";
			return false;
		}
		const CRYPT_PRIVATE_KEY_INFO *pki =
			(const CRYPT_PRIVATE_KEY_INFO*)info.data();
		std::string inner((const char*)pki->PrivateKey.pbData,
			pki->PrivateKey.cbData);
		if (!Decode(PKCS_RSA_PRIVATE_KEY, inner, capiBlob)) {
			error = "PKCS#8 key is not RSA";
			return false;
		}
	}
	BCRYPT_KEY_HANDLE key = NULL;
	if (BCryptImportKeyPair(g_rsa, NULL, LEGACY_RSAPRIVATE_BLOB, &key,
		(PUCHAR)capiBlob.data(), (ULONG)capiBlob.size(), 0) != 0) {
		error = "CNG cannot import the key";
		return false;
	}
	key_ = key;
	const RSAPUBKEY *pub = (const RSAPUBKEY*)(capiBlob.data() + sizeof(BLOBHEADER));
	bits_ = (int)pub->bitlen;
	return true;
}

bool Key::Generate(int bits, std::string &error) {
	Reset();
	if (!Providers()) {
		error = "CNG providers are not available";
		return false;
	}
	BCRYPT_KEY_HANDLE key = NULL;
	if (BCryptGenerateKeyPair(g_rsa, &key, (ULONG)bits, 0) != 0 ||
		BCryptFinalizeKeyPair(key, 0) != 0) {
		if (key)
			BCryptDestroyKey(key);
		error = "CNG cannot generate the key";
		return false;
	}
	key_ = key;
	bits_ = bits;
	return true;
}

std::string Key::PrivatePem() const {
	std::string blob, der;
	if (!key_ || !ExportBlob((BCRYPT_KEY_HANDLE)key_, LEGACY_RSAPRIVATE_BLOB,
		blob) || !Encode(PKCS_RSA_PRIVATE_KEY, blob.data(), der))
		return "";
	return ToPem(der, "RSA PRIVATE KEY");
}

std::string Key::PublicKeyBase64() const {
	std::string blob, rsaPublic, spki;
	if (!key_ || !ExportBlob((BCRYPT_KEY_HANDLE)key_, LEGACY_RSAPUBLIC_BLOB,
		blob) || !Encode(RSA_CSP_PUBLICKEYBLOB, blob.data(), rsaPublic))
		return "";
	static BYTE nullParams[] = {0x05, 0x00};
	CERT_PUBLIC_KEY_INFO info;
	memset(&info, 0, sizeof(info));
	info.Algorithm.pszObjId = (LPSTR)szOID_RSA_RSA;
	info.Algorithm.Parameters.cbData = sizeof(nullParams);
	info.Algorithm.Parameters.pbData = nullParams;
	info.PublicKey.cbData = (DWORD)rsaPublic.size();
	info.PublicKey.pbData = (BYTE*)rsaPublic.data();
	info.PublicKey.cUnusedBits = 0;
	if (!Encode(X509_PUBLIC_KEY_INFO, &info, spki))
		return "";
	return Base64Encode(spki);
}

bool Key::SignSha256(const std::string &data, std::string &signature,
	std::string &error) const {
	std::string digest;
	if (!key_ || !Sha256(data, digest)) {
		error = "SHA-256 failed";
		return false;
	}
	BCRYPT_PKCS1_PADDING_INFO padding;
	padding.pszAlgId = BCRYPT_SHA256_ALGORITHM;
	EnterCriticalSection((CRITICAL_SECTION*)lock_);
	ULONG size = 0;
	NTSTATUS status = BCryptSignHash((BCRYPT_KEY_HANDLE)key_, &padding,
		(PUCHAR)digest.data(), (ULONG)digest.size(), NULL, 0, &size,
		BCRYPT_PAD_PKCS1);
	if (status == 0) {
		signature.resize(size);
		status = BCryptSignHash((BCRYPT_KEY_HANDLE)key_, &padding,
			(PUCHAR)digest.data(), (ULONG)digest.size(), (PUCHAR)&signature[0],
			size, &size, BCRYPT_PAD_PKCS1);
		signature.resize(size);
	}
	LeaveCriticalSection((CRITICAL_SECTION*)lock_);
	if (status != 0) {
		error = "RSA signing failed";
		return false;
	}
	return true;
}

bool Key::VerifySha256(const std::string &data, const std::string &signature)
	const {
	std::string digest;
	if (!key_ || !Sha256(data, digest))
		return false;
	BCRYPT_PKCS1_PADDING_INFO padding;
	padding.pszAlgId = BCRYPT_SHA256_ALGORITHM;
	EnterCriticalSection((CRITICAL_SECTION*)lock_);
	NTSTATUS status = BCryptVerifySignature((BCRYPT_KEY_HANDLE)key_, &padding,
		(PUCHAR)digest.data(), (ULONG)digest.size(), (PUCHAR)signature.data(),
		(ULONG)signature.size(), BCRYPT_PAD_PKCS1);
	LeaveCriticalSection((CRITICAL_SECTION*)lock_);
	return status == 0;
}

bool LookupTxt(const std::string &name, std::vector<std::string> &records,
	std::string &error) {
	records.clear();
	PDNS_RECORDA result = NULL;
	DNS_STATUS status = DnsQuery_A(name.c_str(), DNS_TYPE_TEXT,
		DNS_QUERY_STANDARD | DNS_QUERY_BYPASS_CACHE, NULL, (PDNS_RECORD*)&result,
		NULL);
	if (status != 0) {
		char buf[64];
		snprintf(buf, sizeof(buf), "DNS error %ld", (long)status);
		error = status == DNS_ERROR_RCODE_NAME_ERROR ? "no such name" : buf;
		return false;
	}
	for (PDNS_RECORDA r = result; r; r = r->pNext) {
		if (r->wType != DNS_TYPE_TEXT || r->Flags.S.Section != DnsSectionAnswer)
			continue;
		std::string text;
		for (DWORD i = 0; i < r->Data.TXT.dwStringCount; i++)
			text += r->Data.TXT.pStringArray[i];
		records.push_back(text);
	}
	DnsRecordListFree((PDNS_RECORD)result, DnsFreeRecordList);
	if (records.empty()) {
		error = "no TXT records";
		return false;
	}
	return true;
}

#endif // _WIN32

} // namespace dkim
