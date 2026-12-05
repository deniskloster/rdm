// ---------------------------------------------------------------------------
// HeaderPresets - see HeaderPresets.h.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#include "HeaderPresets.h"

namespace headerpresets {

const std::vector<Builtin> &Builtins() {
	static std::vector<Builtin> list;
	if (list.empty()) {
		Builtin html;
		html.name = "The Bat! - HTML";
		html.boundary = "thebat";
		html.text =
		L"Date: {%DATE_TIME(0)%} {%TIMEZONE%}\r\n"
		L"From: {%MIMEWORD_OPEN%}{%FROM_NAME%}{%MIMEWORD_CLOSE%} <{%FROM_ADDRESS%}>\r\n"
		L"X-Mailer: The Bat! (v{%OR{11.5.3|12.0.2}%}) Professional\r\n"
		L"Reply-To: {%MIMEWORD_OPEN%}{%FROM_NAME%}{%MIMEWORD_CLOSE%} <{%FROM_ADDRESS%}>\r\n"
		L"X-Priority: 3 (Normal)\r\n"
		L"Message-ID: {%MESSAGE_ID(thebat)%}\r\n"
		L"To: <{%EMAIL%}>\r\n"
		L"Subject: {%MIMEWORD_OPEN%}{%SUBJECT%}{%MIMEWORD_CLOSE%}\r\n"
		L"MIME-Version: 1.0\r\n"
		L"Content-Type: text/html; charset={%ENCODING%}\r\n"
		L"Content-Transfer-Encoding: quoted-printable\r\n"
		L"\r\n"
		L"{%QP_OPEN%}{%MESSAGE%}{%QP_CLOSE%}\r\n";
		list.push_back(html);
		Builtin alt;
		alt.name = "The Bat! - HTML + text";
		alt.boundary = "thebat";
		alt.text =
		L"Date: {%DATE_TIME(0)%} {%TIMEZONE%}\r\n"
		L"From: {%MIMEWORD_OPEN%}{%FROM_NAME%}{%MIMEWORD_CLOSE%} <{%FROM_ADDRESS%}>\r\n"
		L"X-Mailer: The Bat! (v{%OR{11.5.3|12.0.2}%}) Professional\r\n"
		L"Reply-To: {%MIMEWORD_OPEN%}{%FROM_NAME%}{%MIMEWORD_CLOSE%} <{%FROM_ADDRESS%}>\r\n"
		L"X-Priority: 3 (Normal)\r\n"
		L"Message-ID: {%MESSAGE_ID(thebat)%}\r\n"
		L"To: <{%EMAIL%}>\r\n"
		L"Subject: {%MIMEWORD_OPEN%}{%SUBJECT%}{%MIMEWORD_CLOSE%}\r\n"
		L"MIME-Version: 1.0\r\n"
		L"Content-Type: multipart/alternative;\r\n"
		L" boundary=\"{%BOUNDARY%}\"\r\n"
		L"\r\n"
		L"--{%BOUNDARY%}\r\n"
		L"Content-Type: text/plain; charset={%ENCODING%}\r\n"
		L"Content-Transfer-Encoding: quoted-printable\r\n"
		L"\r\n"
		L"{%QP_OPEN%}{%MESSAGE_TEXT%}{%QP_CLOSE%}\r\n"
		L"--{%BOUNDARY%}\r\n"
		L"Content-Type: text/html; charset={%ENCODING%}\r\n"
		L"Content-Transfer-Encoding: quoted-printable\r\n"
		L"\r\n"
		L"{%QP_OPEN%}{%MESSAGE%}{%QP_CLOSE%}\r\n"
		L"--{%BOUNDARY%}--\r\n";
		list.push_back(alt);
	}
	return list;
}

bool ValidName(const std::wstring &name) {
	if (name.empty() || name.size() > 64)
		return false;
	if (name[0] == L' ' || name[0] == L'.' || name[name.size() - 1] == L' ' ||
		name[name.size() - 1] == L'.')
		return false;
	for (size_t i = 0; i < name.size(); i++) {
		wchar_t c = name[i];
		if (c < 32 || c == L'\\' || c == L'/' || c == L':' || c == L'*' ||
			c == L'?' || c == L'"' || c == L'<' || c == L'>' || c == L'|' ||
			c == L'[' || c == L']') // [ ] would break the ini sections
			return false;
	}
	std::wstring low;
	for (size_t i = 0; i < name.size(); i++)
		low += name[i] >= L'A' && name[i] <= L'Z' ? (wchar_t)(name[i] + 32) :
			name[i];
	if (low == L"store")
		return false;
	// Windows device names cannot be file names, with an extension too
	std::wstring base = low.substr(0, low.find(L'.'));
	static const wchar_t *const devices[] = {L"con", L"prn", L"aux", L"nul"};
	for (size_t i = 0; i < 4; i++)
		if (base == devices[i])
			return false;
	if (base.size() == 4 && (base.compare(0, 3, L"com") == 0 ||
		base.compare(0, 3, L"lpt") == 0) && base[3] >= L'1' && base[3] <= L'9')
		return false;
	return true;
}

} // namespace headerpresets
