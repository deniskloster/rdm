// ---------------------------------------------------------------------------
// SmtpDialogStore - see SmtpDialogStore.h.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "SmtpDialogStore.h"
#include "SmtpDialog.h"
#include <System.Classes.hpp>
#include <System.SysUtils.hpp>

#pragma package(smart_init)

namespace smtpdialogstore {

namespace {

String Utf8ToString(const std::string &s) {
	return UTF8ToString(RawByteString(s.c_str(), (int)s.size()));
}

} // namespace

String FilePath(const String &campaign) {
	return ExtractFileDir(ParamStr(0)) + "\\Categories\\" + campaign +
		"\\Options\\SmtpDialog.json";
}

String LoadText(const String &campaign, TCustomIniFile *ini, String &presetId) {
	presetId = ini->ReadString("SmtpDialog", "Preset", "");
	String path = FilePath(campaign);
	if (FileExists(path)) {
		try {
			std::string raw;
			TFileStream *f = new TFileStream(path, fmOpenRead | fmShareDenyWrite);
			try {
				raw.resize((size_t)f->Size);
				if (!raw.empty())
					f->ReadBuffer(&raw[0], (int)raw.size());
			}
			__finally {
				delete f;
			}
			if (raw.size() >= 3 && (unsigned char)raw[0] == 0xEF &&
				(unsigned char)raw[1] == 0xBB && (unsigned char)raw[2] == 0xBF)
				raw.erase(0, 3);
			return Utf8ToString(raw);
		}
		catch (Exception &) {
			// fall through to the preset
		}
	}
	std::string json;
	if (!presetId.IsEmpty() &&
		smtpdialog::PresetJson(AnsiString(presetId).c_str(), json))
		return Utf8ToString(json);
	// A campaign from before 3.7: keep the commands it sent until now.
	bool accounts = ini->ReadInteger("ComboBox", "22", 0) == 0;
	int helo = accounts ? 2 : ini->ReadInteger("ComboBox", "5", 2);
	if (helo < 0 || helo > 2)
		helo = 2;
	String text = Utf8ToString(smtpdialog::ClassicJson(helo));
	presetId = "classic";
	String error;
	Save(campaign, ini, text, presetId, error);
	return text;
}

bool Save(const String &campaign, TCustomIniFile *ini, const String &text,
	const String &presetId, String &error) {
	String path = FilePath(campaign);
	String tmp = path + ".tmp";
	try {
		UTF8String utf8 = UTF8String(text);
		TFileStream *f = new TFileStream(tmp, fmCreate);
		try {
			if (utf8.Length() > 0)
				f->WriteBuffer(utf8.c_str(), utf8.Length());
		}
		__finally {
			delete f;
		}
		if (!MoveFileExW(tmp.c_str(), path.c_str(),
			MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
			error = SysErrorMessage(GetLastError());
			DeleteFile(tmp);
			return false;
		}
		ini->WriteString("SmtpDialog", "Preset", presetId);
		return true;
	}
	catch (Exception &e) {
		error = e.Message;
		DeleteFile(tmp);
		return false;
	}
}

} // namespace smtpdialogstore
