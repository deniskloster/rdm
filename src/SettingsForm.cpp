// ---------------------------------------------------------------------------
// SettingsForm - program settings: language, theme, Telegram notifications.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "SettingsForm.h"
#include "Unit1.h"
#include "Lang.h"
#include "Theme.h"
#include "Telegram.h"
#include "TlsPage.h"
#include <Vcl.Clipbrd.hpp>
#include <algorithm>
#include "HeaderPresetPage.h"
// ---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TSettingsForm *SettingsForm;

// ---------------------------------------------------------------------------
__fastcall TSettingsForm::TSettingsForm(TComponent *Owner)
	: TForm(Owner), FTabTls(NULL), FTlsPage(NULL), FTabPresets(NULL),
	FPresetPage(NULL), FLoading(false), FClosing(false), FFilter(0), FBusy(false),
	FDnsThread(NULL), FDnsRunning(false) {
	// coloured status text: keep our font colour under the VCL style
	DkimStatus->StyleElements = TStyleElements() << seClient << seBorder;
	// The TLS profiles tab: controls are built in code (TlsPage).
	FTabTls = new TTabSheet(this);
	FTabTls->PageControl = Pages;
	FTabTls->Caption = "TLS";
	FTabTls->BorderWidth = 4;
	FTlsPage = new TTlsPage(this, FTabTls);
	// 1.0.10: header presets, built in code too
	FTabPresets = new TTabSheet(this);
	FTabPresets->PageControl = Pages;
	FTabPresets->BorderWidth = 8;
	FPresetPage = new THeaderPresetPage(this, FTabPresets);
}

// ---------------------------------------------------------------------------
void TSettingsForm::RefreshTexts() {
	bool loading = FLoading;
	FLoading = true;
	LangBox->Items->Clear();
	LangBox->Items->Add("English");
	LangBox->Items->Add(cp("Русский"));
	LangBox->ItemIndex = i18n::Current() == i18n::Ru ? 1 : 0;
	ThemeBox->Items->Clear();
	ThemeBox->Items->Add(tr("Тёмная"));
	ThemeBox->Items->Add(tr("Светлая"));
	ThemeBox->ItemIndex = theme::Current() == theme::Light ? 1 : 0;
	if (DkimCampaign->Items->Count > 0)
		DkimCampaign->Items->Strings[0] = tr("Все кампании");
	if (DkimCampaign->ItemIndex < 0 && DkimCampaign->Items->Count > 0)
		DkimCampaign->ItemIndex = 0;
	FLoading = loading;
	FillDkimGrid();
	DkimSummary->Invalidate();
	if (FTlsPage)
		FTlsPage->RefreshTexts();
	if (FTabPresets)
		FTabPresets->Caption = tr("Пресеты заголовков");
	if (FPresetPage)
		FPresetPage->RefreshTexts();
}

// ---------------------------------------------------------------------------
void TSettingsForm::ShowPage(int index) {
	if (index >= 0 && index < Pages->PageCount)
		Pages->ActivePageIndex = index;
}

// ---------------------------------------------------------------------------
void __fastcall TSettingsForm::FormShow(TObject *Sender) {
	FLoading = true;
	RefreshTexts();
	telegram::Config c = telegram::Load();
	TgEnabled->Checked = c.enabled;
	TgToken->Text = c.token;
	TgChat->Text = c.chatId;
	TgProxy->Text = c.proxy;
	TgOnStart->Checked = c.onStart;
	TgOnFinish->Checked = c.onFinish;
	TgOnProgress->Checked = c.onProgress;
	TgMinutes->Text = IntToStr(c.progressMinutes);
	TgShowToken->Checked = false;
	TgToken->PasswordChar = L'*';
	TgStatus->Caption = "";
	TgTest->Enabled = true;
	FLoading = false;
	LoadDmarc();
	theme::PrepareGrid(DkimGrid, 26);
	if (Pages->ActivePage == TabDkim && !FBusy)
		LoadDkim();
}

// ---------------------------------------------------------------------------
void __fastcall TSettingsForm::LangBoxSelect(TObject *Sender) {
	if (FLoading)
		return;
	i18n::Lang wanted = LangBox->ItemIndex == 1 ? i18n::Ru : i18n::En;
	if (wanted != i18n::Current())
		Form1->ChangeLanguage(wanted == i18n::Ru ? 1 : 0);
	RefreshTexts();
}

// ---------------------------------------------------------------------------
void __fastcall TSettingsForm::ThemeBoxSelect(TObject *Sender) {
	if (FLoading)
		return;
	int wanted = ThemeBox->ItemIndex == 1 ? theme::Light : theme::Dark;
	if (wanted != theme::Current())
		Form1->ChangeTheme(wanted);
	RefreshTexts();
}

// ---------------------------------------------------------------------------
void TSettingsForm::SaveTelegram() {
	if (FLoading)
		return;
	telegram::Config c;
	c.enabled = TgEnabled->Checked;
	c.token = TgToken->Text.Trim();
	c.chatId = TgChat->Text.Trim();
	c.proxy = TgProxy->Text.Trim();
	c.onStart = TgOnStart->Checked;
	c.onFinish = TgOnFinish->Checked;
	c.onProgress = TgOnProgress->Checked;
	c.progressMinutes = StrToIntDef(TgMinutes->Text, 30);
	if (c.progressMinutes < 1)
		c.progressMinutes = 1;
	if (c.progressMinutes > 1440)
		c.progressMinutes = 1440;
	try {
		telegram::Save(c);
	}
	catch (Exception &e) {
		TgStatus->Caption = e.Message;
	}
}

// ---------------------------------------------------------------------------
void __fastcall TSettingsForm::TgChanged(TObject *Sender) {
	SaveTelegram();
}

// ---------------------------------------------------------------------------
void __fastcall TSettingsForm::TgShowTokenClick(TObject *Sender) {
	TgToken->PasswordChar = TgShowToken->Checked ? L'\0' : L'*';
}

// ---------------------------------------------------------------------------
void __fastcall TSettingsForm::TgTestClick(TObject *Sender) {
	SaveTelegram();
	telegram::Config c = telegram::Load();
	if (c.token.IsEmpty() || c.chatId.IsEmpty()) {
		TgStatus->Caption = tr("Укажите токен бота и Chat ID.");
		return;
	}
	TgTest->Enabled = false;
	TgStatus->Caption = tr("Отправляю...");
	telegram::SendAsync(c, "<b>RDM</b>: " +
		telegram::Html(tr("тестовое сообщение, уведомления работают.")), TestDone);
}

// ---------------------------------------------------------------------------
void __fastcall TSettingsForm::TestDone(bool ok, const String error) {
	TgTest->Enabled = true;
	TgStatus->Caption = ok ? tr("Сообщение отправлено.") : tr("Не отправлено: ") + error;
}
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// DKIM tab: keys of all domains. The rows come from dkimstore::BuildRows();
// the five summary cards count the rows of the chosen campaign and search and
// work as a filter of the table.
// ---------------------------------------------------------------------------

namespace {

struct DnsJob {
	String domain, selector, publicKey;
};

// Looks up DNS for the rows one by one and reports each result on the UI
// thread. Owned by the form, which stops and waits for it when it closes.
class TDnsThread : public TThread {
public:
	__fastcall TDnsThread(const std::vector<DnsJob> &jobs)
		: TThread(true), FJobs(jobs), FIndex(0) {
		FreeOnTerminate = false;
	}

protected:
	void __fastcall Execute() {
		for (size_t i = 0; i < FJobs.size() && !Terminated; i++) {
			FStatus = dkimstore::CheckDns(FJobs[i].domain, FJobs[i].selector,
				FJobs[i].publicKey);
			FIndex = i;
			Synchronize(&Deliver);
		}
		Synchronize(&Finish);
	}

private:
	std::vector<DnsJob> FJobs;
	size_t FIndex;
	dkimstore::DnsStatus FStatus;

	void __fastcall Deliver() {
		SettingsForm->DnsResult(FJobs[FIndex].domain, FJobs[FIndex].selector,
			FStatus, (int)FIndex + 1, (int)FJobs.size());
	}

	void __fastcall Finish() {
		SettingsForm->DnsFinished();
	}
};

// Text of a DNS state for the table: found / missing / another key / not
// checked.
String StateText(int state, bool dkimColumn) {
	if (state == dkim::RecordOk)
		return tr("есть");
	if (state == dkim::RecordMissing)
		return tr("нет");
	if (state == dkim::RecordMismatch)
		return dkimColumn ? tr("другой ключ") : tr("нет");
	return L"\x2014";
}

// A small modal dialog built in code: a caption, an optional multi-line box
// and up to two one-line fields.
class TAskDialog {
public:
	TForm *form;
	TMemo *memo;
	TEdit *edit;
	TComboBox *combo;

	TAskDialog(const String &caption, const String &prompt, bool withMemo,
		const String &editLabel, const String &comboLabel,
		const String &okText) : memo(NULL), edit(NULL), combo(NULL) {
		form = new TForm(Application, 0);
		form->Caption = caption;
		form->BorderStyle = bsDialog;
		form->Position = poMainFormCenter;
		form->Font->Name = "Segoe UI";
		form->Font->Height = -12;
		form->ClientWidth = 520;
		int y = 12;
		TLabel *l = new TLabel(form);
		l->Parent = form;
		l->AutoSize = false;
		l->WordWrap = true;
		l->SetBounds(12, y, 496, 34);
		l->Caption = prompt;
		y += 40;
		if (withMemo) {
			memo = new TMemo(form);
			memo->Parent = form;
			memo->SetBounds(12, y, 496, 220);
			memo->ScrollBars = ssVertical;
			memo->WordWrap = false;
			y += 230;
		}
		if (!editLabel.IsEmpty()) {
			TLabel *el = new TLabel(form);
			el->Parent = form;
			el->SetBounds(12, y + 4, 120, 15);
			el->Caption = editLabel;
			edit = new TEdit(form);
			edit->Parent = form;
			edit->SetBounds(140, y, 180, 23);
			y += 32;
		}
		if (!comboLabel.IsEmpty()) {
			TLabel *cl = new TLabel(form);
			cl->Parent = form;
			cl->SetBounds(12, y + 4, 120, 15);
			cl->Caption = comboLabel;
			combo = new TComboBox(form);
			combo->Parent = form;
			combo->Style = csDropDownList;
			combo->SetBounds(140, y, 100, 23);
			combo->Items->Add("1024");
			combo->Items->Add("2048");
			combo->Items->Add("4096");
			y += 32;
		}
		y += 8;
		TButton *ok = new TButton(form);
		ok->Parent = form;
		ok->SetBounds(272, y, 140, 28);
		ok->Caption = okText;
		ok->Default = true;
		ok->ModalResult = mrOk;
		TButton *cancel = new TButton(form);
		cancel->Parent = form;
		cancel->SetBounds(418, y, 90, 28);
		cancel->Caption = tr("Отмена");
		cancel->Cancel = true;
		cancel->ModalResult = mrCancel;
		form->ClientHeight = y + 40;
		if (memo)
			form->ActiveControl = memo;
		else if (edit)
			form->ActiveControl = edit;
	}

	~TAskDialog() {
		delete form;
	}

	bool Run() {
		return form->ShowModal() == mrOk;
	}
};

} // namespace

// ---------------------------------------------------------------------------
void __fastcall TSettingsForm::FormDestroy(TObject *Sender) {
	FClosing = true;
	if (FTlsPage)
		FTlsPage->Shutdown();
	if (FDnsThread) {
		FDnsThread->Terminate();
		FDnsThread->WaitFor();
		delete FDnsThread;
		FDnsThread = NULL;
	}
}

// ---------------------------------------------------------------------------
void __fastcall TSettingsForm::PagesChange(TObject *Sender) {
	if (Pages->ActivePage == TabDkim && !FBusy)
		LoadDkim();
	if (Pages->ActivePage == FTabTls && FTlsPage)
		FTlsPage->Load();
	if (Pages->ActivePage == FTabPresets && FPresetPage)
		FPresetPage->Load();
}

// ---------------------------------------------------------------------------
void TSettingsForm::ShowPresets(const String &name) {
	if (!FTabPresets || !FPresetPage)
		return;
	Pages->ActivePage = FTabPresets;
	FPresetPage->Load();
	if (!name.IsEmpty())
		FPresetPage->Select(name);
}

// ---------------------------------------------------------------------------
void TSettingsForm::ShowDkim(const String &campaign) {
	ShowPage(2);
	FFilter = 0;
	DkimSearch->Text = "";
	LoadDkim();
	int index = campaign.IsEmpty() ? 0 : DkimCampaign->Items->IndexOf(campaign);
	DkimCampaign->ItemIndex = index >= 0 ? index : 0;
	ApplyDkimFilter();
}

// ---------------------------------------------------------------------------
void TSettingsForm::LoadDkim() {
	String keepCampaign = DkimCampaign->ItemIndex > 0 ?
		DkimCampaign->Items->Strings[DkimCampaign->ItemIndex] : String();
	int keepRow = RowAt(DkimGrid->Row);
	String keepDomain = keepRow >= 0 ? FRows[keepRow].domain : String();
	Screen->Cursor = crHourGlass;
	try {
		FRows = dkimstore::BuildRows();
	}
	__finally {
		Screen->Cursor = crDefault;
	}
	std::vector<String> names;
	for (size_t i = 0; i < FRows.size(); i++)
		for (size_t k = 0; k < FRows[i].campaigns.size(); k++)
			if (std::find(names.begin(), names.end(), FRows[i].campaigns[k]) ==
				names.end())
				names.push_back(FRows[i].campaigns[k]);
	std::sort(names.begin(), names.end());
	DkimCampaign->Items->BeginUpdate();
	DkimCampaign->Items->Clear();
	DkimCampaign->Items->Add(tr("Все кампании"));
	for (size_t i = 0; i < names.size(); i++)
		DkimCampaign->Items->Add(names[i]);
	DkimCampaign->Items->EndUpdate();
	int index = keepCampaign.IsEmpty() ? 0 :
		DkimCampaign->Items->IndexOf(keepCampaign);
	DkimCampaign->ItemIndex = index >= 0 ? index : 0;
	ApplyDkimFilter();
	for (size_t i = 0; i < FVisible.size(); i++)
		if (FRows[FVisible[i]].domain == keepDomain) {
			DkimGrid->Row = (int)i + 1;
			break;
		}
	ShowDkimDetail(DkimGrid->Row);
}

// ---------------------------------------------------------------------------
// filter: 0 all, 1 with a key, 2 DNS ok, 3 DNS error, 4 without a key.
bool TSettingsForm::RowMatches(const dkimstore::Row &row, int filter) {
	bool working = row.Working();
	switch (filter) {
	case 1:
		return working;
	case 2:
		return working && row.dns.dkim == dkim::RecordOk;
	case 3:
		return working && (row.dns.dkim == dkim::RecordMissing ||
			row.dns.dkim == dkim::RecordMismatch);
	case 4:
		return !working;
	}
	return true;
}

// Rows of the chosen campaign that contain the search text, per filter.
void TSettingsForm::CountDkim(int counts[5]) {
	for (int f = 0; f < 5; f++)
		counts[f] = 0;
	String campaign = DkimCampaign->ItemIndex > 0 ?
		DkimCampaign->Items->Strings[DkimCampaign->ItemIndex] : String();
	String search = DkimSearch->Text.Trim().LowerCase();
	for (size_t i = 0; i < FRows.size(); i++) {
		const dkimstore::Row &r = FRows[i];
		if (!campaign.IsEmpty() && std::find(r.campaigns.begin(),
			r.campaigns.end(), campaign) == r.campaigns.end())
			continue;
		if (!search.IsEmpty() && r.domain.Pos(search) == 0)
			continue;
		for (int f = 0; f < 5; f++)
			if (RowMatches(r, f))
				counts[f]++;
	}
}

void TSettingsForm::ApplyDkimFilter() {
	String campaign = DkimCampaign->ItemIndex > 0 ?
		DkimCampaign->Items->Strings[DkimCampaign->ItemIndex] : String();
	String search = DkimSearch->Text.Trim().LowerCase();
	FVisible.clear();
	for (size_t i = 0; i < FRows.size(); i++) {
		const dkimstore::Row &r = FRows[i];
		if (!campaign.IsEmpty() && std::find(r.campaigns.begin(),
			r.campaigns.end(), campaign) == r.campaigns.end())
			continue;
		if (!search.IsEmpty() && r.domain.Pos(search) == 0)
			continue;
		if (RowMatches(r, FFilter))
			FVisible.push_back((int)i);
	}
	FillDkimGrid();
	DkimSummary->Invalidate();
}

int TSettingsForm::RowAt(int gridRow) {
	int i = gridRow - 1;
	return i >= 0 && i < (int)FVisible.size() ? FVisible[i] : -1;
}

void TSettingsForm::FillDkimGrid() {
	TStringGrid *g = DkimGrid;
	g->RowCount = FVisible.empty() ? 2 : (int)FVisible.size() + 1;
	const String head[8] = {tr("Домен"), tr("Селектор"), tr("Ключ"), "DKIM",
		"DMARC", "SPF", tr("Кампаний"), tr("Проверено")};
	for (int c = 0; c < 8; c++)
		g->Cells[c][0] = head[c];
	if (FVisible.empty())
		for (int c = 0; c < 8; c++)
			g->Cells[c][1] = "";
	for (size_t i = 0; i < FVisible.size(); i++) {
		const dkimstore::Row &r = FRows[FVisible[i]];
		int row = (int)i + 1;
		g->Cells[0][row] = r.domain;
		g->Cells[1][row] = r.hasKey ? r.selector : String();
		g->Cells[2][row] = r.Working() ? IntToStr(r.bits) :
			(r.hasKey ? tr("ошибка") : tr("нет"));
		g->Cells[3][row] = r.Working() ? StateText(r.dns.dkim, true) :
			String(L"\x2014");
		g->Cells[4][row] = StateText(r.dns.dmarc, false);
		g->Cells[5][row] = StateText(r.dns.spf, false);
		g->Cells[6][row] = r.campaigns.empty() ? String(L"\x2014") :
			IntToStr((int)r.campaigns.size());
		g->Cells[7][row] = r.dns.checked.Val > 0 ?
			FormatDateTime("dd.mm hh:nn", r.dns.checked) : String(L"\x2014");
	}
	FitDkimColumns();
	g->Invalidate();
	ShowDkimDetail(g->Row);
}

// The domain column takes what the fixed columns leave.
void TSettingsForm::FitDkimColumns() {
	TStringGrid *g = DkimGrid;
	const int widths[8] = {0, 110, 64, 96, 70, 60, 80, 96};
	int rest = g->ClientWidth;
	for (int c = 1; c < 8; c++) {
		if (g->ColWidths[c] != widths[c])
			g->ColWidths[c] = widths[c];
		rest -= widths[c];
	}
	if (rest < 140)
		rest = 140;
	if (g->ColWidths[0] != rest)
		g->ColWidths[0] = rest;
}

// ---------------------------------------------------------------------------
void __fastcall TSettingsForm::DkimSummaryPaint(TObject *Sender) {
	TCanvas *c = DkimSummary->Canvas;
	const theme::Palette &p = theme::Colors();
	int counts[5];
	CountDkim(counts);
	const String labels[5] = {tr("Доменов"), tr("С ключом"),
		tr("DNS в порядке"), tr("Ошибка DNS"), tr("Без ключа")};
	const TColor colors[5] = {p.text, p.text, counts[2] ? p.ok : p.muted,
		counts[3] ? p.bad : p.muted, counts[4] ? p.warn : p.muted};
	const int gap = 8;
	int w = (DkimSummary->Width - gap * 4) / 5;
	for (int i = 0; i < 5; i++) {
		TRect r(i * (w + gap), 0, i * (w + gap) + w, DkimSummary->Height);
		bool active = i == FFilter;
		c->Pen->Width = 1;
		c->Pen->Color = active ? p.accent : p.line;
		c->Brush->Style = bsSolid;
		c->Brush->Color = active ? p.rowAlt : p.window;
		c->Rectangle(r);
		if (active) {
			TRect inner(r.Left + 1, r.Top + 1, r.Right - 1, r.Bottom - 1);
			c->Brush->Style = bsClear;
			c->Rectangle(inner);
		}
		c->Brush->Style = bsClear;
		c->Font->Name = "Segoe UI Semibold";
		c->Font->Height = -26;
		c->Font->Style = TFontStyles();
		c->Font->Color = colors[i];
		TRect num(r.Left + 14, r.Top + 6, r.Right - 8, r.Top + 42);
		String n = IntToStr(counts[i]);
		c->TextRect(num, n, TTextFormat() << tfSingleLine << tfVerticalCenter <<
			tfNoPrefix);
		c->Font->Name = Font->Name;
		c->Font->Height = Font->Height;
		c->Font->Color = active ? p.text : p.muted;
		TRect cap(r.Left + 14, r.Top + 44, r.Right - 8, r.Bottom - 6);
		String text = labels[i];
		c->TextRect(cap, text, TTextFormat() << tfSingleLine << tfNoPrefix <<
			tfEndEllipsis);
	}
	c->Brush->Style = bsSolid;
}

void __fastcall TSettingsForm::DkimSummaryMouseDown(TObject *Sender,
	TMouseButton Button, TShiftState Shift, int X, int Y) {
	const int gap = 8;
	int w = (DkimSummary->Width - gap * 4) / 5;
	int i = X / (w + gap);
	if (i < 0 || i > 4 || X - i * (w + gap) > w)
		return;
	FFilter = i == FFilter ? 0 : i;
	ApplyDkimFilter();
}

// ---------------------------------------------------------------------------
void __fastcall TSettingsForm::DkimGridDrawCell(TObject *Sender, int ACol,
	int ARow, TRect &Rect, TGridDrawState State) {
	FitDkimColumns();
	TStringGrid *g = DkimGrid;
	const theme::Palette &p = theme::Colors();
	if (ARow == 0) {
		theme::DrawGridCell(g, ACol, ARow, Rect, State, false);
		return;
	}
	if (FVisible.empty()) {
		String empty = ACol == 0 ? tr("Нет доменов. Нажмите \"Добавить домены\".") :
			String();
		String blank;
		theme::DrawGridCell(g, ACol, ARow, Rect, State, false, false, false,
			&blank);
		if (ACol == 0) {
			TCanvas *c = g->Canvas;
			c->Font->Assign(g->Font);
			c->Font->Color = p.muted;
			c->Brush->Style = bsClear;
			TRect r(Rect.Left + 8, Rect.Top, g->ClientWidth - 8, Rect.Bottom);
			c->TextRect(r, empty, TTextFormat() << tfSingleLine <<
				tfVerticalCenter << tfNoPrefix);
			c->Brush->Style = bsSolid;
		}
		return;
	}
	int index = RowAt(ARow);
	if (ACol < 2 || ACol > 7 || index < 0) {
		theme::DrawGridCell(g, ACol, ARow, Rect, State, false, false, ACol == 0);
		return;
	}
	// status columns: coloured text
	const dkimstore::Row &r = FRows[index];
	TColor color = p.muted;
	if (ACol == 2)
		color = r.Working() ? p.text : (r.hasKey ? p.bad : p.warn);
	else if (ACol == 3 && r.Working())
		color = r.dns.dkim == dkim::RecordOk ? p.ok :
			(r.dns.dkim == dkim::RecordUnknown ? p.muted : p.bad);
	else if (ACol == 4 || ACol == 5) {
		int s = ACol == 4 ? r.dns.dmarc : r.dns.spf;
		color = s == dkim::RecordOk ? p.ok :
			(s == dkim::RecordMissing ? p.warn : p.muted);
	}
	else if (ACol == 6)
		color = r.campaigns.empty() ? p.muted : p.text;
	else if (ACol == 7)
		color = p.muted;
	String text = g->Cells[ACol][ARow];
	String blank;
	theme::DrawGridCell(g, ACol, ARow, Rect, State, false, false, false, &blank);
	bool selected = State.Contains(gdSelected) || ARow == g->Row;
	TCanvas *c = g->Canvas;
	c->Font->Assign(g->Font);
	c->Font->Color = selected && g->Focused() ? p.accentText : color;
	c->Brush->Style = bsClear;
	TRect box(Rect.Left + 8, Rect.Top, Rect.Right - 8, Rect.Bottom);
	TTextFormat f = TTextFormat() << tfSingleLine << tfVerticalCenter <<
		tfEndEllipsis << tfNoPrefix;
	if (ACol == 2 || ACol == 6)
		f << tfRight;
	c->TextRect(box, text, f);
	c->Brush->Style = bsSolid;
}

void __fastcall TSettingsForm::DkimGridSelectCell(TObject *Sender, int ACol,
	int ARow, bool &CanSelect) {
	ShowDkimDetail(ARow);
}

// ---------------------------------------------------------------------------
void TSettingsForm::ShowDkimDetail(int gridRow) {
	int index = RowAt(gridRow);
	bool any = index >= 0;
	const dkimstore::Row *r = any ? &FRows[index] : NULL;
	bool working = any && r->Working();
	DkimDetail->Caption = any ? r->domain : tr("Выбранный домен");
	if (!any)
		DkimDetailText->Caption = tr("Выберите домен в таблице.");
	else if (!r->hasKey)
		DkimDetailText->Caption = tr("Ключа нет. Нажмите \"Новый ключ\" или \"Создать недостающие\".");
	else if (!working)
		DkimDetailText->Caption = tr("Ключ не читается: ") + r->keyError;
	else if (r->dns.dkim == dkim::RecordOk)
		DkimDetailText->Caption = tr("Запись DKIM в DNS найдена, ключ совпадает.");
	else if (r->dns.dkim == dkim::RecordMismatch)
		DkimDetailText->Caption = tr("В DNS другой ключ: опубликуйте запись заново.");
	else if (r->dns.dkim == dkim::RecordMissing)
		DkimDetailText->Caption = tr("Записи DKIM в DNS нет: добавьте её.");
	else
		DkimDetailText->Caption = tr("DNS ещё не проверялся.");
	if (any && !r->campaigns.empty()) {
		String names;
		for (size_t i = 0; i < r->campaigns.size(); i++)
			names += (i ? ", " : "") + r->campaigns[i];
		DkimDetailText->Hint = tr("Кампании: ") + names;
		DkimDetailText->ShowHint = true;
	}
	else
		DkimDetailText->ShowHint = false;
	DkimTxtName->Text = working ? r->selector + "._domainkey." + r->domain :
		String();
	DkimCopyName->Enabled = working && !FBusy;
	DkimCopyValue->Enabled = working && !FBusy;
	DkimNewKeyBtn->Enabled = any && !FBusy;
	DkimSelectorBtn->Enabled = working && !FBusy;
	DkimImportBtn->Enabled = any && !FBusy;
}

void TSettingsForm::SetDkimBusy(bool busy) {
	FBusy = busy;
	DkimAddBtn->Enabled = !busy;
	DkimCreateBtn->Enabled = !busy;
	DkimExportBtn->Enabled = !busy;
	DkimDeleteBtn->Enabled = !busy;
	DkimCheckBtn->Enabled = !busy || FDnsRunning;
	ShowDkimDetail(DkimGrid->Row);
}

int TSettingsForm::DefaultBits() {
	int bits = StrToIntDef(Form1->ini->ReadString("DKIM", "Bits", "2048"), 2048);
	return bits == 1024 || bits == 4096 ? bits : 2048;
}

// ---------------------------------------------------------------------------
void TSettingsForm::CreateKeys(const std::vector<String> &domains,
	const String &selector, int bits) {
	int done = 0, failed = 0;
	String lastError;
	SetDkimBusy(true);
	Screen->Cursor = crHourGlass;
	try {
		for (size_t i = 0; i < domains.size(); i++) {
			if (FClosing || Application->Terminated)
				break;
			DkimStatus->Caption = tr("Создаю ключи: ") + IntToStr((int)i + 1) +
				tr(" из ") + IntToStr((int)domains.size()) + "...";
			DkimStatus->Font->Color = theme::Colors().muted;
			Application->ProcessMessages();
			String error;
			if (dkimstore::CreateKey(domains[i], selector, bits, error))
				done++;
			else {
				failed++;
				lastError = domains[i] + ": " + error;
			}
		}
	}
	__finally {
		Screen->Cursor = crDefault;
		SetDkimBusy(false);
	}
	if (FClosing)
		return;
	LoadDkim();
	String status = tr("Создано ключей: ") + IntToStr(done);
	if (failed)
		status += tr(", ошибок: ") + IntToStr(failed) + " (" + lastError + ")";
	else if (done)
		status += tr(". Добавьте записи в DNS: кнопка \"Записи DNS\".");
	DkimStatus->Caption = status;
	DkimStatus->Font->Color = failed ? theme::Colors().bad : theme::Colors().text;
}

void __fastcall TSettingsForm::DkimAddBtnClick(TObject *Sender) {
	TAskDialog d(tr("Добавить домены"),
		tr("Вставьте домены или адреса: по одному на строку или списком через запятую. Подойдут и строки аккаунтов \"логин:пароль:адрес\"."),
		true, tr("Селектор"), tr("Длина ключа"), tr("Создать ключи"));
	d.edit->Text = dkimstore::DefaultSelector();
	d.combo->ItemIndex = d.combo->Items->IndexOf(IntToStr(DefaultBits()));
	if (!d.Run())
		return;
	String selector = d.edit->Text.Trim();
	if (!dkim::IsValidSelector(AnsiString(selector).c_str())) {
		MessageDlg(tr("Селектор: латинские буквы, цифры, '-', '_' или '.', например rdm1"),
			mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	int bits = StrToIntDef(d.combo->Text, 2048);
	Form1->ini->WriteString("DKIM", "Bits", IntToStr(bits));
	std::vector<std::string> found = dkim::ExtractDomains(
		AnsiString(d.memo->Text).c_str());
	std::vector<String> fresh;
	int existing = 0;
	for (size_t i = 0; i < found.size(); i++) {
		String domain = found[i].c_str();
		if (FileExists(dkimstore::KeyPath(domain)))
			existing++;
		else
			fresh.push_back(domain);
	}
	if (fresh.empty()) {
		DkimStatus->Caption = found.empty() ? tr("Доменов в тексте не найдено.") :
			tr("У всех найденных доменов уже есть ключи: ") + IntToStr(existing);
		DkimStatus->Font->Color = theme::Colors().warn;
		return;
	}
	String list;
	for (size_t i = 0; i < fresh.size() && i < 15; i++)
		list += fresh[i] + "\n";
	if (fresh.size() > 15)
		list += tr("и ещё ") + IntToStr((int)fresh.size() - 15) + "\n";
	String question = tr("Создать ключи для доменов: ") +
		IntToStr((int)fresh.size()) + "?\n\n" + list;
	if (existing)
		question += "\n" + tr("Уже с ключом (пропущены): ") + IntToStr(existing);
	if (MessageDlg(question, mtConfirmation, TMsgDlgButtons() << mbYes << mbNo,
		0) != mrYes)
		return;
	FFilter = 0;
	DkimCampaign->ItemIndex = 0;
	DkimSearch->Text = "";
	CreateKeys(fresh, selector, bits);
}

void __fastcall TSettingsForm::DkimCreateBtnClick(TObject *Sender) {
	std::vector<String> missing;
	for (size_t i = 0; i < FVisible.size(); i++)
		if (!FRows[FVisible[i]].hasKey)
			missing.push_back(FRows[FVisible[i]].domain);
	if (missing.empty()) {
		DkimStatus->Caption = tr("Домены без ключа в списке не найдены.");
		DkimStatus->Font->Color = theme::Colors().muted;
		return;
	}
	String selector = dkimstore::DefaultSelector();
	int bits = DefaultBits();
	if (MessageDlg(tr("Создать ключи для доменов без ключа: ") +
		IntToStr((int)missing.size()) + "?\n" + tr("Селектор ") + selector +
		tr(", длина ") + IntToStr(bits) + tr(" бит."), mtConfirmation,
		TMsgDlgButtons() << mbYes << mbNo, 0) != mrYes)
		return;
	CreateKeys(missing, selector, bits);
}

// ---------------------------------------------------------------------------
void __fastcall TSettingsForm::DkimCheckBtnClick(TObject *Sender) {
	if (FDnsRunning) {
		FDnsThread->Terminate();
		DkimCheckBtn->Enabled = false;
		return;
	}
	if (FDnsThread) { // the previous check has finished
		FDnsThread->WaitFor();
		delete FDnsThread;
		FDnsThread = NULL;
	}
	std::vector<DnsJob> jobs;
	for (size_t i = 0; i < FVisible.size(); i++) {
		const dkimstore::Row &r = FRows[FVisible[i]];
		DnsJob job;
		job.domain = r.domain;
		job.selector = r.Working() ? r.selector : String();
		job.publicKey = r.Working() ? r.publicKey : String();
		jobs.push_back(job);
	}
	if (jobs.empty())
		return;
	FDnsThread = new TDnsThread(jobs);
	FDnsRunning = true;
	SetDkimBusy(true);
	DkimCheckBtn->Caption = tr("Остановить");
	DkimStatus->Caption = tr("Проверяю DNS: 0 из ") + IntToStr((int)jobs.size());
	DkimStatus->Font->Color = theme::Colors().muted;
	FDnsThread->Start();
}

void TSettingsForm::DnsResult(const String &domain, const String &selector,
	const dkimstore::DnsStatus &status, int done, int total) {
	if (FClosing)
		return;
	for (size_t i = 0; i < FRows.size(); i++) {
		dkimstore::Row &r = FRows[i];
		if (r.domain != domain)
			continue;
		if ((r.Working() ? r.selector : String()) == selector) {
			r.dns = status;
			dkimstore::SaveDns(domain, r.hasKey ? r.selector : String(), status);
		}
		break;
	}
	DkimStatus->Caption = tr("Проверяю DNS: ") + IntToStr(done) + tr(" из ") +
		IntToStr(total);
	FillDkimGrid();
	DkimSummary->Invalidate();
}

void TSettingsForm::DnsFinished() {
	if (FClosing)
		return;
	// The thread is still inside this call; it is freed on the next check
	// or when the form closes.
	FDnsRunning = false;
	DkimCheckBtn->Caption = tr("Проверить DNS");
	SetDkimBusy(false);
	ApplyDkimFilter();
	int counts[5];
	CountDkim(counts);
	DkimStatus->Caption = tr("DNS проверен: в порядке ") + IntToStr(counts[2]) +
		tr(", ошибок ") + IntToStr(counts[3]) + ".";
	DkimStatus->Font->Color = counts[3] ? theme::Colors().bad :
		theme::Colors().ok;
}

// ---------------------------------------------------------------------------
void __fastcall TSettingsForm::DkimExportBtnClick(TObject *Sender) {
	std::vector<dkimstore::Row> rows;
	for (size_t i = 0; i < FVisible.size(); i++)
		if (FRows[FVisible[i]].Working())
			rows.push_back(FRows[FVisible[i]]);
	if (rows.empty()) {
		DkimStatus->Caption = tr("В списке нет доменов с ключом.");
		DkimStatus->Font->Color = theme::Colors().warn;
		return;
	}
	String text = dkimstore::RecordsText(rows, DmarcFromUi());
	TStringList *file = new TStringList;
	try {
		file->Text = text;
		file->SaveToFile(dkimstore::RecordsPath());
	}
	catch (Exception &e) {
		DkimStatus->Caption = e.Message;
	}
	delete file;
	Clipboard()->AsText = text;
	DkimStatus->Caption = tr("Записи для доменов: ") + IntToStr((int)rows.size()) +
		tr(". Скопированы в буфер обмена и сохранены в DnsRecords.txt.");
	DkimStatus->Font->Color = theme::Colors().ok;
}

void __fastcall TSettingsForm::DkimDeleteBtnClick(TObject *Sender) {
	TGridRect sel = DkimGrid->Selection;
	std::vector<String> domains;
	for (int row = sel.Top; row <= sel.Bottom; row++) {
		int index = RowAt(row);
		if (index >= 0 && FRows[index].hasKey)
			domains.push_back(FRows[index].domain);
	}
	if (domains.empty()) {
		DkimStatus->Caption = tr("Выберите строки с ключами (Shift + клик - несколько).");
		DkimStatus->Font->Color = theme::Colors().warn;
		return;
	}
	String list;
	for (size_t i = 0; i < domains.size() && i < 15; i++)
		list += domains[i] + "\n";
	if (domains.size() > 15)
		list += tr("и ещё ") + IntToStr((int)domains.size() - 15) + "\n";
	if (MessageDlg(tr("Удалить ключи DKIM: ") + IntToStr((int)domains.size()) +
		"?\n\n" + list + "\n" +
		tr("Файлы ключей удаляются насовсем. Письма с этих доменов перестанут подписываться; записи в DNS удалите сами."),
		mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0) != mrYes)
		return;
	int deleted = 0;
	for (size_t i = 0; i < domains.size(); i++)
		if (dkimstore::DeleteKey(domains[i]))
			deleted++;
	LoadDkim();
	DkimStatus->Caption = tr("Удалено ключей: ") + IntToStr(deleted);
	DkimStatus->Font->Color = theme::Colors().text;
}

void __fastcall TSettingsForm::DkimFilterChange(TObject *Sender) {
	ApplyDkimFilter();
}

// ---------------------------------------------------------------------------
void __fastcall TSettingsForm::DkimCopyNameClick(TObject *Sender) {
	int index = RowAt(DkimGrid->Row);
	if (index < 0 || !FRows[index].Working())
		return;
	Clipboard()->AsText = DkimTxtName->Text;
	DkimStatus->Caption = tr("Имя записи скопировано: ") + DkimTxtName->Text;
	DkimStatus->Font->Color = theme::Colors().text;
}

void __fastcall TSettingsForm::DkimCopyValueClick(TObject *Sender) {
	int index = RowAt(DkimGrid->Row);
	if (index < 0 || !FRows[index].Working())
		return;
	Clipboard()->AsText = dkim::DkimTxtValue(
		AnsiString(FRows[index].publicKey).c_str()).c_str();
	DkimStatus->Caption = tr("Значение записи скопировано.");
	DkimStatus->Font->Color = theme::Colors().text;
}

void __fastcall TSettingsForm::DkimNewKeyBtnClick(TObject *Sender) {
	int index = RowAt(DkimGrid->Row);
	if (index < 0)
		return;
	dkimstore::Row r = FRows[index];
	std::vector<String> one;
	one.push_back(r.domain);
	if (!r.hasKey) {
		CreateKeys(one, dkimstore::DefaultSelector(), DefaultBits());
		return;
	}
	String selector = dkimstore::NewSelector(r.selector);
	if (MessageDlg(tr("Создать новый ключ для ") + r.domain + "?\n\n" +
		tr("Новый селектор: ") + selector + "\n" +
		tr("Старый ключ будет заменён. Опубликуйте новую запись DNS сразу: пока её нет, подпись писем не проходит проверку."),
		mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0) != mrYes)
		return;
	CreateKeys(one, selector, r.Working() ? r.bits : DefaultBits());
}

void __fastcall TSettingsForm::DkimSelectorBtnClick(TObject *Sender) {
	int index = RowAt(DkimGrid->Row);
	if (index < 0 || !FRows[index].Working())
		return;
	dkimstore::Row r = FRows[index];
	String selector = r.selector;
	if (!InputQuery(tr("Сменить селектор"), tr("Новый селектор для ") +
		r.domain + ":", selector))
		return;
	selector = selector.Trim();
	if (selector == r.selector)
		return;
	if (!dkim::IsValidSelector(AnsiString(selector).c_str())) {
		MessageDlg(tr("Селектор: латинские буквы, цифры, '-', '_' или '.', например rdm1"),
			mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	String pem, old, error;
	if (!dkimstore::ReadKeyFile(dkimstore::KeyPath(r.domain), pem, old) ||
		!dkimstore::SaveKey(r.domain, pem, selector, error)) {
		DkimStatus->Caption = tr("Не удалось сохранить ключ: ") + error;
		DkimStatus->Font->Color = theme::Colors().bad;
		return;
	}
	LoadDkim();
	DkimStatus->Caption = tr("Селектор изменён. Опубликуйте запись DNS под новым именем.");
	DkimStatus->Font->Color = theme::Colors().text;
}

void __fastcall TSettingsForm::DkimImportBtnClick(TObject *Sender) {
	int index = RowAt(DkimGrid->Row);
	if (index < 0)
		return;
	dkimstore::Row r = FRows[index];
	TAskDialog d(tr("Свой ключ для ") + r.domain,
		tr("Вставьте закрытый ключ RSA в формате PEM (BEGIN RSA PRIVATE KEY или BEGIN PRIVATE KEY). Текущий ключ домена будет заменён."),
		true, tr("Селектор"), String(), tr("Сохранить"));
	d.memo->Font->Name = theme::MonoFont();
	d.edit->Text = r.hasKey && !r.selector.IsEmpty() ? r.selector :
		dkimstore::DefaultSelector();
	if (!d.Run())
		return;
	String error;
	String selector = d.edit->Text.Trim();
	if (!dkim::IsValidSelector(AnsiString(selector).c_str())) {
		MessageDlg(tr("Селектор: латинские буквы, цифры, '-', '_' или '.', например rdm1"),
			mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	if (!dkimstore::SaveKey(r.domain, d.memo->Text, selector, error)) {
		MessageDlg(tr("Ключ не распознан: ") + error, mtWarning,
			TMsgDlgButtons() << mbOK, 0);
		return;
	}
	LoadDkim();
	DkimStatus->Caption = tr("Ключ сохранён: ") + r.domain;
	DkimStatus->Font->Color = theme::Colors().text;
}

// ---------------------------------------------------------------------------
void TSettingsForm::LoadDmarc() {
	bool loading = FLoading;
	FLoading = true;
	TCustomIniFile *ini = Form1->ini;
	int policy = ini->ReadInteger("DMARC", "Policy", 0);
	DmarcPolicy->ItemIndex = policy >= 0 && policy < 3 ? policy : 0;
	DmarcRua->Text = ini->ReadString("DMARC", "Rua", "");
	DmarcPct->Text = ini->ReadString("DMARC", "Pct", "100");
	DmarcStrict->Checked = ini->ReadBool("DMARC", "Strict", false);
	FLoading = loading;
}

dkim::DmarcOptions TSettingsForm::DmarcFromUi() {
	dkim::DmarcOptions options;
	const char *policies[] = {"none", "quarantine", "reject"};
	int index = DmarcPolicy->ItemIndex;
	options.policy = policies[index >= 0 && index < 3 ? index : 0];
	options.rua = AnsiString(DmarcRua->Text.Trim()).c_str();
	options.percent = StrToIntDef(DmarcPct->Text.Trim(), 100);
	if (options.percent < 1 || options.percent > 100)
		options.percent = 100;
	options.strictDkim = DmarcStrict->Checked;
	options.strictSpf = DmarcStrict->Checked;
	return options;
}

void __fastcall TSettingsForm::DmarcChange(TObject *Sender) {
	if (FLoading)
		return;
	TCustomIniFile *ini = Form1->ini;
	ini->WriteInteger("DMARC", "Policy", DmarcPolicy->ItemIndex);
	ini->WriteString("DMARC", "Rua", DmarcRua->Text.Trim());
	ini->WriteString("DMARC", "Pct", DmarcPct->Text.Trim());
	ini->WriteBool("DMARC", "Strict", DmarcStrict->Checked);
}
// ---------------------------------------------------------------------------
