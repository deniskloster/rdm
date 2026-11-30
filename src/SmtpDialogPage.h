// ---------------------------------------------------------------------------
// SmtpDialogPage - the "SMTP dialog" tab of a campaign: preset, HELO name,
// the dialog as JSON (checked before it is saved) and a short help.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#ifndef SmtpDialogPageH
#define SmtpDialogPageH

#include <System.Classes.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.StdCtrls.hpp>
#include "SynEdit.hpp"
#include "SmtpDialog.h"

class TSmtpDialogPage : public TComponent {
public:
	// heloLabel/heloEdit: the campaign HELO name controls, moved onto the tab.
	__fastcall TSmtpDialogPage(TComponent *owner, TPageControl *pages,
		TControl *heloLabel, TControl *heloEdit);
	void Load();            // the dialog of the current campaign
	void RefreshTexts();    // language changed
	void ApplyTheme();
	// Before another campaign is shown: unsaved text -> ask to save it.
	void BeforeSwitch();
	bool Dirty();

	// For /uishots: confirmations answer "yes" without a window.
	bool AutoConfirm;
	TTabSheet *Sheet;
	TComboBox *PresetBox;
	TButton *ApplyBtn, *CheckBtn, *SaveBtn, *RevertBtn;
	Synedit::TSynEdit *Editor;
	TLabel *PresetLabel, *Status, *Result, *HeloHint;
	TMemo *Help;

	void __fastcall ApplyClick(TObject *Sender);
	void __fastcall CheckClick(TObject *Sender);
	void __fastcall SaveClick(TObject *Sender);
	void __fastcall RevertClick(TObject *Sender);

private:
	String campaign_, saved_, presetId_;
	bool loading_;
	bool asking_;
	void __fastcall EditorChange(TObject *Sender);
	void UpdateState();
	bool CheckText(bool showOk);
	void SaveText();
	bool Confirm(const String &text);
	String Campaign();
};

// "Postfix", "Exim", "RDM (как раньше)" (+ ", изменён"), or "Свой SMTP-диалог".
String SmtpDialogTitle(const String &presetId, const String &text);
// "Шаг 3 (строка 5): ..." for the user.
String DialogProblemText(const smtpdialog::Problem &p);

#endif
