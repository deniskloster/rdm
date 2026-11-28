//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop
#include "Unit1.h"
#include "Unit17.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm17 *Form17;
//---------------------------------------------------------------------------
__fastcall TForm17::TForm17(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TForm17::FormShow(TObject *Sender)
{
	CheckListBox2->Clear();
	ComboBox1->Clear();
	for (int i = 0; i < Form1->countCompanies; i++) {
		CheckListBox2->Items->Append(Form1->companies[i]);
		ComboBox1->Items->Append(Form1->companies[i]);
	};
	ComboBox1->ItemIndex = indexCompany;
	CheckListBox1->Clear();
	TSearchRec Search;
	AnsiString Path = ExtractFileDir(ParamStr(0))
	+ "\\Categories\\" + Form1->companies[ComboBox1->ItemIndex] + "\\Macros";
	if (FindFirst(Path + "\\*", faDirectory, Search) == 0) {
		do {
			if (Search.Name == "." || Search.Name == ".." || Search.Name ==
				"TempBase.txt")
				continue;
			if (Search.FindData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
				// Если это папка
			}
			else {
				CheckListBox1->Items->Append(Search.Name);
			};
		}
		while (FindNext(Search) == 0);
		FindClose(Search);
	};
}
//---------------------------------------------------------------------------

void __fastcall TForm17::ComboBox1Change(TObject *Sender)
{
	CheckListBox1->Clear();
	TSearchRec Search;
	AnsiString Path = ExtractFileDir(ParamStr(0))
	+ "\\Categories\\" + Form1->companies[ComboBox1->ItemIndex] + "\\Macros";
	if (FindFirst(Path + "\\*", faDirectory, Search) == 0) {
		do {
			if (Search.Name == "." || Search.Name == ".." || Search.Name ==
				"TempBase.txt")
				continue;
			if (Search.FindData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
				// Если это папка
			}
			else {
				CheckListBox1->Items->Append(Search.Name);
			};
		}
		while (FindNext(Search) == 0);
		FindClose(Search);
	};
}
//---------------------------------------------------------------------------

void __fastcall TForm17::SpeedButton1Click(TObject *Sender)
{
	AnsiString o,n;
	for(int i=0;i<CheckListBox2->Items->Count;i++) {
		if(CheckListBox2->Items->operator [](i).Compare(ComboBox1->Items->operator [](ComboBox1->ItemIndex))!=0) {
			for(int b=0;b<CheckListBox1->Items->Count;b++) {
				o = ExtractFileDir(ParamStr(0))+"\\Categories\\" + ComboBox1->Items->operator [](ComboBox1->ItemIndex) + "\\Macros\\" + CheckListBox1->Items->operator [](CheckListBox1->ItemIndex);
				n = ExtractFileDir(ParamStr(0))+"\\Categories\\" + CheckListBox2->Items->operator [](i) + "\\Macros\\" + CheckListBox1->Items->operator [](CheckListBox1->ItemIndex);
				CopyFile (o.c_str(),n.c_str(),false);
            }
        }
	}
}
//---------------------------------------------------------------------------

