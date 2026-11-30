// ---------------------------------------------------------------------------
// SmtpDialogStore - the SMTP dialog of a campaign on disk:
// Categories\<campaign>\Options\SmtpDialog.json (UTF-8) and
// [SmtpDialog] Preset=<id> in the campaign Options.ini.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#ifndef SmtpDialogStoreH
#define SmtpDialogStoreH

#include <System.hpp>
#include <System.IniFiles.hpp>

namespace smtpdialogstore {

String FilePath(const String &campaign);
// The dialog text of a campaign: the file; else the preset named in the ini;
// else (a campaign from before 3.7) the commands it sent until now, written
// to the file with Preset=classic: SMTP accounts -> EHLO, MX mode -> the old
// EHLO/HELO/none choice ([ComboBox] 5). presetId: the preset it is based on.
String LoadText(const String &campaign, TCustomIniFile *ini, String &presetId);
// Saves the text (UTF-8, through a temporary file) and the preset id.
bool Save(const String &campaign, TCustomIniFile *ini, const String &text,
	const String &presetId, String &error);

} // namespace smtpdialogstore

#endif
