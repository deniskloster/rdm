// ---------------------------------------------------------------------------
// SettingsForm - program settings: language, theme, Telegram notifications.
// Shown on the right side of the main window (TForm1::ShowView), not as a
// separate window. A new section is one more tab in Pages.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#ifndef SettingsFormH
#define SettingsFormH

#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.ComCtrls.hpp>

class TSettingsForm : public TForm {
__published:
	TPageControl *Pages;
	TTabSheet *TabGeneral;
	TLabel *LangLabel;
	TComboBox *LangBox;
	TLabel *ThemeLabel;
	TComboBox *ThemeBox;
	TLabel *GeneralNote;
	TTabSheet *TabNotify;
	TCheckBox *TgEnabled;
	TLabel *TgTokenLabel;
	TEdit *TgToken;
	TCheckBox *TgShowToken;
	TLabel *TgChatLabel;
	TEdit *TgChat;
	TLabel *TgProxyLabel;
	TEdit *TgProxy;
	TLabel *TgWhenLabel;
	TCheckBox *TgOnStart;
	TCheckBox *TgOnFinish;
	TCheckBox *TgOnProgress;
	TEdit *TgMinutes;
	TLabel *TgMinutesLabel;
	TButton *TgTest;
	TLabel *TgStatus;
	TLabel *TgHelp;
	void __fastcall FormShow(TObject *Sender);
	void __fastcall LangBoxSelect(TObject *Sender);
	void __fastcall ThemeBoxSelect(TObject *Sender);
	void __fastcall TgChanged(TObject *Sender);
	void __fastcall TgShowTokenClick(TObject *Sender);
	void __fastcall TgTestClick(TObject *Sender);

private:
	bool FLoading;
	void SaveTelegram();
	void __fastcall TestDone(bool ok, const String error);

public:
	__fastcall TSettingsForm(TComponent *Owner);
	// 0 - general, 1 - notifications.
	void ShowPage(int index);
	// Fills the texts set from code (after a language change).
	void RefreshTexts();
};

extern PACKAGE TSettingsForm *SettingsForm;

#endif
