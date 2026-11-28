// ---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Unit12.h"
#include <iostream>
#include <fstream>
#include "Unit1.h"
// ---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm12 *Form12;

// ---------------------------------------------------------------------------
__fastcall TForm12::TForm12(TComponent* Owner) : TForm(Owner) {
}

// ---------------------------------------------------------------------------


void __fastcall TForm12::CheckBox1Click(TObject *Sender)
{
	Form1->Ini->WriteBool("Form12","CheckBox1",CheckBox1->Checked);
}
//---------------------------------------------------------------------------

void __fastcall TForm12::CheckBox2Click(TObject *Sender)
{
	Form1->Ini->WriteBool("Form12","CheckBox2",CheckBox2->Checked);
}
//---------------------------------------------------------------------------

void __fastcall TForm12::CheckBox3Click(TObject *Sender)
{
	Form1->Ini->WriteBool("Form12","CheckBox3",CheckBox3->Checked);
}
//---------------------------------------------------------------------------

void __fastcall TForm12::CheckBox4Click(TObject *Sender)
{
	Form1->Ini->WriteBool("Form12","CheckBox4",CheckBox4->Checked);
}
//---------------------------------------------------------------------------

void __fastcall TForm12::CheckBox5Click(TObject *Sender)
{
	Form1->Ini->WriteBool("Form12","CheckBox5",CheckBox5->Checked);
}
//---------------------------------------------------------------------------

void __fastcall TForm12::CheckBox6Click(TObject *Sender)
{
	Form1->Ini->WriteBool("Form12","CheckBox6",CheckBox6->Checked);
}
//---------------------------------------------------------------------------

void __fastcall TForm12::ComboBox1Select(TObject *Sender)
{
	Form1->Ini->WriteInteger("Form12","ComboBox1",ComboBox1->ItemIndex);
}
//---------------------------------------------------------------------------

void __fastcall TForm12::FormShow(TObject *Sender)
{
	CheckBox1->Checked = Form1->Ini->ReadBool("Form12","CheckBox1",false);
	CheckBox2->Checked = Form1->Ini->ReadBool("Form12","CheckBox2",false);
	CheckBox3->Checked = Form1->Ini->ReadBool("Form12","CheckBox3",false);
	CheckBox4->Checked = Form1->Ini->ReadBool("Form12","CheckBox4",false);
	CheckBox5->Checked = Form1->Ini->ReadBool("Form12","CheckBox5",false);
	CheckBox6->Checked = Form1->Ini->ReadBool("Form12","CheckBox6",false);

	ComboBox1->Clear();
	for(int i=1;i<Form1->StringGrid4->RowCount;i++) {
		ComboBox1->Items->Append(Form1->StringGrid4->Cells[0][i]);
		ComboBox1->ItemIndex = 0;
	}
	Edit1->Text = Form1->Ini->ReadString("Form12","Edit1","");
    ComboBox1->ItemIndex = Form1->Ini->ReadInteger("Form12","ComboBox1",-1);
}
//---------------------------------------------------------------------------

void __fastcall TForm12::Edit1Change(TObject *Sender)
{
	Form1->Ini->WriteString("Form12","Edit1",Edit1->Text);
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

