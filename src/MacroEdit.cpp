// ---------------------------------------------------------------------------
// MacroEdit - see MacroEdit.h.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <algorithm>
#include "MacroEdit.h"
#include "MacroCatalog.h"
#include "SynDWrite.hpp"
#include "SynEditTypes.hpp"
#include "Lang.h"
#include "Theme.h"
#include "Unit1.h"
#include "Unit10.h"
#pragma package(smart_init)

namespace {

// {6E0B6E52-0B1F-4C55-9A57-5C1B1E0A0901} .. 03
const GUID kMacroId = {0x6E0B6E52, 0x0B1F, 0x4C55,
	{0x9A, 0x57, 0x5C, 0x1B, 0x1E, 0x0A, 0x09, 0x01}};
const GUID kUnknownId = {0x6E0B6E52, 0x0B1F, 0x4C55,
	{0x9A, 0x57, 0x5C, 0x1B, 0x1E, 0x0A, 0x09, 0x02}};
const GUID kSquiggleId = {0x6E0B6E52, 0x0B1F, 0x4C55,
	{0x9A, 0x57, 0x5C, 0x1B, 0x1E, 0x0A, 0x09, 0x03}};

const int kCmdUndo = 1, kCmdCut = 2, kCmdCopy = 3, kCmdPaste = 4,
	kCmdSelectAll = 5, kCmdDelete = 6;

String S(const std::wstring &w) {
	return String(w.c_str(), (int)w.size());
}

std::wstring W(const String &s) {
	return std::wstring(s.c_str(), s.Length());
}

// "&" in a menu caption is the accelerator mark
String Esc(const String &s) {
	return StringReplace(s, "&", "&&", TReplaceFlags() << rfReplaceAll);
}

TColor Blend(TColor a, TColor b, double t) {
	int x = ColorToRGB(a), y = ColorToRGB(b);
	int r = (int)(GetRValue(x) * t + GetRValue(y) * (1 - t));
	int g = (int)(GetGValue(x) * t + GetGValue(y) * (1 - t));
	int bl = (int)(GetBValue(x) * t + GetBValue(y) * (1 - t));
	return (TColor)RGB(r, g, bl);
}

// What the menu shows of the default code: long codes by name only.
String Shown(const std::string &name, const std::wstring &code,
	const std::wstring &close) {
	String s = S(code);
	if (s.Length() > 34)
		s = "{%" + String(name.c_str()) + L"\x2026%}";
	if (!close.empty())
		s += L"\x2026" + S(close);
	return s;
}

} // namespace

void PutMacroCode(Synedit::TSynEdit *ed, const String &code,
	const String &close, bool lineStart, const String *inner) {
	if (lineStart) {
		ed->CaretX = 1;
		ed->BlockBegin = ed->CaretXY;
		ed->BlockEnd = ed->CaretXY;
	}
	if (!close.IsEmpty()) {
		String in = inner ? *inner : ed->SelText;
		ed->SelText = code + in + close;
		if (in.IsEmpty()) { // the caret between OPEN and CLOSE
			int pos = ed->SelStart;
			ed->SelStart = pos - close.Length();
			ed->SelLength = 0;
		}
	}
	else
		ed->SelText = code;
}

__fastcall TMacroEdit::TMacroEdit(TComponent *owner) : TComponent(owner),
	current_(NULL), usersTick_(0), editLine_(0), editStart_(0), editEnd_(0) {
	Menu = new TPopupMenu(this);
	Menu->AutoHotkeys = maManual;
	Menu->OnPopup = MenuPopup;
	menuUsers_ = new TStringList;
}

void TMacroEdit::Attach(Synedit::TSynEdit *editor, int target) {
	editors_.push_back(editor);
	targets_.push_back(target);
	editor->PopupMenu = Menu;
	editor->Options = editor->Options << Synedittypes::eoRightMouseMovesCursor;
	editor->OnGetLineIndicators = LineIndicators;
	RegisterSpecs(editor);
}

// TSynIndicatorSpec::New is not exported from the SynEdit unit: the fields
// are set here.
Syneditmiscclasses::TSynIndicatorSpec Spec(
	Syneditmiscclasses::TSynIndicatorStyle style, TColor fg, TColor bg) {
	Syneditmiscclasses::TSynIndicatorSpec s;
	s.Style = style;
	s.Foreground = Syndwrite::D2D1ColorF(fg);
	s.Background = Syndwrite::D2D1ColorF(bg);
	s.FontStyle = TFontStyles();
	return s;
}

void TMacroEdit::RegisterSpecs(Synedit::TSynEdit *ed) {
	const theme::Palette &p = theme::Colors();
	ed->Indicators->RegisterSpec(kMacroId, Spec(
		Syneditmiscclasses::sisTextDecoration, p.macroText, p.macroBg));
	ed->Indicators->RegisterSpec(kUnknownId, Spec(
		Syneditmiscclasses::sisTextDecoration, p.bad, Blend(p.bad, p.edBg, 0.18)));
	ed->Indicators->RegisterSpec(kSquiggleId, Spec(
		Syneditmiscclasses::sisSquiggleMicrosoftWord, p.bad, p.bad));
}

void TMacroEdit::ApplyTheme() {
	for (size_t i = 0; i < editors_.size(); i++) {
		RegisterSpecs(editors_[i]);
		editors_[i]->Invalidate();
	}
}

int TMacroEdit::TargetOf(Synedit::TSynEdit *ed) {
	for (size_t i = 0; i < editors_.size(); i++)
		if (editors_[i] == ed)
			return targets_[i];
	return 0;
}

bool TMacroEdit::CanInsert(int target) {
	if (target == 2) { // 1.0.10: the preset editor, open when a preset is shown
		for (size_t i = 0; i < editors_.size(); i++)
			if (targets_[i] == 2)
				return !editors_[i]->ReadOnly;
		return false;
	}
	if (!Form1 || Form1->nowIndexCompany < 0)
		return false;
	return target == 1 ? Form1->CheckListBox2->ItemIndex >= 0 :
		Form1->CheckListBox1->ItemIndex >= 0;
}

// The file names in Categories\<campaign>\Macros, read again after 2 s or
// when another campaign is shown.
const std::vector<std::wstring> &TMacroEdit::UserNames() {
	String campaign = Form1 && Form1->nowIndexCompany >= 0 ?
		Form1->companies[Form1->nowIndexCompany] : String();
	unsigned long long now = GetTickCount64();
	if (campaign == usersCampaign_ && now - usersTick_ < 2000)
		return users_;
	usersCampaign_ = campaign;
	usersTick_ = now;
	users_.clear();
	if (campaign.IsEmpty())
		return users_;
	TSearchRec sr;
	String dir = ExtractFileDir(ParamStr(0)) + "\\Categories\\" + campaign +
		"\\Macros\\";
	if (FindFirst(dir + "*", faAnyFile, sr) == 0) {
		do {
			if ((sr.Attr & faDirectory) || sr.Name == "TempBase.txt" ||
				ExtractFileExt(sr.Name).LowerCase() == ".rdmtmp")
				continue;
			users_.push_back(W(sr.Name));
		}
		while (FindNext(sr) == 0);
		FindClose(sr);
	}
	std::sort(users_.begin(), users_.end());
	return users_;
}

void __fastcall TMacroEdit::LineIndicators(TObject *Sender, const NativeInt Line,
	System::DynamicArray<Syneditmiscclasses::TSynIndicator> &list) {
	Synedit::TSynEdit *ed = dynamic_cast<Synedit::TSynEdit*>(Sender);
	if (!ed || Line < 1 || Line > ed->Lines->Count)
		return;
	String s = ed->Lines->Strings[(int)Line - 1];
	if (s.Pos("{%") == 0)
		return;
	std::vector<macrocat::Span> spans = macrocat::ScanLine(W(s), UserNames());
	for (size_t i = 0; i < spans.size(); i++) {
		bool known = spans[i].kind == macrocat::SpanMacro;
		int n = list.Length;
		list.Length = n + (known ? 1 : 2);
		list[n] = Syneditmiscclasses::TSynIndicator::New(
			known ? kMacroId : kUnknownId, spans[i].start + 1, spans[i].end + 1);
		if (!known)
			list[n + 1] = Syneditmiscclasses::TSynIndicator::New(kSquiggleId,
				spans[i].start + 1, spans[i].end + 1);
	}
}

String TMacroEdit::LineMarks(Synedit::TSynEdit *editor, int line) {
	System::DynamicArray<Syneditmiscclasses::TSynIndicator> list;
	LineIndicators(editor, line, list);
	String out;
	for (int i = 0; i < list.Length; i++) {
		if (list[i].Id == kSquiggleId)
			continue;
		if (!out.IsEmpty())
			out += " ";
		out += String(list[i].Id == kMacroId ? "M" : "U") +
			IntToStr((int)list[i].CharStart - 1) + "-" +
			IntToStr((int)list[i].CharEnd - 1);
	}
	return out;
}

// ---- the menu ----
TMenuItem *TMacroEdit::Item(TMenuItem *parent, const String &caption,
	TNotifyEvent click, int tag, bool enabled) {
	TMenuItem *it = new TMenuItem(Menu);
	it->Caption = caption;
	it->OnClick = click;
	it->Tag = tag;
	it->Enabled = enabled;
	parent->Add(it);
	return it;
}

void __fastcall TMacroEdit::MenuPopup(TObject *Sender) {
	BuildFor(dynamic_cast<Synedit::TSynEdit*>(Menu->PopupComponent));
}

void TMacroEdit::BuildFor(Synedit::TSynEdit *ed) {
	Menu->Items->Clear();
	menuUsers_->Clear();
	current_ = ed;
	if (!ed)
		return;
	int target = TargetOf(ed);
	bool can = CanInsert(target);

	// the macro under the caret (or at the start of the selection)
	editLine_ = 0;
	Synedittypes::TBufferCoord at = ed->SelAvail ? ed->BlockBegin : ed->CaretXY;
	if (at.Line >= 1 && at.Line <= ed->Lines->Count) {
		std::wstring line = W(ed->Lines->Strings[at.Line - 1]);
		int start = 0, end = 0;
		if (target != 2 && macrocat::MacroAt(line, at.Char - 1, start, end)) {
			editLine_ = at.Line;
			editStart_ = start;
			editEnd_ = end;
			String code = S(line.substr(start, end - start));
			if (code.Length() > 40)
				code = code.SubString(1, 38) + L"\x2026";
			Item(Menu->Items, tr("Изменить макрос") + " " + Esc(code) +
				L"\x2026", EditMacroClick, 0, Form1 && Form1->nowIndexCompany >= 0);
			Item(Menu->Items, "-", NULL);
		}
	}
	if (!can)
		Item(Menu->Items, target == 1 ?
			tr("Выберите заголовок справа, чтобы вставить макрос") :
			tr("Выберите письмо справа, чтобы вставить макрос"), NULL, 0, false);

	// the system macros by group, in the order of the catalog
	const std::vector<macrocat::Def> &c = macrocat::Catalog();
	const macrocat::Group groups[] = {macrocat::GLetter, macrocat::GRecipient,
		macrocat::GRandom, macrocat::GDate, macrocat::GText, macrocat::GEncode,
		macrocat::GNet};
	for (size_t g = 0; g < sizeof(groups) / sizeof(groups[0]); g++) {
		TMenuItem *sub = Item(Menu->Items, Esc(MacroGroupText(groups[g])), NULL);
		for (size_t i = 0; i < c.size(); i++) {
			if (c[i].group != groups[g])
				continue;
			std::wstring code, close;
			macrocat::Problem problem;
			macrocat::Build(c[i], macrocat::Defaults(c[i]), code, close, problem);
			Item(sub, Esc(MacroTitleText(c[i].name)) + "\t" +
				Esc(Shown(c[i].name, code, close)), MacroClick, (int)i,
				can && !(c[i].headerOnly && target == 0));
		}
	}
	// the campaign's own macros (not in a preset: it is for every campaign)
	if (target != 2) {
		TMenuItem *own = Item(Menu->Items, tr("Мои макросы"), NULL);
		const std::vector<std::wstring> &users = UserNames();
		for (size_t i = 0; i < users.size(); i++) {
			menuUsers_->Add(S(users[i]));
			Item(own, Esc(S(users[i])) + "\t" +
				Esc(S(macrocat::BuildUser(users[i], 1, 1))), UserClick, (int)i, can);
		}
		if (users.empty())
			Item(own, tr("Своих макросов нет"), NULL, 0, false);
	}
	if (target != 2) {
		Item(Menu->Items, "-", NULL);
		Item(Menu->Items, tr("Окно «Макросы»…"), WindowClick, 0,
			Form1 && Form1->nowIndexCompany >= 0);
	}

	// the usual commands
	Item(Menu->Items, "-", NULL);
	bool editable = can && !ed->ReadOnly;
	Item(Menu->Items, tr("Отменить") + "\tCtrl+Z", CommandClick, kCmdUndo,
		editable && ed->CanUndo);
	Item(Menu->Items, tr("Вырезать") + "\tCtrl+X", CommandClick, kCmdCut,
		editable && ed->SelAvail);
	Item(Menu->Items, tr("Копировать") + "\tCtrl+C", CommandClick, kCmdCopy,
		ed->SelAvail);
	Item(Menu->Items, tr("Вставить из буфера") + "\tCtrl+V", CommandClick,
		kCmdPaste, editable && ed->CanPaste);
	Item(Menu->Items, tr("Удалить"), CommandClick, kCmdDelete,
		editable && ed->SelAvail);
	Item(Menu->Items, tr("Выделить всё") + "\tCtrl+A", CommandClick,
		kCmdSelectAll, ed->Lines->Count > 0);
}

void __fastcall TMacroEdit::MacroClick(TObject *Sender) {
	TMenuItem *it = dynamic_cast<TMenuItem*>(Sender);
	Synedit::TSynEdit *ed = current_;
	if (!it || !ed || !CanInsert(TargetOf(ed)))
		return;
	const std::vector<macrocat::Def> &c = macrocat::Catalog();
	if (it->Tag < 0 || it->Tag >= (int)c.size())
		return;
	std::wstring code, close;
	macrocat::Problem problem;
	if (!macrocat::Build(c[it->Tag], macrocat::Defaults(c[it->Tag]), code,
		close, problem))
		return;
	if (TargetOf(ed) != 2)
		ed->ReadOnly = false;
	PutMacroCode(ed, S(code), S(close), c[it->Tag].lineStart);
	if (ed->CanFocus())
		ed->SetFocus();
}

void __fastcall TMacroEdit::UserClick(TObject *Sender) {
	TMenuItem *it = dynamic_cast<TMenuItem*>(Sender);
	Synedit::TSynEdit *ed = current_;
	if (!it || !ed || !CanInsert(TargetOf(ed)) || it->Tag < 0 ||
		it->Tag >= menuUsers_->Count)
		return;
	ed->ReadOnly = false;
	PutMacroCode(ed, S(macrocat::BuildUser(W(menuUsers_->Strings[it->Tag]), 1,
		1)), "", false);
	if (ed->CanFocus())
		ed->SetFocus();
}

void __fastcall TMacroEdit::EditMacroClick(TObject *Sender) {
	Synedit::TSynEdit *ed = current_;
	if (!ed || editLine_ < 1 || editLine_ > ed->Lines->Count || !Form1 ||
		Form1->nowIndexCompany < 0 || !Form10)
		return;
	ed->BlockBegin = Synedittypes::BufferCoord(editStart_ + 1, editLine_);
	ed->BlockEnd = Synedittypes::BufferCoord(editEnd_ + 1, editLine_);
	Form10->indexCompany = Form1->nowIndexCompany;
	Form10->OpenFor(TargetOf(ed));
}

void __fastcall TMacroEdit::WindowClick(TObject *Sender) {
	if (!Form1 || Form1->nowIndexCompany < 0 || !Form10)
		return;
	Form10->indexCompany = Form1->nowIndexCompany;
	Form10->OpenFor(current_ ? TargetOf(current_) : 0);
}

void __fastcall TMacroEdit::CommandClick(TObject *Sender) {
	TMenuItem *it = dynamic_cast<TMenuItem*>(Sender);
	Synedit::TSynEdit *ed = current_;
	if (!it || !ed)
		return;
	switch (it->Tag) {
	case kCmdUndo:
		ed->Undo();
		break;
	case kCmdCut:
		ed->CutToClipboard();
		break;
	case kCmdCopy:
		ed->CopyToClipboard();
		break;
	case kCmdPaste:
		ed->PasteFromClipboard();
		break;
	case kCmdSelectAll:
		ed->SelectAll();
		break;
	case kCmdDelete:
		ed->SelText = "";
		break;
	}
}
