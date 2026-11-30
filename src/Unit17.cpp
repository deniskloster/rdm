//---------------------------------------------------------------------------
// Copying user macros into other campaigns (3.8: only the checked macros
// into the checked campaigns; same names are replaced only after a question).
//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop
#include "Unit1.h"
#include "Unit17.h"
#include "Lang.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm17 *Form17;
//---------------------------------------------------------------------------
__fastcall TForm17::TForm17(TComponent* Owner)
	: TForm(Owner), indexCompany(-1), AutoConfirm(false)
{
}
//---------------------------------------------------------------------------
static String MacrosOf(const String &campaign) {
	return ExtractFileDir(ParamStr(0)) + "\\Categories\\" + campaign + "\\Macros";
}

// The user macros of the campaign chosen at the bottom left.
void TForm17::FillMacros() {
	CheckListBox1->Clear();
	if (ComboBox1->ItemIndex < 0)
		return;
	TSearchRec Search;
	String Path = MacrosOf(ComboBox1->Items->Strings[ComboBox1->ItemIndex]);
	TStringList *names = new TStringList;
	names->Sorted = true;
	if (FindFirst(Path + "\\*", faAnyFile, Search) == 0) {
		do {
			if ((Search.Attr & faDirectory) || Search.Name == "TempBase.txt" ||
				ExtractFileExt(Search.Name).LowerCase() == ".rdmtmp")
				continue;
			names->Add(Search.Name);
		}
		while (FindNext(Search) == 0);
		FindClose(Search);
	}
	for (int i = 0; i < names->Count; i++) {
		CheckListBox1->Items->Append(names->Strings[i]);
		CheckListBox1->Checked[i] = names->Strings[i] == checked_;
	}
	delete names;
}

void __fastcall TForm17::FormShow(TObject *Sender)
{
	CheckListBox2->Clear();
	ComboBox1->Clear();
	for (int i = 0; i < Form1->countCompanies; i++) {
		CheckListBox2->Items->Append(Form1->companies[i]);
		ComboBox1->Items->Append(Form1->companies[i]);
	};
	ComboBox1->ItemIndex = indexCompany;
	FillMacros();
}

void TForm17::OpenFor(int company, const String &checkedMacro) {
	indexCompany = company;
	checked_ = checkedMacro;
	if (Visible)
		FormShow(this);
	else
		Show();
}
//---------------------------------------------------------------------------
void __fastcall TForm17::ComboBox1Change(TObject *Sender)
{
	checked_ = "";
	FillMacros();
}
//---------------------------------------------------------------------------
int TForm17::CopyChecked() {
	if (ComboBox1->ItemIndex < 0)
		return 0;
	String source = ComboBox1->Items->Strings[ComboBox1->ItemIndex];
	TStringList *macros = new TStringList, *targets = new TStringList;
	for (int i = 0; i < CheckListBox1->Items->Count; i++)
		if (CheckListBox1->Checked[i])
			macros->Add(CheckListBox1->Items->Strings[i]);
	int running = 0;
	for (int i = 0; i < CheckListBox2->Items->Count; i++) {
		if (!CheckListBox2->Checked[i] || CheckListBox2->Items->Strings[i] == source)
			continue;
		// a campaign that is sending reads its macro files: not touched
		bool busy = false;
		for (int c = 0; c < Form1->countCompanies && c < 200; c++)
			if (Form1->companies[c] == CheckListBox2->Items->Strings[i])
				busy = Form1->StatCompany[c].StartCompany;
		if (busy)
			running++;
		else
			targets->Add(CheckListBox2->Items->Strings[i]);
	}
	int copied = 0;
	if (macros->Count == 0 || targets->Count == 0) {
		if (!AutoConfirm)
			MessageDlg(tr("Отметьте макросы слева и кампании справа."),
				mtInformation, TMsgDlgButtons() << mbOK, 0);
	}
	else {
		int existing = 0;
		for (int t = 0; t < targets->Count; t++)
			for (int m = 0; m < macros->Count; m++)
				if (FileExists(MacrosOf(targets->Strings[t]) + "\\" +
					macros->Strings[m]))
					existing++;
		bool replace = true;
		if (existing > 0 && !AutoConfirm)
			replace = MessageDlg(Format(tr("В отмеченных кампаниях уже есть макросы с такими именами: %d. Заменить их?"),
				ARRAYOFCONST((existing))), mtConfirmation, TMsgDlgButtons() <<
				mbYes << mbNo, 0) == mrYes;
		for (int t = 0; t < targets->Count; t++) {
			String dir = MacrosOf(targets->Strings[t]);
			ForceDirectories(dir);
			for (int m = 0; m < macros->Count; m++) {
				String from = MacrosOf(source) + "\\" + macros->Strings[m];
				String to = dir + "\\" + macros->Strings[m];
				if (FileExists(to) && !replace)
					continue;
				if (CopyFileW(from.c_str(), to.c_str(), false))
					copied++;
			}
		}
		if (!AutoConfirm) {
			String text = tr("Скопировано файлов: ") + IntToStr(copied);
			if (running > 0)
				text += "\n" + tr("Пропущены кампании, которые сейчас рассылают: ") +
					IntToStr(running);
			MessageDlg(text, mtInformation, TMsgDlgButtons() << mbOK, 0);
		}
	}
	delete macros;
	delete targets;
	return copied;
}

void __fastcall TForm17::SpeedButton1Click(TObject *Sender)
{
	CopyChecked();
}
//---------------------------------------------------------------------------
