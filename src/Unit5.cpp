// ---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop
#include "Unit1.h"
#include "Lang.h"
#include "Unit5.h"
// ---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm5 *Form5;


// ---------------------------------------------------------------------------
__fastcall TForm5::TForm5(TComponent* Owner) : TForm(Owner) {
}

// ---------------------------------------------------------------------------
void __fastcall TForm5::FormShow(TObject *Sender) {

	int countCategory;
	countCategory = Form1->countCategories;
	ListBox1->Clear();
	CheckListBox1->Clear();
	for (int i = 0; i < countCategory; i++) {
		if (Form1->categories[i].SubString(1, 3).Compare("-+-") == 0) {
			ListBox1->Items->Append(Form1->categories[i].SubString(4,
				Form1->categories[i].Length() - 3));
		};
	};
}

// ---------------------------------------------------------------------------
void __fastcall TForm5::ListBox1Click(TObject *Sender) {
	if (ListBox1->ItemIndex >= 0) {
		CheckListBox1->Clear();
		int countCategory;
		countCategory = Form1->countCategories;
		bool find = false;
		for (int i = 0; i < countCategory; i++) {
			if (Form1->categories[i].SubString(1, 3).Compare("-+-") == 0) {
				if (Form1->categories[i].SubString(4,
					Form1->categories[i].Length() - 3).Compare
					(ListBox1->Items->operator[](ListBox1->ItemIndex)) == 0) {
					find = true;
				}
				else {
					find = false;
				};
			}
			else {
				if (find == true) {
					CheckListBox1->Items->Append(Form1->categories[i]);
				};
			};
		};
	};
}

// ---------------------------------------------------------------------------
void __fastcall TForm5::SpeedButton1Click(TObject *Sender) {
	for (int i = 0; i < CheckListBox1->Items->Count; i++) {
		CheckListBox1->Checked[i] = true;
	};
}

// ---------------------------------------------------------------------------
void __fastcall TForm5::SpeedButton2Click(TObject *Sender) {
	for (int i = 0; i < CheckListBox1->Items->Count; i++) {
		CheckListBox1->Checked[i] = false;
	};
}

// ---------------------------------------------------------------------------
void __fastcall TForm5::SpeedButton3Click(TObject *Sender) {
	if (TreeLocked()) // 1.0.9: not while a mailing runs
		return;
	TStringList *deleteList = new TStringList;
	if (ListBox1->ItemIndex < 0)
		ShowMessage(tr("Не выделено ни одной категории"));
	else {
		for (int i = 0; i < CheckListBox1->Items->Count; i++) {
			if (CheckListBox1->Checked[i] == true)
				deleteList->Append(CheckListBox1->Items->operator[](i));
		};
		if (deleteList->Count < 1)
			ShowMessage(tr("Не выделено ни одной кампании"));
		else {
			for (int a = 0; a < deleteList->Count; a++) {
				int countCategory;
				countCategory = Form1->countCategories;
				for (int b = 0; b < countCategory; b++) {
					if (deleteList->operator[](a).Compare
						(Form1->categories[b]) == 0) {
						Form1->DeleteCategories(b);
						if (Form1->nowIndexCompany >= 0) {
							if (deleteList->operator[](a).Compare
								(Form1->categories
								[Form1->nowIndexCompany]) == 0)
								Form1->nowIndexCompany = -1;
						};
						break;
					};
				};
			};
			Form1->SaveCategories();
			Form1->CategoriesToCompanies();
			Form1->ClearCategories();
			Form1->LoadListView();
			FormShow(Form5);
		};
	};
	delete deleteList;
}
// ---------------------------------------------------------------------------
//---------------------------------------------------------------------------

