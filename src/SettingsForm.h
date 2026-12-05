// ---------------------------------------------------------------------------
// SettingsForm - program settings: language, theme, Telegram notifications,
// DKIM keys of all domains.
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
#include <Vcl.Grids.hpp>
#include <vector>
#include "DkimStore.h"

class TTlsPage;
class THeaderPresetPage;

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
	TTabSheet *TabDkim;
	TPaintBox *DkimSummary;
	TPanel *DkimTools;
	TButton *DkimAddBtn;
	TButton *DkimCreateBtn;
	TButton *DkimCheckBtn;
	TButton *DkimExportBtn;
	TButton *DkimDeleteBtn;
	TPanel *DkimFilter;
	TLabel *DkimCampaignLabel;
	TComboBox *DkimCampaign;
	TLabel *DkimSearchLabel;
	TEdit *DkimSearch;
	TLabel *DkimStatus;
	TPanel *DkimBottom;
	TGroupBox *DmarcGroup;
	TLabel *DmarcPolicyLabel;
	TComboBox *DmarcPolicy;
	TLabel *DmarcRuaLabel;
	TEdit *DmarcRua;
	TLabel *DmarcPctLabel;
	TEdit *DmarcPct;
	TCheckBox *DmarcStrict;
	TGroupBox *DkimDetail;
	TLabel *DkimDetailText;
	TEdit *DkimTxtName;
	TButton *DkimCopyName;
	TButton *DkimCopyValue;
	TButton *DkimNewKeyBtn;
	TButton *DkimSelectorBtn;
	TButton *DkimImportBtn;
	TStringGrid *DkimGrid;
	void __fastcall FormShow(TObject *Sender);
	void __fastcall FormDestroy(TObject *Sender);
	void __fastcall PagesChange(TObject *Sender);
	void __fastcall DkimSummaryPaint(TObject *Sender);
	void __fastcall DkimSummaryMouseDown(TObject *Sender, TMouseButton Button,
		TShiftState Shift, int X, int Y);
	void __fastcall DkimAddBtnClick(TObject *Sender);
	void __fastcall DkimCreateBtnClick(TObject *Sender);
	void __fastcall DkimCheckBtnClick(TObject *Sender);
	void __fastcall DkimExportBtnClick(TObject *Sender);
	void __fastcall DkimDeleteBtnClick(TObject *Sender);
	void __fastcall DkimFilterChange(TObject *Sender);
	void __fastcall DkimGridDrawCell(TObject *Sender, int ACol, int ARow,
		TRect &Rect, TGridDrawState State);
	void __fastcall DkimGridSelectCell(TObject *Sender, int ACol, int ARow,
		bool &CanSelect);
	void __fastcall DkimCopyNameClick(TObject *Sender);
	void __fastcall DkimCopyValueClick(TObject *Sender);
	void __fastcall DkimNewKeyBtnClick(TObject *Sender);
	void __fastcall DkimSelectorBtnClick(TObject *Sender);
	void __fastcall DkimImportBtnClick(TObject *Sender);
	void __fastcall DmarcChange(TObject *Sender);
	void __fastcall LangBoxSelect(TObject *Sender);
	void __fastcall ThemeBoxSelect(TObject *Sender);
	void __fastcall TgChanged(TObject *Sender);
	void __fastcall TgShowTokenClick(TObject *Sender);
	void __fastcall TgTestClick(TObject *Sender);

private:
	TTabSheet *FTabTls;
	TTlsPage *FTlsPage;
	TTabSheet *FTabPresets;           // 1.0.10: header presets
	THeaderPresetPage *FPresetPage;
	bool FLoading;
	bool FClosing;
	// DKIM tab: every row, the rows shown (indexes into FRows), the summary
	// card used as a filter (0 all, 1 with a key, 2 DNS ok, 3 DNS error,
	// 4 without a key), the running DNS check.
	std::vector<dkimstore::Row> FRows;
	std::vector<int> FVisible;
	int FFilter;
	bool FBusy;
	TThread *FDnsThread;
	bool FDnsRunning;
	void LoadDkim();
	void ApplyDkimFilter();
	void FillDkimGrid();
	void FitDkimColumns();
	void ShowDkimDetail(int gridRow);
	bool RowMatches(const dkimstore::Row &row, int filter);
	void CountDkim(int counts[5]);
	int RowAt(int gridRow);
	void SetDkimBusy(bool busy);
	void CreateKeys(const std::vector<String> &domains, const String &selector,
		int bits);
	int DefaultBits();
	void LoadDmarc();
	dkim::DmarcOptions DmarcFromUi();
	void SaveTelegram();
	void __fastcall TestDone(bool ok, const String error);

public:
	__fastcall TSettingsForm(TComponent *Owner);
	// 0 - general, 1 - notifications.
	void ShowPage(int index);
	// Fills the texts set from code (after a language change).
	void RefreshTexts();
	TTlsPage *TlsPage() { return FTlsPage; }
	TTabSheet *TlsSheet() { return FTabTls; }
	THeaderPresetPage *PresetPage() { return FPresetPage; }
	TTabSheet *PresetSheet() { return FTabPresets; }
	// The "Header presets" tab, with `name` selected when it exists.
	void ShowPresets(const String &name);
	// Opens the DKIM tab with the domains of one campaign (empty = all).
	void ShowDkim(const String &campaign);
	// Called by the DNS check thread on the UI thread.
	void DnsResult(const String &domain, const String &selector,
		const dkimstore::DnsStatus &status, int done, int total);
	void DnsFinished();
};

extern PACKAGE TSettingsForm *SettingsForm;

#endif
