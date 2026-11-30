// ---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Unit2.h"
#include "Lang.h"
#include "Unit1.h"
// ---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm2 *Form2;
// ---------------------------------------------------------------------------
__fastcall TForm2::TForm2(TComponent* Owner) : TForm(Owner) {
}

// ---------------------------------------------------------------------------
void __fastcall TForm2::SpeedButton1Click(TObject *Sender) {
	if (TreeLocked()) // 1.0.9: not while a mailing runs
		return;
	bool povtor = false;
	int countCategory;
	countCategory = Form1->countCategories;
	if (Edit1->Text.Length() < 1) {
		ShowMessage(tr("Введите название категории"));
	}
	else {
		for (int i = 0; i < countCategory; i++) {
			if (Form1->categories[i].Compare(Edit1->Text) == 0) {
				povtor = true;
				break;
			};
		};
		if (povtor == true) {
			ShowMessage(tr("Такое наименование уже существует"));
		}
		else {
			Form1->categories[Form1->countCategories] = "-+-" + Edit1->Text;
			Form1->countCategories++;
			Form1->SaveCategories();
			Form1->LoadListView();
			Form2->Close();
		};
	};
}

// ---------------------------------------------------------------------------
