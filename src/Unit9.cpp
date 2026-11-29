// ---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Unit9.h"
#include "Lang.h"
#include "Unit1.h"
// ---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm9 *Form9;

int TForm9::LoadMessHeader(String mess, String head) {
	TStringList *message = new TStringList;
	message->Text = mess;
	message->SaveToFile(ExtractFileDir(ParamStr(0)) +
		"\\Categories\\Preview.html", TEncoding::Unicode);
	delete message;
	// WebBrowser1->Navigate disabled - IE removed
		// preview disabled
	RichEdit1->Lines->Text = head;
	Label1->Caption = tr("Вес: ") + IntToStr(head.Length()) + tr(" байт");
	return 0;
}

// ---------------------------------------------------------------------------
__fastcall TForm9::TForm9(TComponent* Owner) : TForm(Owner) {
}

// ---------------------------------------------------------------------------
void __fastcall TForm9::N1Click(TObject *Sender) {
	Form1->SpeedButton8Click(Form1);
}
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
