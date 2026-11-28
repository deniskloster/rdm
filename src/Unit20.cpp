//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Unit1.h"
#include "Unit20.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm20 *Form20;
TStringList *fonts;
//---------------------------------------------------------------------------
__fastcall TForm20::TForm20(TComponent* Owner)
	: TForm(Owner)
{
	fonts = new TStringList;
}
//---------------------------------------------------------------------------
void __fastcall TForm20::FormShow(TObject *Sender)
{
	fonts->Clear();
	//Грузим системные шрифты
	CheckListBox1->Items->Assign(Screen->Fonts);
	for(int i=0;i<CheckListBox1->Items->Count;i++) {
		CheckListBox1->Checked[i]=false;
	};
	String pathFonts=ExtractFileDir(ParamStr(0))+"\\Categories\\"+Form1->companies[indexCompany]+"\\Options\\UsedFonts.txt";
	if(FileExists(pathFonts)==false) fonts->SaveToFile(pathFonts,TEncoding::Unicode);
	fonts->LoadFromFile(pathFonts);
	for(int i=0;i<fonts->Count;i++) {
		CheckListBox1->Checked[CheckListBox1->Items->IndexOf(fonts->operator [](i))]=true;
	};
	//грузим пользвательские шрифты
	//доделать
}
//---------------------------------------------------------------------------

void __fastcall TForm20::SpeedButton3Click(TObject *Sender)
{
	for(int i=0;i<CheckListBox1->Items->Count;i++) {
		CheckListBox1->Checked[i]=true;
	};
}
//---------------------------------------------------------------------------

void __fastcall TForm20::SpeedButton4Click(TObject *Sender)
{
	for(int i=0;i<CheckListBox1->Items->Count;i++) {
		CheckListBox1->Checked[i]=false;
	};
}
//---------------------------------------------------------------------------

void __fastcall TForm20::SpeedButton7Click(TObject *Sender)
{
	String pathFonts=ExtractFileDir(ParamStr(0))+"\\Categories\\"+Form1->companies[indexCompany]+"\\Options\\UsedFonts.txt";
	fonts->Clear();
	for(int i=0;i<CheckListBox1->Items->Count;i++) {
		if(CheckListBox1->Checked[i]==true) fonts->Append(CheckListBox1->Items->operator [](i));
	}
	fonts->SaveToFile(pathFonts,TEncoding::Unicode);
	Form20->Close();
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------

