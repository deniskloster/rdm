//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop
#include "Unit1.h"
#include "Lang.h"
#include "Unit13.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm13 *Form13;
//---------------------------------------------------------------------------
__fastcall TForm13::TForm13(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TForm13::SpeedButton1Click(TObject *Sender)
{
	if (FileExists(Path + "" + Name) == true) {
		try {
			MoveFile(AnsiString(Path + "" + Name).c_str(),
				AnsiString(Path + "" + Edit1->Text+".txt").c_str());
			if(form==12) {
			for (int i = 0; i < Form1->countCompanies; i++) {
				if (FileExists(ExtractFileDir(ParamStr(0))
						+ "\\Categories\\" + Form1->companies[i]
						+ "\\Bases\\" + Name) == true) {
					MoveFile(AnsiString(ExtractFileDir(ParamStr(0))
						+ "\\Categories\\" + Form1->companies[i]
						+ "\\Bases\\" + Name).c_str(),
				AnsiString(ExtractFileDir(ParamStr(0))
						+ "\\Categories\\" + Form1->companies[i]
						+ "\\Bases\\" + Edit1->Text+".txt").c_str());
				}
			}
			};
		}
		catch(Exception * ex) {
			ShowMessage(tr("Не удалось переименовать файл из-за ошибки: ") +
				ex->Message);
		}
		Form1->LoadBases(index);
		//Form1->LoadAllBases();
		Form13->Close();
	};
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------

