// ---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Unit26.h"
#include "Lang.h"
#include "Theme.h"
#include "Unit1.h"
#include "LogPage.h"
#include "SendLog.h"
#include <memory>
#include <string>
#include <vector>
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
	if (ListBox1->ItemIndex < 0)
		return;
	// 1.0.9: the .tsv files of 1.0.9 and the old ";" files through SendLog
	// (a reply with ";" wrote past data[6]); at most 100000 rows.
	String path = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
		nameCompany + "\\Logs\\" + ListBox1->Items->Strings[ListBox1->ItemIndex];
	std::vector<sendlog::Record> recs;
	const size_t kMax = 100000;
	if (ExtractFileExt(path).LowerCase() == ".tsv") {
		std::string data;
		try {
			std::unique_ptr<TFileStream> f(new TFileStream(path,
				fmOpenRead | fmShareDenyNone));
			data.resize((size_t)f->Size);
			if (!data.empty())
				f->ReadBuffer(&data[0], (int)data.size());
		}
		catch (Exception &) {
			return;
		}
		size_t start = 0;
		while (start < data.size() && recs.size() < kMax) {
			size_t nl = data.find('\n', start);
			sendlog::Record r;
			if (sendlog::FromTsv(data.substr(start, nl == std::string::npos ?
				std::string::npos : nl - start), r))
				recs.push_back(r);
			if (nl == std::string::npos)
				break;
			start = nl + 1;
		}
	}
	else {
		TStringList *lines = new TStringList;
		try {
			lines->LoadFromFile(path);
		}
		catch (...) {
		}
		for (int i = 0; i < lines->Count && recs.size() < kMax; i++) {
			sendlog::Record r;
			String line = lines->Strings[i];
			if (sendlog::FromOldLine(std::wstring(line.c_str(), line.Length()), r))
				recs.push_back(r);
		}
		delete lines;
	}
	StringGrid1->RowCount = recs.empty() ? 2 : (int)recs.size() + 1;
	for (int c = 0; c < StringGrid1->ColCount; c++)
		StringGrid1->Cells[c][1] = "";
	for (size_t k = 0; k < recs.size(); k++) {
		const sendlog::Record &r = recs[k];
		int row = (int)k + 1;
		StringGrid1->Cells[0][row] = IntToStr(row);
		StringGrid1->Cells[1][row] = r.thread > 0 ? IntToStr(r.thread) : String();
		StringGrid1->Cells[2][row] = FormatDateTime(r.time >= 1 ?
			"dd.mm.yyyy hh:nn:ss" : "hh:nn:ss", TDateTime(r.time));
		StringGrid1->Cells[3][row] = String(r.from.c_str());
		StringGrid1->Cells[4][row] = String(r.recipient.c_str());
		StringGrid1->Cells[5][row] = String(r.via.c_str());
		String status = LogKindText(r.kind);
		if (!r.text.empty())
			status += ": " + String(r.text.c_str());
		StringGrid1->Cells[6][row] = status;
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
