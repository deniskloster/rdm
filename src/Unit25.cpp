// ---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Unit25.h"
#include "Unit11.h"
// ---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm25 *Form25;

// ---------------------------------------------------------------------------
__fastcall TForm25::TForm25(TComponent* Owner) : TForm(Owner) {
}

// ---------------------------------------------------------------------------
void __fastcall TForm25::FormClose(TObject *Sender, TCloseAction &Action) {
	Form11->LoadProfilesList();
}
// ---------------------------------------------------------------------------

void __fastcall TForm25::FormShow(TObject *Sender) {
	ListBox1->Clear();
	TSearchRec Search;
	AnsiString Path = ExtractFileDir(ParamStr(0)) + "\\Profiles";
	if (FindFirst(Path + "\\*", faDirectory, Search) == 0) {
		do {
			if (Search.Name == "." || Search.Name == "..")
				continue;
			ListBox1->Items->Append(Search.Name);
		}
		while (FindNext(Search) == 0);
		FindClose(Search);
	};
	TStringList *cat = new TStringList;
	Path = ExtractFileDir(ParamStr(0)) + "\\Categories";
	if (FindFirst(Path + "\\*", faDirectory, Search) == 0) {
		do {
			if (Search.Name == "." || Search.Name == "..")
				continue;
			if (Search.FindData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
				// Если это папка
				cat->Append(Search.Name);
			}
		}
		while (FindNext(Search) == 0);
		FindClose(Search);
	};
	CategoryButtons1->Categories->Clear();
	CategoryButtons1->Categories->Add();
	CategoryButtons1->Categories->operator[](0)->Caption = "Свободные кампании";
	for (int i = 0; i < cat->Count; i++) {
		CategoryButtons1->Categories->operator[](0)->Items->Add();
		CategoryButtons1->Categories->operator[](0)->Items->operator[]
			(CategoryButtons1->Categories->operator[](0)->Items->Count - 1)
			->Caption = cat->operator[](i);
	}
	delete cat;

}
// ---------------------------------------------------------------------------

void __fastcall TForm25::ListBox1Click(TObject *Sender) {
	if (ListBox1->ItemIndex >= 0) {
		LabeledEdit1->Text = ListBox1->Items->operator[](ListBox1->ItemIndex);
		TStringList *list = new TStringList;
		TStringList *cat = new TStringList;
		CategoryButtons1->Categories->Clear();
		int indexCategory;
		int indexCompany;
		while (true) {
			TSearchRec Search;
			AnsiString Path = ExtractFileDir(ParamStr(0)) + "\\Categories";
			if (FindFirst(Path + "\\*", faDirectory, Search) == 0) {
				do {
					if (Search.Name == "." || Search.Name == "..")
						continue;
					if (Search.FindData.dwFileAttributes &
						FILE_ATTRIBUTE_DIRECTORY) {
						// Если это папка
						cat->Append(Search.Name);
					}
				}
				while (FindNext(Search) == 0);
				FindClose(Search);
			};
			try {
				list->LoadFromFile(ExtractFileDir(ParamStr(0)) +
					"\\Profiles\\" + ListBox1->Items->operator[]
					(ListBox1->ItemIndex));
			}
			catch (...) {
				break;
			}
            list->SaveToFile("listcat.txt");
            cat->SaveToFile("catcat.txt");
			indexCategory = 0;
			CategoryButtons1->Categories->Add();
			CategoryButtons1->Categories->operator[](0)->Caption =
				"Свободные кампании";
			for (int i = 0; i < list->Count; i++) {

				if (list->operator[](i).SubString(1, 3).Compare("-+-") == 0) {
					CategoryButtons1->Categories->Add();
					indexCategory++;
					CategoryButtons1->Categories->operator[](indexCategory)
						->Caption =
						list->operator[](i).SubString(4,
						list->operator[](i).Length() - 3);
					indexCompany = 0;
				}
				else {
					for (int a = 0; a < cat->Count; a++) {
						if (cat->operator[](a).Compare
							(list->operator[](i)) == 0) {
							cat->Delete(a);
							break;
						}
					}

					if (indexCategory >= 0) {
						CategoryButtons1->Categories->operator[](indexCategory)
							->Items->Add();
						CategoryButtons1->Categories->operator[](indexCategory)
							->Items->operator[](indexCompany)->Caption =
							list->operator[](i);
						indexCompany++;
					}

				}
			}
			for (int i = 0; i < cat->Count; i++) {
				CategoryButtons1->Categories->operator[](0)->Items->Add();
				CategoryButtons1->Categories->operator[](0)->Items->operator[]
					(CategoryButtons1->Categories->operator[](0)->Items->Count -
					1)->Caption = cat->operator[](i);
			}
			break;
		}
		delete cat;
		delete list;
	}
}

// ---------------------------------------------------------------------------
void __fastcall TForm25::CategoryButtons1CancelEdit(TObject *Sender,
	TBaseItem * const Item)

{
	ShowMessage("Edited");
}
// ---------------------------------------------------------------------------

void __fastcall TForm25::SpeedButton7Click(TObject *Sender) {
	TSearchRec Search;
	AnsiString Path;
	TStringList *cat = new TStringList;
	Path = ExtractFileDir(ParamStr(0)) + "\\Categories";
	if (FindFirst(Path + "\\*", faDirectory, Search) == 0) {
		do {
			if (Search.Name == "." || Search.Name == "..")
				continue;
			if (Search.FindData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
				// Если это папка
				cat->Append(Search.Name);
			}
		}
		while (FindNext(Search) == 0);
		FindClose(Search);
	};
	CategoryButtons1->Categories->Clear();
	CategoryButtons1->Categories->Add();
	CategoryButtons1->Categories->operator[](0)->Caption = "Свободные кампании";
	for (int i = 0; i < cat->Count; i++) {
		CategoryButtons1->Categories->operator[](0)->Items->Add();
		CategoryButtons1->Categories->operator[](0)->Items->operator[]
			(CategoryButtons1->Categories->operator[](0)->Items->Count - 1)
			->Caption = cat->operator[](i);
	}
	delete cat;
}
// ---------------------------------------------------------------------------

void __fastcall TForm25::CategoryButtons1Click(TObject *Sender) {
	LabeledEdit3->Text = CategoryButtons1->CurrentCategory->Caption;
}

// ---------------------------------------------------------------------------
void __fastcall TForm25::SpeedButton6Click(TObject *Sender) {
	if (ListBox1->ItemIndex >= 0) {
		if (LabeledEdit1->Text.Length() == 0) {
			ShowMessage("Введите наименование профиля");
		}
		else {
			bool nameComp = false;
			for (int i = 0; i < ListBox1->Items->Count; i++) {
				if (ListBox1->ItemIndex != i) {
					if (ListBox1->Items->operator[](i).Compare
						(LabeledEdit1->Text) == 0) {
						nameComp = true;
						break;
					}
				}
			}
			if (nameComp == true) {
				ShowMessage("Профиль с таким наименованием уже существует");
			}
			else {
				RenameFile(ExtractFileDir(ParamStr(0)) + "\\Profiles\\" +
					ListBox1->Items->operator[](ListBox1->ItemIndex),
					ExtractFileDir(ParamStr(0)) + "\\Profiles\\" +
					LabeledEdit1->Text);
				TStringList *temp = new TStringList;
				String text;
				for (int a = 0; a < CategoryButtons1->Categories->Count; a++) {
					if (CategoryButtons1->Categories->operator[](a)
						->Caption.Compare("Свободные кампании") != 0) {
						text = "-+-" + CategoryButtons1->Categories->operator[]
							(a)->Caption;
						temp->Append(text);
						for (int b = 0;
						b < CategoryButtons1->Categories->operator[](a)
							->Items->Count; b++) {
							temp->Append
								(CategoryButtons1->Categories->operator[](a)
								->Items->operator[](b)->Caption);
						}
					}
				}
				temp->SaveToFile(ExtractFileDir(ParamStr(0)) + "\\Profiles\\" +
					LabeledEdit1->Text);
				delete temp;
                int index = ListBox1->ItemIndex;
				Form25->FormShow(Form25);
                ListBox1->ItemIndex = index;
			}
		}
	}
}

// ---------------------------------------------------------------------------
void __fastcall TForm25::SpeedButton3Click(TObject *Sender) {
	if (LabeledEdit1->Text.Length() == 0) {
		ShowMessage("Введите наименование профиля");
	}
	else {
		bool nameComp = false;
		for (int i = 0; i < ListBox1->Items->Count; i++) {
			if (ListBox1->Items->operator[](i).Compare(LabeledEdit1->Text) == 0)
			{
				nameComp = true;
				break;
			}
		}
		if (nameComp == true) {
			ShowMessage("Профиль с таким наименованием уже существует");
		}
		else {
			TStringList *temp = new TStringList;
			String text;
			for (int a = 0; a < CategoryButtons1->Categories->Count; a++) {
				if (CategoryButtons1->Categories->operator[](a)->Caption.Compare
					("Свободные кампании") != 0) {
					text = "-+-" + CategoryButtons1->Categories->operator[](a)
						->Caption;
					temp->Append(text);
					for (int b = 0;
					b < CategoryButtons1->Categories->operator[](a)
						->Items->Count; b++) {
						temp->Append(CategoryButtons1->Categories->operator[](a)
							->Items->operator[](b)->Caption);
					}
				}
			}
			temp->SaveToFile(ExtractFileDir(ParamStr(0)) + "\\Profiles\\" +
				LabeledEdit1->Text);
			delete temp;
            int index = ListBox1->ItemIndex;
            Form25->FormShow(Form25);
            ListBox1->ItemIndex = index;

		}
	}
}

// ---------------------------------------------------------------------------
void __fastcall TForm25::SpeedButton5Click(TObject *Sender) {
    if (LabeledEdit3->Text.Length() == 0) {
		ShowMessage("Введите наименование категории");
	}
	else {
	if (CategoryButtons1->CurrentCategory->Caption.Compare
		("Свободные кампании") != 0) {
		bool good = true;
		for (int i = 0; i < CategoryButtons1->Categories->Count; i++) {
			if (CategoryButtons1->Categories->operator[](i)->Caption.Compare
				(LabeledEdit3->Text) == 0) {
				good = false;
				break;
			}
		}
		if (good == false) {
			ShowMessage("Категория с таким именем уже существует");
		}
		else {
			CategoryButtons1->CurrentCategory->Caption = LabeledEdit3->Text;
		}
	}
        }
}
// ---------------------------------------------------------------------------

void __fastcall TForm25::SpeedButton2Click(TObject *Sender) {
	if (LabeledEdit3->Text.Length() == 0) {
		ShowMessage("Введите наименование категории");
	}
	else {
		bool good = true;
		for (int i = 0; i < CategoryButtons1->Categories->Count; i++) {
			if (CategoryButtons1->Categories->operator[](i)->Caption.Compare
				(LabeledEdit3->Text) == 0) {
				good = false;
				break;
			}
		}
		if (good == false) {
			ShowMessage("Категория с таким именем уже существует");
		}
		else {
			CategoryButtons1->Categories->Add();
			CategoryButtons1->Categories->operator[]
				(CategoryButtons1->Categories->Count - 1)->Caption =
				LabeledEdit3->Text;
		}
	}
}
// ---------------------------------------------------------------------------

void __fastcall TForm25::SpeedButton4Click(TObject *Sender) {
	if (CategoryButtons1->CurrentCategory->Caption.Compare
		("Свободные кампании") != 0) {
		for (int a = 0; a < CategoryButtons1->Categories->Count; a++) {
			if (CategoryButtons1->Categories->operator[](a)->Caption.Compare
				("Свободные кампании") == 0) {
				for (int i = 0;
				i < CategoryButtons1->CurrentCategory->Items->Count; i++) {
					CategoryButtons1->Categories->operator[](a)->Items->Add()
						->Caption =
						CategoryButtons1->CurrentCategory->Items->operator[](i)
						->Caption;

				}
				CategoryButtons1->Categories->Delete
					(CategoryButtons1->CurrentCategory->Index);
				break;
			}
		}
	}
}
// ---------------------------------------------------------------------------
void __fastcall TForm25::SpeedButton1Click(TObject *Sender)
{
	if(ListBox1->Items->Count>1) {
    	if (MessageDlg("Вы уверены, что хотите удалить профиль \"" + ListBox1->Items->operator [](ListBox1->ItemIndex)  + "\"?", mtConfirmation,
				TMsgDlgButtons() << mbYes << mbNo, 0) == mrYes) {
                	DeleteFile(ExtractFileDir(ParamStr(0)) + "\\Profiles\\" + ListBox1->Items->operator [](ListBox1->ItemIndex));
                    Form25->FormShow(Form25);
                }
    }
}
//---------------------------------------------------------------------------


//---------------------------------------------------------------------------

