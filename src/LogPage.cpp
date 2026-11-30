// ---------------------------------------------------------------------------
// LogPage - see LogPage.h.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <algorithm>
#include <cstdio>
#include <string>
#include <commctrl.h>
#include <Vcl.Clipbrd.hpp>
#include "LogPage.h"
#include "Lang.h"
#include "Theme.h"
#include "Unit1.h"
#pragma package(smart_init)

extern String GeneratedNameLogs[200]; // Unit1.cpp: the run of each campaign

namespace {

std::wstring W(const String &s) {
	return std::wstring(s.c_str(), s.Length());
}

String S(const std::wstring &w) {
	return String(w.c_str(), (int)w.size());
}

String OneLine(const std::wstring &w) {
	String s = S(w);
	s = StringReplace(s, "\r\n", " ", TReplaceFlags() << rfReplaceAll);
	s = StringReplace(s, "\n", " ", TReplaceFlags() << rfReplaceAll);
	return StringReplace(s, "\r", " ", TReplaceFlags() << rfReplaceAll);
}

bool WriteBytes(const String &path, const std::string &bytes) {
	FILE *f = _wfopen(path.c_str(), L"ab");
	if (!f)
		return false;
	size_t done = fwrite(bytes.data(), 1, bytes.size(), f);
	fclose(f);
	return done == bytes.size();
}

const sendlog::Kind kKinds[] = {sendlog::KSent, sendlog::KError,
	sendlog::KWarn, sendlog::KInfo};

} // namespace

sendlog::Store &CampaignLog(int i) {
	// never freed: a sending thread may still log while the process ends
	static sendlog::Store *logs = new sendlog::Store[201];
	return logs[i >= 0 && i < 200 ? i : 200];
}

void LogEvent(int i, sendlog::Kind kind, int thread, const String &from,
	const String &recipient, const String &server, const String &via,
	const String &bucket, const String &text) {
	sendlog::Record r;
	r.time = (double)Now();
	r.thread = thread;
	r.kind = kind;
	r.from = W(from);
	r.recipient = W(recipient);
	r.server = W(server);
	r.via = W(via);
	r.bucket = W(bucket);
	r.text = W(text);
	CampaignLog(i).Add(r);
}

String LogKindText(sendlog::Kind kind) {
	switch (kind) {
	case sendlog::KSent:
		return tr("Отправлено");
	case sendlog::KError:
		return tr("Ошибка");
	case sendlog::KWarn:
		return tr("Предупреждение");
	default:
		return tr("Сообщение");
	}
}

String RunLogPath(int i) {
	if (i < 0 || i >= 200 || !Form1 || i >= Form1->countCompanies ||
		GeneratedNameLogs[i].IsEmpty())
		return String();
	return ExtractFileDir(ParamStr(0)) + "\\Categories\\" + Form1->companies[i] +
		"\\Logs\\" + GeneratedNameLogs[i] + ".tsv";
}

// ---------------------------------------------------------------------------
__fastcall TLogPage::TLogPage(TComponent *owner, TWinControl *parent,
	TControl *above) : TComponent(owner), campaign_(-1), seen_(1) {
	Bar = new TPanel(this);
	Bar->Parent = parent;
	Bar->BevelOuter = bvNone;
	Bar->Caption = "";
	Bar->ParentBackground = true;
	Bar->Top = above->Top + above->Height + 1;
	Bar->Align = alTop;
	Bar->Height = 38;
	Bar->OnResize = BarResize;

	KindLabel = new TLabel(this);
	KindLabel->Parent = Bar;
	KindBox = new TComboBox(this);
	KindBox->Parent = Bar;
	KindBox->Style = csDropDownList;
	KindBox->Width = 140;
	KindBox->OnChange = FilterChange;
	BucketLabel = new TLabel(this);
	BucketLabel->Parent = Bar;
	BucketBox = new TComboBox(this);
	BucketBox->Parent = Bar;
	BucketBox->Style = csDropDownList;
	BucketBox->Width = 150;
	BucketBox->DropDownCount = 16;
	BucketBox->OnChange = FilterChange;
	SearchEdit = new TEdit(this);
	SearchEdit->Parent = Bar;
	SearchEdit->OnChange = SearchChange;

	// "follow" and the count sit in the "Log" group (where "Auto refresh" was)
	FollowBox = new TCheckBox(this);
	FollowBox->Checked = true;
	CountLabel = new TLabel(this);
	CountLabel->Parent = Bar;

	Popup = new TPopupMenu(this);
	TMenuItem *copy = new TMenuItem(Popup);
	copy->OnClick = CopyClick;
	Popup->Items->Add(copy);

	List = new TListView(this);
	List->Parent = parent;
	List->AlignWithMargins = true;
	List->Margins->Left = 11;
	List->Margins->Right = 11;
	List->Margins->Top = 0;
	List->Margins->Bottom = 11;
	List->Align = alClient;
	List->ViewStyle = vsReport;
	List->OwnerData = true;
	List->ReadOnly = true;
	List->RowSelect = true;
	List->MultiSelect = true;
	List->HideSelection = false;
	List->DoubleBuffered = true;
	List->StyleElements = TStyleElements() << seClient << seBorder;
	List->OnData = ListData;
	List->OnCustomDrawItem = ListDrawItem;
	List->OnCustomDrawSubItem = ListDrawSubItem;
	List->OnKeyDown = ListKeyDown;
	List->PopupMenu = Popup;
	const int widths[] = {64, 96, 58, 170, 140, 130, 110, 420};
	for (int i = 0; i < 8; i++) {
		TListColumn *c = List->Columns->Add();
		c->Width = widths[i];
	}

	searchTimer_ = new TTimer(this);
	searchTimer_->Enabled = false;
	searchTimer_->Interval = 300;
	searchTimer_->OnTimer = SearchTimer;
	RefreshTexts();
	ReadFilter();
}

void TLogPage::RefreshTexts() {
	KindLabel->Caption = tr("Показать:");
	int kind = KindBox->ItemIndex;
	KindBox->Items->BeginUpdate();
	KindBox->Items->Clear();
	KindBox->Items->Add(tr("Все записи"));
	KindBox->Items->Add(tr("Отправлено"));
	KindBox->Items->Add(tr("Ошибки"));
	KindBox->Items->Add(tr("Предупреждения"));
	KindBox->Items->Add(tr("Сообщения"));
	KindBox->Items->EndUpdate();
	KindBox->ItemIndex = kind < 0 ? 0 : kind;
	BucketLabel->Caption = tr("Фильтр:");
	SearchEdit->TextHint = tr("Поиск: адрес, домен, прокси, ответ");
	FollowBox->Caption = tr("Следить за новыми");
	FollowBox->Hint = tr("Список сам прокручивается к последней записи");
	FollowBox->ShowHint = true;
	Popup->Items->Items[0]->Caption = tr("Копировать");
	String cols[] = {tr("Время"), tr("Статус"), tr("Поток"), tr("Получатель"),
		tr("Сервер"), tr("Прокси / аккаунт"), tr("Фильтр"), tr("Сообщение")};
	for (int i = 0; i < 8; i++)
		List->Columns->Items[i]->Caption = cols[i];
	if (BucketBox->Items->Count == 0)
		BucketBox->Items->Add("");
	BucketBox->Items->Strings[0] = tr("Все фильтры");
	for (int i = 1; i < BucketBox->Items->Count; i++)
		if (BucketBox->Items->Objects[i] == (TObject *)1)
			BucketBox->Items->Strings[i] = tr("Другие");
	if (BucketBox->ItemIndex < 0)
		BucketBox->ItemIndex = 0;
	Layout();
	UpdateCount();
}

void TLogPage::Layout() {
	int x = 12;
	KindLabel->Left = x;
	KindLabel->Top = 11;
	x += KindLabel->Width + 6;
	KindBox->Left = x;
	KindBox->Top = 7;
	x += KindBox->Width + 14;
	BucketLabel->Left = x;
	BucketLabel->Top = 11;
	x += BucketLabel->Width + 6;
	BucketBox->Left = x;
	BucketBox->Top = 7;
	x += BucketBox->Width + 14;
	SearchEdit->Left = x;
	SearchEdit->Top = 7;
	SearchEdit->Width = std::max(120, Bar->ClientWidth - x - CountLabel->Width - 26);
	CountLabel->Left = SearchEdit->Left + SearchEdit->Width + 12;
	CountLabel->Top = 11;
}

void __fastcall TLogPage::BarResize(TObject *Sender) {
	Layout();
}

void TLogPage::ApplyTheme() {
	const theme::Palette &p = theme::Colors();
	List->Color = p.window;
	List->Font->Color = p.text;
	List->Invalidate();
}

void TLogPage::SetBuckets(TStrings *names) {
	String keep = filter_.bucket.empty() ? String() : S(filter_.bucket);
	BucketBox->Items->BeginUpdate();
	BucketBox->Items->Clear();
	BucketBox->Items->Add(tr("Все фильтры"));
	int select = 0;
	for (int i = 0; names && i < names->Count; i++) {
		String raw = names->Strings[i];
		if (raw.IsEmpty())
			continue;
		bool others = raw == "Others";
		int at = BucketBox->Items->AddObject(others ? tr("Другие") : raw,
			(TObject *)(others ? 1 : 0));
		if (raw == keep)
			select = at;
	}
	BucketBox->Items->EndUpdate();
	BucketBox->ItemIndex = select;
	if (select == 0 && !keep.IsEmpty()) {
		ReadFilter();
		Rebuild();
	}
}

void TLogPage::ReadFilter() {
	sendlog::Filter f;
	int k = KindBox->ItemIndex;
	f.kinds = k <= 0 || k > 4 ? sendlog::KindsAll : sendlog::KindBit(kKinds[k - 1]);
	int b = BucketBox->ItemIndex;
	if (b > 0)
		f.bucket = BucketBox->Items->Objects[b] == (TObject *)1 ? L"Others" :
			W(BucketBox->Items->Strings[b]);
	f.text = W(SearchEdit->Text);
	filter_ = f;
}

void __fastcall TLogPage::FilterChange(TObject *Sender) {
	ReadFilter();
	Rebuild();
}

void __fastcall TLogPage::SearchChange(TObject *Sender) {
	searchTimer_->Enabled = false; // typing: wait for a pause
	searchTimer_->Enabled = true;
}

void __fastcall TLogPage::SearchTimer(TObject *Sender) {
	searchTimer_->Enabled = false;
	ReadFilter();
	Rebuild();
}

void TLogPage::SetKind(int index) {
	KindBox->ItemIndex = index;
	ReadFilter();
	Rebuild();
}

void TLogPage::SetBucket(const String &name) {
	int select = 0;
	for (int i = 1; i < BucketBox->Items->Count; i++) {
		String raw = BucketBox->Items->Objects[i] == (TObject *)1 ? String("Others") :
			BucketBox->Items->Strings[i];
		if (raw == name)
			select = i;
	}
	BucketBox->ItemIndex = select;
	ReadFilter();
	Rebuild();
}

void TLogPage::SetSearch(const String &text) {
	SearchEdit->OnChange = NULL;
	SearchEdit->Text = text;
	SearchEdit->OnChange = SearchChange;
	ReadFilter();
	Rebuild();
}

int TLogPage::Shown() {
	return (int)view_.size();
}

int TLogPage::Kept() {
	if (campaign_ < 0)
		return 0;
	sendlog::Store &s = CampaignLog(campaign_);
	return (int)(s.Next() - s.First());
}

void TLogPage::ShowCampaign(int index) {
	campaign_ = index;
	Rebuild();
}

void TLogPage::Rebuild() {
	view_.clear();
	seen_ = 1;
	if (campaign_ >= 0)
		AppendNew(false);
	List->Items->Count = (int)view_.size();
	List->Invalidate();
	if (FollowBox->Checked && !view_.empty())
		ListView_EnsureVisible(List->Handle, (int)view_.size() - 1, FALSE);
	UpdateCount();
}

// New records of the campaign into the view; rows that left the ring go.
void TLogPage::AppendNew(bool scroll) {
	sendlog::Store &s = CampaignLog(campaign_);
	unsigned long long first = s.First(), next = s.Next();
	size_t before = view_.size();
	std::vector<unsigned long long>::iterator it =
		std::lower_bound(view_.begin(), view_.end(), first);
	size_t dropped = (size_t)(it - view_.begin());
	if (dropped)
		view_.erase(view_.begin(), it);
	if (seen_ < first)
		seen_ = first;
	sendlog::Record r;
	for (unsigned long long seq = seen_; seq < next; seq++)
		if (s.Get(seq, r) && sendlog::Matches(r, filter_))
			view_.push_back(seq);
	seen_ = next;
	if (!scroll)
		return;
	if (dropped || view_.size() != before) {
		List->Items->Count = (int)view_.size();
		if (dropped)
			List->Invalidate();
		if (FollowBox->Checked && !view_.empty())
			ListView_EnsureVisible(List->Handle, (int)view_.size() - 1, FALSE);
	}
}

void TLogPage::Tick() {
	WriteFiles();
	if (campaign_ < 0)
		return;
	AppendNew(true);
	UpdateCount();
}

void TLogPage::UpdateCount() {
	String text = tr("Показано") + " " + IntToStr(Shown()) + " " + tr("из") +
		" " + IntToStr(Kept());
	if (CountLabel->Caption != text) {
		CountLabel->Caption = text;
		Layout();
	}
}

void TLogPage::WriteFiles() {
	for (int i = 0; i <= 200; i++) {
		std::vector<sendlog::Record> recs;
		size_t lost = CampaignLog(i).TakeUnsaved(recs);
		if (recs.empty() && !lost)
			continue;
		String path = RunLogPath(i);
		if (path.IsEmpty())
			continue; // a "Test" or an error outside a run: only on screen
		ForceDirectories(ExtractFileDir(path));
		std::string out;
		if (!FileExists(path))
			out = std::string(sendlog::kTsvHeader) + "\r\n";
		if (lost)
			out += "# " + std::to_string((unsigned long long)lost) +
				" records lost\r\n";
		for (size_t k = 0; k < recs.size(); k++)
			out += sendlog::ToTsv(recs[k]) + "\r\n";
		WriteBytes(path, out);
	}
}

void TLogPage::ClearCampaign() {
	if (campaign_ < 0)
		return;
	CampaignLog(campaign_).Clear();
	Rebuild();
}

bool TLogPage::SaveShown(const String &file) {
	if (campaign_ < 0)
		return false;
	std::string out = std::string(sendlog::kTsvHeader) + "\r\n";
	sendlog::Record r;
	for (size_t i = 0; i < view_.size(); i++)
		if (CampaignLog(campaign_).Get(view_[i], r))
			out += sendlog::ToTsv(r) + "\r\n";
	DeleteFile(file);
	return WriteBytes(file, out);
}

// ---- the list ----
void __fastcall TLogPage::ListData(TObject *Sender, TListItem *Item) {
	sendlog::Record r;
	if (campaign_ < 0 || Item->Index < 0 || Item->Index >= (int)view_.size() ||
		!CampaignLog(campaign_).Get(view_[Item->Index], r)) {
		Item->Caption = "";
		return;
	}
	Item->Caption = FormatDateTime("hh:nn:ss", TDateTime(r.time));
	Item->SubItems->Add(LogKindText(r.kind));
	Item->SubItems->Add(r.thread > 0 ? IntToStr(r.thread) : String());
	Item->SubItems->Add(S(r.recipient));
	Item->SubItems->Add(S(r.server));
	Item->SubItems->Add(S(r.via));
	Item->SubItems->Add(r.bucket == L"Others" ? tr("Другие") : S(r.bucket));
	Item->SubItems->Add(OneLine(r.text));
}

static TColor KindColor(const sendlog::Record &r) {
	const theme::Palette &p = theme::Colors();
	switch (r.kind) {
	case sendlog::KSent:
		return p.ok;
	case sendlog::KError:
		return p.bad;
	case sendlog::KWarn:
		return p.warn;
	default:
		return p.text;
	}
}

void __fastcall TLogPage::ListDrawItem(TCustomListView *Sender, TListItem *Item,
	TCustomDrawState State, bool &DefaultDraw) {
	sendlog::Record r;
	if (campaign_ >= 0 && Item->Index >= 0 && Item->Index < (int)view_.size() &&
		CampaignLog(campaign_).Get(view_[Item->Index], r))
		Sender->Canvas->Font->Color = KindColor(r);
}

void __fastcall TLogPage::ListDrawSubItem(TCustomListView *Sender,
	TListItem *Item, int SubItem, TCustomDrawState State, bool &DefaultDraw) {
	ListDrawItem(Sender, Item, State, DefaultDraw);
}

void __fastcall TLogPage::CopyClick(TObject *Sender) {
	if (campaign_ < 0)
		return;
	String text;
	sendlog::Record r;
	int i = ListView_GetNextItem(List->Handle, -1, LVNI_SELECTED);
	while (i >= 0 && i < (int)view_.size()) {
		if (CampaignLog(campaign_).Get(view_[i], r))
			text += FormatDateTime("yyyy-mm-dd hh:nn:ss", TDateTime(r.time)) +
				"\t" + LogKindText(r.kind) + "\t" + S(r.recipient) + "\t" +
				S(r.server) + "\t" + S(r.via) + "\t" + S(r.bucket) + "\t" +
				OneLine(r.text) + "\r\n";
		i = ListView_GetNextItem(List->Handle, i, LVNI_SELECTED);
	}
	if (!text.IsEmpty())
		Clipboard()->AsText = text;
}

void __fastcall TLogPage::ListKeyDown(TObject *Sender, WORD &Key,
	TShiftState Shift) {
	if (Shift.Contains(ssCtrl) && Key == 'C') {
		CopyClick(Sender);
		Key = 0;
	}
	else if (Shift.Contains(ssCtrl) && Key == 'A') {
		ListView_SetItemState(List->Handle, -1, LVIS_SELECTED, LVIS_SELECTED);
		Key = 0;
	}
}
