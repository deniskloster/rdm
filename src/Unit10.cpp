//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Unit10.h"
#include "Unit17.h"
#include "Unit1.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm10 *Form10;
String Form10Lang[22];
//---------------------------------------------------------------------------
__fastcall TForm10::TForm10(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TForm10::FormShow(TObject *Sender)
{
	try {
		for(int i=0;i<22;i++){
			Form10Lang[i]=Form1->LanguagesList->Lines->operator [](i+258);
		};
	} catch (...) {
		// LanguagesList not populated
	}
	// The old language list is no longer shipped: built-in texts.
	static const char *defaults[] = {
		"Укажите название макроса.",
		"Выберите файл макроса.",
		"Макрос пустой: добавьте строки.",
		"Макрос с таким названием уже есть.",
		"Укажите название макроса.",
		"Выберите файл макроса.",
		"Макрос пустой: добавьте строки.",
		"Макроса с таким названием нет.",
		"Количество строк"
	};
	for (int i = 0; i < 9; i++)
		if (Form10Lang[i].IsEmpty())
			Form10Lang[i] = defaults[i];


	ListBox1->Clear();
	if (RadioButton1->Checked) {
		ListBox1->Items = Form1->SystemsMacros->Lines;
	}
	else {
		TSearchRec Search;
		int count;
		AnsiString Path = ExtractFileDir(ParamStr(0))
		+ "\\Categories\\" + Form1->companies[indexCompany]
		+ "\\Macros";
		if (FindFirst(Path + "\\*", faDirectory, Search) == 0) {
			do {
				if (Search.Name == "." || Search.Name == "..")
					continue;
				ListBox1->Items->Append(Search.Name);
			}
			while (FindNext(Search) == 0);
			FindClose(Search);
		};
	};
}
//---------------------------------------------------------------------------

void __fastcall TForm10::RadioButton1Click(TObject *Sender)
{
	ListBox1->Clear();
	RichEdit1->Clear();
	RichEdit1->ReadOnly=true;
	if (RadioButton1->Checked) {
		RichEdit1->WordWrap=true;
		ListBox1->Items = Form1->SystemsMacros->Lines;
	}
	else {
	    RichEdit1->WordWrap=false;
		TSearchRec Search;
		int count;
		AnsiString Path = ExtractFileDir(ParamStr(0))
			+ "\\Categories\\" + Form1->companies[indexCompany]
			+ "\\Macros";
		if (FindFirst(Path + "\\*", faDirectory, Search) == 0) {
			do {
				if (Search.Name == "." || Search.Name == "..")
					continue;
				ListBox1->Items->Append(Search.Name);
			}
			while (FindNext(Search) == 0);
			FindClose(Search);
		};
	};
}
//---------------------------------------------------------------------------

void __fastcall TForm10::RadioButton2Click(TObject *Sender)
{
	ListBox1->Clear();
	RichEdit1->Clear();
	RichEdit1->ReadOnly=false;
	if (RadioButton1->Checked) {
		RichEdit1->WordWrap=true;
		ListBox1->Items = Form1->SystemsMacros->Lines;
	}
	else {
	    RichEdit1->WordWrap=false;
		TSearchRec Search;
		int count;
		AnsiString Path = ExtractFileDir(ParamStr(0))
			+ "\\Categories\\" + Form1->companies[indexCompany]
			+ "\\Macros";
		if (FindFirst(Path + "\\*", faDirectory, Search) == 0) {
			do {
				if (Search.Name == "." || Search.Name == "..")
					continue;
				ListBox1->Items->Append(Search.Name);
			}
			while (FindNext(Search) == 0);
			FindClose(Search);
		};
	};
}
//---------------------------------------------------------------------------

void __fastcall TForm10::ListBox1Click(TObject *Sender)
{
	RichEdit1->Clear();
	if (ListBox1->ItemIndex >= 0) {
		if (RadioButton2->Checked == true) {
			RichEdit1->ReadOnly=false;
			Edit1->Text = ListBox1->Items->operator[](ListBox1->ItemIndex);
			RichEdit1->Lines->LoadFromFile(ExtractFileDir(ParamStr(0))
				+ "\\Categories\\" + Form1->companies[indexCompany]
				+ "\\Macros\\" + ListBox1->Items->operator[]
				(ListBox1->ItemIndex));
		} else {
			RichEdit1->ReadOnly=true;
			TStringList *tem=new TStringList;
			tem->Text=Memo1->Lines->operator [](ListBox1->ItemIndex);
			String temp=Memo1->Lines->operator [](ListBox1->ItemIndex);
			Form10->RichEdit1->WordWrap = true;
			RichEdit1->Lines->Text=Memo1->Lines->operator [](ListBox1->ItemIndex);
			delete tem;
		};
	};
}
//---------------------------------------------------------------------------

void __fastcall TForm10::SpeedButton1Click(TObject *Sender)
{
	OpenDialog1->Execute();
}
//---------------------------------------------------------------------------

void __fastcall TForm10::OpenDialog1CanClose(TObject *Sender, bool &CanClose)
{
	Edit2->Text = OpenDialog1->FileName;
}
//---------------------------------------------------------------------------

void __fastcall TForm10::SpeedButton2Click(TObject *Sender)
{
	bool good = true;
	String error = "";
	if (RadioButton2->Checked == true) {
		if (Edit1->Text.Length() < 1) {
			error += Form10Lang[0]+"\r\n";
			good = false;
		};
		if (RadioButton3->Checked == true) {
			if (Edit2->Text.Length() < 1) {
				error += Form10Lang[1]+"\r\n";
				good = false;
			};
		}
		else {
			if (RichEdit1->Lines->Count < 1) {
				error += Form10Lang[2]+"\r\n";
				good = false;
			};
		};
		for (int i = 0; i < ListBox1->Items->Count; i++) {
			if (ListBox1->Items->operator[](i).Compare(Edit1->Text) == 0) {
				good = false;
				error += Form10Lang[3]+"\r\n";
				break;
			};
		};
		if (good == false) {
			ShowMessage(error);
		}
		else {
			TStringList *temp = new TStringList;
			if (RadioButton3->Checked == true) {
				temp->LoadFromFile(Edit2->Text);
				temp->SaveToFile
					(ExtractFileDir(ParamStr(0))
					+ "\\Categories\\" + Form1->companies
					[indexCompany] + "\\Macros\\" + Edit1->Text,TEncoding::Unicode);
			}
			else {
				temp->Text=RichEdit1->Lines->Text;
				temp->SaveToFile(ExtractFileDir(ParamStr(0))
					+ "\\Categories\\" + Form1->companies
					[indexCompany] + "\\Macros\\" + Edit1->Text,TEncoding::Unicode);
			};
			FormShow(Form10);
			delete temp;
		};
	};
}
//---------------------------------------------------------------------------

void __fastcall TForm10::SpeedButton3Click(TObject *Sender)
{
	bool good = true;
	String error = "";
	if (RadioButton2->Checked == true) {
		if (Edit1->Text.Length() < 1) {
			error += Form10Lang[4]+"\r\n";
			good = false;
		};
		if (RadioButton3->Checked == true) {
			if (Edit2->Text.Length() < 1) {
				error += Form10Lang[5]+"\r\n";
				good = false;
			};
		}
		else {
			if (RichEdit1->Lines->Count < 1) {
				error += Form10Lang[6]+"\r\n";
				good = false;
			};
		};
		int comp = 0;
		for (int i = 0; i < ListBox1->Items->Count; i++) {
			if (ListBox1->Items->operator[](i).Compare(Edit1->Text) == 0) {
				comp++;
			};
		};
		if (comp < 1) {
			good = false;
			error += Form10Lang[7]+"\r\n";
		};

		if (good == false) {
			ShowMessage(error);
		}
		else {
			TStringList *temp = new TStringList;
			if (RadioButton3->Checked == true) {
				temp->LoadFromFile(Edit2->Text);
				temp->SaveToFile
					(ExtractFileDir(ParamStr(0))
					+ "\\Categories\\" + Form1->companies
					[indexCompany] + "\\Macros\\" + Edit1->Text,TEncoding::Unicode);
			}
			else {
				temp->Text=RichEdit1->Lines->Text;
				temp->SaveToFile(ExtractFileDir(ParamStr(0))
					+ "\\Categories\\" + Form1->companies
					[indexCompany] + "\\Macros\\" + Edit1->Text,TEncoding::Unicode);
			};
			FormShow(Form10);
			delete temp;
		};
	};
}
//---------------------------------------------------------------------------

void __fastcall TForm10::SpeedButton4Click(TObject *Sender)
{
	if (ListBox1->ItemIndex >= 0) {
		if (RadioButton2->Checked == true) {
			DeleteFile(ExtractFileDir(ParamStr(0))
				+ "\\Categories\\" + Form1->companies[indexCompany]
				+ "\\Macros\\" + ListBox1->Items->operator[]
				(ListBox1->ItemIndex));
		};
		FormShow(Form10);
	};
}
//---------------------------------------------------------------------------

void __fastcall TForm10::SpeedButton5Click(TObject *Sender)
{
	RichEdit1->Clear();
}
//---------------------------------------------------------------------------

void __fastcall TForm10::ListBox1DblClick(TObject *Sender)
{
	if (ListBox1->ItemIndex >= 0) {
	   if (RadioButton2->Checked == false) {
			if(Form1->PageControl2->ActivePageIndex==0){
			  Form1->SynEdit1->SelText= Form1->SynCompletionProposal1->InsertList->operator [](ListBox1->ItemIndex);
			};
			if(Form1->PageControl2->ActivePageIndex==1){
			  Form1->SynEdit2->SelText=Form1->SynCompletionProposal1->InsertList->operator [](ListBox1->ItemIndex);
			};
		} else {
			if(Form1->PageControl2->ActivePageIndex==0){
			  Form1->SynEdit1->SelText="{%USER_"+ListBox1->Items->operator [](ListBox1->ItemIndex) + "(1;1)%}";
			};
			if(Form1->PageControl2->ActivePageIndex==1){
			  Form1->SynEdit2->SelText="{%USER_"+ListBox1->Items->operator [](ListBox1->ItemIndex) + "(1;1)%}";
			};
		};
  };
}
//---------------------------------------------------------------------------

void __fastcall TForm10::RichEdit1Change(TObject *Sender)
{
	Label2->Caption=Form10Lang[8]+": "+IntToStr(RichEdit1->Lines->Count);
}
//---------------------------------------------------------------------------

void __fastcall TForm10::SpeedButton6Click(TObject *Sender)
{
	Form17->indexCompany=indexCompany;
	Form17->Show();
}
//---------------------------------------------------------------------------

void __fastcall TForm10::CheckBox1Click(TObject *Sender)
{
	if (Form1->nowIndexCompany >= 0)
		Form1->Ini->WriteBool("Form10", "CheckBox1", CheckBox1->Checked);
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

