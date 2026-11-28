// ---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Unit11.h"
#include "Unit1.h"
#include "Unit25.h"
// ---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm11 *Form11;

bool GetAppVersion(char* FileName, int* VerInfo) {
	if (FileExists(FileName, true) == false) {
		return false;
	}
	DWORD FSize = GetFileVersionInfoSize(FileName, NULL);
	if (FSize == 0) {
		return false;
	}
	LPVOID pBlock = (char*)malloc(FSize);
	GetFileVersionInfo(FileName, NULL, FSize, pBlock);
	LPVOID MS;
	UINT LS;
	try {
		VerQueryValue(pBlock, "\\", &MS, &LS);
	}
	catch (...) {
		free(pBlock);
		return false;
	}
	VS_FIXEDFILEINFO FixedFileInfo;
	memmove(&FixedFileInfo, MS, LS);
	free(pBlock);

	DWORD FileVersionMS = FixedFileInfo.dwFileVersionMS;
	DWORD FileVersionLS = FixedFileInfo.dwFileVersionLS;

	VerInfo[0] = HIWORD(FileVersionMS);
	VerInfo[1] = LOWORD(FileVersionMS);
	VerInfo[2] = HIWORD(FileVersionLS);
	VerInfo[3] = LOWORD(FileVersionLS);

	return true;
}

int LoadProfiles() {
	if(Form11->ComboBox1->ItemIndex >= 0) {
		TStringList *temp = new TStringList;
		try{
			temp->LoadFromFile(ExtractFileDir(ParamStr(0))+"\\Profiles\\" + Form11->ComboBox1->Items->operator [](Form11->ComboBox1->ItemIndex));
			temp->SaveToFile(ExtractFileDir(ParamStr(0)) + "\\Categories\\Categories.txt");
		} catch(Exception *ex) {
			ShowMessage(ex->Message);
		}
		delete temp;
	}
	return 0;
}

// ---------------------------------------------------------------------------
__fastcall TForm11::TForm11(TComponent* Owner) : TForm(Owner) {
	int ApplicationVersion[4] = {0, 0, 0, 0};

	if (GetAppVersion(AnsiString(Application->ExeName).c_str(),
		ApplicationVersion)) {
		Version = "";
		Version += IntToStr(ApplicationVersion[0]);
		Version += ".";
		Version += IntToStr(ApplicationVersion[1]);
		Version += ".";
		Version += IntToStr(ApplicationVersion[2]);
		Version += ".";
		Version += IntToStr(ApplicationVersion[3]);
	}
	else {
		Version = "0.0.0.0";
	}

	ini = new TIniFile(ExtractFileDir(ParamStr(0)) + "\\Options.ini");
}

// ---------------------------------------------------------------------------
void __fastcall TForm11::SpeedButton1Click(TObject *Sender) {
	LoadProfiles();
	Form11->Hide();
	Application->CreateForm(__classid(TForm1), &Form1);
	Form1->Show();
	Form1->Timer1->Enabled = true;
	Form1->DateTimer->Enabled = true;
}
// ---------------------------------------------------------------------------

int TForm11::LoadProfilesList() {
	Form11->ComboBox1->Items->Clear();
	if (FileExists(ExtractFileDir(ParamStr(0)) + "\\Categories\\Categories.txt")
		== false) {
		Form11->ComboBox1->Enabled = false;
	}
	else {
		Form11->ComboBox1->Enabled = true;
		TSearchRec Search;
		AnsiString Path = ExtractFileDir(ParamStr(0)) + "\\Profiles";
		if (FindFirst(Path + "\\*", faDirectory, Search) == 0) {
			do {
				if (Search.Name == "." || Search.Name == "..")
					continue;
				Form11->ComboBox1->Items->Append(Search.Name);
			}
			while (FindNext(Search) == 0);
			FindClose(Search);
		};
		if(Form11->ComboBox1->Items->Count == 0) {
			TStringList *temp = new TStringList;
			temp->LoadFromFile(ExtractFileDir(ParamStr(0)) + "\\Categories\\Categories.txt");
			temp->SaveToFile(ExtractFileDir(ParamStr(0)) + "\\Profiles\\Profile1");
			delete temp;
			Form11->ComboBox1->Items->Append("Profile1");
		}
		Form11->ComboBox1->ItemIndex = Form11->ini->ReadInteger("ComboBox","1",0);
	}
	return 0;
}

void __fastcall TForm11::FormCreate(TObject *Sender) {
	ComboBox1->Clear();
	if (DirectoryExists(ExtractFileDir(ParamStr(0)) + "\\Profiles") == false) {
		CreateDir(ExtractFileDir(ParamStr(0)) + "\\Profiles");
	}
	LoadProfilesList();
}
// ---------------------------------------------------------------------------
void __fastcall TForm11::ComboBox1Select(TObject *Sender)
{
	Form11->ini->WriteInteger("ComboBox","1",ComboBox1->ItemIndex);
}
//---------------------------------------------------------------------------

void __fastcall TForm11::SpeedButton3Click(TObject *Sender)
{
	Form25->Show();
}
//---------------------------------------------------------------------------
