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
#include "SmtpDialog.h"
#include "SendLogic.h"
#include "Unit6.h"

String Check(sendlogic::CheckKind kind);
bool CheckOrWarn(sendlogic::CheckKind kind);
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

	void SendTest(const std::vector<String> &args) {
		if (args.size() < 2) {
			Log("sendtest needs <account> <recipient>");
			return;
		}
		PrepareSend(args);
		int i = Form1->nowIndexCompany;
		int before = Form1->Logs[i]->Count;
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
			int n = Form1->Logs[i]->Count;
			if (n != last) {
				last = n;
				quiet = GetTickCount();
			}
			else if (n != before && GetTickCount() - quiet > 6000)
				break;
		}
		Log("sendtest test flag " + IntToStr((int)Form1->Test) + ", log lines " +
			IntToStr(Form1->Logs[i]->Count));
		for (int k = 0; k < Form1->Logs[i]->Count; k++)
			Log("sendtest log: " + Form1->Logs[i]->Strings[k]);
		for (int k = 0; k < Form1->Memo1->Lines->Count; k++)
			Log("sendtest memo: " + Form1->Memo1->Lines->Strings[k]);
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
		for (int k = 0; k < Form1->Logs[i]->Count; k++)
			Log("sendstart log: " + Form1->Logs[i]->Strings[k]);
		for (int k = 0; k < Form1->Memo1->Lines->Count; k++)
			Log("sendstart memo: " + Form1->Memo1->Lines->Strings[k]);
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
	g_dir = ExcludeTrailingPathDelimiter(ParamStr(2));
	ForceDirectories(g_dir);
	g_log.reset(new TStringList());
	new TShooter(Application);
}
