// ---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Unit26.h"
#include "Lang.h"
#include "Theme.h"
#include "Unit1.h"
// ---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm26 *Form26;

// ---------------------------------------------------------------------------
__fastcall TForm26::TForm26(TComponent* Owner) : TForm(Owner) {
}

// ---------------------------------------------------------------------------

void __fastcall TForm26::FormShow(TObject *Sender) {
	ListBox1->Clear();
	AnsiString path = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
		nameCompany + "\\Logs";
	if (DirectoryExists(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
		nameCompany + "\\Logs", false) == false) {
		CreateDir(ExtractFileDir(ParamStr(0)) + "\\Categories\\" + nameCompany +
			"\\Logs");
	}
	TSearchRec Search;
	if (FindFirst(path + "\\*", faDirectory, Search) == 0) {
		do {
			if (Search.Name == "." || Search.Name == "..")
				continue;
			if (Search.FindData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
				// Если это папка
			}
			else {
				ListBox1->Items->Append(Search.Name);
			}
		}
		while (FindNext(Search) == 0);
	};
	FindClose(Search);
	StringGrid1->RowCount = 2;
	for (int i = 0; i < StringGrid1->ColCount; i++) {
		StringGrid1->Cells[i][1] = "";
	}
	TIniFile *ini = new TIniFile(ExtractFileDir(ParamStr(0)) + "\\Options.ini");
	StringGrid1->ColWidths[0] = ini->ReadInteger("Form26", "Col1", 24);
	StringGrid1->ColWidths[1] = ini->ReadInteger("Form26", "Col2", 64);
	StringGrid1->ColWidths[2] = ini->ReadInteger("Form26", "Col3", 64);
	StringGrid1->ColWidths[3] = ini->ReadInteger("Form26", "Col4", 64);
	StringGrid1->ColWidths[4] = ini->ReadInteger("Form26", "Col5", 64);
	StringGrid1->ColWidths[5] = ini->ReadInteger("Form26", "Col6", 64);
	StringGrid1->ColWidths[6] = ini->ReadInteger("Form26", "Col7", 128);
	delete ini;
	StringGrid1->Cells[0][0] = "№";
	StringGrid1->Cells[1][0] = tr("№ потока");
	StringGrid1->Cells[2][0] = tr("Время");
	StringGrid1->Cells[3][0] = tr("От кого");
	StringGrid1->Cells[4][0] = tr("Кому");
	StringGrid1->Cells[5][0] = tr("Прокси");
	StringGrid1->Cells[6][0] = tr("Статус");
}
// ---------------------------------------------------------------------------

void __fastcall TForm26::ListBox1Click(TObject *Sender) {
	if (ListBox1->ItemIndex >= 0) {
		String data[6];
		int index;
		int find;
		String t;
		TStringList *temp = new TStringList;
		temp->LoadFromFile(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
			nameCompany + "\\Logs\\" + ListBox1->Items->operator[]
			(ListBox1->ItemIndex));
		StringGrid1->RowCount = 2;
		for (int i = 0; i < StringGrid1->ColCount; i++) {
			StringGrid1->Cells[i][1] = "";
		}
		for (int i = 0; i < temp->Count; i++) {
			t = temp->operator[](i);
			index = 0;
			find = t.Pos(";");
			while (find > 0) {
				data[index++] = t.SubString(1, find - 1);
				t.Delete(1, find);
				find = t.Pos(";");
			}
			data[index++] = t;
			if (StringGrid1->Cells[0][StringGrid1->RowCount - 1].Length() > 0) {
				StringGrid1->RowCount++;
			}
			StringGrid1->Cells[0][StringGrid1->RowCount - 1] =
				IntToStr(StringGrid1->RowCount - 1);
			StringGrid1->Cells[1][StringGrid1->RowCount - 1] = data[0];
			StringGrid1->Cells[2][StringGrid1->RowCount - 1] = data[1];
			StringGrid1->Cells[3][StringGrid1->RowCount - 1] = data[2];
			StringGrid1->Cells[4][StringGrid1->RowCount - 1] = data[3];
			StringGrid1->Cells[5][StringGrid1->RowCount - 1] = data[4];
			StringGrid1->Cells[6][StringGrid1->RowCount - 1] = data[5];
			StringGrid1->Row = StringGrid1->RowCount - 1;
		}
		delete temp;
	}
}

// ---------------------------------------------------------------------------
void __fastcall TForm26::StringGrid1MouseUp(TObject *Sender,
	TMouseButton Button, TShiftState Shift, int X, int Y) {
	TIniFile *ini = new TIniFile(ExtractFileDir(ParamStr(0)) + "\\Options.ini");
	ini->WriteInteger("Form26", "Col1", StringGrid1->ColWidths[0]);
	ini->WriteInteger("Form26", "Col2", StringGrid1->ColWidths[1]);
	ini->WriteInteger("Form26", "Col3", StringGrid1->ColWidths[2]);
	ini->WriteInteger("Form26", "Col4", StringGrid1->ColWidths[3]);
	ini->WriteInteger("Form26", "Col5", StringGrid1->ColWidths[4]);
	ini->WriteInteger("Form26", "Col6", StringGrid1->ColWidths[5]);
	ini->WriteInteger("Form26", "Col7", StringGrid1->ColWidths[6]);
	delete ini;
}
// ---------------------------------------------------------------------------

void __fastcall TForm26::N1Click(TObject *Sender) {
	if (MessageDlg(tr("Вы уверены, что хотите удалить все журналы?"),
		mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0) == mrYes) {

		AnsiString path = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
			nameCompany + "\\Logs";
		if (DirectoryExists(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
			nameCompany + "\\Logs", false) == false) {
			CreateDir(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
				nameCompany + "\\Logs");
		}
		TSearchRec Search;
		if (FindFirst(path + "\\*", faDirectory, Search) == 0) {
			do {
				if (Search.Name == "." || Search.Name == "..")
					continue;
				if (Search.FindData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
				{
					// Если это папка
				}
				else {
					DeleteFile(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
						nameCompany + "\\Logs\\" + Search.Name);
				}
			}
			while (FindNext(Search) == 0);
		};
		FindClose(Search);
        Form26->FormShow(Form26);
	};
}
// ---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

void __fastcall TForm26::StringGrid1DrawCell(TObject *Sender, int ACol,
	int ARow, TRect &Rect, TGridDrawState State) {
	theme::DrawGridCell(StringGrid1, ACol, ARow, Rect, State, false);
}
// ---------------------------------------------------------------------------
