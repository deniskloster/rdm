// ---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop
#include "Unit1.h"
#include "Lang.h"
#include "Unit3.h"
// ---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm3 *Form3;

// ---------------------------------------------------------------------------
__fastcall TForm3::TForm3(TComponent* Owner) : TForm(Owner) {
}

// ---------------------------------------------------------------------------
void __fastcall TForm3::FormShow(TObject *Sender) {
	int countCategory;
	countCategory = Form1->countCategories;
	CheckListBox1->Items->Clear();
	for (int i = 0; i < countCategory; i++) {
		if (Form1->categories[i].SubString(1, 3).Compare("-+-") == 0) {
			CheckListBox1->Items->Append(Form1->categories[i].SubString(4,
				Form1->categories[i].Length() - 3));
		};
	};
}

// ---------------------------------------------------------------------------
void __fastcall TForm3::SpeedButton1Click(TObject *Sender) {
	if (TreeLocked()) // 1.0.9: not while a mailing runs
		return;
	int countCategory;
	countCategory = CheckListBox1->Items->Count;
	TStringList *deleteList = new TStringList;
	TStringList *saveList = new TStringList;
	bool save;
	bool check;
	check = false;
	for (int i = 0; i < countCategory; i++) {
		if (CheckListBox1->Checked[i] == true) {
			check = true;
			deleteList->Append(CheckListBox1->Items->operator[](i));
		};
	};
	if (check == false) {
		ShowMessage(tr("Не выбрано ни одной категории"));
	}
	else {
		save = true;
		for (int a = 0; a < Form1->countCategories; a++) {
			for (int b = 0; b < deleteList->Count; b++) {
				if (Form1->categories[a].SubString(1, 3).Compare("-+-") == 0)
				{ // Если категория
					if (Form1->categories[a].SubString(4,
						Form1->categories[a].Length() - 3).Compare
						(deleteList->operator[](b)) == 0) {
						save = false;
						break;
					}
					else {
						save = true;
					};
				};
			};
			if (save == true) {
				saveList->Append(Form1->categories[a]);
			};
		};
		for (int i = 0; i < saveList->Count; i++) {
			Form1->categories[i] = saveList->operator[](i);
		};
		Form1->countCategories = saveList->Count;
		Form1->SaveCategories();
		Form1->CategoriesToCompanies();
		Form1->LoadListView();
		Form1->ClearCategories();
		Form3->Close();
	};
	delete deleteList;
	delete saveList;
}
// ---------------------------------------------------------------------------

void __fastcall TForm3::SpeedButton2Click(TObject *Sender) {
	for (int i = 0; i < CheckListBox1->Items->Count; i++) {
		CheckListBox1->Checked[i] = true;
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm3::SpeedButton3Click(TObject *Sender) {
	for (int i = 0; i < CheckListBox1->Items->Count; i++) {
		CheckListBox1->Checked[i] = false;
	};
}
// ---------------------------------------------------------------------------
//---------------------------------------------------------------------------

