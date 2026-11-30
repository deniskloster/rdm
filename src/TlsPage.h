// ---------------------------------------------------------------------------
// TlsPage - the "TLS" tab of the settings: TLS profiles (list, create, copy,
// rename, delete, default) and the editor of the selected profile, with the
// JA3/JA4 fingerprint of its hello and a connection check. Controls are
// created in code on the given tab sheet.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#ifndef TlsPageH
#define TlsPageH

#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.CheckLst.hpp>
#include <memory>
#include <vector>
#include "TlsProfile.h"

class TTlsCheckThread;

class TTlsPage : public TComponent {
public:
	__fastcall TTlsPage(TComponent *owner, TWinControl *parent);
	__fastcall ~TTlsPage();
	void Load();            // profiles from disk, keeps the selection
	void RefreshTexts();    // language changed: rebuild the controls
	// wait: stop and wait for a running check (program exit); otherwise the
	// check is left to finish on its own and its result is dropped.
	void Shutdown(bool wait = true);
	void CheckDone(const String &text);
	// For /uishots: the server of "Check".
	void SetCheckTarget(const String &host, const String &port, bool implicitTls);

	// For /uishots.
	TPageControl *Sub;
	TListBox *List;
	TButton *NewBtn, *CopyBtn, *RenameBtn, *DeleteBtn, *DefaultBtn, *ResetBtn,
		*CheckBtn;

private:
	struct Editor {
		TCheckListBox *list;
		TCheckBox *shuffle;
		TButton *keyBtn;
		std::vector<tlsprofile::Item> items;
		bool groups;
		Editor() : list(NULL), shuffle(NULL), keyBtn(NULL), groups(false) {
		}
	};

	TWinControl *parent_;
	bool loading_;
	std::vector<tlsprofile::Profile> profiles_;
	String selectedId_;
	tlsprofile::Profile current_;
	TTlsCheckThread *check_;
	std::shared_ptr<struct TlsCheckLink> link_; // the running check -> this page
	bool checkRunning_;

	TLabel *title_, *status_, *campaigns_;
	TEdit *ja3_, *ja4_;
	TComboBox *startTls_, *minVer_, *maxVer_, *secLevel_, *sni_, *verify_,
		*maxFrag_, *certMode_, *certKey_, *checkMode_;
	TCheckBox *fallback_, *ticket_, *etm_, *ems_, *ocsp_, *pha_, *padding_,
		*compress_, *resume_;
	TEdit *sniValue_, *alpn_, *cacheSize_, *minutes_, *certDays_, *certOrg_,
		*certCountry_, *certFile_, *checkHost_, *checkPort_;
	TMemo *checkOut_;
	Editor c13_, c12_, groups_, sigalgs_;

	void Build();
	void Clear();
	TTabSheet *AddSheet(const String &caption);
	void BuildEditor(Editor &e, TWinControl *p, const String &caption,
		const String &shuffleText, bool groups);
	void FillEditor(Editor &e, const std::vector<tlsprofile::Item> &have,
		const std::vector<std::string> &known);
	void ShowEditor(Editor &e, int select);
	Editor *EditorOf(TObject *sender);
	void ToUi();
	void FromUi();
	void UpdateFooter();
	void SelectIndex(int index);
	void Changed();

	void __fastcall ListClick(TObject *Sender);
	void __fastcall AnyChange(TObject *Sender);
	void __fastcall EditorCheck(TObject *Sender);
	void __fastcall EditorUp(TObject *Sender);
	void __fastcall EditorDown(TObject *Sender);
	void __fastcall EditorAll(TObject *Sender);
	void __fastcall EditorNone(TObject *Sender);
	void __fastcall EditorShuffle(TObject *Sender);
	void __fastcall EditorKey(TObject *Sender);
	void __fastcall NewClick(TObject *Sender);
	void __fastcall CopyClick(TObject *Sender);
	void __fastcall RenameClick(TObject *Sender);
	void __fastcall DeleteClick(TObject *Sender);
	void __fastcall DefaultClick(TObject *Sender);
	void __fastcall ResetClick(TObject *Sender);
	void __fastcall BrowseClick(TObject *Sender);
	void __fastcall CheckClick(TObject *Sender);
};

// The question before a profile is deleted: its campaigns by name (up to 10).
String TlsDeleteWarning(const String &name, const std::vector<String> &users);

#endif
