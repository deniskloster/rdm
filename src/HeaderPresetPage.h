// ---------------------------------------------------------------------------
// HeaderPresetPage (1.0.10) - the "Header presets" tab of the settings (list,
// New / Clone / Rename / Delete / Restore built-ins, the boundary format a
// preset gives the campaign, an editor with macro highlight and menu) and the
// "Preset" button of the campaign "Headers" tab, which fills the selected
// header template with a preset.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#ifndef HeaderPresetPageH
#define HeaderPresetPageH

#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Menus.hpp>
#include <vector>
#include "SynEdit.hpp"

class THeaderPresetPage : public TComponent {
public:
	__fastcall THeaderPresetPage(TComponent *owner, TWinControl *parent);
	void Load();                       // the list from disk, keeps the selection
	void RefreshTexts();
	void ApplyTheme();
	// Unsaved text -> "save?" (AutoConfirm: yes). false: the save failed.
	bool BeforeSwitch();
	bool Dirty();

	// The buttons call these after asking for a name; /uishots calls them
	// directly. false (with a message) when the name does not fit.
	bool Select(const String &name);
	bool NewPreset(const String &name);
	bool ClonePreset(const String &name);
	bool RenamePreset(const String &name);
	bool DeletePreset();               // asks first
	bool SaveCurrent();
	int RestoreBuiltins();             // asks first
	String Current() { return current_; }

	bool AutoConfirm;                  // /uishots: no windows, ConfirmAnswer
	bool ConfirmAnswer;                // what AutoConfirm answers (true: yes)
	String LastMessage;                // the last message (also for /uishots)
	TListBox *List;
	TButton *NewBtn, *CloneBtn, *RenameBtn, *DeleteBtn, *RestoreBtn, *SaveBtn,
		*RevertBtn;
	TComboBox *BoundaryBox;
	TLabel *Title, *BoundaryLabel, *Hint, *Status;
	Synedit::TSynEdit *Editor;

private:
	String current_;
	String saved_;
	bool loading_;

	void ShowPreset(const String &name);
	bool CreatePreset(const String &name, bool copy);
	void UpdateButtons();
	bool Confirm(const String &text);
	void Message(const String &text);
	String AskName(const String &caption, const String &value);
	String BoundaryKey();
	void __fastcall ListClick(TObject *Sender);
	void __fastcall EditorChange(TObject *Sender);
	void __fastcall BoundaryChange(TObject *Sender);
	void __fastcall NewClick(TObject *Sender);
	void __fastcall CloneClick(TObject *Sender);
	void __fastcall RenameClick(TObject *Sender);
	void __fastcall DeleteClick(TObject *Sender);
	void __fastcall RestoreClick(TObject *Sender);
	void __fastcall SaveClick(TObject *Sender);
	void __fastcall RevertClick(TObject *Sender);
};

class THeaderPresetButton : public TComponent {
public:
	// Goes after `macros` on its panel; `preview` moves to the right.
	__fastcall THeaderPresetButton(TComponent *owner, TControl *macros,
		TControl *preview);
	void RefreshTexts();
	// Fills the selected header template; asks before replacing text
	// (AutoConfirm: yes). false when nothing was filled.
	bool Apply(const String &name);
	void BuildMenu();
	bool AutoConfirm;
	String LastMessage;
	TButton *Button;
	TPopupMenu *Menu;

private:
	std::vector<String> names_;
	void __fastcall ButtonClick(TObject *Sender);
	void __fastcall PresetClick(TObject *Sender);
	void __fastcall SetupClick(TObject *Sender);
};

#endif
