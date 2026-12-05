// ---------------------------------------------------------------------------
// MacroEdit (1.0.9) - macros in the letter and header editors: the right-click
// menu (the system macros by group, the campaign's own macros, "edit this
// macro" and the usual editing commands) and the highlight of whole macros on
// top of the HTML colours, with unknown names in red.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#ifndef MacroEditH
#define MacroEditH

#include <System.Classes.hpp>
#include <Vcl.Menus.hpp>
#include <string>
#include <vector>
#include "SynEdit.hpp"
#include "SynEditMiscClasses.hpp"

// The code into the editor at the caret. A pair (close not empty) wraps
// *inner, or the selection when inner is NULL; nothing inside -> the caret
// between OPEN and CLOSE. lineStart: to the start of the line first. The
// "Macros" window uses it too.
void PutMacroCode(Synedit::TSynEdit *ed, const String &code,
	const String &close, bool lineStart, const String *inner = NULL);

class TMacroEdit : public TComponent {
public:
	__fastcall TMacroEdit(TComponent *owner);
	// target 0 the letter, 1 the header (header-only macros are grey in the
	// letter), 2 an editor outside the campaign (header presets: always open,
	// no "edit in the Macros window").
	void Attach(Synedit::TSynEdit *editor, int target);
	void ApplyTheme();
	// For /uishots: the menu as a right click on `editor` builds it, and the
	// marks of one line ("M3-12 U7-15": kind, characters [start, end)).
	void BuildFor(Synedit::TSynEdit *editor);
	String LineMarks(Synedit::TSynEdit *editor, int line);
	TPopupMenu *Menu;

private:
	std::vector<Synedit::TSynEdit *> editors_;
	std::vector<int> targets_;
	Synedit::TSynEdit *current_;        // the editor the menu was built for
	TStringList *menuUsers_;            // own macros in the menu, by Tag
	std::vector<std::wstring> users_;   // own macros of the campaign
	String usersCampaign_;
	unsigned long long usersTick_;
	int editLine_, editStart_, editEnd_;

	int TargetOf(Synedit::TSynEdit *ed);
	bool CanInsert(int target);
	const std::vector<std::wstring> &UserNames();
	void RegisterSpecs(Synedit::TSynEdit *ed);
	TMenuItem *Item(TMenuItem *parent, const String &caption,
		TNotifyEvent click, int tag = 0, bool enabled = true);
	void __fastcall MenuPopup(TObject *Sender);
	void __fastcall MacroClick(TObject *Sender);
	void __fastcall UserClick(TObject *Sender);
	void __fastcall EditMacroClick(TObject *Sender);
	void __fastcall WindowClick(TObject *Sender);
	void __fastcall CommandClick(TObject *Sender);
	void __fastcall LineIndicators(TObject *Sender, const NativeInt Line,
		System::DynamicArray<Syneditmiscclasses::TSynIndicator> &list);
};

#endif
