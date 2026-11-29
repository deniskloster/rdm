//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Unit23.h"
#include "Lang.h"
#include "Theme.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm23 *Form23;
//---------------------------------------------------------------------------
__fastcall TForm23::TForm23(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TForm23::FormShow(TObject *Sender)
{
	StringGrid1->DefaultColWidth=StringGrid1->ClientWidth/6-1;
	StringGrid1->RowCount=2;
	StringGrid1->Cells[0][0]=tr("Домен");
	StringGrid1->Cells[1][0]=tr("Адрес");
	StringGrid1->Cells[2][0]=tr("Порт");
	StringGrid1->Cells[3][0]="SSL";
	StringGrid1->Cells[4][0]=tr("Без домена");
	StringGrid1->Cells[5][0]="HELO";

	StringGrid1->Cells[0][1]="";
	StringGrid1->Cells[1][1]="";
	StringGrid1->Cells[2][1]="";
	StringGrid1->Cells[3][1]="";
	StringGrid1->Cells[4][1]="";
	StringGrid1->Cells[5][1]="";
	String temp;
	String str[6];
	int find;
	TStringList *SMTPServers =  new TStringList;
	try{
		SMTPServers->LoadFromFile(ExtractFileDir(ParamStr(0))+"\\SMTPServers.txt");
		for(int i=0;i<SMTPServers->Count;i++) {
			temp=SMTPServers->operator [](i);
			for(int a=0;a<6;a++) {
				find=temp.Pos(";");
				str[a]=temp.SubString(1,find-1);
				temp.Delete(1,find);
				StringGrid1->Cells[a][StringGrid1->RowCount-1]= a >= 3 ? tr(str[a]) : str[a];
			};
			StringGrid1->RowCount++;
		};
		if(StringGrid1->RowCount>2)
		StringGrid1->RowCount--;
	} catch (...) {
		SMTPServers->Clear();
		SMTPServers->SaveToFile(ExtractFileDir(ParamStr(0))+"\\SMTPServers.txt",TEncoding::Unicode);
		StringGrid1->RowCount=2;
		StringGrid1->Cells[0][1]="";
		StringGrid1->Cells[1][1]="";
		StringGrid1->Cells[2][1]="";
		StringGrid1->Cells[3][1]="";
		StringGrid1->Cells[4][1]="";
		StringGrid1->Cells[5][1]="";
	}
	delete SMTPServers;
    Form23->ComboBox1->Items->Clear();
	Form23->ComboBox1->Items->Append(tr("Нет"));
	Form23->ComboBox1->Items->Append("HELO");
	Form23->ComboBox1->Items->Append("EHLO");
	Form23->ComboBox1->ItemIndex=0;
}
//---------------------------------------------------------------------------

void __fastcall TForm23::SpeedButton1Click(TObject *Sender)
{
	TStringList *SMTPServers =  new TStringList;
	try{
		SMTPServers->LoadFromFile(ExtractFileDir(ParamStr(0))+"\\SMTPServers.txt");
		String SSL;
		String withoutDomain;
		if(CheckBox1->Checked==true) {
			SSL=cp("Да");
		} else {
			SSL=cp("Нет");
		};
		if(CheckBox2->Checked==true) {
			withoutDomain=cp("Да");
		} else {
			withoutDomain=cp("Нет");
		};
		SMTPServers->Append(Edit1->Text+";"+Edit2->Text+";"+Edit3->Text+";"+SSL+";"+withoutDomain+";"+(Form23->ComboBox1->ItemIndex == 0 ? cp("Нет") : Form23->ComboBox1->Items->operator [](Form23->ComboBox1->ItemIndex)) + ";");
		SMTPServers->SaveToFile(ExtractFileDir(ParamStr(0))+"\\SMTPServers.txt");
	} catch (...) {
		SMTPServers->Clear();
		SMTPServers->SaveToFile(ExtractFileDir(ParamStr(0))+"\\SMTPServers.txt");
	}
	delete SMTPServers;
	FormShow(Form23);
}
//---------------------------------------------------------------------------

void __fastcall TForm23::SpeedButton2Click(TObject *Sender)
{
	if(StringGrid1->Row>0) {
		TStringList *SMTPServers =  new TStringList;
		try{
			SMTPServers->LoadFromFile(ExtractFileDir(ParamStr(0))+"\\SMTPServers.txt");
			SMTPServers->Delete(StringGrid1->Row-1);
			SMTPServers->SaveToFile(ExtractFileDir(ParamStr(0))+"\\SMTPServers.txt");
		} catch (...) {
			SMTPServers->Clear();
			SMTPServers->SaveToFile(ExtractFileDir(ParamStr(0))+"\\SMTPServers.txt");
		}
		delete SMTPServers;
		FormShow(Form23);
	};
}
//---------------------------------------------------------------------------

void __fastcall TForm23::StringGrid1SelectCell(TObject *Sender, int ACol, int ARow,
          bool &CanSelect)
{
	String temp;
	String str[6];
	int find;
	int index=ARow-1;
	if(index>=0) {
		TStringList *SMTPServers =  new TStringList;
		SMTPServers->LoadFromFile(ExtractFileDir(ParamStr(0))+"\\SMTPServers.txt");
		temp=SMTPServers->operator [](index);
		for(int a=0;a<6;a++) {
			find=temp.Pos(";");
			str[a]=temp.SubString(1,find-1);
			temp.Delete(1,find);
		};
		Edit1->Text=str[0];
		Edit2->Text=str[1];
		Edit3->Text=str[2];
		if(str[3].Compare(cp("Да"))==0) {
			CheckBox1->Checked=true;
		} else {
			CheckBox1->Checked=false;
		};
		if(str[4].Compare(cp("Да"))==0) {
			CheckBox2->Checked=true;
		} else {
			CheckBox2->Checked=false;
		};
		if(str[5].Compare(cp("Нет"))==0) {
			Form23->ComboBox1->ItemIndex = 0;
		} else {
			if(str[5].Compare("HELO")==0) {
				Form23->ComboBox1->ItemIndex = 1;
			} else {
				Form23->ComboBox1->ItemIndex = 2;
			}
		}
		delete SMTPServers;
	};
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

void __fastcall TForm23::SpeedButton3Click(TObject *Sender)
{
	if(StringGrid1->Row>0) {
	TStringList *SMTPServers =  new TStringList;
	try{
		SMTPServers->LoadFromFile(ExtractFileDir(ParamStr(0))+"\\SMTPServers.txt");
		String SSL;
		String withoutDomain;
		if(CheckBox1->Checked==true) {
			SSL=cp("Да");
		} else {
			SSL=cp("Нет");
		};
		if(CheckBox2->Checked==true) {
			withoutDomain=cp("Да");
		} else {
			withoutDomain=cp("Нет");
		};
		SMTPServers->Strings[StringGrid1->Row-1] = Edit1->Text+";"+Edit2->Text+";"+Edit3->Text+";"+SSL+";"+withoutDomain+";"+(Form23->ComboBox1->ItemIndex == 0 ? cp("Нет") : Form23->ComboBox1->Items->operator [](Form23->ComboBox1->ItemIndex)) + ";";
		SMTPServers->SaveToFile(ExtractFileDir(ParamStr(0))+"\\SMTPServers.txt");
	} catch (...) {
		//SMTPServers->Clear();
		SMTPServers->SaveToFile(ExtractFileDir(ParamStr(0))+"\\SMTPServers.txt");
	}
	delete SMTPServers;
	FormShow(Form23);
    }
}
//---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

void __fastcall TForm23::StringGrid1DrawCell(TObject *Sender, int ACol,
	int ARow, TRect &Rect, TGridDrawState State) {
	theme::DrawGridCell(StringGrid1, ACol, ARow, Rect, State, false);
}
// ---------------------------------------------------------------------------
