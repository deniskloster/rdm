// ---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Unit8.h"
#include "Lang.h"
// ---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm8 *Form8;
// ---------------------------------------------------------------------------
__fastcall TForm8::TForm8(TComponent* Owner) : TForm(Owner) {
}

// ---------------------------------------------------------------------------
void __fastcall TForm8::FormShow(TObject *Sender) {
	Form8->Caption = tr("Просмотр фильтра");
	RichEdit1->Clear();
	if (FileExists(Form8->Path + "\\Users.txt") == false) {
		TStringList *temp = new TStringList;
		temp->SaveToFile(Form8->Path + "\\Users.txt", TEncoding::Unicode);
		delete temp;
	};
	RichEdit1->Lines->LoadFromFile(Form8->Path + "\\Users.txt");
}
// ---------------------------------------------------------------------------
//---------------------------------------------------------------------------

