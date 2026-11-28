//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop
#include "Unit1.h"
#include "Unit16.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm16 *Form16;
//---------------------------------------------------------------------------
__fastcall TForm16::TForm16(TComponent* Owner)
	: TForm(Owner)
{
	filtersList = new TStringList;
}
//---------------------------------------------------------------------------
void __fastcall TForm16::FormShow(TObject *Sender)
{
	TStringList *FilterOptions = new TStringList;
	try{
		FilterOptions->LoadFromFile(ExtractFileDir(ParamStr(0))
				+ "\\Categories\\" + Form1->companies[indexCompany] + "\\Options\\FilterOptions.txt");
	} catch(...) {
		FilterOptions->SaveToFile(ExtractFileDir(ParamStr(0))
				+ "\\Categories\\" + Form1->companies[indexCompany] + "\\Options\\FilterOptions.txt",TEncoding::Unicode);
	}
	int max;
	if( FilterOptions->Count<1) {
		max=50;
		FilterOptions->Append("50");
	} else {
		try{
			max=StrToInt(FilterOptions->operator [](0));
		} catch (...) {
			max=50;
			FilterOptions->operator [](0)=50;
		};
	};
	Edit1->Text=IntToStr(max);

	CheckListBox1->Clear();
	CheckListBox1->Items=Form16->filtersList;
	for(int i=1;i<FilterOptions->Count;i++) {
		for(int a=0;a<CheckListBox1->Count;a++) {
			if(FilterOptions->operator [](i).Compare(CheckListBox1->Items->operator [](a))==0) {
				CheckListBox1->Checked[a]=true;
				break;
			}
		};
	};
	FilterOptions->SaveToFile(ExtractFileDir(ParamStr(0))
				+ "\\Categories\\" + Form1->companies[indexCompany] + "\\Options\\FilterOptions.txt",TEncoding::Unicode);
	Form1->FilterOptions[indexCompany]->Text=FilterOptions->Text;
	delete FilterOptions;
}
//---------------------------------------------------------------------------

void __fastcall TForm16::SpeedButton2Click(TObject *Sender)
{
	for(int i=0;i<CheckListBox1->Count;i++) {
		CheckListBox1->Checked[i]=true;
	};
}
//---------------------------------------------------------------------------

void __fastcall TForm16::SpeedButton3Click(TObject *Sender)
{
	for(int i=0;i<CheckListBox1->Count;i++) {
		CheckListBox1->Checked[i]=false;
	};
}
//---------------------------------------------------------------------------

void __fastcall TForm16::SpeedButton1Click(TObject *Sender)
{
	TStringList *FilterOptions = new TStringList;
	FilterOptions->Append(Edit1->Text);
	for(int i=0;i<CheckListBox1->Count;i++) {
		if(CheckListBox1->Checked[i]==true) {
			FilterOptions->Append(CheckListBox1->Items->operator [](i));
		};
	};
	FilterOptions->SaveToFile(ExtractFileDir(ParamStr(0))
				+ "\\Categories\\" + Form1->companies[indexCompany] + "\\Options\\FilterOptions.txt",TEncoding::Unicode);
	Form1->FilterOptions[indexCompany]->Text=FilterOptions->Text;
	try{
		Form1->MaxCountFilters[indexCompany]=StrToInt(Edit1->Text);
	} catch(...) {
        Form1->MaxCountFilters[indexCompany]=50;
    }
	delete FilterOptions;
	Form16->Close();
}
//---------------------------------------------------------------------------

