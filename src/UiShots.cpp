// ---------------------------------------------------------------------------
// UiShots - developer screenshot tool. See UiShots.h.
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "UiShots.h"
#include "Theme.h"
#include "Lang.h"

#include <algorithm>
#include <memory>
#include <vector>
#include <Vcl.Themes.hpp>
#include <Vcl.Imaging.pngimage.hpp>

#include "Unit1.h"
#include "Unit2.h"
#include "Unit3.h"
#include "Unit4.h"
#include "Unit5.h"
#include "Unit6.h"
#include "Unit7.h"
#include "Unit8.h"
#include "Unit9.h"
#include "Unit10.h"
#include "Unit12.h"
#include "Unit13.h"
#include "Unit14.h"
#include "Unit16.h"
#include "Unit17.h"
#include "Unit22.h"
#include "Unit23.h"
#include "Unit26.h"
#include "SettingsForm.h"
#include "DkimStore.h"
#include "Telegram.h"
#include "TlsSocket.h"
#include "TlsStore.h"
#include "SmtpDialogStore.h"
#include "SmtpDialogPage.h"
#include "MacroEdit.h"
#include "LogPage.h"
#include "HeaderPresetPage.h"
#include "HeaderPresetStore.h"
#include "HeaderPresets.h"
#include "SendLog.h"

extern String GeneratedNameLogs[200]; // Unit1.cpp: the run of each campaign
#include "MacroCatalog.h"
#include "SynEditTypes.hpp"
#include "SmtpDialog.h"
#include "SendLogic.h"
#include "Unit6.h"

String Check(sendlogic::CheckKind kind);
bool CheckOrWarn(sendlogic::CheckKind kind);
String EncodingMacroPlace(); // 1.0.11
#include "SmtpTls.h"
#include "TlsPage.h"
#include "TlsHello.h"
#include "httpsend.hpp"

namespace {

String g_dir;
std::unique_ptr<TStringList> g_log;

void Log(const String &line) {
	g_log->Add(line);
	try {
		g_log->SaveToFile(g_dir + "\\uishots.log", TEncoding::UTF8);
	}
	catch (Exception &) {
	}
}

void Pump(int ms) {
	DWORD until = GetTickCount() + (DWORD)ms;
	while ((int)(until - GetTickCount()) > 0) {
		Application->ProcessMessages();
		::Sleep(15);
	}
}

bool FrameBounds(HWND h, RECT &r) {
	typedef HRESULT(WINAPI * TGetAttr)(HWND, DWORD, PVOID, DWORD);
	static HMODULE dwm = LoadLibraryW(L"dwmapi.dll");
	static TGetAttr getAttr = dwm ?
		(TGetAttr)GetProcAddress(dwm, "DwmGetWindowAttribute") : NULL;
	if (getAttr && SUCCEEDED(getAttr(h, 9 /* DWMWA_EXTENDED_FRAME_BOUNDS */ ,
		&r, sizeof(r))))
		return true;
	return GetWindowRect(h, &r) != 0;
}

void Capture(TForm *form, const String &name) {
	HWND h = form->Handle;
	form->BringToFront();
	Pump(300);
	RECT win, frame;
	if (!GetWindowRect(h, &win)) {
		Log("no bounds: " + name);
		return;
	}
	if (!FrameBounds(h, frame))
		frame = win;
	int w = win.right - win.left, ht = win.bottom - win.top;
	std::unique_ptr<Vcl::Graphics::TBitmap>full(new Vcl::Graphics::TBitmap());
	full->PixelFormat = pf24bit;
	full->SetSize(w, ht);
	// Put the window above everything (no foreground rights needed), copy it
	// from the screen, then return it to its place.
	SetWindowPos(h, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE |
		SWP_NOACTIVATE | SWP_SHOWWINDOW);
	Pump(350);
	HDC screen = GetDC(0);
	BitBlt(full->Canvas->Handle, 0, 0, w, ht, screen, win.left, win.top,
		SRCCOPY);
	ReleaseDC(0, screen);
	SetWindowPos(h, HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE |
		SWP_NOACTIVATE);
	// drop the invisible resize border around the window
	int fw = frame.right - frame.left, fh = frame.bottom - frame.top;
	std::unique_ptr<Vcl::Graphics::TBitmap>bmp(new Vcl::Graphics::TBitmap());
	bmp->PixelFormat = pf24bit;
	bmp->SetSize(fw, fh);
	BitBlt(bmp->Canvas->Handle, 0, 0, fw, fh, full->Canvas->Handle,
		frame.left - win.left, frame.top - win.top, SRCCOPY);
	std::unique_ptr<TPngImage>png(new TPngImage());
	png->Assign(bmp.get());
	png->SaveToFile(g_dir + "\\" + name + ".png");
	Log("shot " + name + " " + IntToStr(fw) + "x" + IntToStr(fh));
}

String Slug(const String &style) {
	String s;
	for (int i = 1; i <= style.Length(); i++) {
		wchar_t c = style[i];
		if ((c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z') ||
			(c >= L'0' && c <= L'9'))
			s += c;
	}
	return s;
}

void SelectFirstCampaign() {
	TTreeView *tree = Form1->TreeView1;
	for (int i = 0; i < tree->Items->Count; i++) {
		TTreeNode *node = tree->Items->Item[i];
		if (node->Level == 1) {
			tree->Selected = node;
			Form1->TreeView1Click(tree);
			Pump(500);
			Log("campaign " + node->Text + " index=" +
				IntToStr(Form1->nowIndexCompany));
			return;
		}
	}
	Log("no campaign in the tree");
}

void ShotMainTabs(const String &prefix) {
	TPageControl *pages = Form1->PageControl2;
	for (int i = 0; i < pages->PageCount; i++) {
		if (!pages->Pages[i]->TabVisible) // 3.8: the old "Macros" tab
			continue;
		pages->ActivePageIndex = i;
		Pump(250);
		if (pages->ActivePage == Form1->TabSheet3) {
			TPageControl *sub = Form1->PageControl1;
			for (int j = 0; j < sub->PageCount; j++) {
				sub->ActivePageIndex = j;
				Pump(250);
				Capture(Form1, prefix + "main" + IntToStr(i) + "_" +
					IntToStr(j));
			}
			sub->ActivePageIndex = 0;
		}
		else
			Capture(Form1, prefix + "main" + IntToStr(i));
	}
}

void LogGutter(const String &name, Synedit::TSynEdit *e) {
	Syneditmiscclasses::TSynGutter *g = e->Gutter;
	String s = name + " gutter visible=" + BoolToStr(g->Visible, true) +
		" lineNumbers=" + BoolToStr(g->ShowLineNumbers, true) + " real=" +
		IntToStr((int)g->RealGutterWidth()) + " width=" +
		IntToStr(e->GutterWidth) + " bands=" + IntToStr(g->Bands->Count);
	for (int i = 0; i < g->Bands->Count; i++) {
		Syneditmiscclasses::TSynGutterBand *band = g->Bands->Bands[i];
		s += " [" + IntToStr((int)band->Kind) + " v=" +
			BoolToStr(band->Visible, true) + " w=" +
			IntToStr((int)band->RealWidth()) + "]";
	}
	Log(s);
}

// Centre of a control relative to the top-left corner of the Form1 window
// (the origin step.ps1 uses for clicks).
void LogPoint(const String &name, TControl *c, int dx = -1, int dy = -1) {
	RECT win;
	GetWindowRect(Form1->Handle, &win);
	TPoint p = c->ClientToScreen(TPoint(dx < 0 ? c->Width / 2 : dx,
		dy < 0 ? c->Height / 2 : dy));
	Log("point " + name + " " + IntToStr((int)(p.X - win.left)) + "," +
		IntToStr((int)(p.Y - win.top)));
}

void LogPoints() {
	TPageControl *pages = Form1->PageControl2;
	RECT win;
	GetWindowRect(Form1->Handle, &win);
	for (int i = 0; i < pages->PageCount; i++) {
		if (!pages->Pages[i]->TabVisible)
			continue;
		TRect r = pages->TabRect(i);
		TPoint p = pages->ClientToScreen(TPoint((r.Left + r.Right) / 2,
			(r.Top + r.Bottom) / 2));
		Log("point tab" + IntToStr(i) + " " + IntToStr((int)(p.X - win.left)) +
			"," + IntToStr((int)(p.Y - win.top)));
	}
	for (int i = 0; i < pages->PageCount; i++)
		if (pages->Pages[i] == Form1->TabSheet5)
			pages->ActivePageIndex = i;
	Pump(200);
	LogPoint("Edit12", Form1->Edit12);
	LogPoint("Open", Form1->SpeedButton33);
	LogPoint("Recount", Form1->SpeedButton65);
	LogPoint("GridRow1", Form1->StringGrid4, 40, 24 + 12);
	LogPoint("Remaining", Form1->SpeedButton84);
	LogPoint("AddBase", Form1->SpeedButton22);
	LogPoint("DeleteBase", Form1->SpeedButton39);
	LogPoint("RecountList", Form1->SpeedButton49);
	LogPoint("TakeCount", Form1->Edit36);
	LogPoint("Take", Form1->SpeedButton17);
	LogPoint("Shuffle", Form1->SpeedButton40);
	LogPoint("SubtractFile", Form1->Edit33);
	LogPoint("Url", Form1->CheckBox15, 6);
	LogPoint("Subtract", Form1->SpeedButton32);
	LogPoint("Status", Form1->Label42);
	pages->ActivePageIndex = 0;
	Pump(200);
	TTreeView *tree = Form1->TreeView1;
	if (tree->Items->Count > 1) {
		TRect r = tree->Items->Item[1]->DisplayRect(true);
		LogPoint("Campaign", tree, (r.Left + r.Right) / 2,
			(r.Top + r.Bottom) / 2);
	}
	LogPoint("Editor", Form1->SynEdit1);
	LogPoint("ThemeBtn", Form1->ThemeBtn);
	LogPoint("MacrosBtn", Form1->SpeedButton7); // 3.8
}

struct Dialog {
	TForm *form;
	const char *name;
	bool callOnShow;
	bool needsCampaign;
};

void ShotDialogs(const String &prefix) {
	int company = Form1->nowIndexCompany;
	if (company >= 0) {
		Form10->indexCompany = company;
		Form17->indexCompany = company;
		Form16->indexCompany = company;
		Form22->indexCompany = company;
		Form6->indexCompany = company;
	}
	std::vector<Dialog>list;
	list.push_back(Dialog{Form2, "dlg02", true, false});
	list.push_back(Dialog{Form3, "dlg03", true, false});
	list.push_back(Dialog{Form4, "dlg04", true, false});
	list.push_back(Dialog{Form5, "dlg05", true, false});
	list.push_back(Dialog{Form6, "dlg06", false, false});
	list.push_back(Dialog{Form7, "dlg07", true, false});
	list.push_back(Dialog{Form8, "dlg08", false, false});
	list.push_back(Dialog{Form9, "dlg09", true, false});
	list.push_back(Dialog{Form10, "dlg10", true, true});
	list.push_back(Dialog{Form12, "dlg12", true, true});
	list.push_back(Dialog{Form13, "dlg13", true, false});
	list.push_back(Dialog{Form14, "dlg14", true, false});
	list.push_back(Dialog{Form16, "dlg16", false, true});
	list.push_back(Dialog{Form17, "dlg17", true, true});
	list.push_back(Dialog{Form22, "dlg22", false, true});
	list.push_back(Dialog{Form23, "dlg23", false, false});
	list.push_back(Dialog{Form26, "dlg26", false, false});
	for (size_t i = 0; i < list.size(); i++) {
		Dialog &d = list[i];
		if (d.needsCampaign && company < 0)
			continue;
		TNotifyEvent onShow = d.form->OnShow;
		if (!d.callOnShow)
			d.form->OnShow = NULL;
		try {
			d.form->Show();
			Pump(300);
			Capture(d.form, prefix + d.name);
		}
		catch (Exception &e) {
			Log(String("error ") + d.name + ": " + e.Message);
		}
		d.form->Hide();
		d.form->OnShow = onShow;
		Pump(100);
	}
	// 3.8: the "Macros" window with a constructor, the campaign boundary
	// format and the user macros tab (a temporary macro, deleted after).
	if (company >= 0) {
		try {
			Form10->AutoConfirm = true;
			Form10->OpenFor(0);
			Pump(300);
			// click points of the window, relative to the main window (step.ps1)
			for (int k = 0; k < Form10->List->Items->Count; k++)
				if (Form10->List->Items->Strings[k] == "RND_ALL") {
					TRect r = Form10->List->ItemRect(k);
					LogPoint("MacroRndAll", Form10->List, (r.Left + r.Right) / 2,
						(r.Top + r.Bottom) / 2);
				}
			LogPoint("MacroInsert", Form10->InsertBtn);
			LogPoint("MacroClose", Form10->CloseBtn);
			LogPoint("MacroCode", Form10->CodeEdit);
			TControl *lastEdit = NULL; // RND_ALL: the "to" field
			for (int k = 0; k < Form10->ParamPanel->ControlCount; k++)
				if (dynamic_cast<TEdit *>(Form10->ParamPanel->Controls[k]))
					lastEdit = Form10->ParamPanel->Controls[k];
			if (lastEdit)
				LogPoint("MacroTo", lastEdit);
			for (int k = 0; k < 2; k++) {
				TRect r = Form10->Pages->TabRect(k);
				LogPoint("MacroTab" + IntToStr(k), Form10->Pages, (r.Left + r.Right) / 2,
					(r.Top + r.Bottom) / 2);
			}
			Form10->SelectMacro("BOUNDARY");
			Pump(200);
			Capture(Form10, prefix + "dlg10_boundary");
			Form10->SelectMacro("MESSAGE_ID");
			Pump(200);
			Capture(Form10, prefix + "dlg10_msgid");
			Form10->SelectMacro("OR");
			Pump(200);
			Capture(Form10, prefix + "dlg10_or");
			String file = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
				Form1->companies[company] + "\\Macros\\RDMSHOT";
			Form10->CreateUserMacro("RDMSHOT", "Anna\r\nBoris\r\nVera");
			Pump(200);
			LogPoint("MacroNew", Form10->NewBtn);
			LogPoint("MacroName", Form10->NameEdit);
			LogPoint("MacroLines", Form10->UserEditor);
			LogPoint("MacroSave", Form10->SaveBtn);
			LogPoint("MacroDelete", Form10->DeleteBtn);
			Capture(Form10, prefix + "dlg10_user");
			Form10->SelectUserMacro("RDMSHOT");
			Form10->DeleteUserClick(NULL);
			DeleteFile(file);
			Form10->SelectMacro("RND_ALL");
			Form10->Hide();
			Form10->AutoConfirm = false;
			Pump(100);
		}
		catch (Exception &e) {
			Log("error dlg10 views: " + e.Message);
		}
	}
	// Settings are a view on the right side of the main window.
	try {
		Form1->ShowView(3);
		Pump(300);
		SettingsForm->ShowPage(0);
		Pump(150);
		Capture(Form1, prefix + "settings_general");
		TPageControl *pages = SettingsForm->Pages;
		for (int i = 0; i < pages->PageCount; i++) {
			TRect r = pages->TabRect(i);
			LogPoint("settingstab" + IntToStr(i), pages, (r.Left + r.Right) / 2,
				(r.Top + r.Bottom) / 2);
		}
		LogPoint("LangBox", SettingsForm->LangBox);
		LogPoint("ThemeBox", SettingsForm->ThemeBox);
		SettingsForm->ShowPage(1);
		Pump(150);
		Capture(Form1, prefix + "settings_notify");
		LogPoint("TgTest", SettingsForm->TgTest);
		SettingsForm->ShowDkim("");
		Pump(400);
		Capture(Form1, prefix + "settings_dkim");
		std::vector<dkimstore::Row> rows = dkimstore::BuildRows();
		for (size_t i = 0; i < rows.size(); i++)
			Log("dkim row " + rows[i].domain + " key=" + IntToStr(rows[i].bits) +
				" selector=" + rows[i].selector + " campaigns=" +
				IntToStr((int)rows[i].campaigns.size()));
		TControl *points[] = {SettingsForm->DkimAddBtn,
			SettingsForm->DkimCreateBtn, SettingsForm->DkimCheckBtn,
			SettingsForm->DkimExportBtn, SettingsForm->DkimDeleteBtn,
			SettingsForm->DkimCampaign, SettingsForm->DkimSearch,
			SettingsForm->DkimNewKeyBtn, SettingsForm->DkimSelectorBtn,
			SettingsForm->DkimImportBtn, SettingsForm->DkimCopyName};
		for (size_t i = 0; i < sizeof(points) / sizeof(points[0]); i++)
			LogPoint(points[i]->Name, points[i]);
		LogPoint("DkimRow1", SettingsForm->DkimGrid, 60,
			SettingsForm->DkimGrid->DefaultRowHeight * 3 / 2);
		int w = (SettingsForm->DkimSummary->Width - 32) / 5;
		for (int i = 0; i < 5; i++)
			LogPoint("DkimCard" + IntToStr(i), SettingsForm->DkimSummary,
				i * (w + 8) + w / 2, 36);
		// TLS profiles: every sub-page of the selected (default) profile.
		SettingsForm->ShowPage(3);
		SettingsForm->Pages->OnChange(SettingsForm->Pages);
		Pump(300);
		TTlsPage *tls = SettingsForm->TlsPage();
		if (tls) {
			for (int i = 0; i < tls->Sub->PageCount; i++) {
				tls->Sub->ActivePageIndex = i;
				Pump(200);
				Capture(Form1, prefix + "settings_tls_" + IntToStr(i));
				TRect r = tls->Sub->TabRect(i);
				LogPoint("TlsSub" + IntToStr(i), tls->Sub, (r.Left + r.Right) / 2,
					(r.Top + r.Bottom) / 2);
			}
			tls->Sub->ActivePageIndex = 0;
			TControl *tp[] = {tls->List, tls->NewBtn, tls->CopyBtn, tls->RenameBtn,
				tls->DeleteBtn, tls->DefaultBtn, tls->ResetBtn, tls->CheckBtn};
			const char *tn[] = {"TlsList", "TlsNew", "TlsCopy", "TlsRename",
				"TlsDelete", "TlsDefault", "TlsReset", "TlsCheck"};
			for (int i = 0; i < 8; i++)
				LogPoint(tn[i], tp[i]);
		}
		SettingsForm->ShowPage(0);
	}
	catch (Exception &e) {
		Log("error settings: " + e.Message);
	}
	Form1->ShowView(0);
	Pump(100);
}

// The counters under the tree must cover their whole panel.
void LogStatsGrid() {
	TStringGrid *g = Form1->StringGrid1;
	int w = 0, h = 0;
	for (int i = 0; i < g->ColCount; i++)
		w += g->ColWidths[i];
	for (int i = 0; i < g->RowCount; i++)
		h += g->RowHeights[i];
	Log("stats grid: cols " + IntToStr(w) + "/" + IntToStr(g->ClientWidth) +
		", rows " + IntToStr(h) + "/" + IntToStr(g->ClientHeight) +
		(w == g->ClientWidth && h == g->ClientHeight ? String(" filled") :
		String(" GAP")));
}

// Fingerprint of what a style change must not touch: editor texts, rich edit
// texts and the campaign template files (size + time).
String ContentState() {
	String s = IntToStr(Form1->SynEdit1->Text.Length()) + "/" +
		IntToStr(Form1->SynEdit2->Text.Length()) + "/" +
		IntToStr(Form1->RichEdit4->Text.Length()) + "/" +
		IntToStr(Form1->RichEdit5->Text.Length());
	int company = Form1->nowIndexCompany;
	if (company >= 0) {
		String base = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
			Form1->companies[company];
		const char *dirs[] = {"\\Messages\\", "\\Headers\\"};
		for (int d = 0; d < 2; d++) {
			TSearchRec r;
			if (FindFirst(base + dirs[d] + "*", faAnyFile, r) == 0) {
				do {
					if (r.Name != "." && r.Name != "..")
						s += " " + r.Name + ":" + IntToStr((int)r.Size) + "@" +
							IntToStr((int)r.Time);
				}
				while (FindNext(r) == 0);
				FindClose(r);
			}
		}
	}
	return s;
}

class TShooter : public TComponent {
public:
	__fastcall TShooter(TComponent *owner) : TComponent(owner) {
		timer = new TTimer(this);
		timer->Interval = 2000;
		timer->OnTimer = Tick;
		timer->Enabled = true;
	}

	void __fastcall Tick(TObject *Sender) {
		timer->Enabled = false;
		try {
			Run();
		}
		catch (Exception &e) {
			Log("fatal: " + e.Message);
		}
		Log("done");
		Application->Terminate();
	}

private:
	TTimer *timer;

	// /uishots <dir> tgtest: sends the message texts of campaign 0 with the
	// [Telegram] settings of Options.ini and logs Telegram's answer.
	void TelegramTest() {
		SelectFirstCampaign();
		telegram::Config cfg = telegram::Load();
		Log("telegram proxy=" + cfg.proxy + " chat=" + cfg.chatId +
			" token set=" + (cfg.token.IsEmpty() ? String("no") : String("yes")));
		for (int kind = 0; kind < 3; kind++) {
			String text = Form1->TelegramText(0, kind);
			Log("telegram text " + IntToStr(kind) + ": " +
				StringReplace(text, "\n", " | ", TReplaceFlags() << rfReplaceAll));
		}
		String error;
		DWORD t = GetTickCount();
		bool ok = telegram::Send(cfg, Form1->TelegramText(0, 2), error);
		Log("telegram send: " + (ok ? String("ok") : "failed: " + error) +
			" (" + IntToStr((int)(GetTickCount() - t)) + " ms)");
	}

	// /uishots <dir> sslspike: every Synapse socket gets the C++ TLS plugin.
	void SslSpike() {
		Blcksock::TTCPBlockSocket *tcp = new Blcksock::TTCPBlockSocket();
		Log("sslspike plugin class=" + tcp->SSL->ClassName() + " cast=" +
			(tlssocket::Of(tcp) ? String("ok") : String("null")) + " lib=" +
			tcp->SSL->LibVersion() + " init=" + tlssocket::InitError());
		delete tcp;
	}

	// /uishots <dir> tlsstore: checks the TLS profile store and restores it.
	int storeFailures = 0;
	void Check(bool ok, const String &what) {
		Log(String("tlsstore ") + (ok ? "PASS " : "FAIL ") + what);
		if (!ok)
			storeFailures++;
	}

	void TlsStoreTest() {
		String startDefault = tlsstore::DefaultId();
		String campaign = "11111";
		String startCampaign = tlsstore::CampaignProfileId(campaign);
		std::vector<tlsprofile::Profile> all = tlsstore::List();
		Check(!all.empty() && !tlsstore::DefaultId().IsEmpty(), "a default profile exists (" +
			IntToStr((int)all.size()) + " profiles, default " + tlsstore::DefaultId() + ")");
		tlsprofile::Profile def;
		Check(tlsstore::Get(tlsstore::DefaultId(), def), "default profile readable: " + tlsstore::FromU8(def.name));
		tlsprofile::Profile a;
		tlsprofile::FromPreset("strict", a);
		a.name = "selftest-A";
		String error;
		Check(tlsstore::Save(a, error) && !a.id.empty(), "save new profile -> id " + tlsstore::FromU8(a.id));
		String idA = tlsstore::FromU8(a.id);
		tlsprofile::Profile dup;
		tlsprofile::FromPreset("strict", dup);
		dup.name = "SELFTEST-a";
		Check(!tlsstore::Save(dup, error), "duplicate name refused: " + error);
		tlsprofile::Profile back;
		Check(tlsstore::Get(idA, back) && back.name == "selftest-A" && back.preset == "strict",
			"profile read back");
		String used;
		Check(tlsstore::ContextFor(idA, used, error) && used == "selftest-A" && error.IsEmpty(),
			"context for the profile");
		Check(tlsstore::ContextFor("deadbeef", used, error) && !error.IsEmpty(),
			"unknown id falls back to the default: " + error);
		std::unique_ptr<TStringList> bad(new TStringList);
		bad->Text = "garbage";
		bad->SaveToFile(tlsstore::Folder() + "\\badbad01.ini");
		tlsprofile::Profile tmp;
		Check(!tlsstore::Get("badbad01", tmp), "broken file is not a profile");
		Check(tlsstore::ContextFor("badbad01", used, error) && !error.IsEmpty(),
			"broken profile falls back to the default");
		DeleteFile(tlsstore::Folder() + "\\badbad01.ini");
		// A file that parses but cannot work (cut while saving) is no profile
		// either: the default one is used.
		bad->Text = "[Profile]\r\nName=cut\r\nCiphers13=\r\n";
		bad->SaveToFile(tlsstore::Folder() + "\\cutcut01.ini");
		Check(!tlsstore::Get("cutcut01", tmp), "cut file is not a profile");
		Check(tlsstore::ContextFor("cutcut01", used, error) && !error.IsEmpty(),
			"cut profile falls back to the default: " + error);
		DeleteFile(tlsstore::Folder() + "\\cutcut01.ini");
		tlsstore::SetCampaignProfileId(campaign, idA);
		std::vector<String> users = tlsstore::CampaignsUsing(idA);
		Check(tlsstore::CampaignProfileId(campaign) == idA &&
			std::find(users.begin(), users.end(), campaign) != users.end(),
			"campaign uses the profile");
		tlsstore::SetCampaignProfileId(campaign, startCampaign);
		tlsprofile::Profile b;
		tlsprofile::FromPreset("compatible", b);
		b.name = "selftest-B";
		tlsstore::Save(b, error);
		String idB = tlsstore::FromU8(b.id);
		tlsstore::SetDefaultId(idB);
		Check(tlsstore::Remove(idB) && tlsstore::DefaultId() != idB && !tlsstore::DefaultId().IsEmpty(),
			"removing the default picks another default");
		Check(tlsstore::Remove(idA) && !FileExists(tlsstore::Folder() + "\\" + idA + ".ini"),
			"profile removed");
		tlsstore::SetDefaultId(startDefault);
		tlsstore::EnsureDefault();
		Check(tlsstore::CampaignProfileId(campaign) == startCampaign, "campaign restored");
		Log("tlsstore " + String(storeFailures ? "SOME FAILED" : "ALL PASS"));
	}

	// /uishots <dir> tlstest [profile=<id|preset>] host:port:starttls|tls ...
	// [https=<url>]: opens SMTP sessions like the send functions do and logs
	// the TLS result and the fingerprint of the hello that was sent.
	void TlsTest(const std::vector<String> &args) {
		std::shared_ptr<tlscore::Context> ctx;
		String profileName;
		bool inspect = false;
		for (size_t a = 0; a < args.size(); a++) {
			String arg = args[a];
			if (arg.Pos("profile=") == 1) {
				String v = arg.SubString(9, arg.Length());
				tlsprofile::Profile p;
				std::string why;
				String error;
				if (tlsprofile::FromPreset(AnsiString(v).c_str(), p)) {
					ctx = tlscore::Context::Create(p,
						tlsstore::U8(tlsstore::CertFolder()), why);
					profileName = v + " (preset)";
					error = why.c_str();
				}
				else
					ctx = tlsstore::ContextFor(v, profileName, error);
				Log("tlstest profile " + profileName + (ctx ? String("") :
					" FAILED " + error));
				continue;
			}
			if (arg == "inspect") {
				inspect = true;
				continue;
			}
			if (arg.Pos("https=") == 1) {
				String url = arg.SubString(7, arg.Length());
				THTTPSend *http = new THTTPSend;
				bool ok = http->HTTPMethod("GET", url);
				Log("tlstest https " + url + " -> " + (ok ? String("ok ") +
					IntToStr(http->ResultCode) + " " + IntToStr((int)http->Document->Size) +
					" bytes" : "failed: " + http->Sock->LastErrorDesc + " " +
					(tlssocket::Of(http->Sock) ? tlssocket::Of(http->Sock)->TlsError() :
					String())));
				delete http;
				continue;
			}
			if (!ctx) {
				String error;
				ctx = tlsstore::ContextFor("", profileName, error);
				Log("tlstest profile " + profileName + " (default)");
			}
			TStringList *parts = new TStringList;
			parts->Delimiter = L':';
			parts->StrictDelimiter = true;
			parts->DelimitedText = arg;
			if (parts->Count < 3) {
				Log("tlstest bad target " + arg);
				delete parts;
				continue;
			}
			Blcksock::TTCPBlockSocket *tcp = new Blcksock::TTCPBlockSocket();
			tcp->SetTimeout(20000);
			SmtpOpenParams sp;
			sp.tcp = tcp;
			sp.tls = ctx;
			sp.host = parts->Strings[0];
			sp.port = parts->Strings[1];
			sp.implicitTls = SameText(parts->Strings[2], "tls");
			sp.heloMode = parts->Count > 3 ? StrToIntDef(parts->Strings[3], 2) : 2;
			sp.heloName = "rdm-check.example.org";
			sp.certName = sp.heloName;
			sp.inspect = inspect;
			sp.timeout = 20000;
			sp.verbose = false;
			String target = arg;
			sp.log = [target](const String &text) {
				Log("tlstest " + target + " log: " + text);
			};
			SmtpOpenInfo si;
			String reply;
			DWORD t = GetTickCount();
			SmtpOpenResult r = SmtpOpen(sp, si, reply);
			const char *names[] = {"ok", "connect-error", "tls-refused", "protocol-error"};
			String fp;
			tlshello::Hello h;
			std::string perr;
			if (!si.tls.clientHello.empty() &&
				tlshello::Parse(si.tls.clientHello, h, perr))
				fp = " ja3=" + String(tlshello::Ja3(h).c_str()) + " ja4=" +
					String(tlshello::Ja4(h).c_str());
			Log("tlstest " + target + " result=" + names[r] + " encrypted=" +
				IntToStr((int)si.encrypted) + " offered=" + IntToStr((int)si.startTlsOffered) +
				" fellBack=" + IntToStr((int)si.fellBack) + " version=" +
				si.tls.version.c_str() + " cipher=" + si.tls.cipher.c_str() +
				" group=" + si.tls.group.c_str() + " sni=" + si.tls.sni.c_str() +
				" resumed=" + IntToStr((int)si.tls.resumed) + " verified=" +
				IntToStr((int)si.tls.verified) + " verifyError=" +
				si.tls.verifyError.c_str() + " peer=" + si.tls.peerSubject.c_str() +
				" until=" + si.tls.peerNotAfter.c_str() + fp + " reason=" + si.reason +
				" reply=" + reply.SubString(1, 120) + " (" +
				IntToStr((int)(GetTickCount() - t)) + " ms)");
			if (r == SmtpOpenOk) {
				tcp->SendString("QUIT\r\n");
				tcp->RecvString(5000);
			}
			tcp->CloseSocket();
			delete tcp;
			delete parts;
		}
	}

	// /uishots <dir> sendtest <account> <recipient> [profile=<preset>]:
	// puts a test SMTP account and recipient into the first campaign, presses
	// "Test" (the real send path, MainThreadTest) and logs the campaign log.
	// SMTPServers.txt is prepared by the caller; the caller restores the
	// campaign folder afterwards.
	// Test account, recipient, sender name/address/subject/encoding and an
	// optional TLS profile preset for the first campaign.
	void PrepareSend(const std::vector<String> &args) {
		SelectFirstCampaign();
		Pump(300);
		for (size_t a = 2; a < args.size(); a++)
			if (args[a].Pos("profile=") == 1) {
				tlsprofile::Profile p;
				std::string id = AnsiString(args[a].SubString(9, 100)).c_str();
				if (tlsprofile::FromPreset(id, p)) {
					p.name = "sendtest-" + id;
					std::vector<tlsprofile::Profile> all = tlsstore::List();
					for (size_t k = 0; k < all.size(); k++)
						if (all[k].name == p.name)
							p.id = all[k].id;
					String error;
					tlsstore::Save(p, error);
					Form1->Ini->WriteString("TLS", "Profile", tlsstore::FromU8(p.id));
					Log("sendtest profile " + tlsstore::FromU8(p.name) + " " + error);
				}
			}
		Form1->ComboBox22->ItemIndex = 0;
		Form1->CheckBox14->Checked = false;
		// dialog=<preset> mx=<host> automx helo=<name> (3.7 send tests)
		// 1.0.9: proxies=none - proxies asked for, but the list has no proxy
		for (size_t a = 2; a < args.size(); a++)
			if (SameText(args[a], "proxies=none")) {
				Form1->CheckBox14->Checked = true;
				Form1->CheckBox25->Checked = false;
				Form1->RichEdit4->Text = "\r\n  \r\nnot a proxy\r\n";
				Log("send proxies asked for, none in the list");
			}
		for (size_t a = 2; a < args.size(); a++) {
			String arg = args[a];
			if (arg.Pos("dialog=") == 1) {
				String id = arg.SubString(8, 100);
				Form1->Ini->WriteString("SmtpDialog", "Preset", id);
				DeleteFile(smtpdialogstore::FilePath(
					Form1->companies[Form1->nowIndexCompany]));
				Log("sendtest dialog " + id);
			}
			else if (arg.Pos("helo=") == 1)
				Form1->Edit5->Text = arg.SubString(6, 200);
			else if (arg.Pos("boundary=") == 1) { // 3.8: campaign boundary format
				Form1->Edit11->Text = "{%RND_BOUNDARY(" + arg.SubString(10, 50) +
					")%}";
				Log("sendtest boundary " + Form1->Edit11->Text);
			}
			else if (arg.Pos("letter=") == 1) { // 1.0.10: letter text from a file
				std::unique_ptr<TStringList> l(new TStringList);
				try {
					l->LoadFromFile(arg.SubString(8, 500));
					if (Form1->CheckListBox1->Items->Count) {
						Form1->CheckListBox1->ItemIndex = 0;
						Form1->CheckListBox1Click(Form1->CheckListBox1);
						for (int k = 0; k < Form1->CheckListBox1->Items->Count; k++)
							Form1->CheckListBox1->Checked[k] = k == 0;
						Form1->CheckListBox1ClickCheck(Form1->CheckListBox1);
						Form1->SynEdit1->ReadOnly = false;
						Form1->SynEdit1->Text = l->Text;
						Form1->SynEdit1Exit(Form1->SynEdit1);
					}
					Log("sendtest letter " + IntToStr(l->Count) + " lines");
				}
				catch (Exception &e) {
					Log("sendtest letter error " + e.Message);
				}
			}
			else if (arg.Pos("fields=") == 1) {
				// 1.0.10: name=, address=, subject=, encoding= lines of a file
				std::unique_ptr<TStringList> f(new TStringList);
				try {
					f->LoadFromFile(arg.SubString(8, 500));
					TComboBox *box[] = {Form1->ComboBox1, Form1->ComboBox2,
						Form1->ComboBox3, Form1->ComboBox7};
					const char *keys[] = {"name", "address", "subject", "encoding"};
					for (int k = 0; k < 4; k++) {
						String v = f->Values[keys[k]];
						if (v.IsEmpty())
							continue;
						box[k]->Items->Clear();
						box[k]->Items->Add(v);
						box[k]->ItemIndex = 0;
					}
					Form1->CheckBox1->Checked = false;
					Form1->CheckBox2->Checked = false;
					Form1->CheckBox3->Checked = false;
					Log("sendtest fields " + f->CommaText);
				}
				catch (Exception &e) {
					Log("sendtest fields error " + e.Message);
				}
			}
			else if (arg.Pos("preset=") == 1) { // 1.0.10: a header preset
				if (Form1->CheckListBox2->Items->Count) {
					Form1->CheckListBox2->ItemIndex = 0;
					Form1->CheckListBox2Click(Form1->CheckListBox2);
					for (int k = 0; k < Form1->CheckListBox2->Items->Count; k++)
						Form1->CheckListBox2->Checked[k] = k == 0;
					Form1->CheckListBox2ClickCheck(Form1->CheckListBox2);
				}
				Form1->presetButton->AutoConfirm = true;
				bool ok = Form1->presetButton->Apply(StringReplace(arg.SubString(8, 200),
					"_", " ", TReplaceFlags() << rfReplaceAll));
				Log("sendtest preset " + arg.SubString(8, 200) + " " + IntToStr((int)ok) +
					" boundary " + Form1->Edit11->Text);
			}
			else if (arg.Pos("header=") == 1) { // 3.8: header template from a file
				TStringList *h = new TStringList;
				try {
					h->LoadFromFile(arg.SubString(8, 500));
					if (Form1->CheckListBox2->Items->Count) {
						Form1->CheckListBox2->ItemIndex = 0;
						Form1->CheckListBox2Click(Form1->CheckListBox2);
						for (int k = 0; k < Form1->CheckListBox2->Items->Count; k++)
							Form1->CheckListBox2->Checked[k] = k == 0;
						Form1->CheckListBox2ClickCheck(Form1->CheckListBox2);
						Form1->SynEdit2->ReadOnly = false;
						Form1->SynEdit2->Text = h->Text;
						Form1->SynEdit2Exit(Form1->SynEdit2);
					}
					Log("sendtest header " + IntToStr(h->Count) + " lines");
				}
				catch (Exception &e) {
					Log("sendtest header error " + e.Message);
				}
				delete h;
			}
			else if (arg.Pos("mx=") == 1 || SameText(arg, "automx")) {
				Form1->ComboBox22->ItemIndex = 1; // straight to the MX
				Form1->CheckBox25->Checked = false;
				Form1->RichEdit4->Clear(); // no proxies: direct connection
				Form1->CheckBox12->Checked = SameText(arg, "automx");
				if (arg.Pos("mx=") == 1) {
					Form1->ComboBox13->Items->Clear();
					Form1->ComboBox13->Items->Add(arg.SubString(4, 200));
					Form1->ComboBox13->ItemIndex = 0;
				}
				Log("sendtest MX mode " + arg);
			}
		}
		Form1->RichEdit5->Text = args[0];
		Form1->ComboBox4->Items->Clear();
		Form1->ComboBox4->Items->Add(args[1]);
		Form1->ComboBox4->ItemIndex = 0;
		// The test message needs a sender name, an address and a subject.
		TComboBox *fill[] = {Form1->ComboBox1, Form1->ComboBox2, Form1->ComboBox3,
			Form1->ComboBox7};
		const char *values[] = {"TLS tester", "x@rdm-tls.test", "TLS test", "utf-8"};
		for (int k = 0; k < 4; k++)
			if (fill[k]->Items->Count == 0) {
				fill[k]->Items->Add(values[k]);
				fill[k]->ItemIndex = 0;
			}
	}

	// 1.0.9: the log of a campaign, one line per record from `from`.
	void DumpLog(const String &tag, int i, unsigned long long from) {
		sendlog::Store &s = CampaignLog(i);
		sendlog::Record r;
		for (unsigned long long q = std::max(from, s.First()); q < s.Next(); q++)
			if (s.Get(q, r))
				Log(tag + " " + String(sendlog::KindName(r.kind)) + " t" +
					IntToStr(r.thread) + " to=" + String(r.recipient.c_str()) +
					" server=" + String(r.server.c_str()) + " via=" +
					String(r.via.c_str()) + " filter=" + String(r.bucket.c_str()) +
					" | " + String(r.text.c_str()));
	}

	void SendTest(const std::vector<String> &args) {
		if (args.size() < 2) {
			Log("sendtest needs <account> <recipient>");
			return;
		}
		PrepareSend(args);
		int i = Form1->nowIndexCompany;
		int before = (int)CampaignLog(i).Next();
		int headers = 0;
		for (int k = 0; k < Form1->CheckListBox2->Items->Count; k++)
			headers += Form1->CheckListBox2->Checked[k] ? 1 : 0;
		Log("sendtest campaign index " + IntToStr(i) + ", headers checked " +
			IntToStr(headers) + ", recipients " +
			IntToStr(Form1->ComboBox4->Items->Count) + ", log lines " +
			IntToStr(before) + ", pressing Test");
		Form1->SpeedButton12Click(NULL);
		int last = before;
		DWORD quiet = GetTickCount(), start = GetTickCount();
		while (GetTickCount() - start < 90000) {
			Pump(250);
			int n = (int)CampaignLog(i).Next();
			if (n != last) {
				last = n;
				quiet = GetTickCount();
			}
			else if (n != before && GetTickCount() - quiet > 6000)
				break;
		}
		Log("sendtest test flag " + IntToStr((int)Form1->Test) + ", log records " +
			IntToStr((int)CampaignLog(i).Next() - before));
		DumpLog("sendtest log:", i, (unsigned long long)before);
		Log("sendtest done");
	}

	// /uishots <dir> sendstart <account> <base file> [profile=<preset>]:
	// "Start" of the first campaign (the real mass-send thread) with one
	// thread over a small base of test addresses. The caller prepares
	// SMTPServers.txt, removes SaveSended.txt and restores the campaign.
	void SendStart(const std::vector<String> &args) {
		if (args.size() < 2) {
			Log("sendstart needs <account> <base file>");
			return;
		}
		std::vector<String> testArgs;
		testArgs.push_back(args[0]);
		testArgs.push_back("unused@rdm-tls.test");
		for (size_t a = 2; a < args.size(); a++)
			testArgs.push_back(args[a]);
		PrepareSend(testArgs);
		Form1->Edit12->Text = args[1];
		Form1->Edit8->Text = "1";
		// Optional campaign settings: threads=N rcpt=A-B pause=N,M wait=S
		DWORD maxWait = 120000;
		for (size_t a = 2; a < args.size(); a++) {
			int eq = args[a].Pos("=");
			if (eq < 2)
				continue;
			String key = args[a].SubString(1, eq - 1);
			String val = args[a].SubString(eq + 1, args[a].Length());
			int sep = val.Pos("-") > 0 ? val.Pos("-") : val.Pos(",");
			String first = sep > 0 ? val.SubString(1, sep - 1) : val;
			String second = sep > 0 ? val.SubString(sep + 1, val.Length()) : val;
			if (key == "threads")
				Form1->Edit8->Text = val;
			else if (key == "rcpt") {
				Form1->Edit1->Text = first;
				Form1->Edit2->Text = second;
			}
			else if (key == "pause") {
				Form1->CheckBox9->Checked = true;
				Form1->Edit6->Text = first;
				Form1->Edit7->Text = second;
			}
			else if (key == "wait")
				maxWait = (DWORD)StrToIntDef(val, 120) * 1000;
		}
		int i = Form1->nowIndexCompany;
		Log("sendstart base " + args[1] + ", threads " + Form1->Edit8->Text +
			", rcpt " + Form1->Edit1->Text + "-" + Form1->Edit2->Text +
			", pause " + IntToStr((int)Form1->CheckBox9->Checked) + " " +
			Form1->Edit6->Text + "/" + Form1->Edit7->Text + ", pressing Start");
		Form1->SpeedButton9Click(NULL);
		bool started = false, finished = false;
		DWORD start = GetTickCount();
		while (GetTickCount() - start < maxWait) {
			Pump(250);
			int threads = Form1->StatCompany[i].statThreadsCount;
			if (threads > 0)
				started = true;
			if (started && threads == 0) {
				finished = true;
				break;
			}
		}
		bool exitDuringRun = false; // 1.0.9: "exit" - close RDM mid-run
		for (size_t a = 2; a < args.size(); a++)
			exitDuringRun = exitDuringRun || SameText(args[a], "exit");
		if (!finished && exitDuringRun) {
			Log("sendstart exit: closing RDM during the run, threads " +
				IntToStr(Form1->StatCompany[i].statThreadsCount));
			DWORD closeAt = GetTickCount();
			Form1->Close(); // ends the process when a thread outlives 15 s
			Log("sendstart exit: Close returned after " +
				IntToStr((int)(GetTickCount() - closeAt) / 1000) + " s");
			return;
		}
		if (!finished) {
			Log("sendstart timeout: campaign still running, pressing Stop");
			Form1->SpeedButton11Click(NULL);
			DWORD stop = GetTickCount();
			while (Form1->StatCompany[i].statThreadsCount > 0 &&
				GetTickCount() - stop < 60000)
				Pump(250);
		}
		Pump(1500);
		Log("sendstart started=" + IntToStr((int)started) + " sent=" +
			IntToStr(Form1->StatCompany[i].statSendSuccess) + " errors=" +
			IntToStr(Form1->StatCompany[i].statSendError) + " base=" +
			IntToStr(Form1->StatCompany[i].statFullBaseCount) + " (" +
			IntToStr((int)(GetTickCount() - start) / 1000) + " s)");
		DumpLog("sendstart log:", i, 1);
		if (Form1->logPage) {
			Form1->logPage->WriteFiles();
			Log("sendstart run file " + RunLogPath(i) + " exists=" +
				IntToStr((int)FileExists(RunLogPath(i))));
		}
		Log("sendstart done");
	}

	// /uishots <dir> conntest <host> <port> <ms>: one TCP connect with the
	// connect time limit; logs the error and how long it took.
	void ConnTest(const std::vector<String> &args) {
		if (args.size() < 3) {
			Log("conntest needs <host> <port> <ms>");
			return;
		}
		TTCPBlockSocket *tcp = new TTCPBlockSocket;
		tcp->ConnectionTimeout = StrToIntDef(args[2], 0);
		DWORD start = GetTickCount();
		tcp->Connect(args[0], args[1]);
		DWORD took = GetTickCount() - start;
		Log("conntest " + args[0] + ":" + args[1] + " limit " + args[2] +
			" ms: error " + IntToStr(tcp->LastError) + " " + tcp->LastErrorDesc +
			", " + IntToStr((int)took) + " ms, non-blocking after " +
			IntToStr((int)tcp->NonBlockMode));
		delete tcp;
	}

	static std::string Utf8Of(const String &s) {
		UTF8String u = UTF8String(s);
		return std::string(u.c_str(), u.Length());
	}

	static String Flag(bool b) {
		return b ? "1" : "0";
	}

	static void DeleteTree(const String &dir) {
		TSearchRec sr;
		if (FindFirst(dir + "\\*", faAnyFile, sr) == 0) {
			do {
				if (sr.Name == "." || sr.Name == "..")
					continue;
				String path = dir + "\\" + sr.Name;
				if (sr.Attr & faDirectory)
					DeleteTree(path);
				else
					DeleteFile(path);
			}
			while (FindNext(sr) == 0);
			FindClose(sr);
		}
		RemoveDir(dir);
	}

	// /uishots <dir> dialogtest: SMTP dialog storage, migration of an old
	// campaign and the campaign tab. The caller backs up and restores the
	// first campaign's Options folder.
	void DialogTest() {
		SelectFirstCampaign();
		Pump(300);
		String campaign = Form1->companies[Form1->nowIndexCompany];
		TCustomIniFile *ini = Form1->Ini;
		String path = smtpdialogstore::FilePath(campaign), presetId, text;
		int mode = ini->ReadInteger("ComboBox", "22", 0);
		int helo = ini->ReadInteger("ComboBox", "5", 2);
		// an old campaign: MX mode with HELO, then SMTP accounts with "none"
		DeleteFile(path);
		ini->DeleteKey("SmtpDialog", "Preset");
		ini->WriteInteger("ComboBox", "22", 1);
		ini->WriteInteger("ComboBox", "5", 1);
		text = smtpdialogstore::LoadText(campaign, ini, presetId);
		Log("dialogtest migrated MX HELO: preset " + presetId + ", classic(1) " +
			Flag(smtpdialog::SameDialog(Utf8Of(text), smtpdialog::ClassicJson(1))) +
			", file " + Flag(FileExists(path)));
		DeleteFile(path);
		ini->DeleteKey("SmtpDialog", "Preset");
		ini->WriteInteger("ComboBox", "22", 0);
		ini->WriteInteger("ComboBox", "5", 0);
		text = smtpdialogstore::LoadText(campaign, ini, presetId);
		Log("dialogtest migrated accounts: preset " + presetId + ", classic(2) " +
			Flag(smtpdialog::SameDialog(Utf8Of(text), smtpdialog::ClassicJson(2))));
		ini->WriteInteger("ComboBox", "22", mode);
		ini->WriteInteger("ComboBox", "5", helo);
		// the tab
		TSmtpDialogPage *page = Form1->smtpDialogPage;
		page->AutoConfirm = true;
		page->Load();
		Log("dialogtest tab: status " + page->Status->Caption + ", lines " +
			IntToStr(page->Editor->Lines->Count) + ", save enabled " +
			Flag(page->SaveBtn->Enabled));
		page->PresetBox->ItemIndex = 1;
		page->ApplyClick(NULL);
		std::string exim;
		smtpdialog::PresetJson("exim", exim);
		text = smtpdialogstore::LoadText(campaign, ini, presetId);
		Log("dialogtest apply exim: preset " + presetId + ", same " +
			Flag(smtpdialog::SameDialog(Utf8Of(text), exim)) + ", status " +
			page->Status->Caption + ", result " + page->Result->Caption);
		String good = page->Editor->Text;
		String bad = StringReplace(good, "\"starttls\"", "\"starttlz\"",
			TReplaceFlags());
		page->Editor->Text = bad;
		page->CheckClick(NULL);
		Log("dialogtest broken: " + page->Result->Caption + ", caret line " +
			IntToStr(page->Editor->CaretY) + ", save enabled " +
			Flag(page->SaveBtn->Enabled));
		page->SaveClick(NULL);
		text = smtpdialogstore::LoadText(campaign, ini, presetId);
		Log("dialogtest broken not saved: file still exim " +
			Flag(smtpdialog::SameDialog(Utf8Of(text), exim)));
		page->RevertClick(NULL);
		Log("dialogtest reverted: dirty " + Flag(page->Dirty()));
		page->Editor->Text = StringReplace(good, "{{SIZE_PLUS}}", "{{SIZE}}",
			TReplaceFlags());
		page->SaveClick(NULL);
		Log("dialogtest edited: status " + page->Status->Caption + ", result " +
			page->Result->Caption + ", dirty " + Flag(page->Dirty()));
		// "Test" with unsaved text: the save question comes first ("yes").
		std::vector<String> sendArgs;
		sendArgs.push_back("user@rdm-tls.test:secret");
		sendArgs.push_back("t@rdm-tls.test");
		PrepareSend(sendArgs);
		String unsaved = StringReplace(page->Editor->Text,
			"\"method\": \"plain\"", "\"method\": \"login\"", TReplaceFlags());
		page->Editor->Text = unsaved;
		bool checked = ::CheckOrWarn(sendlogic::KindTest);
		text = smtpdialogstore::LoadText(campaign, ini, presetId);
		Log("dialogtest unsaved before Test: saved " +
			Flag(smtpdialog::SameDialog(Utf8Of(text), Utf8Of(unsaved))) +
			", check " + Flag(checked) + ", dirty " + Flag(page->Dirty()));
		Form1->PageControl2->ActivePage = Form1->TabSheet3;
		Form1->PageControl1->ActivePage = page->Sheet;
		Pump(400);
		Capture(Form1, "dialogtab");
		// a new campaign talks like Postfix
		String dir = ExtractFileDir(ParamStr(0)) + "\\Categories\\rdm-dialogtest";
		DeleteTree(dir);
		CreateDir(dir);
		Form1->CreateNewEmptyCompany(dir + "\\");
		TIniFile *fresh = new TIniFile(dir + "\\Options\\Options.ini");
		smtpdialogstore::LoadText("rdm-dialogtest", fresh, presetId);
		delete fresh;
		Log("dialogtest new campaign: preset " + presetId);
		DeleteTree(dir);
		Log("dialogtest done");
	}

	static String FirstLine(const String &s) {
		int p = s.Pos("\n");
		return p > 0 ? s.SubString(1, p - 1) : s;
	}

	void LogCheck(const String &what, sendlogic::CheckKind kind) {
		String r = ::Check(kind);
		int lines = 0;
		for (int i = 1; i <= r.Length(); i++)
			lines += r[i] == L'\n' ? 1 : 0;
		Log("checktest " + what + ": " + IntToStr(lines) + " [" + FirstLine(r) +
			"]");
	}

	// /uishots <dir> checktest: Check() before a start, one bad value at a
	// time, and the MX list editor. The caller restores the campaign.
	void CheckTest() {
		std::vector<String> a;
		a.push_back("user@rdm-tls.test:secret");
		a.push_back("t@rdm-tls.test");
		PrepareSend(a);
		Form1->Edit39->Text = "40000";
		Form1->Edit8->Text = "2";
		Form1->Edit1->Text = "1";
		Form1->Edit2->Text = "2";
		Form1->CheckBox9->Checked = false;
		Form1->Edit5->Text = "";
		LogCheck("good start", sendlogic::KindStart);
		LogCheck("good test", sendlogic::KindTest);
		Form1->Edit39->Text = "";
		LogCheck("empty timeout", sendlogic::KindStart);
		Form1->Edit39->Text = "40";
		LogCheck("timeout 40", sendlogic::KindStart);
		Form1->Edit39->Text = "40000";
		Form1->Edit8->Text = "1001";
		LogCheck("1001 threads", sendlogic::KindStart);
		LogCheck("1001 threads, test", sendlogic::KindTest);
		Form1->Edit8->Text = "2";
		Form1->Edit1->Text = "3";
		LogCheck("recipients 3..2", sendlogic::KindStart);
		Form1->Edit1->Text = "1";
		Form1->CheckBox9->Checked = true;
		Form1->Edit6->Text = "";
		Form1->Edit7->Text = "5";
		LogCheck("pause without count", sendlogic::KindStart);
		Form1->CheckBox9->Checked = false;
		bool random = Form1->CheckBox3->Checked;
		int subject = Form1->ComboBox3->ItemIndex;
		Form1->CheckBox3->Checked = false;
		Form1->ComboBox3->ItemIndex = -1;
		LogCheck("no subject chosen", sendlogic::KindTest);
		LogCheck("no subject chosen, preview", sendlogic::KindPreview);
		Form1->CheckBox3->Checked = random;
		Form1->ComboBox3->ItemIndex = subject;
		Form1->Edit5->Text = L"\x043c\x0445.ru";
		LogCheck("non-ASCII HELO", sendlogic::KindStart);
		Form1->Edit5->Text = "";
		String accounts = Form1->RichEdit5->Text;
		Form1->RichEdit5->Text = "";
		LogCheck("no accounts", sendlogic::KindStart);
		Form1->RichEdit5->Text = accounts;
		Form1->ComboBox4->ItemIndex = -1;
		LogCheck("no test recipient", sendlogic::KindTest);
		Form1->ComboBox4->ItemIndex = 0;
		String campaign = Form1->companies[Form1->nowIndexCompany];
		TStringList *broken = new TStringList;
		broken->Text = "[\r\n  {\"action\": \"expect\", \"code\": 220},\r\n"
			"  {\"action\": \"send\", \"raw\": \"EHLO {{HELO}}\"}\r\n]";
		broken->SaveToFile(smtpdialogstore::FilePath(campaign), TEncoding::UTF8);
		delete broken;
		LogCheck("broken dialog", sendlogic::KindStart);
		LogCheck("broken dialog, preview", sendlogic::KindPreview);
		DeleteFile(smtpdialogstore::FilePath(campaign));
		// the MX list editor must not leave Options\Mxs behind
		String options = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
			campaign + "\\Options";
		DeleteTree(options + "\\Mxs");
		Form6->Path = options + "\\Mxs.txt";
		Form6->indexCompany = Form1->nowIndexCompany;
		Form6->Tag = 0;
		Form6->Show();
		Pump(300);
		Form6->SpeedButton1Click(NULL);
		Pump(300);
		Log("checktest MX list saved: Mxs folder " +
			Flag(DirectoryExists(options + "\\Mxs")));
		Log("checktest done");
	}

	// /uishots <dir> httpstest <url> <ms>: one HTTPS GET with the limit set the
	// way Telegram sets it; logs the result and the time.
	void HttpsTest(const std::vector<String> &args) {
		if (args.size() < 2) {
			Log("httpstest needs <url> <ms>");
			return;
		}
		THTTPSend *http = new THTTPSend;
		http->Timeout = StrToIntDef(args[1], 20000);
		http->Sock->ConnectionTimeout = http->Timeout;
		DWORD start = GetTickCount();
		bool ok = http->HTTPMethod("GET", args[0]);
		Log("httpstest " + args[0] + " limit " + args[1] + " ms: ok " +
			Flag(ok) + ", code " + IntToStr(http->ResultCode) + ", error " +
			IntToStr(http->Sock->LastError) + " " + http->Sock->LastErrorDesc +
			", " + IntToStr((int)(GetTickCount() - start)) + " ms");
		delete http;
	}

	// /uishots <dir> tlsdelete: the question before deleting a profile used by
	// 12 campaigns lists ten of them and "and 2 more".
	void TlsDeleteTest() {
		std::vector<String> users;
		for (int i = 1; i <= 12; i++)
			users.push_back("campaign " + IntToStr(i));
		String text = TlsDeleteWarning("Test", users);
		text = StringReplace(text, "\r\n", " | ", TReplaceFlags() << rfReplaceAll);
		Log("tlsdelete " + text);
	}

	// /uishots <dir> tlsdetach <host> <port>: starts "Check" on the TLS page
	// against a silent server and changes the language at once; the change must
	// not wait for the check.
	void TlsDetachTest(const std::vector<String> &args) {
		if (args.size() < 2) {
			Log("tlsdetach needs <host> <port>");
			return;
		}
		Form1->ShowView(3);
		SettingsForm->ShowPage(3);
		SettingsForm->Pages->OnChange(SettingsForm->Pages);
		Pump(500);
		TTlsPage *page = SettingsForm->TlsPage();
		Log("tlsdetach page " + Flag(page != NULL));
		if (!page)
			return;
		page->SetCheckTarget(args[0], args[1], true);
		page->CheckBtn->Click();
		Pump(1500);
		DWORD start = GetTickCount();
		i18n::Lang lang = i18n::Current();
		Form1->ChangeLanguage(lang == i18n::Ru ? i18n::En : i18n::Ru);
		Log("tlsdetach language change took " +
			IntToStr((int)(GetTickCount() - start)) + " ms");
		Form1->ChangeLanguage(lang);
		Form1->ShowView(0);
		Log("tlsdetach done");
	}

	// ---- 3.8: /uishots <dir> macrostest --------------------------------------
	int macroFails;

	void MacroCheck(const String &what, bool ok, const String &got) {
		Log(String("macrostest ") + (ok ? "PASS " : "FAIL ") + what + " [" +
			got + "]");
		if (!ok)
			macroFails++;
	}

	static String CampaignDir() {
		return ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
			Form1->companies[Form1->nowIndexCompany];
	}

	static void WriteMacro(const String &name, const String &text) {
		ForceDirectories(CampaignDir() + "\\Macros");
		TStringList *l = new TStringList;
		l->Text = text;
		l->SaveToFile(CampaignDir() + "\\Macros\\" + name, TEncoding::Unicode);
		delete l;
	}

	static int FileLines(const String &file) {
		TStringList *l = new TStringList;
		int n = -1;
		try {
			l->LoadFromFile(file);
			n = l->Count;
		}
		catch (Exception &) {
		}
		delete l;
		return n;
	}

	String Sample(const String &text) {
		return ExpandMacroSample(text, Form1->nowIndexCompany, SamplePreview);
	}

	void UseRecipient(const String &line) {
		Form1->ComboBox4->Items->Add(line);
		Form1->ComboBox4->ItemIndex = Form1->ComboBox4->Items->Count - 1;
	}

	// The engine: new macros and E4-E13. The caller backs up and restores the
	// campaign folder.
	void MacrosEngineTest() {
		int c = Form1->nowIndexCompany;
		String s;
		Form1->ComboBox4->ItemIndex = -1;
		s = Sample("{%EMAIL%}");
		MacroCheck("EMAIL of the sample recipient", s == "ivan.petrov@example.com" ||
			s == "john.smith@example.com", s);
		UseRecipient("x@example.test");
		s = Sample("{%RECIPIENT_NAME(Friend)%}");
		MacroCheck("RECIPIENT_NAME(Friend) without a name", s == "Friend", s);
		s = Sample("{%RECIPIENT_NAME%}");
		MacroCheck("RECIPIENT_NAME without a name stays empty", s == "", s);
		UseRecipient("y@example.test;Anna");
		s = Sample("{%RECIPIENT_NAME(Friend)%}");
		MacroCheck("RECIPIENT_NAME(Friend) with a name", s == "Anna", s);
		s = Sample("{%EMAIL%}");
		MacroCheck("EMAIL of the test recipient", s == "y@example.test", s);
		s = Sample("{%DATE(dd.mm.yyyy;+1)%}");
		MacroCheck("DATE +1", s == FormatDateTime("dd.mm.yyyy", Now() + 1), s);
		s = Sample("{%DATE(dd.mm.yyyy;abc)%}");
		MacroCheck("DATE with a bad offset gives nothing", s == "", s);
		String addr = Sample("{%FROM_ADDRESS%}");
		String dom = "localhost";
		if (addr.Pos("@") > 0) {
			dom = addr.SubString(addr.Pos("@") + 1, addr.Length());
			if (dom.Pos(">") > 0)
				dom = dom.SubString(1, dom.Pos(">") - 1);
			dom = dom.Trim();
		}
		s = Sample("{%MESSAGE_ID(outlook)%}");
		MacroCheck("MESSAGE_ID(outlook) with the sender domain " + dom,
			s.Pos("<") == 1 && s.Length() > 52 &&
			s.SubString(s.Length() - dom.Length(), dom.Length() + 1) == dom + ">", s);
		s = Sample("{%UUID%}");
		MacroCheck("UUID", s.Length() == 36 && s[15] == L'4', s);
		s = Sample("{%RND_BOUNDARY(thunderbird)%}");
		MacroCheck("RND_BOUNDARY(thunderbird)", s.Length() == 36 &&
			s.SubString(1, 12) == "------------", s);
		s = Sample("{%MULTI{ab;2-2}%}");
		MacroCheck("MULTI", s == "abab", s);
		s = Sample("{%RND_SYMBOLS(0;5-5)%}");
		bool same = s.Length() == 5;
		for (int i = 1; i <= s.Length(); i++)
			same = same && s[i] == s[1] && !(s[i] >= L'0' && s[i] <= L'9');
		MacroCheck("RND_SYMBOLS(0;5-5): one symbol, no digits (E6)", same, s);
		String tpl = Form1->Edit11->Text;
		Form1->Edit11->Text = "fixedb";
		s = Sample("{%BOUNDARY2%}");
		MacroCheck("BOUNDARY2 without its digit (E10)", s == "fixedb", s);
		Form1->Edit11->Text = tpl;
		s = Sample("{%DATE_TIME(0)%}");
		String days = "Mon Tue Wed Thu Fri Sat Sun";
		String months = "Jan Feb Mar Apr May Jun Jul Aug Sep Oct Nov Dec";
		MacroCheck("DATE_TIME: 3-letter weekday and month (E11)",
			s.Length() > 12 && s.Pos(", ") == 4 &&
			days.Pos(s.SubString(1, 3)) > 0 && months.Pos(s.SubString(9, 3)) > 0 &&
			s[12] == L' ', s);
		DWORD t0 = GetTickCount();
		s = Sample("{%RANGE(10-5)%}");
		int v = StrToIntDef(s, -1);
		MacroCheck("RANGE(10-5) gives 5..10 (E12)", v >= 5 && v <= 10, s);
		s = Sample("{%RANGE(0-2147483647)%}");
		MacroCheck("RANGE(0-2147483647) returns (E12)", StrToInt64Def(s, -1) >= 0 &&
			GetTickCount() - t0 < 5000, s);
		s = Sample("{%MULTI{ab;1-1}%}{%USER_NOPE(0;1)%}");
		MacroCheck("an unknown user macro gives nothing (E13)", s == "ab", s);
		WriteMacro("RDMCOLOR", "x");
		WriteMacro("RDMCOLORS", "y");
		s = Sample("{%USER_RDMCOLORS(0;1)%}|{%USER_RDMCOLOR(0;1)%}");
		MacroCheck("exact user macro names (E5)", s == "y|x", s);
		WriteMacro("rdm list", "one\r\ntwo");
		s = Sample("{%USER_rdm list(0;1)%}");
		MacroCheck("an old name with a space (Review Focus 3)", s == "one", s);
		WriteMacro("RDMTEST", "a\r\nb\r\nc");
		String three = "{%USER_RDMTEST(2;1)%}|{%USER_RDMTEST(2;1)%}|"
			"{%USER_RDMTEST(2;1)%}";
		String file = CampaignDir() + "\\Macros\\RDMTEST";
		s = Sample(three);
		MacroCheck("preview: mode 2 keeps the file (E7)", s == "a|a|a" &&
			FileLines(file) == 3, s);
		bool memory = Form1->Ini->ReadBool("Form10", "CheckBox1", false);
		Form1->Ini->WriteBool("Form10", "CheckBox1", true);
		LoadUserMacroMemory(c);
		s = ExpandMacroSample(three, c, SampleSend);
		MacroCheck("memory + mode 2: next lines, the file empties (E4)",
			s == "a|b|c" && FileLines(file) == 0, s + " lines " +
			IntToStr(FileLines(file)));
		Form1->Ini->WriteBool("Form10", "CheckBox1", memory);
		s = Sample("{%GET(http://127.0.0.1:9/x)%}");
		MacroCheck("GET in a sample makes no request", s ==
			"[GET http://127.0.0.1:9/x]", s);
		bool header = false;
		for (int i = 0; i < Form1->SynCompletionProposal1->EditorsCount(); i++)
			header = header || Form1->SynCompletionProposal1->Editors[i] ==
				Form1->SynEdit2;
		MacroCheck("Ctrl+Space in the header editor", header, "");
		MacroCheck("Ctrl+Space MULTI with ';' (E1)",
			Form1->SynCompletionProposal1->InsertList->IndexOf(
			"{%MULTI{text;5-10}%}") >= 0, "");
		const char *names[] = {"RDMCOLOR", "RDMCOLORS", "rdm list", "RDMTEST"};
		for (int i = 0; i < 4; i++)
			DeleteFile(CampaignDir() + "\\Macros\\" + names[i]);
		// final review #2: user macros after the 100th still work
		for (int i = 0; i <= 100; i++)
			WriteMacro(String().sprintf(L"RDMM%03d", i), String().sprintf(L"v%03d", i));
		s = Sample("{%USER_RDMM100(0;1)%}");
		MacroCheck("the 101st user macro, from the file (final review #2)",
			s == "v100", s);
		Form1->Ini->WriteBool("Form10", "CheckBox1", true);
		LoadUserMacroMemory(c);
		s = ExpandMacroSample("{%USER_RDMM100(0;1)%}|{%USER_RDMM000(0;1)%}", c,
			SampleSend);
		MacroCheck("the 101st user macro with memory on", s == "v100|v000", s);
		Form1->Ini->WriteBool("Form10", "CheckBox1", memory);
		for (int i = 0; i <= 100; i++)
			DeleteFile(CampaignDir() + "\\Macros\\" + String().sprintf(L"RDMM%03d", i));
		// E8: a new campaign gets coding.txt
		String dir = ExtractFileDir(ParamStr(0)) + "\\Categories\\rdm-macrostest";
		DeleteTree(dir);
		CreateDir(dir);
		Form1->CreateNewEmptyCompany(dir + "\\");
		MacroCheck("a new campaign has coding.txt with 3 charsets (E8)",
			FileLines(dir + "\\Options\\coding.txt") == 3, "");
		DeleteTree(dir);
		// E8: an existing campaign without the file and with [ComboBox] 7=-1
		String coding = CampaignDir() + "\\Options\\coding.txt";
		DeleteFile(coding);
		Form1->Ini->WriteInteger("ComboBox", "7", -1);
		SelectFirstCampaign();
		MacroCheck("an old campaign without coding.txt: file made, first selected",
			FileLines(coding) == 3 && Form1->ComboBox7->ItemIndex == 0, "");
		MacroCheck("... and Start has no encoding issue",
			::Check(sendlogic::KindStart).Pos("ENCODING") == 0, "");
		// Review Focus 2: an own list is not rewritten
		TStringList *own = new TStringList;
		own->Add("utf-8");
		own->SaveToFile(coding);
		delete own;
		Form1->Ini->WriteInteger("ComboBox", "7", 0);
		SelectFirstCampaign();
		MacroCheck("an own coding.txt and [ComboBox] 7 stay", FileLines(coding) == 1 &&
			Form1->Ini->ReadInteger("ComboBox", "7", -5) == 0, "");
		Log("macrostest engine: " + IntToStr(macroFails) + " failed");
	}

	static void CaretToEnd(Synedit::TSynEdit *e) {
		e->SelStart = e->Text.Length();
		e->SelLength = 0;
	}

	static void SelectText(Synedit::TSynEdit *e, const String &text) {
		int p = e->Text.Pos(text);
		e->SelStart = p > 0 ? p - 1 : 0;
		e->SelLength = p > 0 ? text.Length() : 0;
	}

	static int Count(const String &text, const String &part) {
		int n = 0;
		String s = text;
		for (int p = s.Pos(part); p > 0; p = s.Pos(part)) {
			n++;
			s.Delete(1, p + part.Length() - 1);
		}
		return n;
	}

	void SelectTemplates() {
		Form1->ShowView(0);
		Form1->PageControl2->ActivePageIndex = 0;
		if (Form1->CheckListBox1->Items->Count) {
			Form1->CheckListBox1->ItemIndex = 0;
			Form1->CheckListBox1Click(Form1->CheckListBox1);
		}
		if (Form1->CheckListBox2->Items->Count) {
			Form1->CheckListBox2->ItemIndex = 0;
			Form1->CheckListBox2Click(Form1->CheckListBox2);
		}
		Pump(200);
	}

	// The window: constructor, samples, Insert/Replace, pairs, header.
	void MacrosWindowTest() {
		TForm10 *w = Form10;
		w->AutoConfirm = true;
		SelectTemplates();
		Synedit::TSynEdit *body = Form1->SynEdit1, *header = Form1->SynEdit2;
		w->OpenFor(0);
		Pump(400);
		w->SelectMacro("RND_ALL");
		w->SetParam("to", "12");
		MacroCheck("window RND_ALL code", w->Code() ==
			"{%RND_ALL(1;1;1;0;0;10-12)%}", w->Code());
		TStringList *lines = new TStringList;
		lines->Text = w->Samples();
		bool lengths = lines->Count == 3;
		for (int i = 0; i < lines->Count; i++)
			lengths = lengths && lines->Strings[i].Length() >= 10 &&
				lines->Strings[i].Length() <= 12;
		delete lines;
		MacroCheck("window RND_ALL: 3 samples of 10-12 chars", lengths, w->Samples());
		Capture(w, "macros_rnd_all");
		int before = Count(body->Text, "{%RND_ALL(");
		CaretToEnd(body);
		w->InsertClick(NULL);
		Pump(200);
		MacroCheck("Insert puts the code into the letter", body->Text.Pos(
			"{%RND_ALL(1;1;1;0;0;10-12)%}") > 0, "");
		SelectText(body, "{%RND_ALL(1;1;1;0;0;10-12)%}");
		w->CheckSelection();
		MacroCheck("a selected macro opens for Replace", w->ReplaceMode() &&
			w->Code() == "{%RND_ALL(1;1;1;0;0;10-12)%}", w->InsertBtn->Caption);
		w->SetParam("to", "13");
		w->FormActivate(NULL); // back to the window: the edit stays (review #5)
		MacroCheck("coming back to the window keeps the changed field",
			w->Code() == "{%RND_ALL(1;1;1;0;0;10-13)%}" && w->ReplaceMode(),
			w->Code());
		w->InsertClick(NULL);
		Pump(200);
		MacroCheck("Replace changes the selected macro",
			body->Text.Pos("{%RND_ALL(1;1;1;0;0;10-13)%}") > 0 &&
			body->Text.Pos("{%RND_ALL(1;1;1;0;0;10-12)%}") == 0 &&
			Count(body->Text, "{%RND_ALL(") == before + 1, "");
		CaretToEnd(body);
		body->SelText = "\r\nabc";
		SelectText(body, "abc");
		w->SelectMacro("TAG");
		w->InsertClick(NULL);
		Pump(200);
		MacroCheck("a pair wraps the selection", body->Text.Pos(
			"{%TAG_OPEN%}abc{%TAG_CLOSE%}") > 0, "");
		String nested = "{%OR{a|{%RND_ALL(1;0;0;0;0;3-3)%}}%}";
		CaretToEnd(body);
		body->SelText = "\r\n" + nested;
		String bodyBefore = body->Text;
		SelectText(body, nested);
		w->CheckSelection();
		MacroCheck("a nested OR opens for Replace (Review Focus 1)",
			w->ReplaceMode() && w->Code() == nested, w->Code());
		w->InsertClick(NULL);
		Pump(200);
		MacroCheck("Replace without changes keeps the text", body->Text ==
			bodyBefore, "");
		w->OpenFor(1);
		Pump(200);
		w->SelectMacro("UUID");
		CaretToEnd(header);
		w->InsertClick(NULL);
		Pump(200);
		MacroCheck("Insert into the header", header->Text.Pos("{%UUID%}") > 0, "");
		w->SetTarget(0);
		int index = Form1->CheckListBox1->ItemIndex;
		Form1->CheckListBox1->ItemIndex = -1;
		bodyBefore = body->Text;
		w->SelectMacro("EMAIL");
		w->InsertClick(NULL);
		MacroCheck("no letter chosen: nothing is inserted", body->Text ==
			bodyBefore, "");
		Form1->CheckListBox1->ItemIndex = index;
		Form1->ShowView(3);
		Pump(200);
		CaretToEnd(body);
		w->InsertClick(NULL);
		Pump(200);
		MacroCheck("Insert from the settings view goes back to the letter",
			Form1->CurrentView() == 0 && body->Text.Pos("{%EMAIL%}") > 0, "");
		w->SelectMacro("GET");
		MacroCheck("GET: no request in samples", w->GetBtn->Visible &&
			!w->MoreBtn->Visible && w->Samples().Pos("http") == 0, w->Samples());
		// review #9: keyboard Up over a group row goes on to the group above
		int head = -1;
		for (int k = 1; k < w->List->Items->Count && head < 0; k++)
			if (w->List->Items->Objects[k] == NULL && k + 1 < w->List->Items->Count)
				head = k;
		w->List->ItemIndex = head + 1;
		w->List->Perform(WM_KEYDOWN, (WPARAM)VK_UP, (LPARAM)0);
		MacroCheck("keyboard Up over a group row", head > 1 &&
			w->List->ItemIndex == head - 1, IntToStr(head) + " -> " +
			IntToStr(w->List->ItemIndex));
		// Up with nothing chosen (the search hides the shown macro)
		w->SelectMacro("GET");
		w->Search->Text = "UUID";
		int shown = w->List->ItemIndex;
		w->List->Perform(WM_KEYDOWN, (WPARAM)VK_UP, (LPARAM)0);
		MacroCheck("keyboard Up with nothing chosen takes the first macro",
			shown == -1 && w->List->ItemIndex == 1 && w->Code() == "{%UUID%}",
			IntToStr(shown) + " -> " + IntToStr(w->List->ItemIndex) + " " + w->Code());
		w->Search->Text = "";
		Log("macrostest window: " + IntToStr(macroFails) + " failed so far");
	}

	// BOUNDARY and ENCODING settings in the window (Task 5).
	void MacrosSettingsTest() {
		TForm10 *w = Form10;
		MacroCheck("the old Macros tab is hidden", !Form1->TabSheet15->TabVisible, "");
		String tpl = Form1->Edit11->Text;
		Form1->Edit11->Text = "{%RND_ALL(1;1;1;0;0;25-60)%}";
		String ini = Form1->Ini->ReadString("Edit", "11", "");
		w->SelectMacro("BOUNDARY");
		Pump(200);
		MacroCheck("own boundary template: \"own\" and nothing rewritten (Review Focus 2)",
			w->BoundaryBox->ItemIndex == 0 && Form1->Edit11->Text ==
			"{%RND_ALL(1;1;1;0;0;25-60)%}" && Form1->Ini->ReadString("Edit", "11",
			"") == ini, Form1->Edit11->Text);
		w->BoundaryBox->ItemIndex = 2; // Outlook
		w->BoundaryBoxChange(NULL);
		Pump(200);
		MacroCheck("Outlook format writes the template and the campaign",
			Form1->Edit11->Text == "{%RND_BOUNDARY(outlook)%}" &&
			Form1->Ini->ReadString("Edit", "11", "") == "{%RND_BOUNDARY(outlook)%}",
			Form1->Edit11->Text);
		MacroCheck("BOUNDARY sample in Outlook format", w->Samples().Pos(
			"----_=_NextPart_") == 1, w->Samples());
		w->BoundaryBox->ItemIndex = 0; // "own template" again (review #8)
		w->BoundaryBoxChange(NULL);
		Pump(100);
		MacroCheck("\"own template\" brings the own template back",
			Form1->Edit11->Text == "{%RND_ALL(1;1;1;0;0;25-60)%}",
			Form1->Edit11->Text);
		w->BoundaryBox->ItemIndex = 2;
		w->BoundaryBoxChange(NULL);
		Pump(100);
		MacroCheck("the template field is in the window", Form1->Edit11->Parent ==
			w->SettingsPanel && Form1->Edit11->Visible, "");
		Capture(w, "macros_boundary");
		Form1->Edit11->Text = tpl;
		w->SelectMacro("ENCODING");
		Pump(200);
		MacroCheck("the encodings list is in the window", Form1->ComboBox7->Parent ==
			w->SettingsPanel && Form1->ComboBox7->Visible && !Form1->Edit11->Visible,
			"");
		Capture(w, "macros_encoding");
		Log("macrostest settings: " + IntToStr(macroFails) + " failed so far");
	}

	// The user macros tab and copying into campaigns (Task 6).
	void MacrosUserTest() {
		TForm10 *w = Form10;
		String dir = CampaignDir() + "\\Macros\\";
		MacroCheck("create RDMTEST1", w->CreateUserMacro("RDMTEST1",
			"a\r\nb\r\nc") && FileExists(dir + "RDMTEST1") &&
			FileLines(dir + "RDMTEST1") == 3, "");
		MacroCheck("the list shows lines", w->UserList->Items->IndexOf(
			"RDMTEST1  (3)") >= 0, w->UserList->Items->CommaText);
		w->ModeBox->ItemIndex = 0;
		w->ModeBox->OnChange(w->ModeBox);
		w->RepeatEdit->Text = "2";
		Pump(100);
		MacroCheck("user code and samples", w->UserCodeEdit->Text ==
			"{%USER_RDMTEST1(0;2)%}" && w->UserSampleMemo->Lines->Count >= 3 &&
			w->UserSampleMemo->Lines->Strings[0] == "a" &&
			w->UserSampleMemo->Lines->Strings[1] == "a" &&
			w->UserSampleMemo->Lines->Strings[2] == "b", w->UserSampleMemo->Text);
		Capture(w, "macros_user");
		w->NewUserClick(NULL);
		w->NameEdit->Text = "bad name";
		w->UserEditor->Text = "x";
		w->SaveUserClick(NULL);
		MacroCheck("a bad name is refused", !FileExists(dir + "bad name"), "");
		w->RevertUserClick(NULL);
		// final review #3: "yes" to save, the save fails: the edit stays
		w->NewUserClick(NULL);
		w->NameEdit->Text = "bad name";
		w->UserEditor->Text = "x1\r\nx2";
		w->NewUserClick(NULL); // another action in the window
		MacroCheck("a failed save keeps the unsaved edit (final review #3)",
			w->UserDirty() && w->NameEdit->Text == "bad name" &&
			w->UserEditor->Text.Pos("x1") > 0, w->NameEdit->Text);
		w->RevertUserClick(NULL);
		w->SelectUserMacro("RDMTEST1");
		w->UserEditor->Text = "a\r\nb\r\nc\r\nd";
		w->UserBeforeSwitch();
		MacroCheck("an unsaved edit is saved before a switch", FileLines(dir +
			"RDMTEST1") == 4 && !w->UserDirty(), "");
		// a big list (Review Focus 5)
		TStringList *big = new TStringList;
		for (int i = 0; i < 100000; i++)
			big->Add("line " + IntToStr(i));
		big->SaveToFile(dir + "RDMBIG", TEncoding::Unicode);
		delete big;
		WIN32_FILE_ATTRIBUTE_DATA a1, a2;
		GetFileAttributesExW((dir + "RDMBIG").c_str(), GetFileExInfoStandard, &a1);
		DWORD t0 = GetTickCount();
		w->RefreshUserList();
		DWORD took = GetTickCount() - t0;
		MacroCheck("100 000 lines counted fast", w->UserList->Items->IndexOf(
			"RDMBIG  (100000)") >= 0 && took < 1000, IntToStr((int)took) + " ms");
		w->SelectUserMacro("RDMBIG");
		w->ModeBox->ItemIndex = 2;
		w->ModeBox->OnChange(w->ModeBox);
		w->RepeatEdit->Text = "1";
		Pump(100);
		GetFileAttributesExW((dir + "RDMBIG").c_str(), GetFileExInfoStandard, &a2);
		MacroCheck("samples of mode 2 leave the file as it was",
			w->UserSampleMemo->Lines->Count >= 1 &&
			w->UserSampleMemo->Lines->Strings[0] == "line 0" &&
			a1.nFileSizeLow == a2.nFileSizeLow &&
			CompareFileTime(&a1.ftLastWriteTime, &a2.ftLastWriteTime) == 0, "");
		WriteMacro("my list", "one\r\ntwo");
		w->RefreshUserList();
		w->SelectUserMacro("my list");
		w->ModeBox->ItemIndex = 1;
		w->ModeBox->OnChange(w->ModeBox); // as a click does
		w->RepeatEdit->Text = "1";
		Pump(100);
		MacroCheck("an old name with a space is shown and inserted (Review Focus 3)",
			w->UserCodeEdit->Text == "{%USER_my list(1;1)%}" &&
			w->UserSampleMemo->Lines->Count >= 1, w->UserCodeEdit->Text);
		SelectTemplates();
		w->SetTarget(0);
		Synedit::TSynEdit *body = Form1->SynEdit1;
		CaretToEnd(body);
		w->InsertClick(NULL);
		Pump(200);
		MacroCheck("Insert a user macro", body->Text.Pos("{%USER_my list(1;1)%}") > 0,
			"");
		// running campaign: no changes
		int c = Form1->nowIndexCompany;
		Form1->StatCompany[c].StartCompany = true;
		w->SelectUserMacro("RDMTEST1");
		w->FormActivate(NULL);
		bool blocked = !w->SaveBtn->Enabled && w->RunningLabel->Visible &&
			!w->DeleteBtn->Enabled;
		bool refused = !w->CreateUserMacro("RDMRUN", "x");
		Form1->StatCompany[c].StartCompany = false;
		w->RevertUserClick(NULL);
		MacroCheck("a sending campaign: save and delete blocked (plan review I7)",
			blocked && refused && !FileExists(dir + "RDMRUN"), "");
		// unsaved edit + Test (CheckOrWarn) saves first
		std::vector<String> sendArgs;
		sendArgs.push_back("user@rdm-tls.test:secret");
		sendArgs.push_back("t@rdm-tls.test");
		PrepareSend(sendArgs);
		w->CampaignChanged();
		w->SelectUserMacro("RDMTEST1");
		w->UserEditor->Text = "z1\r\nz2";
		::CheckOrWarn(sendlogic::KindTest);
		MacroCheck("an unsaved macro is saved before Test (Review Focus 4)",
			FileLines(dir + "RDMTEST1") == 2 && !w->UserDirty(), "");
		// copying into campaigns
		w->CreateUserMacro("RDMTEST2", "q");
		String other = "rdm-macrostest2";
		String otherDir = ExtractFileDir(ParamStr(0)) + "\\Categories\\" + other;
		DeleteTree(otherDir);
		ForceDirectories(otherDir + "\\Macros");
		int n = Form1->countCompanies;
		Form1->companies[n] = other;
		Form1->countCompanies = n + 1;
		Form17->AutoConfirm = true;
		Form17->OpenFor(c, "RDMTEST1");
		Pump(300);
		int checkedMacros = 0;
		for (int i = 0; i < Form17->CheckListBox1->Items->Count; i++)
			checkedMacros += Form17->CheckListBox1->Checked[i] ? 1 : 0;
		int target = Form17->CheckListBox2->Items->IndexOf(other);
		if (target >= 0)
			Form17->CheckListBox2->Checked[target] = true;
		int copied = Form17->CopyChecked();
		MacroCheck("copy: only the checked macro into the checked campaign (E3)",
			checkedMacros == 1 && copied == 1 && FileExists(otherDir +
			"\\Macros\\RDMTEST1") && !FileExists(otherDir + "\\Macros\\RDMTEST2"),
			IntToStr(copied));
		copied = Form17->CopyChecked();
		MacroCheck("copy again replaces after the question", copied == 1, "");
		Form17->Close();
		Form1->countCompanies = n;
		Form1->companies[n] = "";
		DeleteTree(otherDir);
		w->SelectUserMacro("RDMTEST2");
		w->DeleteUserClick(NULL);
		MacroCheck("delete removes the file", !FileExists(dir + "RDMTEST2"), "");
		// the dirty question on close
		w->SelectUserMacro("RDMTEST1");
		w->UserEditor->Text = "closed";
		w->Close();
		Pump(200);
		MacroCheck("closing the window saves the edit", FileLines(dir + "RDMTEST1") ==
			1, "");
		const char *names[] = {"RDMTEST1", "RDMBIG", "my list"};
		for (int i = 0; i < 3; i++)
			DeleteFile(dir + names[i]);
		Log("macrostest user: " + IntToStr(macroFails) + " failed so far");
	}

	// 1.0.9: the right-click menu of the editors and the highlight.
	TMenuItem *MenuMacro(TMacroEdit *m, int tag, bool user = false) {
		for (int i = 0; i < m->Menu->Items->Count; i++) {
			TMenuItem *sub = m->Menu->Items->Items[i];
			for (int k = 0; k < sub->Count; k++)
				if (sub->Items[k]->Tag == tag && sub->Items[k]->OnClick &&
					(sub->Items[k]->Caption.Pos("{%USER_") > 0) == user)
					return sub->Items[k];
		}
		return NULL;
	}

	void MacroMenuTest() {
		SelectFirstCampaign();
		Pump(200);
		Form1->ShowView(0);
		Form1->PageControl2->ActivePageIndex = 0;
		Pump(100);
		Synedit::TSynEdit *ed = Form1->SynEdit1;
		TMacroEdit *m = Form1->macroEdit;
		MacroCheck("version 1.0.x from the exe", AppVersion().Pos("1.0.") == 1,
			AppVersion());
		MacroCheck("menu: the letter has a template", Form1->CheckListBox1->ItemIndex >= 0,
			IntToStr(Form1->CheckListBox1->ItemIndex));
		String saved = ed->Text;
		ed->Text = "Hi {%EMAIL%}!\r\n{%OR{a|{%EMAL%}}%} {%USER_NOFILE(1;1)%}\r\nplain";
		MacroCheck("highlight: a whole macro", m->LineMarks(ed, 1) == "M3-12",
			m->LineMarks(ed, 1));
		MacroCheck("highlight: nested, a typo inside, a user macro without a file",
			m->LineMarks(ed, 2) == "M0-18 U19-39 U7-15", m->LineMarks(ed, 2));
		MacroCheck("highlight: no macro, no mark", m->LineMarks(ed, 3) == "",
			m->LineMarks(ed, 3));

		ed->Text = "abc def";
		ed->CaretXY = Synedittypes::BufferCoord(5, 1);
		m->BuildFor(ed);
		int groups = 0;
		for (int i = 0; i < m->Menu->Items->Count; i++)
			groups += m->Menu->Items->Items[i]->Count > 0 ? 1 : 0;
		MacroCheck("menu: 7 groups and my macros", groups == 8, IntToStr(groups));
		TMenuItem *message = MenuMacro(m, macrocat::Find("MESSAGE"));
		MacroCheck("menu: header-only macros are grey in the letter",
			message && !message->Enabled, message ? message->Caption : String());
		TMenuItem *email = MenuMacro(m, macrocat::Find("EMAIL"));
		if (email)
			email->Click();
		MacroCheck("menu: a macro goes in at the caret", ed->Text.Trim() ==
			"abc {%EMAIL%}def", ed->Text);
		ed->BlockBegin = Synedittypes::BufferCoord(1, 1);
		ed->BlockEnd = Synedittypes::BufferCoord(4, 1);
		m->BuildFor(ed);
		TMenuItem *tag = MenuMacro(m, macrocat::Find("TAG"));
		if (tag)
			tag->Click();
		MacroCheck("menu: a pair wraps the selection", ed->Text.Trim() ==
			"{%TAG_OPEN%}abc{%TAG_CLOSE%} {%EMAIL%}def", ed->Text);
		ed->Text = "x {%EMAIL%} y";
		ed->CaretXY = Synedittypes::BufferCoord(6, 1);
		m->BuildFor(ed);
		TMenuItem *first = m->Menu->Items->Count ? m->Menu->Items->Items[0] :
			(TMenuItem*)NULL;
		MacroCheck("menu: the macro under the caret can be edited", first &&
			first->Caption.Pos("{%EMAIL%}") > 0, first ? first->Caption : String());
		if (first)
			first->Click();
		Pump(200);
		MacroCheck("menu: edit opens the window to Replace", Form10 &&
			Form10->Visible && Form10->ReplaceMode() && Form10->Code() == "{%EMAIL%}",
			Form10 ? Form10->Code() : String());
		if (Form10)
			Form10->Hide();
		Form1->PageControl2->ActivePageIndex = 1;
		Pump(100);
		m->BuildFor(Form1->SynEdit2);
		message = MenuMacro(m, macrocat::Find("MESSAGE"));
		MacroCheck("menu: MESSAGE can go into the header", message &&
			message->Enabled == (Form1->CheckListBox2->ItemIndex >= 0), "");
		Form1->PageControl2->ActivePageIndex = 0;
		ed->Text = saved; // OnChange writes the template back
		Pump(100);
		Log("macrostest menu: " + IntToStr(macroFails) + " failed so far");
	}

	// Review #10 and #11: the place of the window when RDM closes with it
	// open, the smallest size.
	void MacrosPlaceTest() {
		TForm10 *w = Form10;
		w->OpenFor(0);
		Pump(200);
		w->SetBounds(40, 50, 900, 610);
		std::unique_ptr<TIniFile>ini(new TIniFile(ExtractFileDir(ParamStr(0)) +
			"\\Options.ini"));
		ini->DeleteKey("View", "MacrosBounds");
		TCloseAction action = caFree;
		Form1->FormClose(Form1, action); // RDM closes, the window is open
		String b = ini->ReadString("View", "MacrosBounds", "");
		MacroCheck("closing RDM with the window open keeps its place",
			action != caNone && b == "40,50,900,610", b);
		w->WindowState = wsMaximized;
		Pump(200);
		w->SavePlace();
		b = ini->ReadString("View", "MacrosBounds", "");
		MacroCheck("a maximized window keeps its normal place", b == "40,50,900,610",
			b);
		w->WindowState = wsNormal;
		Pump(200);
		ini->DeleteKey("View", "MacrosBounds");
		w->SetBounds(40, 50, 100, 100);
		Pump(100);
		MacroCheck("the smallest window keeps 820x560 inside",
			w->ClientWidth >= ::MulDiv(820, Screen->PixelsPerInch, 96) &&
			w->ClientHeight >= ::MulDiv(560, Screen->PixelsPerInch, 96),
			IntToStr(w->ClientWidth) + "x" + IntToStr(w->ClientHeight));
		w->SetBounds(40, 50, 900, 610);
		w->Hide();
	}

	// Review #10: a GET check that ends after the window is gone. Last: the
	// window is destroyed here.
	void MacrosLifetimeTest() {
		TForm10 *w = Form10;
		w->OpenFor(0);
		Pump(200);
		w->SelectMacro("GET");
		w->SetParam("url", "http://127.0.0.1:9/");
		int done = MacrosGetChecksDone();
		w->GetClick(NULL);
		delete w; // the thread hands its result over only when this thread pumps
		MacroCheck("the window is gone: Form10 is cleared", Form10 == NULL, "");
		for (int i = 0; i < 400 && MacrosGetChecksDone() == done; i++)
			Pump(100);
		MacroCheck("a GET result after the window is gone: no crash",
			MacrosGetChecksDone() == done + 1, IntToStr(MacrosGetChecksDone() - done));
	}

	// 1.0.9: /uishots <dir> logtest - the "Log" tab over the structured log:
	// filters, search, new records under a filter, the run file, Form26 with
	// an old ";" file and a .tsv, a picture of the tab.
	int logFails;
	void LogCheck(const String &what, bool ok, const String &got) {
		if (!ok)
			logFails++;
		Log(String("logtest ") + (ok ? "PASS " : "FAIL ") + what + " [" + got + "]");
	}

	void LogTest() {
		logFails = 0;
		SelectFirstCampaign();
		Pump(300);
		int i = Form1->nowIndexCompany;
		TLogPage *lp = Form1->logPage;
		LogCheck("a campaign and the page", i >= 0 && lp, IntToStr(i));
		if (i < 0 || !lp)
			return;
		Form1->ShowView(0);
		for (int p = 0; p < Form1->PageControl2->PageCount; p++)
			if (Form1->PageControl2->Pages[p]->Name == "TabSheet4")
				Form1->PageControl2->ActivePageIndex = p;
		LogCheck("the Log tab is on screen", Form1->PageControl2->ActivePage &&
			Form1->PageControl2->ActivePage->Name == "TabSheet4", "");
		Pump(200);
		CampaignLog(i).Clear();
		lp->SetKind(0);
		lp->SetBucket("");
		lp->SetSearch("");
		LogEvent(i, sendlog::KInfo, 0, "", "", "", "", "", "RDM " + AppVersion() +
			": start");
		LogEvent(i, sendlog::KSent, 1, "news@rdm.test", "a@one.test",
			"mx.one.test:25", "10.0.0.1:1080", "", "250 2.0.0 Ok");
		LogEvent(i, sendlog::KSent, 2, "news@rdm.test", "b@two.test",
			"mx.two.test:25", "10.0.0.2:1080", "", "250 Ok");
		LogEvent(i, sendlog::KError, 1, "news@rdm.test", "c@one.test",
			"mx.one.test:25", "10.0.0.1:1080", "Invalid user",
			"550 5.1.1 User unknown");
		LogEvent(i, sendlog::KError, 2, "news@rdm.test", "d@two.test",
			"mx.two.test:25", "10.0.0.2:1080", "Others", "451 4.7.1 try later");
		LogEvent(i, sendlog::KWarn, 0, "", "", "", "", "", "DKIM: no key");
		lp->Tick();
		LogCheck("all records shown", lp->Shown() == 6 && lp->Kept() == 6,
			IntToStr(lp->Shown()) + "/" + IntToStr(lp->Kept()));
		LogCheck("the list has the rows", lp->List->Items->Count == 6,
			IntToStr(lp->List->Items->Count));
		lp->SetKind(1);
		LogCheck("only sent", lp->Shown() == 2, IntToStr(lp->Shown()));
		lp->SetKind(2);
		LogCheck("only errors", lp->Shown() == 2, IntToStr(lp->Shown()));
		lp->SetKind(3);
		LogCheck("only warnings", lp->Shown() == 1, IntToStr(lp->Shown()));
		lp->SetKind(4);
		LogCheck("only messages", lp->Shown() == 1, IntToStr(lp->Shown()));
		lp->SetKind(0);
		lp->SetSearch("ONE.test");
		LogCheck("search, any case", lp->Shown() == 2, IntToStr(lp->Shown()));
		lp->SetSearch("10.0.0.2");
		LogCheck("search by proxy", lp->Shown() == 2, IntToStr(lp->Shown()));
		lp->SetSearch("");
		lp->SetBucket("Invalid user");
		LogCheck("by error filter", lp->Shown() == 1, IntToStr(lp->Shown()));
		lp->SetBucket("Others");
		LogCheck("by the Others filter", lp->Shown() == 1, IntToStr(lp->Shown()));
		lp->SetBucket("");
		lp->SetKind(2);
		LogEvent(i, sendlog::KSent, 3, "news@rdm.test", "e@one.test", "", "", "",
			"");
		LogEvent(i, sendlog::KError, 3, "news@rdm.test", "f@one.test", "", "",
			"Others", "554 no");
		lp->Tick();
		LogCheck("new records under a filter", lp->Shown() == 3 && lp->Kept() == 8,
			IntToStr(lp->Shown()) + "/" + IntToStr(lp->Kept()));
		lp->SetKind(0);
		Pump(200);
		Capture(Form1, "logtab");

		// the run file
		String keep = GeneratedNameLogs[i];
		GeneratedNameLogs[i] = "rdm-logtest";
		String path = RunLogPath(i);
		DeleteFile(path);
		LogEvent(i, sendlog::KError, 4, "news@rdm.test", "g@x.test", "", "", "",
			"550 a\ttab and ; semicolon");
		lp->WriteFiles();
		std::unique_ptr<TStringList> lines(new TStringList);
		if (FileExists(path))
			lines->LoadFromFile(path, TEncoding::UTF8);
		LogCheck("the run file: header and the record", lines->Count == 2 &&
			lines->Strings[0].Pos("#RDM-LOG") == 1, IntToStr(lines->Count));
		Form26->nameCompany = Form1->companies[i];
		String old = ExtractFileDir(path) + "\\rdm-logtest-old";
		std::unique_ptr<TStringList> o(new TStringList);
		o->Add("1/2;10:00:00;news@rdm.test;h@x.test;1.2.3.4:1080;550 no; really");
		o->Add("1/2;10:00:01;news@rdm.test;k@x.test;1.2.3.4:1080;sent successfully");
		o->SaveToFile(old);
		Form26->Show();
		Pump(200);
		int tsv = Form26->ListBox1->Items->IndexOf(ExtractFileName(path));
		int oldIx = Form26->ListBox1->Items->IndexOf(ExtractFileName(old));
		Form26->ListBox1->ItemIndex = tsv;
		Form26->ListBox1Click(NULL);
		LogCheck("Form26 reads the .tsv", tsv >= 0 &&
			Form26->StringGrid1->Cells[4][1] == "g@x.test" &&
			Form26->StringGrid1->Cells[6][1].Pos("semicolon") > 0,
			Form26->StringGrid1->Cells[6][1]);
		Form26->ListBox1->ItemIndex = oldIx;
		Form26->ListBox1Click(NULL);
		LogCheck("Form26 reads an old file with ';' in the reply", oldIx >= 0 &&
			Form26->StringGrid1->RowCount == 3 &&
			Form26->StringGrid1->Cells[6][1].Pos("no; really") > 0 &&
			Form26->StringGrid1->Cells[4][2] == "k@x.test",
			Form26->StringGrid1->Cells[6][1] + " | " + Form26->StringGrid1->Cells[6][2]);
		Capture(Form26, "logtest_form26");
		Form26->Close();
		DeleteFile(path);
		DeleteFile(old);
		GeneratedNameLogs[i] = keep;

		lp->ClearCampaign();
		LogCheck("Clear empties the list", lp->Shown() == 0 && lp->Kept() == 0,
			IntToStr(lp->Shown()));
		Log("logtest done: " + IntToStr(logFails) + " failed");
	}

	// 1.0.10: /uishots <dir> presettest - header presets: the settings tab
	// (built-ins, clone, rename, names, edit and save, the question on
	// switching, new, boundary, delete, restore) and the "Preset" button of
	// the Headers tab (fill, question, boundary format, the letter it makes).
	int presetFails;
	void PresetCheck(const String &what, bool ok, const String &got) {
		if (!ok)
			presetFails++;
		Log(String("presettest ") + (ok ? "PASS " : "FAIL ") + what + " [" + got + "]");
	}

	void PresetTest() {
		presetFails = 0;
		SelectFirstCampaign();
		Pump(300);
		int i = Form1->nowIndexCompany;
		const String html = "The Bat! - HTML", alt = "The Bat! - HTML + text";
		const std::vector<headerpresets::Builtin> &b = headerpresets::Builtins();
		String altText = b.size() > 1 ? String(b[1].text.c_str()) : String();
		Form1->ShowView(3);
		SettingsForm->ShowPresets("");
		Pump(300);
		THeaderPresetPage *pg = SettingsForm->PresetPage();
		pg->AutoConfirm = true;
		PresetCheck("the built-ins are there", pg->List->Items->IndexOf(html) >= 0 &&
			pg->List->Items->IndexOf(alt) >= 0, IntToStr(pg->List->Items->Count));
		PresetCheck("built-ins give the The Bat! boundary",
			presetstore::Boundary(html) == "thebat" && presetstore::Boundary(alt) == "thebat",
			presetstore::Boundary(html));
		pg->Select(alt);
		Pump(100);
		Capture(Form1, "presets_settings");
		PresetCheck("the editor shows the preset", pg->Editor->Text.Trim() ==
			altText.Trim(), IntToStr(pg->Editor->Text.Length()));
		PresetCheck("clone", pg->ClonePreset("rdm-test-clone") &&
			presetstore::Exists("rdm-test-clone") &&
			presetstore::Boundary("rdm-test-clone") == "thebat" &&
			pg->Editor->Text.Trim() == altText.Trim(), pg->Current());
		PresetCheck("rename", pg->RenamePreset("rdm-test-renamed") &&
			presetstore::Exists("rdm-test-renamed") &&
			!presetstore::Exists("rdm-test-clone") &&
			presetstore::Boundary("rdm-test-renamed") == "thebat", pg->Current());
		PresetCheck("a name with / is refused", !pg->NewPreset("a/b") &&
			!pg->LastMessage.IsEmpty(), pg->LastMessage);
		PresetCheck("a taken name is refused", !pg->NewPreset("RDM-TEST-RENAMED"),
			pg->LastMessage);
		pg->Editor->Text = "Subject: test\r\n\r\n{%MESSAGE%}\r\n";
		bool dirty = pg->Dirty();
		String saved;
		PresetCheck("edit and save", dirty && pg->SaveCurrent() &&
			presetstore::Load("rdm-test-renamed", saved) &&
			saved.Pos("Subject: test") == 1 && !pg->Dirty(), saved);
		pg->Editor->Text = "X-Test: 1\r\n";
		pg->Select(html); // unsaved: the question, "yes" saves
		presetstore::Load("rdm-test-renamed", saved);
		PresetCheck("switching with an unsaved edit saves it (yes)",
			saved.Pos("X-Test: 1") == 1 && pg->Current() == html, saved);
		// final review 1.0.10 #3: "no" drops the edit, the question does not come back
		pg->Editor->Text = "X-Dropped: 1\r\n";
		pg->ConfirmAnswer = false;
		pg->BeforeSwitch();
		pg->ConfirmAnswer = true;
		String kept;
		presetstore::Load(pg->Current(), kept);
		PresetCheck("\"no\" drops the unsaved edit", !pg->Dirty() &&
			pg->Editor->Text.Pos("X-Dropped") == 0 && kept.Pos("X-Dropped") == 0,
			pg->Editor->Text.SubString(1, 40));
		PresetCheck("new empty preset", pg->NewPreset("rdm-test-new") &&
			presetstore::Exists("rdm-test-new") && pg->Editor->Text.Trim().IsEmpty() &&
			presetstore::Boundary("rdm-test-new").IsEmpty(), pg->Current());
		pg->BoundaryBox->ItemIndex = 2; // outlook
		pg->BoundaryBox->OnChange(pg->BoundaryBox);
		PresetCheck("the boundary format is kept", presetstore::Boundary("rdm-test-new") ==
			"outlook", presetstore::Boundary("rdm-test-new"));
		PresetCheck("delete", pg->DeletePreset() && !presetstore::Exists("rdm-test-new"),
			pg->Current());
		presetstore::Save(html, "changed");
		pg->RestoreBuiltins();
		String back;
		presetstore::Load(html, back);
		PresetCheck("restore the built-ins", b.size() > 0 &&
			back == String(b[0].text.c_str()), IntToStr(back.Length()));
		presetstore::Remove("rdm-test-renamed");

		// the "Preset" button of the Headers tab
		Form1->ShowView(0);
		Form1->PageControl2->ActivePageIndex = 1;
		Pump(200);
		THeaderPresetButton *btn = Form1->presetButton;
		btn->AutoConfirm = true;
		PresetCheck("the button sits between Macros and Preview",
			btn->Button->Left > Form1->SpeedButton15->Left + Form1->SpeedButton15->Width &&
			Form1->SpeedButton16->Left > btn->Button->Left + btn->Button->Width,
			IntToStr(btn->Button->Left) + "/" + IntToStr(Form1->SpeedButton16->Left));
		btn->BuildMenu();
		PresetCheck("the menu lists the presets and the setup item",
			btn->Menu->Items->Count == (int)presetstore::Names().size() + 2,
			IntToStr(btn->Menu->Items->Count));
		Capture(Form1, "presets_headers");
		String keepHeader = Form1->SynEdit2->Text, keepBoundary = Form1->Edit11->Text;
		PresetCheck("a header template is selected", Form1->CheckListBox2->ItemIndex >= 0,
			IntToStr(Form1->CheckListBox2->ItemIndex));
		bool applied = btn->Apply(alt);
		PresetCheck("fill: asks before replacing, puts the preset, sets the boundary",
			applied && btn->LastMessage.Pos(alt) > 0 &&
			Form1->SynEdit2->Text.Trim() == altText.Trim() &&
			Form1->Edit11->Text == "{%RND_BOUNDARY(thebat)%}",
			Form1->Edit11->Text + " | " + btn->LastMessage);
		Pump(100);
		Capture(Form1, "presets_filled");
		String letter = ExpandMacroSample(Form1->SynEdit2->Text, i, SamplePreview);
		String bnd;
		int at = letter.Pos("boundary=\"");
		if (at > 0) {
			bnd = letter.SubString(at + 10, letter.Length());
			bnd = bnd.SubString(1, bnd.Pos("\"") - 1);
		}
		int count = 0;
		for (int p = letter.Pos(bnd); bnd.Length() > 0 && p > 0;) {
			count++;
			String rest = letter.SubString(p + bnd.Length(), letter.Length());
			int q = rest.Pos(bnd);
			p = q > 0 ? p + bnd.Length() + q - 1 : 0;
		}
		bool bndOk = bnd.Length() == 24 && bnd.SubString(1, 10) == "----------";
		for (int k = 11; bndOk && k <= bnd.Length(); k++)
			bndOk = (bnd[k] >= '0' && bnd[k] <= '9') || (bnd[k] >= 'A' && bnd[k] <= 'F');
		PresetCheck("the letter: The Bat! boundary 4 times, no macro left",
			bndOk && count == 4 && letter.Pos("{%") == 0, bnd + " x" + IntToStr(count));
		PresetCheck("the letter: X-Mailer, Message-ID, zone, quoted-printable",
			letter.Pos("X-Mailer: The Bat! (v") > 0 && letter.Pos("Message-ID: <") > 0 &&
			letter.Pos("Content-Transfer-Encoding: quoted-printable") > 0 &&
			(letter.Pos(" +") > 0 || letter.Pos(" -") > 0) &&
			letter.Pos("Content-Type: text/plain; charset=") > 0, letter.SubString(1, 200));
		Log("presettest letter begin");
		std::unique_ptr<TStringList> lines(new TStringList);
		lines->Text = letter;
		for (int k = 0; k < lines->Count && k < 40; k++)
			Log("presettest letter: " + lines->Strings[k]);
		// final review 1.0.10 #4: a character the charset has no byte for
		std::unique_ptr<TStringList> subj(new TStringList), enc(new TStringList);
		subj->Assign(Form1->ComboBox3->Items);
		enc->Assign(Form1->ComboBox7->Items);
		int subjAt = Form1->ComboBox3->ItemIndex, encAt = Form1->ComboBox7->ItemIndex;
		Form1->ComboBox3->Items->Text = String(L"Sale \x2605 \x0441\x043a\x0438\x0434\x043a\x0430");
		Form1->ComboBox3->ItemIndex = 0;
		Form1->ComboBox7->Items->Text = "windows-1251";
		Form1->ComboBox7->ItemIndex = 0;
		unsigned long long logFrom = CampaignLog(i).Next();
		String word = ExpandMacroSample("Subject: {%MIMEWORD_OPEN%}{%SUBJECT%}{%MIMEWORD_CLOSE%}",
			i, SamplePreview);
		PresetCheck("MIMEWORD: a star not in windows-1251 -> the word goes in utf-8",
			word.Pos("=?utf-8?B?") > 0, word);
		String part = ExpandMacroSample("Content-Type: text/plain; charset=windows-1251\r\n\r\n"
			"{%QP_OPEN%}{%SUBJECT%}{%QP_CLOSE%}", i, SamplePreview);
		bool warned = false;
		sendlog::Record rec;
		for (unsigned long long q = logFrom; q < CampaignLog(i).Next(); q++)
			if (CampaignLog(i).Get(q, rec) && rec.kind == sendlog::KWarn &&
				rec.text.find(L"windows-1251") != std::wstring::npos)
				warned = true;
		PresetCheck("QP: a lost character is said in the log", warned &&
			part.Pos("=3F") == 0 && part.Pos("?") > 0, part);
		// 1.0.11: an encoding is needed only when a checked template uses it
		Form1->ComboBox7->Items->Clear();
		Form1->ComboBox7->ItemIndex = -1;
		int hi = Form1->CheckListBox2->ItemIndex;
		String hname = hi >= 0 ? Form1->CheckListBox2->Items->Strings[hi] : String();
		bool hchecked = hi >= 0 && Form1->CheckListBox2->Checked[hi];
		Form1->SynEdit2->Text = "Content-Type: text/html; charset=utf-8\r\n\r\n{%MESSAGE%}\r\n";
		Pump(50);
		String place = EncodingMacroPlace(), err = ::Check(sendlogic::KindPreview);
		PresetCheck("no {%ENCODING%} in the header: it needs no encoding", hchecked &&
			!hname.IsEmpty() && place.Pos(hname) == 0, hname + " | " + place);
		PresetCheck("... and Preview asks for one only if another template uses it",
			place.IsEmpty() == (err.Pos("ENCODING") == 0), place + " | " + err);
		Form1->SynEdit2->Text = "Content-Type: text/html; charset={%ENCODING%}\r\n\r\n{%MESSAGE%}\r\n";
		Pump(50);
		place = EncodingMacroPlace();
		err = ::Check(sendlogic::KindPreview);
		PresetCheck("{%ENCODING%} in the header, none chosen: the message names the header",
			place.Pos(hname) > 0 && err.Pos(hname) > 0, err);
		Form1->ComboBox3->Items->Assign(subj.get());
		Form1->ComboBox3->ItemIndex = subjAt;
		Form1->ComboBox7->Items->Assign(enc.get());
		Form1->ComboBox7->ItemIndex = encAt;
		Form1->SynEdit2->Text = keepHeader; // OnChange writes the template back
		Form1->Edit11->Text = keepBoundary;
		Pump(100);
		Log("presettest done: " + IntToStr(presetFails) + " failed");
	}

	void MacrosTest() {
		SelectFirstCampaign();
		Pump(300);
		macroFails = 0;
		MacrosEngineTest();
		SelectFirstCampaign();
		MacrosWindowTest();
		MacrosSettingsTest();
		MacrosUserTest();
		MacroMenuTest();
		MacrosPlaceTest();
		MacrosLifetimeTest();
		Log("macrostest done: " + IntToStr(macroFails) + " failed");
	}

	void Run() {
		std::vector<String>styles;
		std::vector<String>langs;
		for (int i = 3; i <= ParamCount(); i++) {
			String arg = ParamStr(i);
			if (SameText(arg, "tgtest")) {
				TelegramTest();
				return;
			}
			if (SameText(arg, "sslspike")) {
				SslSpike();
				return;
			}
			if (SameText(arg, "sendstart")) {
				std::vector<String> rest;
				for (int k = i + 1; k <= ParamCount(); k++)
					rest.push_back(ParamStr(k));
				SendStart(rest);
				return;
			}
			if (SameText(arg, "sendtest")) {
				std::vector<String> rest;
				for (int k = i + 1; k <= ParamCount(); k++)
					rest.push_back(ParamStr(k));
				SendTest(rest);
				return;
			}
			if (SameText(arg, "tlstest")) {
				std::vector<String> rest;
				for (int k = i + 1; k <= ParamCount(); k++)
					rest.push_back(ParamStr(k));
				TlsTest(rest);
				return;
			}
			if (SameText(arg, "conntest")) {
				std::vector<String> rest;
				for (int k = i + 1; k <= ParamCount(); k++)
					rest.push_back(ParamStr(k));
				ConnTest(rest);
				return;
			}
			if (SameText(arg, "tlsdelete")) {
				TlsDeleteTest();
				return;
			}
			if (SameText(arg, "tlsdetach")) {
				std::vector<String> rest;
				for (int k = i + 1; k <= ParamCount(); k++)
					rest.push_back(ParamStr(k));
				TlsDetachTest(rest);
				return;
			}
			if (SameText(arg, "httpstest")) {
				std::vector<String> rest;
				for (int k = i + 1; k <= ParamCount(); k++)
					rest.push_back(ParamStr(k));
				HttpsTest(rest);
				return;
			}
			if (SameText(arg, "checktest")) {
				CheckTest();
				return;
			}
			if (SameText(arg, "dialogtest")) {
				DialogTest();
				return;
			}
			if (SameText(arg, "macrostest")) {
				MacrosTest();
				return;
			}
			if (SameText(arg, "logtest")) {
				LogTest();
				return;
			}
			if (SameText(arg, "presettest")) {
				PresetTest();
				return;
			}
			if (SameText(arg, "tlsstore")) {
				TlsStoreTest();
				return;
			}
			if (arg.Pos("lang=") == 1) {
				TStringList *parts = new TStringList;
				parts->CommaText = arg.SubString(6, arg.Length());
				for (int k = 0; k < parts->Count; k++)
					langs.push_back(parts->Strings[k].LowerCase());
				delete parts;
			}
			else
				styles.push_back(arg);
		}
		if (langs.empty()) {
			langs.push_back("en");
			langs.push_back("ru");
		}
		i18n::Lang startLang = i18n::Current();
		if (styles.empty()) {
			styles.push_back(theme::StyleName(theme::Dark));
			styles.push_back(theme::StyleName(theme::Light));
		}
		String names;
		DynamicArray<String>all = TStyleManager::StyleNames;
		for (int i = 0; i < all.Length; i++) {
			if (i)
				names += ", ";
			names += all[i];
		}
		Log("styles linked: " + names);
		Log("fonts: mono=" + theme::MonoFont() + " icons=" + theme::IconFont());

		Form1->WindowState = wsNormal;
		Form1->SetBounds(16, 16, 1024, 700);
		Pump(300);
		SelectFirstCampaign();
		LogGutter("SynEdit1", Form1->SynEdit1);
		LogGutter("SynEdit2", Form1->SynEdit2);

		String before = ContentState();
		Log("content " + before);
		LogPoints();
		for (size_t l = 0; l < langs.size(); l++)
		for (size_t s = 0; s < styles.size(); s++) {
			if (!theme::ApplyStyle(styles[s])) {
				Log("style not found: " + styles[s]);
				continue;
			}
			i18n::Set(langs[l] == "ru" ? i18n::Ru : i18n::En);
			Form1->ApplyLanguage();
			Form1->ApplyTheme();
			Pump(600);
			String prefix = langs[l] + "_" + Slug(styles[s]) + "_";
			Form1->SetBounds(16, 16, 1024, 700);
			Pump(200);
			ShotMainTabs(prefix);

			// the smallest useful size
			Form1->SetBounds(16, 16, 961, 606);
			for (int i = 0; i < Form1->PageControl2->PageCount; i++) {
				if (Form1->PageControl2->Pages[i] == Form1->TabSheet1 ||
					Form1->PageControl2->Pages[i] == Form1->TabSheet5) {
					Form1->PageControl2->ActivePageIndex = i;
					Pump(250);
					Capture(Form1, prefix + "small" + IntToStr(i));
				}
			}
			Form1->SetBounds(16, 16, 1024, 700);

			LogStatsGrid();
			Form1->SpeedButton1Click(Form1->SpeedButton1);
			Pump(300);
			Capture(Form1, prefix + "allstats");
			Form1->SpeedButton60Click(Form1->SpeedButton60);
			Form1->SpeedButton46Click(Form1->SpeedButton46);
			Pump(300);
			Capture(Form1, prefix + "whatsnew");
			Form1->SpeedButton60Click(Form1->SpeedButton60);
			Form1->PageControl2->ActivePageIndex = 0;
			Pump(200);

			ShotDialogs(prefix);
			String after = ContentState();
			Log(String("content kept after ") + langs[l] + " " + styles[s] + ": " +
				(after == before ? String("yes") : String("NO ") + after));
		}
		i18n::Set(startLang);
	}
};

} // namespace

bool UiShotsRequested() {
	return ParamCount() >= 2 && SameText(ParamStr(1), "/uishots");
}

void StartUiShots() {
	g_noExitQuestion = true; // 1.0.9
	g_quietMessages = true;
	g_dir = ExcludeTrailingPathDelimiter(ParamStr(2));
	ForceDirectories(g_dir);
	g_log.reset(new TStringList());
	new TShooter(Application);
}
