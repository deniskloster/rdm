// ---------------------------------------------------------------------------
// SmtpDialogPage - see SmtpDialogPage.h.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "SmtpDialogPage.h"
#include "SmtpDialogStore.h"
#include "Unit1.h"
#include "Lang.h"
#include "Theme.h"

#pragma package(smart_init)

namespace {

const char *const kPresetIds[] = {"postfix", "exim", "classic"};
const int kPresetCount = 3;

std::string Utf8(const String &s) {
	UTF8String u = UTF8String(s);
	return std::string(u.c_str(), u.Length());
}

String FromUtf8(const std::string &s) {
	return UTF8ToString(RawByteString(s.c_str(), (int)s.size()));
}

String JsonDetail(const std::string &key) {
	if (key == "value")
		return tr("ожидается значение");
	if (key == "comma-array")
		return tr("ожидается «,» или «]»");
	if (key == "comma-object")
		return tr("ожидается «,» или «}»");
	if (key == "colon")
		return tr("ожидается «:»");
	if (key == "key")
		return tr("ожидается имя поля в кавычках");
	if (key == "string")
		return tr("строка не закрыта кавычкой");
	if (key == "escape")
		return tr("неверная escape-последовательность");
	if (key == "number")
		return tr("неверное число");
	if (key == "trailing")
		return tr("лишний текст после массива");
	if (key == "control")
		return tr("управляющий символ в строке");
	return String(key.c_str());
}

TPanel *Panel(TComponent *o, TWinControl *p, TAlign align, int size) {
	TPanel *x = new TPanel(o);
	x->Parent = p;
	x->BevelOuter = bvNone;
	x->Caption = "";
	x->ParentBackground = true;
	x->Align = align;
	if (align == alLeft || align == alRight)
		x->Width = size;
	else if (align == alTop || align == alBottom)
		x->Height = size;
	return x;
}

TButton *Button(TComponent *o, TWinControl *p, int x, int y, int w,
	TNotifyEvent ev) {
	TButton *b = new TButton(o);
	b->Parent = p;
	b->SetBounds(x, y, w, 26);
	b->OnClick = ev;
	return b;
}

TLabel *Label(TComponent *o, TWinControl *p, int x, int y, int w) {
	TLabel *l = new TLabel(o);
	l->Parent = p;
	l->AutoSize = false;
	l->SetBounds(x, y, w, 17);
	l->EllipsisPosition = epEndEllipsis;
	return l;
}

} // namespace

String SmtpDialogTitle(const String &presetId, const String &text) {
	String name;
	if (presetId == "postfix")
		name = "Postfix";
	else if (presetId == "exim")
		name = "Exim";
	else if (presetId == "classic")
		name = tr("RDM (как раньше)");
	else
		return tr("Свой SMTP-диалог");
	std::string json;
	smtpdialog::PresetJson(AnsiString(presetId).c_str(), json);
	if (!smtpdialog::SameDialog(Utf8(text), json))
		name += tr(", изменён");
	return name;
}

String DialogProblemText(const smtpdialog::Problem &p) {
	String what, d = FromUtf8(p.detail);
	switch (p.code) {
	case smtpdialog::PrJson:
		what = tr("ошибка JSON: ") + JsonDetail(p.detail);
		break;
	case smtpdialog::PrNotArray:
		what = tr("диалог должен быть массивом [ ... ]");
		break;
	case smtpdialog::PrEmpty:
		what = tr("в диалоге нет шагов");
		break;
	case smtpdialog::PrNotObject:
		what = tr("шаг должен быть объектом { ... }");
		break;
	case smtpdialog::PrUnknownField:
		what = tr("неизвестное поле ") + d;
		break;
	case smtpdialog::PrUnknownAction:
		what = tr("неизвестное действие ") + d;
		break;
	case smtpdialog::PrMissingField:
		what = tr("нет поля ") + d;
		break;
	case smtpdialog::PrBadType:
		what = tr("неверный тип поля ") + d;
		break;
	case smtpdialog::PrBadCode:
		what = tr("код ответа должен быть от 100 до 599");
		break;
	case smtpdialog::PrBadMs:
		what = tr("пауза должна быть от 1 до 600000 мс");
		break;
	case smtpdialog::PrBadMethod:
		what = tr("method должен быть login или plain");
		break;
	case smtpdialog::PrRawNewline:
		what = tr("в raw должна быть одна строка");
		break;
	case smtpdialog::PrRawEmpty:
		what = tr("пустая команда");
		break;
	case smtpdialog::PrUnknownMacro:
		what = tr("неизвестный макрос ") + d;
		break;
	case smtpdialog::PrNoData:
		what = tr("нет шага data");
		break;
	case smtpdialog::PrManyData:
		what = tr("шаг data должен быть один");
		break;
	case smtpdialog::PrNoRcpt:
		what = tr("перед data нужна команда с {{TO}}");
		break;
	case smtpdialog::PrNoDataCommand:
		what = tr("перед data нужна команда DATA и её проверка (354)");
		break;
	case smtpdialog::PrRepliesBeforeData:
		what = tr("перед data не проверен ответ на ") + d;
		break;
	case smtpdialog::PrPendingBeforeTls:
		what = tr("перед starttls не проверен ответ на ") + d;
		break;
	case smtpdialog::PrTlsWithoutEhlo:
		what = tr("перед starttls нужен EHLO");
		break;
	case smtpdialog::PrPendingBeforeAuth:
		what = tr("перед auth не проверен ответ на ") + d;
		break;
	case smtpdialog::PrExpectWithoutCommand:
		what = tr("expect, а команды без ответа нет");
		break;
	case smtpdialog::PrUnanswered:
		what = tr("нет expect для ответа на ") +
			(d == "CONNECT" ? tr("приветствие сервера") : d);
		break;
	default:
		what = tr("ошибка");
		break;
	}
	if (p.step > 0)
		return tr("Шаг ") + IntToStr(p.step) + (p.line > 0 ? tr(" (строка ") +
			IntToStr(p.line) + ")" : String()) + ": " + what;
	if (p.line > 0)
		return tr("Строка ") + IntToStr(p.line) + ": " + what;
	return what;
}

__fastcall TSmtpDialogPage::TSmtpDialogPage(TComponent *owner,
	TPageControl *pages, TControl *heloLabel, TControl *heloEdit)
	: TComponent(owner), AutoConfirm(false), loading_(false), asking_(false) {
	Sheet = new TTabSheet(this);
	Sheet->PageControl = pages;
	Sheet->BorderWidth = 6;

	TPanel *top = Panel(this, Sheet, alTop, 66);
	PresetLabel = Label(this, top, 0, 8, 96);
	PresetBox = new TComboBox(this);
	PresetBox->Parent = top;
	PresetBox->Style = csDropDownList;
	PresetBox->SetBounds(100, 4, 190, 23);
	ApplyBtn = Button(this, top, 298, 3, 140, ApplyClick);
	Status = Label(this, top, 446, 8, 230);
	heloLabel->Parent = top;
	heloLabel->SetBounds(0, 40, 96, 17);
	heloEdit->Parent = top;
	heloEdit->SetBounds(100, 36, 190, 23);
	HeloHint = Label(this, top, 298, 40, 378);

	TPanel *bottom = Panel(this, Sheet, alBottom, 36);
	CheckBtn = Button(this, bottom, 0, 6, 100, CheckClick);
	SaveBtn = Button(this, bottom, 106, 6, 100, SaveClick);
	RevertBtn = Button(this, bottom, 212, 6, 150, RevertClick);
	Result = Label(this, bottom, 370, 11, 300);
	Result->Anchors = TAnchors() << akLeft << akTop << akRight;
	Result->ShowHint = true;

	Help = new TMemo(this);
	Help->Parent = Sheet;
	Help->Align = alRight;
	Help->Width = 232;
	Help->ReadOnly = true;
	Help->ScrollBars = ssVertical;
	Help->WordWrap = true;
	Help->AlignWithMargins = true;
	Help->Margins->Top = 0;
	Help->Margins->Bottom = 0;
	Help->Margins->Right = 0;

	Editor = new Synedit::TSynEdit(this);
	Editor->Parent = Sheet;
	Editor->Align = alClient;
	Editor->WantTabs = true;
	Editor->OnChange = EditorChange;
	theme::StyleEditor(Editor);
	RefreshTexts();
}

void TSmtpDialogPage::RefreshTexts() {
	Sheet->Caption = tr("SMTP-диалог");
	PresetLabel->Caption = tr("Пресет:");
	ApplyBtn->Caption = tr("Загрузить пресет");
	HeloHint->Caption = tr("Пусто — домен отправителя. Можно макросы.");
	CheckBtn->Caption = tr("Проверить");
	SaveBtn->Caption = tr("Сохранить");
	RevertBtn->Caption = tr("Отменить изменения");
	int index = PresetBox->ItemIndex;
	PresetBox->Items->BeginUpdate();
	PresetBox->Items->Clear();
	PresetBox->Items->Add("Postfix");
	PresetBox->Items->Add("Exim");
	PresetBox->Items->Add(tr("RDM (как раньше)"));
	PresetBox->Items->EndUpdate();
	PresetBox->ItemIndex = index;
	Help->Lines->Text =
		tr("Шаги — JSON-массив, по шагу в строке:") + "\r\n" +
		tr("send — команда (raw). Строка с {{TO}} уходит на каждого получателя.") +
		"\r\n" +
		tr("expect — ждать ответ с кодом code.") + "\r\n" +
		tr("starttls — шифрование по профилю TLS кампании, затем снова EHLO.") +
		"\r\n" +
		tr("auth — вход SMTP-аккаунта (method: login или plain); при отправке на MX пропускается.") +
		"\r\n" +
		tr("data — текст письма и «.».") + "\r\n" +
		tr("sleep — пауза ms.") + "\r\n" +
		tr("У каждого шага можно comment и enabled: false (шаг пропускается).") + "\r\n\r\n" +
		tr("Подряд идущие send уходят одной пачкой, если сервер объявил PIPELINING.") +
		"\r\n" +
		tr("SIZE, BODY=8BITMIME и SMTPUTF8 в MAIL уходят, только если сервер их объявил (BODY — только у 8-битного письма).") +
		"\r\n\r\n" +
		tr("Макросы: {{HELO}} {{FROM}} {{TO}} {{SIZE}} {{SIZE_PLUS}} (размер + 1024).") +
		"\r\n" +
		tr("Ответ на «.» ждётся по тайм-ауту кампании.");
	UpdateState();
}

void TSmtpDialogPage::ApplyTheme() {
	TNotifyEvent change = Editor->OnChange;
	Editor->OnChange = NULL;
	try {
		theme::StyleEditor(Editor);
	}
	__finally {
		Editor->OnChange = change;
	}
}

String TSmtpDialogPage::Campaign() {
	return Form1 && Form1->nowIndexCompany >= 0 ?
		Form1->companies[Form1->nowIndexCompany] : String();
}

bool TSmtpDialogPage::Dirty() {
	return !campaign_.IsEmpty() && Editor->Text != saved_;
}

bool TSmtpDialogPage::Confirm(const String &text) {
	if (AutoConfirm)
		return true;
	return MessageDlg(text, mtConfirmation, TMsgDlgButtons() << mbYes << mbNo,
		0) == mrYes;
}

void TSmtpDialogPage::Load() {
	campaign_ = Campaign();
	loading_ = true;
	try {
		if (campaign_.IsEmpty()) {
			Editor->Clear();
			presetId_ = "";
		}
		else
			Editor->Text = smtpdialogstore::LoadText(campaign_, Form1->Ini,
				presetId_);
	}
	__finally {
		loading_ = false;
	}
	saved_ = Editor->Text;
	Result->Caption = "";
	Result->Hint = "";
	Sheet->Enabled = !campaign_.IsEmpty();
	UpdateState();
}

void TSmtpDialogPage::BeforeSwitch() {
	if (!Dirty())
		return;
	if (!Confirm(StringReplace(tr("Сохранить изменения SMTP-диалога кампании «%s»?"),
		"%s", campaign_, TReplaceFlags())))
		return;
	if (CheckText(false))
		SaveText();
	else
		MessageDlg(tr("В SMTP-диалоге ошибка, изменения не сохранены.") + "\r\n" +
			Result->Caption, mtWarning, TMsgDlgButtons() << mbOK, 0);
}

void __fastcall TSmtpDialogPage::EditorChange(TObject *Sender) {
	if (!loading_)
		UpdateState();
}

void TSmtpDialogPage::UpdateState() {
	bool dirty = Dirty();
	SaveBtn->Enabled = dirty;
	RevertBtn->Enabled = dirty;
	int index = -1;
	for (int i = 0; i < kPresetCount; i++)
		if (presetId_ == kPresetIds[i])
			index = i;
	if (PresetBox->ItemIndex < 0 || !PresetBox->Focused())
		PresetBox->ItemIndex = index;
	ApplyBtn->Enabled = !campaign_.IsEmpty();
	CheckBtn->Enabled = !campaign_.IsEmpty();
	String title = campaign_.IsEmpty() ? String() :
		SmtpDialogTitle(presetId_, Editor->Text);
	Status->Caption = index < 0 ? title : tr("Основан на: ") + title;
}

bool TSmtpDialogPage::CheckText(bool showOk) {
	std::vector<smtpdialog::Step> steps;
	smtpdialog::Problem problem;
	bool ok = smtpdialog::Load(Utf8(Editor->Text), steps, problem);
	if (ok) {
		if (showOk)
			Result->Caption = tr("Ошибок нет");
		Result->Hint = "";
		return true;
	}
	Result->Caption = DialogProblemText(problem);
	Result->Hint = Result->Caption;
	if (problem.line > 0 && problem.line <= Editor->Lines->Count) {
		Editor->CaretX = 1;
		Editor->CaretY = problem.line;
		if (Editor->CanFocus())
			Editor->SetFocus();
	}
	return false;
}

void TSmtpDialogPage::SaveText() {
	String error;
	if (smtpdialogstore::Save(campaign_, Form1->Ini, Editor->Text, presetId_,
		error)) {
		saved_ = Editor->Text;
		Result->Caption = tr("Сохранено");
	}
	else
		Result->Caption = tr("Не сохранено: ") + error;
	UpdateState();
}

void __fastcall TSmtpDialogPage::ApplyClick(TObject *Sender) {
	int index = PresetBox->ItemIndex;
	if (campaign_.IsEmpty() || index < 0 || index >= kPresetCount || asking_)
		return;
	asking_ = true; // one question at a time (a second click while it is open)
	bool yes = false;
	try {
		yes = Confirm(StringReplace(
			tr("Заменить SMTP-диалог кампании пресетом «%s»?"), "%s",
			PresetBox->Items->Strings[index], TReplaceFlags()));
	}
	__finally {
		asking_ = false;
	}
	if (!yes)
		return;
	std::string json;
	smtpdialog::PresetJson(kPresetIds[index], json);
	presetId_ = kPresetIds[index];
	loading_ = true;
	try {
		Editor->Text = FromUtf8(json);
	}
	__finally {
		loading_ = false;
	}
	SaveText();
}

void __fastcall TSmtpDialogPage::CheckClick(TObject *Sender) {
	CheckText(true);
}

void __fastcall TSmtpDialogPage::SaveClick(TObject *Sender) {
	if (CheckText(false))
		SaveText();
}

void __fastcall TSmtpDialogPage::RevertClick(TObject *Sender) {
	loading_ = true;
	try {
		Editor->Text = saved_;
	}
	__finally {
		loading_ = false;
	}
	Result->Caption = "";
	UpdateState();
}
