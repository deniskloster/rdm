// ---------------------------------------------------------------------------
// HeaderPresetPage - see HeaderPresetPage.h.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <Vcl.Dialogs.hpp>
#include "HeaderPresetPage.h"
#include "HeaderPresetStore.h"
#include "MacroEdit.h"
#include "MacroGen.h"
#include "LogPage.h"
#include "Lang.h"
#include "Theme.h"
#include "Unit1.h"
#include "SettingsForm.h"
#include "SynEditTypes.hpp"
#pragma package(smart_init)

namespace {

TButton *MakeButton(TComponent *o, TWinControl *p, TNotifyEvent ev) {
	TButton *b = new TButton(o);
	b->Parent = p;
	b->Height = 26;
	b->OnClick = ev;
	return b;
}

TPanel *MakePanel(TComponent *o, TWinControl *p, TAlign align, int size) {
	TPanel *x = new TPanel(o);
	x->Parent = p;
	x->BevelOuter = bvNone;
	x->Caption = "";
	x->ParentBackground = true;
	if (align == alBottom)
		x->Top = 100000;
	x->Align = align;
	if (align == alLeft || align == alRight)
		x->Width = size;
	else
		x->Height = size;
	return x;
}

String Esc(const String &s) {
	return StringReplace(s, "&", "&&", TReplaceFlags() << rfReplaceAll);
}

} // namespace

// ---------------------------------------------------------------------------
__fastcall THeaderPresetPage::THeaderPresetPage(TComponent *owner,
	TWinControl *parent) : TComponent(owner), AutoConfirm(false),
	ConfirmAnswer(true), loading_(false) {
	presetstore::SeedIfNeeded();

	TPanel *left = MakePanel(this, parent, alLeft, 230);
	TPanel *buttons = MakePanel(this, left, alBottom, 186);
	List = new TListBox(this);
	List->Parent = left;
	List->Align = alClient;
	List->OnClick = ListClick;
	NewBtn = MakeButton(this, buttons, NewClick);
	CloneBtn = MakeButton(this, buttons, CloneClick);
	RenameBtn = MakeButton(this, buttons, RenameClick);
	DeleteBtn = MakeButton(this, buttons, DeleteClick);
	RestoreBtn = MakeButton(this, buttons, RestoreClick);
	TButton *all[] = {NewBtn, CloneBtn, RenameBtn, DeleteBtn, RestoreBtn};
	for (int i = 0; i < 5; i++) {
		all[i]->SetBounds(0, 8 + i * 34 + (i == 4 ? 8 : 0), 228, 26);
		all[i]->Anchors = TAnchors() << akLeft << akTop << akRight;
	}

	TPanel *gap = MakePanel(this, parent, alLeft, 12);
	gap->Left = left->Left + left->Width + 1;
	TPanel *right = MakePanel(this, parent, alClient, 0);
	TPanel *top = MakePanel(this, right, alTop, 70);
	Title = new TLabel(this);
	Title->Parent = top;
	Title->SetBounds(0, 4, 400, 20);
	Title->Font->Style = TFontStyles() << fsBold;
	BoundaryLabel = new TLabel(this);
	BoundaryLabel->Parent = top;
	BoundaryLabel->SetBounds(0, 38, 220, 17);
	BoundaryBox = new TComboBox(this);
	BoundaryBox->Parent = top;
	BoundaryBox->Style = csDropDownList;
	BoundaryBox->SetBounds(230, 34, 220, 23);
	BoundaryBox->OnChange = BoundaryChange;

	TPanel *bottom = MakePanel(this, right, alBottom, 92);
	// the hint wraps with the width of the tab (aligned, not anchored: the
	// panel has no width yet when it is built)
	Hint = new TLabel(this);
	Hint->Parent = bottom;
	Hint->AutoSize = false;
	Hint->WordWrap = true;
	Hint->AlignWithMargins = true;
	Hint->Margins->Left = 0;
	Hint->Margins->Right = 0;
	Hint->Margins->Top = 6;
	Hint->Margins->Bottom = 0;
	Hint->Align = alTop;
	Hint->Height = 40;
	SaveBtn = MakeButton(this, bottom, SaveClick);
	SaveBtn->SetBounds(0, 58, 130, 26);
	RevertBtn = MakeButton(this, bottom, RevertClick);
	RevertBtn->SetBounds(138, 58, 170, 26);
	Status = new TLabel(this);
	Status->Parent = bottom;
	Status->SetBounds(320, 63, 300, 17);

	Editor = new Synedit::TSynEdit(this);
	Editor->Parent = right;
	Editor->Align = alClient;
	Editor->Font->Name = Form1->SynEdit2->Font->Name;
	Editor->Font->Size = Form1->SynEdit2->Font->Size;
	Editor->Gutter->ShowLineNumbers = true;
	Editor->Highlighter = Form1->SynEdit2->Highlighter;
	Editor->WordWrap = false;
	Editor->RightEdge = 0;
	Editor->OnChange = EditorChange;
	if (Form1->macroEdit)
		Form1->macroEdit->Attach(Editor, 2); // menu and highlight, always open
	Form1->SynCompletionProposal1->AddEditor(Editor);
	RefreshTexts();
	ApplyTheme();
}

void THeaderPresetPage::RefreshTexts() {
	NewBtn->Caption = tr("Новый");
	CloneBtn->Caption = tr("Клонировать");
	RenameBtn->Caption = tr("Переименовать");
	DeleteBtn->Caption = tr("Удалить");
	RestoreBtn->Caption = tr("Вернуть встроенные");
	RestoreBtn->Hint = tr("Записать встроенные пресеты The Bat! заново (их правки пропадут)");
	RestoreBtn->ShowHint = true;
	SaveBtn->Caption = tr("Сохранить");
	RevertBtn->Caption = tr("Отменить изменения");
	BoundaryLabel->Caption = tr("Формат boundary при заполнении:");
	Hint->Caption = tr("Пресет — весь шаблон письма: заголовки и тело ({%MESSAGE%}). Кнопка «Пресет» на вкладке «Заголовок» кампании заполняет им выбранный заголовок.");
	loading_ = true;
	String key = BoundaryKey();
	BoundaryBox->Items->BeginUpdate();
	BoundaryBox->Items->Clear();
	BoundaryBox->Items->Add(tr("Не менять"));
	const std::vector<macrogen::Client> &c = macrogen::BoundaryClients();
	for (size_t i = 0; i < c.size(); i++)
		BoundaryBox->Items->Add(std::string(c[i].key) == "random" ?
			tr("Случайный формат") : std::string(c[i].key) == "yandex" ?
			tr("Яндекс") : String(c[i].name));
	BoundaryBox->Items->EndUpdate();
	int select = 0;
	for (size_t i = 0; i < c.size(); i++)
		if (key == c[i].key)
			select = (int)i + 1;
	BoundaryBox->ItemIndex = select;
	loading_ = false;
	Title->Caption = current_.IsEmpty() ? tr("Пресеты заголовков") : current_;
	UpdateButtons();
}

void THeaderPresetPage::ApplyTheme() {
	theme::StyleEditor(Editor);
	if (Form1->macroEdit)
		Form1->macroEdit->ApplyTheme();
}

String THeaderPresetPage::BoundaryKey() {
	int i = BoundaryBox->ItemIndex;
	const std::vector<macrogen::Client> &c = macrogen::BoundaryClients();
	if (i >= 1 && i <= (int)c.size())
		return String(c[i - 1].key);
	if (!current_.IsEmpty() && BoundaryBox->Items->Count == 0)
		return presetstore::Boundary(current_);
	return String();
}

bool THeaderPresetPage::Confirm(const String &text) {
	LastMessage = text;
	if (AutoConfirm)
		return ConfirmAnswer;
	return MessageDlg(text, mtConfirmation, TMsgDlgButtons() << mbYes << mbNo,
		0) == mrYes;
}

void THeaderPresetPage::Message(const String &text) {
	LastMessage = text;
	if (!AutoConfirm)
		ShowMessage(text);
}

String THeaderPresetPage::AskName(const String &caption, const String &value) {
	String name = value;
	if (!InputQuery(caption, tr("Название пресета:"), name))
		return String();
	return name.Trim();
}

bool THeaderPresetPage::Dirty() {
	return !current_.IsEmpty() && Editor->Text != saved_;
}

void THeaderPresetPage::UpdateButtons() {
	bool has = !current_.IsEmpty();
	CloneBtn->Enabled = has;
	RenameBtn->Enabled = has;
	DeleteBtn->Enabled = has;
	SaveBtn->Enabled = has && Dirty();
	RevertBtn->Enabled = has && Dirty();
	Editor->ReadOnly = !has;
	BoundaryBox->Enabled = has;
}

void THeaderPresetPage::Load() {
	std::vector<String> names = presetstore::Names();
	String keep = current_;
	List->Items->BeginUpdate();
	List->Items->Clear();
	for (size_t i = 0; i < names.size(); i++)
		List->Items->Add(names[i]);
	List->Items->EndUpdate();
	int at = keep.IsEmpty() ? -1 : List->Items->IndexOf(keep);
	if (at < 0 && List->Items->Count > 0)
		at = 0;
	if (at >= 0 && !Dirty()) {
		List->ItemIndex = at;
		ShowPreset(List->Items->Strings[at]);
	}
	else if (at >= 0)
		List->ItemIndex = at;
	else
		ShowPreset("");
}

void THeaderPresetPage::ShowPreset(const String &name) {
	String text;
	current_ = name.IsEmpty() || !presetstore::Load(name, text) ? String() : name;
	saved_ = current_.IsEmpty() ? String() : text;
	loading_ = true;
	TNotifyEvent change = Editor->OnChange;
	Editor->OnChange = NULL;
	Editor->Text = saved_;
	saved_ = Editor->Text; // as the editor keeps it (line ends)
	Editor->OnChange = change;
	String key = current_.IsEmpty() ? String() : presetstore::Boundary(current_);
	const std::vector<macrogen::Client> &c = macrogen::BoundaryClients();
	int select = 0;
	for (size_t i = 0; i < c.size(); i++)
		if (key == c[i].key)
			select = (int)i + 1;
	BoundaryBox->ItemIndex = select;
	loading_ = false;
	Title->Caption = current_.IsEmpty() ? tr("Пресеты заголовков") : current_;
	Status->Caption = "";
	UpdateButtons();
}

bool THeaderPresetPage::BeforeSwitch() {
	if (!Dirty())
		return true;
	if (!Confirm(Format(tr("Сохранить изменения пресета «%s»?"),
		ARRAYOFCONST((current_))))) {
		ShowPreset(current_); // "no": the edit goes, the saved text is back
		return true;
	}
	return SaveCurrent();
}

bool THeaderPresetPage::Select(const String &name) {
	int at = List->Items->IndexOf(name);
	if (at < 0)
		return false;
	if (SameText(current_, name))
		return true;
	if (!BeforeSwitch())
		return false;
	List->ItemIndex = at;
	ShowPreset(List->Items->Strings[at]);
	return true;
}

void __fastcall THeaderPresetPage::ListClick(TObject *Sender) {
	int at = List->ItemIndex;
	if (at < 0)
		return;
	String name = List->Items->Strings[at];
	if (SameText(name, current_))
		return;
	if (!BeforeSwitch()) {
		List->ItemIndex = List->Items->IndexOf(current_);
		return;
	}
	ShowPreset(name);
}

void __fastcall THeaderPresetPage::EditorChange(TObject *Sender) {
	if (!loading_) {
		Status->Caption = "";
		UpdateButtons();
	}
}

void __fastcall THeaderPresetPage::BoundaryChange(TObject *Sender) {
	if (loading_ || current_.IsEmpty())
		return;
	presetstore::SetBoundary(current_, BoundaryKey());
	Status->Caption = tr("Сохранено");
}

bool THeaderPresetPage::SaveCurrent() {
	if (current_.IsEmpty())
		return false;
	if (!presetstore::Save(current_, Editor->Text)) {
		Message(tr("Не удалось записать файл пресета."));
		return false;
	}
	saved_ = Editor->Text;
	Status->Caption = tr("Сохранено");
	UpdateButtons();
	return true;
}

bool THeaderPresetPage::NewPreset(const String &name) {
	return CreatePreset(name, false);
}

bool THeaderPresetPage::ClonePreset(const String &name) {
	return CreatePreset(name, true);
}

// copy: the text and boundary of the shown preset, else an empty preset
bool THeaderPresetPage::CreatePreset(const String &name, bool copy) {
	String n = name.Trim();
	if (!presetstore::ValidName(n)) {
		Message(tr("Такое название пресета не подходит: не больше 64 знаков, без знаков / : * ? < > | [ ], обратной косой черты и кавычек, не имя устройства Windows (CON, NUL…), без пробела в начале или в конце."));
		return false;
	}
	if (presetstore::Exists(n)) {
		Message(tr("Пресет с таким названием уже есть."));
		return false;
	}
	if (!BeforeSwitch())
		return false;
	String text = copy && !current_.IsEmpty() ? Editor->Text : String();
	String boundary = copy && !current_.IsEmpty() ?
		presetstore::Boundary(current_) : String();
	if (!presetstore::Save(n, text)) {
		Message(tr("Не удалось записать файл пресета."));
		return false;
	}
	presetstore::SetBoundary(n, boundary);
	current_ = "";
	Load();
	Select(n);
	return true;
}

bool THeaderPresetPage::RenamePreset(const String &name) {
	String n = name.Trim();
	if (current_.IsEmpty() || n == current_)
		return false;
	if (!presetstore::ValidName(n)) {
		Message(tr("Такое название пресета не подходит: не больше 64 знаков, без знаков / : * ? < > | [ ], обратной косой черты и кавычек, не имя устройства Windows (CON, NUL…), без пробела в начале или в конце."));
		return false;
	}
	if (presetstore::Exists(n) && !SameText(n, current_)) {
		Message(tr("Пресет с таким названием уже есть."));
		return false;
	}
	if (!BeforeSwitch())
		return false;
	if (!presetstore::Rename(current_, n)) {
		Message(tr("Не удалось переименовать пресет."));
		return false;
	}
	current_ = n;
	Load();
	Title->Caption = current_;
	return true;
}

bool THeaderPresetPage::DeletePreset() {
	if (current_.IsEmpty())
		return false;
	if (!Confirm(Format(tr("Удалить пресет «%s»?"), ARRAYOFCONST((current_)))))
		return false;
	int at = List->ItemIndex;
	if (!presetstore::Remove(current_)) {
		Message(tr("Не удалось удалить файл пресета."));
		return false;
	}
	saved_ = Editor->Text; // nothing to save any more
	current_ = "";
	Load();
	if (List->Items->Count > 0) {
		at = at >= List->Items->Count ? List->Items->Count - 1 : at;
		List->ItemIndex = at < 0 ? 0 : at;
		ShowPreset(List->Items->Strings[List->ItemIndex]);
	}
	return true;
}

int THeaderPresetPage::RestoreBuiltins() {
	if (!Confirm(tr("Записать встроенные пресеты The Bat! заново? Их правки пропадут, остальные пресеты не изменятся.")))
		return 0;
	if (!BeforeSwitch())
		return 0;
	int n = presetstore::RestoreBuiltins();
	String keep = current_;
	current_ = "";
	Load();
	if (!keep.IsEmpty())
		Select(keep);
	Status->Caption = tr("Встроенные пресеты записаны");
	return n;
}

void __fastcall THeaderPresetPage::NewClick(TObject *Sender) {
	String name = AskName(tr("Новый пресет"), presetstore::FreeName(tr("Новый пресет")));
	if (!name.IsEmpty())
		NewPreset(name);
}

void __fastcall THeaderPresetPage::CloneClick(TObject *Sender) {
	if (current_.IsEmpty())
		return;
	String base = current_;
	String suffix = " - " + tr("копия");
	if (base.Length() + suffix.Length() > 58) // room for " (2)"
		base = base.SubString(1, 58 - suffix.Length()).TrimRight();
	String name = AskName(tr("Клонировать пресет"),
		presetstore::FreeName(base + suffix));
	if (!name.IsEmpty())
		ClonePreset(name);
}

void __fastcall THeaderPresetPage::RenameClick(TObject *Sender) {
	if (current_.IsEmpty())
		return;
	String name = AskName(tr("Переименовать пресет"), current_);
	if (!name.IsEmpty())
		RenamePreset(name);
}

void __fastcall THeaderPresetPage::DeleteClick(TObject *Sender) {
	DeletePreset();
}

void __fastcall THeaderPresetPage::RestoreClick(TObject *Sender) {
	RestoreBuiltins();
}

void __fastcall THeaderPresetPage::SaveClick(TObject *Sender) {
	SaveCurrent();
}

void __fastcall THeaderPresetPage::RevertClick(TObject *Sender) {
	ShowPreset(current_);
}

// ---------------------------------------------------------------------------
__fastcall THeaderPresetButton::THeaderPresetButton(TComponent *owner,
	TControl *macros, TControl *preview) : TComponent(owner), AutoConfirm(false) {
	presetstore::SeedIfNeeded();
	Button = new TButton(this);
	Button->Parent = macros->Parent;
	Button->SetBounds(macros->Left + macros->Width + 8, macros->Top, 124,
		macros->Height);
	Button->OnClick = ButtonClick;
	preview->Left = Button->Left + Button->Width + 8;
	Menu = new TPopupMenu(this);
	Menu->AutoHotkeys = maManual;
	RefreshTexts();
}

void THeaderPresetButton::RefreshTexts() {
	Button->Caption = tr("Пресет") + L" \x25BE";
	Button->Hint = tr("Заполнить выбранный заголовок пресетом (настройки, вкладка «Пресеты заголовков»)");
	Button->ShowHint = true;
}

void THeaderPresetButton::BuildMenu() {
	Menu->Items->Clear();
	names_ = presetstore::Names();
	for (size_t i = 0; i < names_.size(); i++) {
		TMenuItem *it = new TMenuItem(Menu);
		it->Caption = Esc(names_[i]);
		it->Tag = (int)i;
		it->OnClick = PresetClick;
		Menu->Items->Add(it);
	}
	if (names_.empty()) {
		TMenuItem *none = new TMenuItem(Menu);
		none->Caption = tr("Пресетов нет");
		none->Enabled = false;
		Menu->Items->Add(none);
	}
	TMenuItem *sep = new TMenuItem(Menu);
	sep->Caption = "-";
	Menu->Items->Add(sep);
	TMenuItem *setup = new TMenuItem(Menu);
	setup->Caption = tr("Настроить пресеты…");
	setup->OnClick = SetupClick;
	Menu->Items->Add(setup);
}

void __fastcall THeaderPresetButton::ButtonClick(TObject *Sender) {
	BuildMenu();
	TPoint pt = Button->ClientToScreen(TPoint(0, Button->Height));
	Menu->Popup(pt.x, pt.y);
}

void __fastcall THeaderPresetButton::PresetClick(TObject *Sender) {
	TMenuItem *it = dynamic_cast<TMenuItem*>(Sender);
	if (it && it->Tag >= 0 && it->Tag < (int)names_.size())
		Apply(names_[it->Tag]);
}

void __fastcall THeaderPresetButton::SetupClick(TObject *Sender) {
	Form1->ShowView(3);
	if (SettingsForm)
		SettingsForm->ShowPresets("");
}

bool THeaderPresetButton::Apply(const String &name) {
	LastMessage = "";
	if (!Form1 || Form1->nowIndexCompany < 0)
		return false;
	int at = Form1->CheckListBox2->ItemIndex;
	if (at < 0) {
		LastMessage = tr("Выберите заголовок в списке справа на вкладке «Заголовок».");
		if (!AutoConfirm)
			ShowMessage(LastMessage);
		return false;
	}
	// an unsaved edit of this preset in the settings is saved first (or not)
	if (SettingsForm && SettingsForm->PresetPage() &&
		SameText(SettingsForm->PresetPage()->Current(), name))
		SettingsForm->PresetPage()->BeforeSwitch();
	String text;
	if (!presetstore::Load(name, text)) {
		LastMessage = tr("Не удалось прочитать файл пресета.");
		if (!AutoConfirm)
			ShowMessage(LastMessage);
		return false;
	}
	String header = Form1->CheckListBox2->Items->Strings[at];
	String key = presetstore::Boundary(name);
	String want = key.IsEmpty() ? String() : "{%RND_BOUNDARY(" + key + ")%}";
	bool boundary = !want.IsEmpty() && Form1->Edit11->Text != want;
	if (!Form1->SynEdit2->Text.Trim().IsEmpty() || boundary) {
		LastMessage = Format(tr("Заменить текст заголовка «%s» пресетом «%s»?"),
			ARRAYOFCONST((header, name)));
		if (boundary)
			LastMessage += "\n" + tr("Формат boundary кампании тоже сменится на формат пресета.");
		if (!AutoConfirm && MessageDlg(LastMessage, mtConfirmation,
			TMsgDlgButtons() << mbYes << mbNo, 0) != mrYes)
			return false;
	}
	// as one edit (Ctrl+Z brings the old text back), then saved as usual
	Synedit::TSynEdit *ed = Form1->SynEdit2;
	TNotifyEvent change = ed->OnChange;
	ed->OnChange = NULL;
	ed->ReadOnly = false;
	ed->SelectAll();
	ed->SelText = text;
	ed->CaretXY = Synedittypes::BufferCoord(1, 1);
	ed->OnChange = change;
	Form1->SynEdit2Exit(Form1);
	if (boundary) {
		// an own boundary template is kept, as the Macros window does: anything
		// but the format of a mail program
		String now = Form1->Edit11->Text;
		bool program = false;
		const std::vector<macrogen::Client> &c = macrogen::BoundaryClients();
		for (size_t k = 0; k < c.size(); k++)
			program = program || now == "{%RND_BOUNDARY(" + String(c[k].key) + ")%}";
		if (!now.Trim().IsEmpty() && !program)
			Form1->Ini->WriteString("Edit", "11Own", now);
		Form1->Edit11->Text = want; // its OnChange writes the campaign
	}
	LogEvent(Form1->nowIndexCompany, sendlog::KInfo, 0, "", "", "", "", "",
		Format(tr("Заголовок «%s» заполнен пресетом «%s»."),
		ARRAYOFCONST((header, name))));
	return true;
}
