//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop
#include "Unit1.h"
#include "Lang.h"
#include "Unit22.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm22 *Form22;
//---------------------------------------------------------------------------
__fastcall TForm22::TForm22(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TForm22::SpeedButton1Click(TObject *Sender)
{
	TStringList *temp=new TStringList;
	temp->Text=RichEdit1->Lines->Text;
	temp->SaveToFile(Path,TEncoding::Unicode);
	Form1->LoadVCL(indexCompany);
	delete temp;
	Form22->Close();
}
//---------------------------------------------------------------------------

void __fastcall TForm22::FormShow(TObject *Sender)
{
	RichEdit1->Lines->LoadFromFile(Path);
	Edit1->Text=Form1->Ini->ReadString("Form22","Edit1","");
	CheckBox1->Checked=Form1->Ini->ReadBool("Form22","CheckBox1",false);
	RadioButton1->Checked=Form1->Ini->ReadBool("Form22","RadioButton1",false);
	RadioButton2->Checked=Form1->Ini->ReadBool("Form22","RadioButton2",false);
	RadioButton3->Checked=Form1->Ini->ReadBool("Form22","RadioButton3",true);
	if(RadioButton1->Checked==true) {
		RadioButton2->Checked=false;
		RadioButton3->Checked=false;
	};
	if(RadioButton2->Checked==true) {
		RadioButton1->Checked=false;
		RadioButton3->Checked=false;
	};
	if(RadioButton3->Checked==true) {
		RadioButton2->Checked=false;
		RadioButton1->Checked=false;
	};
}
//---------------------------------------------------------------------------

void __fastcall TForm22::SpeedButton2Click(TObject *Sender)
{
	RichEdit1->Lines->LoadFromFile(Path);
}
//---------------------------------------------------------------------------

void __fastcall TForm22::SpeedButton3Click(TObject *Sender)
{
	OpenDialog1->Execute();
}
//---------------------------------------------------------------------------

void __fastcall TForm22::OpenDialog1CanClose(TObject *Sender, bool &CanClose)
{
	RichEdit1->Lines->LoadFromFile(OpenDialog1->FileName, TEncoding::UTF8);
}
//---------------------------------------------------------------------------

void __fastcall TForm22::Edit1Change(TObject *Sender)
{
	Form1->Ini->WriteString("Form22","Edit1",Edit1->Text);
}
//---------------------------------------------------------------------------

void __fastcall TForm22::CheckBox1Click(TObject *Sender)
{
	Form1->Ini->WriteBool("Form22","CheckBox1",CheckBox1->Checked);
}
//---------------------------------------------------------------------------

void __fastcall TForm22::RadioButton1Click(TObject *Sender)
{
	if(RadioButton1->Checked==true) {
		RadioButton2->Checked=false;
		RadioButton3->Checked=false;
		Form1->Ini->WriteBool("Form22","RadioButton1",true);
		Form1->Ini->WriteBool("Form22","RadioButton2",false);
		Form1->Ini->WriteBool("Form22","RadioButton3",false);
	};
	if(RadioButton2->Checked==true) {
		RadioButton1->Checked=false;
		RadioButton3->Checked=false;
		Form1->Ini->WriteBool("Form22","RadioButton1",false);
		Form1->Ini->WriteBool("Form22","RadioButton2",true);
		Form1->Ini->WriteBool("Form22","RadioButton3",false);
	};
	if(RadioButton3->Checked==true) {
		RadioButton1->Checked=false;
		RadioButton2->Checked=false;
		Form1->Ini->WriteBool("Form22","RadioButton1",false);
		Form1->Ini->WriteBool("Form22","RadioButton2",false);
		Form1->Ini->WriteBool("Form22","RadioButton3",true);
	};
}
//---------------------------------------------------------------------------

void __fastcall TForm22::RadioButton2Click(TObject *Sender)
{
	if(RadioButton1->Checked==true) {
		RadioButton2->Checked=false;
		RadioButton3->Checked=false;
		Form1->Ini->WriteBool("Form22","RadioButton1",true);
		Form1->Ini->WriteBool("Form22","RadioButton2",false);
		Form1->Ini->WriteBool("Form22","RadioButton3",false);
	};
	if(RadioButton2->Checked==true) {
		RadioButton1->Checked=false;
		RadioButton3->Checked=false;
		Form1->Ini->WriteBool("Form22","RadioButton1",false);
		Form1->Ini->WriteBool("Form22","RadioButton2",true);
		Form1->Ini->WriteBool("Form22","RadioButton3",false);
	};
	if(RadioButton3->Checked==true) {
		RadioButton1->Checked=false;
		RadioButton2->Checked=false;
		Form1->Ini->WriteBool("Form22","RadioButton1",false);
		Form1->Ini->WriteBool("Form22","RadioButton2",false);
		Form1->Ini->WriteBool("Form22","RadioButton3",true);
	};
}
//---------------------------------------------------------------------------

void __fastcall TForm22::RadioButton3Click(TObject *Sender)
{
	if(RadioButton1->Checked==true) {
		RadioButton2->Checked=false;
		RadioButton3->Checked=false;
		Form1->Ini->WriteBool("Form22","RadioButton1",true);
		Form1->Ini->WriteBool("Form22","RadioButton2",false);
		Form1->Ini->WriteBool("Form22","RadioButton3",false);
	};
	if(RadioButton2->Checked==true) {
		RadioButton1->Checked=false;
		RadioButton3->Checked=false;
		Form1->Ini->WriteBool("Form22","RadioButton1",false);
		Form1->Ini->WriteBool("Form22","RadioButton2",true);
		Form1->Ini->WriteBool("Form22","RadioButton3",false);
	};
	if(RadioButton3->Checked==true) {
		RadioButton1->Checked=false;
		RadioButton2->Checked=false;
		Form1->Ini->WriteBool("Form22","RadioButton1",false);
		Form1->Ini->WriteBool("Form22","RadioButton2",false);
		Form1->Ini->WriteBool("Form22","RadioButton3",true);
	};
}
//---------------------------------------------------------------------------

void __fastcall TForm22::RichEdit1Change(TObject *Sender)
{
	Label1->Caption=tr("Количество строк: ")+IntToStr(RichEdit1->Lines->Count);
}
//---------------------------------------------------------------------------


//---------------------------------------------------------------------------

