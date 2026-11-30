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
        CheckListBox1->Checked[i] = false; // 1.0.9: was a comparison
    }
}
// ---------------------------------------------------------------------------

void __fastcall TForm7::SpeedButton2Click(TObject *Sender) {
	if (Edit1->Text.Length() < 1)
		ShowMessage(tr("Введите наименование фильтра"));
	else {
		if (RichEdit1->Lines->Text.Length() < 1)
			ShowMessage(tr("Введите маски для фильтра"));
		else {
			bool povtor;
			povtor = false;
			for (int i = 0; i < Form1->StringGrid2->RowCount; i++) {
				if (Edit1->Text.Compare(Form1->StringGrid2->Cells[0][i]) == 0) {
					povtor = true;
					break;
				};
			};
			// 1.0.9: the name is a folder and is split on " - " in the counts
			String name = Edit1->Text.Trim();
			if (name.LastDelimiter("\\/:*?\"<>|") > 0 || name.Pos(" - ") > 0 ||
				name == "Others" || name.IsEmpty()) {
				ShowMessage(tr("В названии фильтра нельзя использовать знаки / : * ? < > | и « - »."));
				return;
			}
			if (povtor == false) {
				String dir;
				dir = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
					Form1->companies[indexCompany] + "\\Filters\\";
				// 1.0.9: the masks as text (the rich edit wrote RTF, and RTF
				// masks never matched); empty lines out
				TStringList *masks = new TStringList;
				masks->Text = RichEdit1->Text;
				for (int k = masks->Count - 1; k >= 0; k--)
					if (masks->Strings[k].Trim().IsEmpty())
						masks->Delete(k);
				masks->SaveToFile(dir + Edit1->Text + ".txt", TEncoding::Unicode);
				delete masks;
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
                delete temp;
				Form1->LoadFilters(indexCompany);
				Form7->Close();
			};

		};
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm7::FormShow(TObject *Sender) {
    CheckListBox1->Clear();
    CheckListBox1->Items->Append(tr("Удалить аккаунт"));

}
// ---------------------------------------------------------------------------
