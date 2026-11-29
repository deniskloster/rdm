//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Unit14.h"
#include "Lang.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm14 *Form14;
//---------------------------------------------------------------------------
__fastcall TForm14::TForm14(TComponent* Owner)
	: TForm(Owner)
{
	FiltersList = new TStringList;
}
//---------------------------------------------------------------------------
void __fastcall TForm14::FormShow(TObject *Sender)
{
	CheckListBox1->Clear();
	if (FileExists(Form14->PathBase) == true) {
		CheckListBox1->Items = Form14->FiltersList;
		Label1->Caption = tr("Выберите фильтры");
	}
	else {
		Label1->Caption = tr("Не найден файл базы");
	};
}
//---------------------------------------------------------------------------

void __fastcall TForm14::SpeedButton1Click(TObject *Sender)
{
	for (int i = 0; i < CheckListBox1->Items->Count; i++) {
		CheckListBox1->Checked[i] = true;
	};
}
//---------------------------------------------------------------------------

void __fastcall TForm14::SpeedButton2Click(TObject *Sender)
{
	for (int i = 0; i < CheckListBox1->Items->Count; i++) {
		CheckListBox1->Checked[i] = false;
	};
}
//---------------------------------------------------------------------------

void __fastcall TForm14::SpeedButton3Click(TObject *Sender)
{
	if (MessageDlg(tr("Вы уверены, что хотите перенести адреса выделенных фильтров в базу?"), mtConfirmation,
			TMsgDlgButtons() << mbYes << mbNo, 0) == mrYes) {

	TStringList *temp = new TStringList;
	TStringList *bigTemp = new TStringList;
	for (int i = 0; i < CheckListBox1->Items->Count; i++) {
		if (CheckListBox1->Checked[i] == true) {
			if (FileExists(Form14->PathFilters + "" +
					CheckListBox1->Items->operator[](i) + "\\Users.txt")
				== true) {
				temp->LoadFromFile
				(Form14->PathFilters + "" + CheckListBox1->Items->operator[]
					(i) + "\\Users.txt");
				bigTemp->AddStrings(temp); // all selected filters, not only the last
			};
		};
	};
	String tempString;
	if (bigTemp->Count > 0) {
		bigTemp->SaveToFile(Form14->PathBase);
		ShowMessage(tr("В базу перенесено ")+IntToStr(bigTemp->Count)+tr(" адресов"));
	} else {
		ShowMessage(tr("В базу перенесено ")+IntToStr(bigTemp->Count)+tr(" адресов"));
    }
	delete temp;
	delete bigTemp;
	}
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

