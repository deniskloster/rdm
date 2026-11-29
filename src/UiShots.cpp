// ---------------------------------------------------------------------------
// UiShots - developer screenshot tool. See UiShots.h.
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "UiShots.h"
#include "Theme.h"
#include "Lang.h"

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
		Sleep(15);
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

	void Run() {
		std::vector<String>styles;
		std::vector<String>langs;
		for (int i = 3; i <= ParamCount(); i++) {
			String arg = ParamStr(i);
			if (SameText(arg, "tgtest")) {
				TelegramTest();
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
