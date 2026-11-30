// ---------------------------------------------------------------------------
// LogPage (1.0.9) - the log of the "Log" tab: a list of the records of the
// campaign on screen (SendLog) with filters by kind, by error filter and by
// text, "follow new lines", "N of M"; once a second new records go into the
// list and every campaign's records go into the .tsv file of its run.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#ifndef LogPageH
#define LogPageH

#include <System.Classes.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Menus.hpp>
#include <Vcl.StdCtrls.hpp>
#include <vector>
#include "SendLog.h"

// The log of campaign i (0..199); any other index - the log of the program.
sendlog::Store &CampaignLog(int i);
// One record into the log of campaign i (any thread).
void LogEvent(int i, sendlog::Kind kind, int thread, const String &from,
	const String &recipient, const String &server, const String &via,
	const String &bucket, const String &text);
// The text of a kind for the list and the saved logs.
String LogKindText(sendlog::Kind kind);
// The .tsv file of the current run of campaign i, "" when there is none.
String RunLogPath(int i);

class TLogPage : public TComponent {
public:
	// parent: the tab panel; above: the panel the filter bar goes under.
	__fastcall TLogPage(TComponent *owner, TWinControl *parent,
		TControl *above);
	void ShowCampaign(int index);      // -1: none
	void Tick();                       // Timer1, once a second
	void WriteFiles();                 // the .tsv files of all campaigns now
	void RefreshTexts();
	void ApplyTheme();
	// The names of the error filters (the rows of the filter table).
	void SetBuckets(TStrings *names);
	void ClearCampaign();
	bool SaveShown(const String &file);
	// For /uishots and the filter table: 0 all, 1 sent, 2 errors,
	// 3 warnings, 4 messages.
	void SetKind(int index);
	void SetBucket(const String &name); // "" - any filter
	void SetSearch(const String &text);
	int Shown();
	int Kept();

	TPanel *Bar;
	TLabel *KindLabel, *BucketLabel, *CountLabel;
	TComboBox *KindBox, *BucketBox;
	TEdit *SearchEdit;
	TCheckBox *FollowBox;
	TListView *List;
	TPopupMenu *Popup;

private:
	int campaign_;
	std::vector<unsigned long long> view_;
	unsigned long long seen_;          // the next seq not looked at
	sendlog::Filter filter_;
	TTimer *searchTimer_;

	void Layout();
	void Rebuild();
	void AppendNew(bool scroll);
	void UpdateCount();
	void ReadFilter();
	void __fastcall ListData(TObject *Sender, TListItem *Item);
	void __fastcall ListDrawItem(TCustomListView *Sender, TListItem *Item,
		TCustomDrawState State, bool &DefaultDraw);
	void __fastcall ListDrawSubItem(TCustomListView *Sender, TListItem *Item,
		int SubItem, TCustomDrawState State, bool &DefaultDraw);
	void __fastcall FilterChange(TObject *Sender);
	void __fastcall SearchChange(TObject *Sender);
	void __fastcall SearchTimer(TObject *Sender);
	void __fastcall BarResize(TObject *Sender);
	void __fastcall CopyClick(TObject *Sender);
	void __fastcall ListKeyDown(TObject *Sender, WORD &Key, TShiftState Shift);
};

#endif
