// ---------------------------------------------------------------------------
// SettingsForm - program settings: language, theme, Telegram notifications.
// New sections are a line in Sections and a page panel next to the others.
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

class TSettingsForm : public TForm {
__published:
	TListBox *Sections;
	TPanel *PageGeneral;
	TLabel *LangLabel;
	TComboBox *LangBox;
	TLabel *ThemeLabel;
	TComboBox *ThemeBox;
	TLabel *GeneralNote;
	TPanel *PageNotify;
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
	TButton *CloseBtn;
	void __fastcall FormShow(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall SectionsClick(TObject *Sender);
	void __fastcall SectionsDrawItem(TWinControl *Control, int Index,
		const TRect &Rect, TOwnerDrawState State);
	void __fastcall LangBoxSelect(TObject *Sender);
	void __fastcall ThemeBoxSelect(TObject *Sender);
	void __fastcall TgChanged(TObject *Sender);
	void __fastcall TgShowTokenClick(TObject *Sender);
	void __fastcall TgTestClick(TObject *Sender);

private:
	bool FLoading;
	int FPage;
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
