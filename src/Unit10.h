//---------------------------------------------------------------------------
// The "Macros" window (3.8): system macros with a constructor, live samples
// and Insert/Replace into the letter or header editor; the campaign boundary
// format and encodings; the user macros of the campaign. Built in code.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
//---------------------------------------------------------------------------
#ifndef Unit10H
#define Unit10H
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Dialogs.hpp>
#include <string>
#include <vector>
#include "SynEdit.hpp"
//---------------------------------------------------------------------------
class TForm10 : public TForm
{
__published:	// IDE-managed Components
	void __fastcall FormShow(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall FormActivate(TObject *Sender);
	void __fastcall FormDestroy(TObject *Sender);
public:		// User declarations
	__fastcall TForm10(TComponent* Owner);
	int indexCompany;          // kept for /uishots; the window follows Form1
	bool AutoConfirm;          // /uishots: questions answer "yes", no messages

	// target: 0 the letter (SynEdit1), 1 the header (SynEdit2).
	void OpenFor(int target);
	// After Form1 shows another campaign (LoadVCL done).
	void CampaignChanged();
	void RefreshTexts();
	void ApplyTheme();
	// Reads the selection of the target editor: one known macro -> it is
	// shown and Insert becomes Replace.
	void CheckSelection(bool force = false);

	// system macros (also for /uishots)
	bool SelectMacro(const String &name);
	void SetParam(const String &id, const String &value);
	String Code();
	String Samples();
	bool ReplaceMode();
	void SetTarget(int target);

	// user macros
	bool UserDirty();
	// Unsaved user macro -> "save?" (AutoConfirm: yes); then it is saved or
	// its saved text is back.
	// forced = the switch cannot be stopped (campaign change, program exit).
	// false: the save failed and the edit stays (only when not forced).
	bool UserBeforeSwitch(bool forced = true);
	bool CreateUserMacro(const String &name, const String &text);
	bool SelectUserMacro(const String &name);
	// Reads the user macro files again (keeps the shown one).
	void RefreshUserList();
	void ShowGetResult(int request, const String &text);
	// Writes the window place to Options.ini [View] MacrosBounds (on close,
	// and by Form1 when RDM closes with the window open).
	void SavePlace();

	TPageControl *Pages;
	TTabSheet *SystemTab, *UserTab;
	TEdit *Search, *CodeEdit;
	TListBox *List;
	TLabel *Title, *Desc, *ErrorText, *CodeLabel, *SampleLabel, *TargetLabel;
	TPanel *ParamPanel, *SettingsPanel;
	TComboBox *BoundaryBox;
	TLabel *BoundaryLabel, *TemplateLabel, *BoundaryHint, *BoundaryWarn,
		*EncodingLabel, *EncodingHint;
	TMemo *SampleMemo;
	TButton *MoreBtn, *GetBtn, *InsertBtn, *CopyBtn, *CloseBtn;
	TRadioButton *ToBody, *ToHeader;

	TListBox *UserList;
	TButton *NewBtn, *FileBtn, *DeleteBtn, *CopyToBtn, *SaveBtn, *RevertBtn;
	TLabel *NameLabel, *LinesLabel, *ModeLabel, *RepeatLabel, *UserCodeLabel,
		*UserSampleLabel, *RunningLabel;
	TEdit *NameEdit, *RepeatEdit, *UserCodeEdit;
	TComboBox *ModeBox;
	Synedit::TSynEdit *UserEditor;
	TMemo *UserSampleMemo;
	TCheckBox *MemoryBox;
	TOpenDialog *OpenDialog;

	void __fastcall InsertClick(TObject *Sender);
	void __fastcall CopyClick(TObject *Sender);
	void __fastcall SaveUserClick(TObject *Sender);
	void __fastcall DeleteUserClick(TObject *Sender);
	void __fastcall NewUserClick(TObject *Sender);
	void __fastcall FileUserClick(TObject *Sender);
	void __fastcall CopyToClick(TObject *Sender);
	void __fastcall RevertUserClick(TObject *Sender);
	void __fastcall MoreClick(TObject *Sender);
	void __fastcall GetClick(TObject *Sender);
	void __fastcall BoundaryBoxChange(TObject *Sender);

private:	// User declarations
	int target_;
	int current_;                       // catalog index shown, -1 none
	std::vector<TControl *> params_;    // one input per catalog param
	std::vector<TControl *> paramDeco_; // labels of the param rows
	bool building_;
	bool replace_;                      // Insert replaces the selection
	bool replaceUser_;
	String replaceInner_;               // pair: text between OPEN and CLOSE
	String lastSelection_;              // target:start:text last read
	String campaign_;                   // the campaign of the user list
	String userSaved_, userSavedName_;
	bool userLoading_;
	bool placed_;
	bool textsDone_;
	TStringList *userNames_;
	// controls of Form1 shown here (Task 5) and where they came from
	TWinControl *homeParent_;
	TNotifyEvent edit11Change_;

	void BuildList();
	int ItemMacro(int item);
	void ShowMacro(int index, const std::vector<std::wstring> *values);
	void ClearParams();
	std::vector<std::wstring> ReadParams();
	void Rebuild();
	void RefreshSamples();
	void UpdateSettings();
	void UpdateButtons();
	void InsertText(const String &code, const String &close, bool lineStart);
	bool TemplateSelected();
	Synedit::TSynEdit *TargetEditor();
	bool Confirm(const String &text);
	void Message(const String &text);
	bool IsRunning();
	String CampaignName();
	String MacrosDir();
	void LoadUserList(const String &select);
	void LoadUser(const String &name);
	bool SaveUser();
	void RefreshUserCode();
	void PlaceWindow();
	void LayoutWidths();
	void __fastcall FormResize(TObject *Sender);
	void __fastcall ListDrawItem(TWinControl *Control, int Index,
		const TRect &Rect, TOwnerDrawState State);
	void __fastcall ListClick(TObject *Sender);
	void __fastcall ListKeyDown(TObject *Sender, WORD &Key, TShiftState Shift);
	void __fastcall SearchChange(TObject *Sender);
	void __fastcall ParamChange(TObject *Sender);
	void __fastcall TargetClick(TObject *Sender);
	void __fastcall CloseClick(TObject *Sender);
	void __fastcall PagesChange(TObject *Sender);
	void __fastcall UserListClick(TObject *Sender);
	void __fastcall UserEditChange(TObject *Sender);
	void __fastcall UserParamChange(TObject *Sender);
	void __fastcall MemoryClick(TObject *Sender);
	void __fastcall Edit11Changed(TObject *Sender);
};
//---------------------------------------------------------------------------
extern PACKAGE TForm10 *Form10;
// GET checks whose result came back to the main thread (with or without the
// window).
int MacrosGetChecksDone();
// 1.0.9: texts of the catalog for the right-click menu of the editors.
String MacroGroupText(int group);
String MacroTitleText(const std::string &name);
//---------------------------------------------------------------------------
#endif
