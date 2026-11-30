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
	// 1.0.9: no empty UTF-16 file any more (the counts append ANSI lines to
	// it); nothing to show when there is no file
	if (FileExists(Form8->Path + "\\Users.txt"))
		RichEdit1->Lines->LoadFromFile(Form8->Path + "\\Users.txt");
}
// ---------------------------------------------------------------------------
//---------------------------------------------------------------------------

