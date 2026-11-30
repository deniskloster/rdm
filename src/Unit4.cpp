//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop
#include "Unit1.h"
#include "Lang.h"
#include "Unit4.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm4 *Form4;
//---------------------------------------------------------------------------
__fastcall TForm4::TForm4(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TForm4::FormShow(TObject *Sender)
{

	int countCategory;
	countCategory = Form1->countCategories;
	ListBox1->Items->Clear();
	for (int i = 0; i < countCategory; i++) {
		if (Form1->categories[i].SubString(1, 3).Compare("-+-") == 0) {
			ListBox1->Items->Append(Form1->categories[i].SubString(4,
					Form1->categories[i].Length() - 3));
		};
	};
	ListBox2->Clear();
	for (int i = 0; i < Form1->countCompanies; i++) {
		ListBox2->Items->Append(Form1->companies[i]);
	};
}
//---------------------------------------------------------------------------

void __fastcall TForm4::RadioButton2Click(TObject *Sender)
{
	if (RadioButton2->Checked == true) {
		ListBox2->Enabled = true;
		Label3->Enabled = true;
		ListBox2->Clear();
		for (int i = 0; i < Form1->countCompanies; i++) {
			ListBox2->Items->Append(Form1->companies[i]);
		};
	}
	else {
		Label3->Enabled = false;
		ListBox2->Enabled = false;
	};
}
//---------------------------------------------------------------------------

void __fastcall TForm4::RadioButton1Click(TObject *Sender)
{
	if (RadioButton2->Checked == true) {
		ListBox2->Enabled = true;
		Label3->Enabled = true;
		ListBox2->Clear();
		for (int i = 0; i < Form1->countCompanies; i++) {
			ListBox2->Items->Append(Form1->companies[i]);
		};
	}
	else {
		Label3->Enabled = false;
		ListBox2->Enabled = false;
	};
}
//---------------------------------------------------------------------------

void __fastcall TForm4::SpeedButton1Click(TObject *Sender)
{
	if (TreeLocked()) // 1.0.9: not while a mailing runs
		return;
	if (ListBox1->ItemIndex < 0)
		ShowMessage(tr("Не выбрано ни одной категории"));
	else {
		if (Edit1->Text.Length() < 1)
			ShowMessage(tr("Не указано наименование кампании"));
		else {
			bool good = true;
			String name;
			for (int i = 0; i < Form1->countCategories; i++) {
				name = Form1->categories[i];
				if (name.Pos("-+-") > 0)
					name.Delete(1, 3);
				if (name.Compare(Edit1->Text) == 0) {
					good = false;
					break;
				};
			};
			if (good == false)
				ShowMessage(
				tr("Наименование кампании не должно совпадать с наименованием других кампаний или категории"));
			else {

				if (RadioButton2->Checked == false) {
					if (ListBox1->ItemIndex == ListBox1->Items->Count - 1) {
						Form1->categories[Form1->countCategories] = Edit1->Text;
						Form1->countCategories++;
						Form1->SaveCategories();
						Form1->CategoriesToCompanies();
						Form1->CreateNewEmptyCompany
							(ExtractFileDir(ParamStr(0))
							+ "\\Categories\\" + Edit1->Text + "\\");
						Form1->LoadListView();
						Form4->Close();
					}
					else {
						bool find = false;
						int countCategory = Form1->countCategories;
						for (int i = 0; i < countCategory; i++) {
							if (Form1->categories[i].SubString(1,
									3).Compare("-+-") == 0) {
								if (Form1->categories[i].SubString(4,
										Form1->categories[i].Length() - 3)
									.Compare(ListBox1->Items->operator[]
										(ListBox1->ItemIndex)) == 0) {
									find = true;
								}
								else {
									if (find == true) {
										Form1->InsertCategories(i, Edit1->Text);
										Form1->SaveCategories();
										Form1->CategoriesToCompanies();
										Form1->CreateNewEmptyCompany
										(ExtractFileDir(ParamStr(0))
										+ "\\Categories\\" + Edit1->Text +
										"\\");
										Form1->LoadListView();
										Form4->Close();
										break;
									};
								};
							};
						};
					};
				}
				else {
					if (ListBox2->ItemIndex < 0)
						ShowMessage(tr("Не выбрано ни одной кампании"));
					else {
						if (ListBox1->ItemIndex == ListBox1->Items->Count - 1) {
							// копируем каталог
							String dir1, dir2;
							dir1 = ExtractFileDir(ParamStr(0))
								+ "\\Categories\\" + ListBox2->Items->operator
								[](ListBox2->ItemIndex);
							dir2 = ExtractFileDir(ParamStr(0))
								+ "\\Categories\\" + Edit1->Text;
							Form1->MyCopyFiles(dir1, dir2);
							Form1->categories[Form1->countCategories]
								= Edit1->Text;
							Form1->countCategories++;
							Form1->SaveCategories();
							Form1->CategoriesToCompanies();
							// закончили копирование
							Form1->LoadListView();
							Form4->Close();
						}
						else {
							bool find = false;
							int countCategory = Form1->countCategories;
							for (int i = 0; i < countCategory; i++) {
								if (Form1->categories[i].SubString(1,
										3).Compare("-+-") == 0) {
									if (Form1->categories[i].SubString(4,
										Form1->categories[i].Length() - 3)
										.Compare(ListBox1->Items->operator[]
										(ListBox1->ItemIndex)) == 0) {
										find = true;
									}
									else {
										if (find == true) {
										// копируем каталог
										String dir3, dir4;
										dir3 = ExtractFileDir(ParamStr(0))
										+ "\\Categories\\" +
										ListBox2->Items->operator[]
										(ListBox2->ItemIndex) + "\\";
										dir4 = ExtractFileDir(ParamStr(0))
										+ "\\Categories\\" + Edit1->Text +
										"\\";
										Form1->MyCopyFiles(dir3, dir4);
										Form1->InsertCategories(i, Edit1->Text);
										Form1->SaveCategories();
										Form1->CategoriesToCompanies();
										// закончили копирование
										Form1->LoadListView();
										Form4->Close();
										break;
										};
									};
								};
							};
						};
					};
				};
			};
		};
	};
}
//---------------------------------------------------------------------------

void __fastcall TForm4::ListBox1Click(TObject *Sender)
{
	ListBox2->Clear();
	for (int i = 0; i < Form1->countCompanies; i++) {
		ListBox2->Items->Append(Form1->companies[i]);
	};
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------

