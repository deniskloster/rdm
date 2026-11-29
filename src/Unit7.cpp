// ---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Unit7.h"
#include "Lang.h"
#include "Unit1.h"
// ---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm7 *Form7;


// ---------------------------------------------------------------------------
__fastcall TForm7::TForm7(TComponent* Owner) : TForm(Owner) {
}

// ---------------------------------------------------------------------------
void __fastcall TForm7::SpeedButton1Click(TObject *Sender) {
	RichEdit1->Clear();
    for(int i=0;i<CheckListBox1->Items->Count;i++) {
        CheckListBox1->Checked[i] == false;
    }
}
// ---------------------------------------------------------------------------

void __fastcall TForm7::SpeedButton2Click(TObject *Sender) {
	if (Edit1->Text.Length() < 1)
		ShowMessage(tr("¬ведите наименование фильтра"));
	else {
		if (RichEdit1->Lines->Text.Length() < 1)
			ShowMessage(tr("¬ведите маски дл€ фильтра"));
		else {
			bool povtor;
			povtor = false;
			for (int i = 0; i < Form1->StringGrid2->RowCount; i++) {
				if (Edit1->Text.Compare(Form1->StringGrid2->Cells[0][i]) == 0) {
					povtor = true;
					break;
				};
			};
			if (povtor == false) {
				String dir;
				dir = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
					Form1->companies[indexCompany] + "\\Filters\\";
				RichEdit1->Lines->SaveToFile(dir + Edit1->Text + ".txt",
					TEncoding::Unicode);
				CreateDir(dir + "" + Edit1->Text + "\\");
                String t = "";
                for(int i=0;i<CheckListBox1->Items->Count;i++) {
                    if(CheckListBox1->Checked[i] == true) {
                        t += "1";
                    } else {
                        t += "0";
                    }
                }
                TStringList *temp = new TStringList;
                temp->Text = t;
                temp->SaveToFile(dir + "" + Edit1->Text + "\\Options.txt");
				Form1->LoadFilters(indexCompany);
				Form7->Close();
			};

		};
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm7::FormShow(TObject *Sender) {
    CheckListBox1->Clear();
    CheckListBox1->Items->Append(tr("”далить аккаунт"));

}
// ---------------------------------------------------------------------------
