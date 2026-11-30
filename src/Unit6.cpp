// ---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Unit6.h"
#include "Lang.h"
#include "Unit1.h"
#include <IniFiles.hpp>
// ---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm6 *Form6;
TStringList *temp;

// ---------------------------------------------------------------------------
__fastcall TForm6::TForm6(TComponent* Owner) : TForm(Owner) {
	temp = new TStringList;
}

// ---------------------------------------------------------------------------
void __fastcall TForm6::FormShow(TObject *Sender) {
	try{
		temp->LoadFromFile(Path);
	} catch(...) {
        //
    }
	RichEdit1->Text = temp->Text;
	Label2->Caption=IntToStr(RichEdit1->Lines->Count);
	if(Form6->Tag == 1) {
		CheckListBox1->Clear();
		CheckListBox1->Items->Append(tr("Удалить аккаунт"));
		String pp = Path;
		pp.Delete(pp.Length()-3,4);
		String t;
		try{
			temp->LoadFromFile(pp + "\\Options.txt");
			t = temp->operator [](0);
			for(int i=0;i<t.Length();i++) {
				if(t.SubString(i+1,1).Compare("1")==0) {
					CheckListBox1->Checked[i] = true;
				} else {
					CheckListBox1->Checked[i] = false;
				}
			}
		} catch(...) {
			//
		}
		Label3->Visible = true;
    	CheckListBox1->Visible = true;
	} else {
        Label3->Visible = false;
		CheckListBox1->Visible = false;
    }
}

// ---------------------------------------------------------------------------
void __fastcall TForm6::SpeedButton2Click(TObject *Sender) {
	temp->LoadFromFile(Path);
	RichEdit1->Text = temp->Text;
    String pp = Path;
    pp.Delete(pp.Length()-3,4);
    String t;
    try{
    	temp->LoadFromFile(pp + "\\Options.txt");
        t = temp->operator [](0);
        for(int i=0;i<t.Length();i++) {
        	if(t.SubString(i+1,1).Compare("1")==0) {
                CheckListBox1->Checked[i] = true;
            } else {
                CheckListBox1->Checked[i] = false;
            }
        }
    } catch(...) {
        //
    }
}
// ---------------------------------------------------------------------------

void __fastcall TForm6::SpeedButton1Click(TObject *Sender) {
	temp->Text = RichEdit1->Text;
	temp->SaveToFile(Path, TEncoding::Unicode);
	// Filter options only for a filter (Tag 1); the MX list (Tag 0) used to
	// leave a stray Options\Mxs\Options.txt folder.
	if (Form6->Tag == 1) {
		String pp = Path;
		pp.Delete(pp.Length()-3,4);
		if(DirectoryExists(pp) == false) {
			CreateDir(pp);
		}
		String t = "";
		for(int i=0;i<CheckListBox1->Items->Count;i++) {
			if(CheckListBox1->Checked[i]==false) {
				t += "0";
			} else {
				t += "1";
			}
		}
		temp->Text = t;
		temp->SaveToFile(pp + "\\Options.txt");
	}
	// The window is not modal: reload the form only if this campaign is shown.
	if (indexCompany == Form1->nowIndexCompany)
		Form1->LoadVCL(indexCompany);
	Form6->Close();
}

// ---------------------------------------------------------------------------
void __fastcall TForm6::SpeedButton3Click(TObject *Sender) {
	OpenDialog1->Execute();
}
// ---------------------------------------------------------------------------

void __fastcall TForm6::OpenDialog1CanClose(TObject *Sender, bool &CanClose) {
	RichEdit1->Lines->LoadFromFile(OpenDialog1->FileName,TEncoding::UTF8 );
	temp->Text = RichEdit1->Lines->Text;
}
// ---------------------------------------------------------------------------

void __fastcall TForm6::CheckBox1Click(TObject *Sender) {
	if (CheckBox1->Checked == true) {
		RichEdit1->WordWrap = true;
	}
	else {
		RichEdit1->WordWrap = false;
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm6::RichEdit1Change(TObject *Sender)
{
	Label2->Caption=IntToStr(RichEdit1->Lines->Count);
}
//---------------------------------------------------------------------------

void __fastcall TForm6::CheckListBox1ClickCheck(TObject *Sender)
{
	TStringList *temp = new TStringList;
	if(CheckListBox1->Checked[0]==true) {
		temp->Text = "1";
		temp->SaveToFile(ExtractFileDir(ParamStr(0)) + "\\Categories\\" + Form1->companies[indexCompany] +"\\Filters\\" +Form6->nameFilter + "\\Options.txt");
	} else {
		temp->Text = "0";
		temp->SaveToFile(ExtractFileDir(ParamStr(0)) + "\\Categories\\" + Form1->companies[indexCompany] +"\\Filters\\" +Form6->nameFilter + "\\Options.txt");
    }
	delete temp;
}
//---------------------------------------------------------------------------

