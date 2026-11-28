//---------------------------------------------------------------------------

#ifndef Unit1H
#define Unit1H
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Grids.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.CheckLst.hpp>
#include <IniFiles.hpp>
#include <Vcl.Menus.hpp>
#include <Vcl.Dialogs.hpp>
#include <Vcl.ImgList.hpp>
#include <IdBaseComponent.hpp>

#include <IdCoder.hpp>
#include <IdCoder3to4.hpp>
#include <IdCoderMIME.hpp>
#include "SynCompletionProposal.hpp"
#include "SynEdit.hpp"
#include "SynEditHighlighter.hpp"
#include "SynHighlighterGeneral.hpp"
#include "SynHighlighterHtml.hpp"
#include "SynHighlighterMulti.hpp"

//---------------------------------------------------------------------------
class TForm1 : public TForm
{
__published:	// IDE-managed Components
	TPanel *Panel1;
	TPanel *Panel2;
	TStringGrid *StringGrid1;
	TTreeView *TreeView1;
	TSpeedButton *SpeedButton1;
	TSpeedButton *SpeedButton46;
	TSpeedButton *SpeedButton60;
	TPanel *Panel3;
	TPanel *Panel4;
	TPageControl *PageControl2;
	TTabSheet *TabSheet1;
	TTabSheet *TabSheet2;
	TTabSheet *TabSheet3;
	TTabSheet *TabSheet4;
	TTabSheet *TabSheet5;
	TSpeedButton *SpeedButton9;
	TSpeedButton *SpeedButton10;
	TSpeedButton *SpeedButton11;
	TSpeedButton *SpeedButton12;
	TComboBox *ComboBox4;
	TSpeedButton *SpeedButton18;
	TStatusBar *StatusBar1;
	TPanel *Panel5;
	TPanel *Panel6;
	TPanel *Panel7;
	TCheckListBox *CheckListBox1;
	TLabel *Label1;
	TComboBox *ComboBox1;
	TComboBox *ComboBox2;
	TComboBox *ComboBox3;
	TLabel *Label2;
	TLabel *Label3;
	TSpeedButton *SpeedButton4;
	TSpeedButton *SpeedButton5;
	TSpeedButton *SpeedButton6;
	TCheckBox *CheckBox1;
	TCheckBox *CheckBox2;
	TCheckBox *CheckBox3;
	TSpeedButton *SpeedButton7;
	TSpeedButton *SpeedButton8;
	TPanel *Panel8;
	TPanel *Panel9;
	TSpeedButton *SpeedButton15;
	TSpeedButton *SpeedButton16;
	TPanel *Panel10;
	TCheckListBox *CheckListBox2;
	TPanel *Panel11;
	TPageControl *PageControl1;
	TTabSheet *TabSheet6;
	TTabSheet *TabSheet7;
	TTabSheet *TabSheet30;
	TGroupBox *GroupBox20;
	TLabel *Label61;
	TEdit *Edit1;
	TEdit *Edit2;
	TLabel *Label33;
	TEdit *Edit8;
	TEdit *Edit39;
	TLabel *Label51;
	TCheckBox *CheckBox10;
	TComboBox *ComboBox5;
	TGroupBox *GroupBox12;
	TCheckBox *CheckBox12;
	TComboBox *ComboBox13;
	TSpeedButton *SpeedButton34;
	TGroupBox *GroupBox1;
	TCheckBox *CheckBox9;
	TLabel *Label10;
	TEdit *Edit6;
	TEdit *Edit7;
	TLabel *Label11;
	TPanel *Panel12;
	TLabel *Label72;
	TComboBox *ComboBox22;
	TSpeedButton *SpeedButton74;
	TCheckBox *CheckBox14;
	TGroupBox *GroupBox5;
	TGroupBox *GroupBox4;
	TPanel *Panel13;
	TPanel *Panel14;
	TRichEdit *RichEdit5;
	TPanel *Panel15;
	TPanel *Panel16;
	TRichEdit *RichEdit4;
	TRadioButton *RadioButton3;
	TRadioButton *RadioButton4;
	TRadioButton *RadioButton1;
	TRadioButton *RadioButton2;
	TSpeedButton *SpeedButton77;
	TSpeedButton *SpeedButton80;
	TSpeedButton *SpeedButton19;
	TSpeedButton *SpeedButton78;
	TSpeedButton *SpeedButton81;
	TCheckBox *CheckBox25;
	TSpeedButton *SpeedButton79;
	TEdit *Edit60;
	TLabel *Label32;
	TEdit *Edit59;
	TSpeedButton *SpeedButton75;
	TCheckBox *CheckBox21;
	TGroupBox *GroupBox8;
	TRichEdit *RichEdit8;
	TSpeedButton *SpeedButton76;
	TLabel *LabelDkimKeys;
	TComboBox *DkimKeyList;
	TSpeedButton *DkimDeleteBtn;
	TLabel *LabelDkimBits;
	TComboBox *DkimBits;
	TSpeedButton *DkimCheckBtn;
	TGroupBox *DmarcGroup;
	TLabel *LabelDmarcPolicy;
	TComboBox *DmarcPolicy;
	TLabel *LabelDmarcRua;
	TEdit *DmarcRua;
	TLabel *LabelDmarcPct;
	TEdit *DmarcPct;
	TCheckBox *DmarcStrict;
	TGroupBox *DkimDnsGroup;
	TMemo *DkimDnsMemo;
	TTabSheet *TabSheet9;
	TPanel *Panel17;
	TPanel *Panel18;
	TMemo *Memo1;
	TStringGrid *StringGrid2;
	TGroupBox *GroupBox17;
	TSpeedButton *SpeedButton26;
	TSpeedButton *SpeedButton27;
	TSpeedButton *SpeedButton29;
	TSpeedButton *SpeedButton28;
	TSpeedButton *SpeedButton36;
	TSpeedButton *SpeedButton57;
	TSpeedButton *SpeedButton56;
	TGroupBox *GroupBox18;
	TSpeedButton *SpeedButton31;
	TSpeedButton *SpeedButton30;
	TSpeedButton *SpeedButton66;
	TCheckBox *CheckBox24;
	TGroupBox *GroupBox25;
	TSpeedButton *SpeedButton59;
	TLabel *Label34;
	TEdit *Edit64;
	TPanel *Panel19;
	TLabel *Label36;
	TLabel *Label46;
	TEdit *Edit12;
	TStringGrid *StringGrid4;
	TSpeedButton *SpeedButton65;
	TSpeedButton *SpeedButton33;
	TGroupBox *GroupBox19;
	TSpeedButton *SpeedButton17;
	TEdit *Edit36;
	TSpeedButton *SpeedButton39;
	TSpeedButton *SpeedButton49;
	TSpeedButton *SpeedButton32;
	TSpeedButton *SpeedButton38;
	TCheckBox *CheckBox15;
	TEdit *Edit33;
	TSpeedButton *SpeedButton40;
	TProgressBar *ProgressBar1;
	TGroupBox *GroupBox10;
	TLabel *Label80;
	TSpeedButton *SpeedButton84;
	TPanel *Panel20;
	TPanel *Panel21;
	TMonthCalendar *MonthCalendar1;
	TLabel *Label39;
	TEdit *Edit37;
	TLabel *Label40;
	TEdit *Edit38;
	TSpeedButton *SpeedButton50;
	TSpeedButton *SpeedButton47;
	TSpeedButton *SpeedButton48;
	TStringGrid *DateBaseTable;
	TPanel *Panel30;
	TStringGrid *StringGrid3;
	TRichEdit *RichEdit3;
	TPopupMenu *PopupMenu1;
	TMenuItem *N1;
	TMenuItem *N2;
	TMenuItem *N3;
	TMenuItem *N4;
	TMenuItem *N5;
	TMenuItem *N6;
	TSaveDialog *SaveDialog1;
	TOpenDialog *OpenBase;
	TTimer *Timer1;
	TOpenDialog *BlackListOpen;
	TPopupMenu *PopupMenu2;
	TMenuItem *N7;
	TMenuItem *N9;
	TOpenDialog *OpenAllBase;
	TOpenDialog *OpenUpdateBase;
	TPopupMenu *PopupAllBases;
	TMenuItem *N8;
	TTimer *DateTimer;
	TOpenDialog *OpenAuthAccount;
	TOpenDialog *OpenProxy;
	TPopupMenu *PopupMenuStat;
	TMenuItem *N10;
	TImageList *ImageList1;
	TRichEdit *LanguagesList;
	TRichEdit *SystemsMacros;
	TIdEncoderMIME *IdEncoderMIME1;
	TLabel *Label12;
	TLabel *Label13;
	TSynCompletionProposal *SynCompletionProposal1;
	TSynCompletionProposal *SynCompletionProposal2;
	TSynEdit *SynEdit1;
	TSynEdit *SynEdit2;
	TLabel *Label49;
	TSynGeneralSyn *SynGeneralSyn1;
	TSpeedButton *SpeedButton22;
	TOpenDialog *OpenDialog1;
	TPageControl *PageControl4;
	TTabSheet *TabSheet13;
	TRichEdit *RichEdit1;
	TIdDecoderMIME *IdDecoderMIME1;
	TSpeedButton *SpeedButton35;
	TLabel *Label42;
	TLabel *Label53;
	TEdit *Edit35;
	TLabel *Label7;
	TEdit *Edit5;
	TIdEncoderMIME *IdEncoderMIME2;
	TPopupMenu *PopupMenuSpeed;
	TMenuItem *N11;
	TMenuItem *N12;
	TGroupBox *GroupBox2;
	TSpeedButton *SpeedButton42;
	TSynMultiSyn *SynMultiSyn1;
	TSynHTMLSyn *SynHTMLSyn1;
	TRichEdit *RichEdit9;
	TTabSheet *TabSheet15;
	TPanel *Panel31;
	TLabel *Label77;
	TEdit *Edit11;
	TLabel *Label9;
	TComboBox *ComboBox7;
	TSpeedButton *SpeedButton43;
	TCheckBox *CheckBox5;
	TPanel *Panel32;
	TSpeedButton *SpeedButton2;
	TSpeedButton *SpeedButton3;
	TLabel *Label54;
	TEdit *Edit3;
	TPanel *Panel33;
	TSpeedButton *SpeedButton13;
	TSpeedButton *SpeedButton14;
	TLabel *Label55;
	TEdit *Edit4;
	void __fastcall SpeedButton1Click(TObject *Sender);
	void __fastcall SpeedButton46Click(TObject *Sender);
	void __fastcall SpeedButton60Click(TObject *Sender);
	void __fastcall RichEdit5Change(TObject *Sender);
	void __fastcall RichEdit4Change(TObject *Sender);
	void __fastcall CheckListBox1Click(TObject *Sender);
	void __fastcall CheckListBox1ClickCheck(TObject *Sender);
	void __fastcall CheckListBox2Click(TObject *Sender);
	void __fastcall CheckListBox2ClickCheck(TObject *Sender);
	void __fastcall FormCreate(TObject *Sender);
	void __fastcall N3Click(TObject *Sender);
	void __fastcall N4Click(TObject *Sender);
	void __fastcall N5Click(TObject *Sender);
	void __fastcall N6Click(TObject *Sender);
	void __fastcall TreeView1Edited(TObject *Sender, TTreeNode *Node, UnicodeString &S);
	void __fastcall TreeView1Click(TObject *Sender);
	void __fastcall SpeedButton4Click(TObject *Sender);
	void __fastcall SpeedButton5Click(TObject *Sender);
	void __fastcall SpeedButton6Click(TObject *Sender);
	void __fastcall SpeedButton18Click(TObject *Sender);
	void __fastcall ComboBox1Select(TObject *Sender);
	void __fastcall ComboBox2Select(TObject *Sender);
	void __fastcall ComboBox3Select(TObject *Sender);
	void __fastcall ComboBox4Select(TObject *Sender);
	void __fastcall CheckBox1Click(TObject *Sender);
	void __fastcall CheckBox2Click(TObject *Sender);
	void __fastcall CheckBox3Click(TObject *Sender);
	void __fastcall Edit1Change(TObject *Sender);
	void __fastcall Edit2Change(TObject *Sender);
	void __fastcall Edit5Change(TObject *Sender);
	void __fastcall RadioButton1Click(TObject *Sender);
	void __fastcall RadioButton2Click(TObject *Sender);
	void __fastcall RadioButton3Click(TObject *Sender);
	void __fastcall RadioButton4Click(TObject *Sender);
	void __fastcall SpeedButton19Click(TObject *Sender);
	void __fastcall Edit8Change(TObject *Sender);
	void __fastcall Edit11Change(TObject *Sender);
	void __fastcall StringGrid2MouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift,
          int X, int Y);
	void __fastcall SpeedButton27Click(TObject *Sender);
	void __fastcall SpeedButton26Click(TObject *Sender);
	void __fastcall SpeedButton28Click(TObject *Sender);
	void __fastcall SpeedButton29Click(TObject *Sender);
	void __fastcall SpeedButton30Click(TObject *Sender);
	void __fastcall SaveDialog1CanClose(TObject *Sender, bool &CanClose);
	void __fastcall SpeedButton31Click(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall SpeedButton12Click(TObject *Sender);
	void __fastcall Edit12Change(TObject *Sender);
	void __fastcall OpenBaseCanClose(TObject *Sender, bool &CanClose);
	void __fastcall SpeedButton33Click(TObject *Sender);
	void __fastcall CheckBox12Click(TObject *Sender);
	void __fastcall ComboBox13Select(TObject *Sender);
	void __fastcall SpeedButton34Click(TObject *Sender);
	void __fastcall SpeedButton9Click(TObject *Sender);
	void __fastcall SpeedButton8Click(TObject *Sender);
	void __fastcall SpeedButton16Click(TObject *Sender);
	void __fastcall SpeedButton3Click(TObject *Sender);
	void __fastcall SpeedButton13Click(TObject *Sender);
	void __fastcall SpeedButton2Click(TObject *Sender);
	void __fastcall SpeedButton14Click(TObject *Sender);
	void __fastcall SpeedButton11Click(TObject *Sender);
	void __fastcall SpeedButton10Click(TObject *Sender);
	void __fastcall Timer1Timer(TObject *Sender);
	void __fastcall SpeedButton36Click(TObject *Sender);
	void __fastcall SpeedButton7Click(TObject *Sender);
	void __fastcall SpeedButton15Click(TObject *Sender);
	void __fastcall CheckBox14Click(TObject *Sender);
	void __fastcall CheckBox15Click(TObject *Sender);
	void __fastcall Edit33Change(TObject *Sender);
	void __fastcall SpeedButton38Click(TObject *Sender);
	void __fastcall BlackListOpenCanClose(TObject *Sender, bool &CanClose);
	void __fastcall SpeedButton32Click(TObject *Sender);
	void __fastcall SpeedButton40Click(TObject *Sender);
	void __fastcall FormShow(TObject *Sender);
	void __fastcall Edit36Change(TObject *Sender);
	void __fastcall SpeedButton17Click(TObject *Sender);
	void __fastcall SpeedButton39Click(TObject *Sender);
	void __fastcall SpeedButton47Click(TObject *Sender);
	void __fastcall SpeedButton48Click(TObject *Sender);
	void __fastcall SpeedButton49Click(TObject *Sender);
	void __fastcall MonthCalendar1Click(TObject *Sender);
	void __fastcall Edit37Change(TObject *Sender);
	void __fastcall Edit38Change(TObject *Sender);
	void __fastcall SpeedButton50Click(TObject *Sender);
	void __fastcall N7Click(TObject *Sender);
	void __fastcall SpeedButton51Click(TObject *Sender);
	void __fastcall DateTimerTimer(TObject *Sender);
	void __fastcall StringGrid4DblClick(TObject *Sender);
	void __fastcall N9Click(TObject *Sender);
	void __fastcall Edit39Change(TObject *Sender);
	void __fastcall SpeedButton56Click(TObject *Sender);
	void __fastcall SpeedButton57Click(TObject *Sender);
	void __fastcall SpeedButton59Click(TObject *Sender);
	void __fastcall SpeedButton65Click(TObject *Sender);
	void __fastcall SpeedButton66Click(TObject *Sender);
	void __fastcall IdMessage1InitializeISO(System::WideChar &VHeaderEncoding, UnicodeString &VCharSet);
	void __fastcall CheckBox24Click(TObject *Sender);
	void __fastcall SpeedButton74Click(TObject *Sender);
	void __fastcall SpeedButton75Click(TObject *Sender);
	void __fastcall SpeedButton77Click(TObject *Sender);
	void __fastcall OpenAuthAccountCanClose(TObject *Sender, bool &CanClose);
	void __fastcall ComboBox22Select(TObject *Sender);
	void __fastcall CheckBox25Click(TObject *Sender);
	void __fastcall Edit60Change(TObject *Sender);
	void __fastcall SpeedButton78Click(TObject *Sender);
	void __fastcall OpenProxyCanClose(TObject *Sender, bool &CanClose);
	void __fastcall SpeedButton79Click(TObject *Sender);
	void __fastcall SpeedButton80Click(TObject *Sender);
	void __fastcall SpeedButton81Click(TObject *Sender);
	void __fastcall ComboBox22Change(TObject *Sender);
	void __fastcall Edit64Change(TObject *Sender);
	void __fastcall FormResize(TObject *Sender);
	void __fastcall FormCanResize(TObject *Sender, int &NewWidth, int &NewHeight, bool &Resize);
	void __fastcall CheckBox21Click(TObject *Sender);
	void __fastcall SpeedButton76Click(TObject *Sender);
	void __fastcall DkimKeyListSelect(TObject *Sender);
	void __fastcall DkimDeleteBtnClick(TObject *Sender);
	void __fastcall DkimCheckBtnClick(TObject *Sender);
	void __fastcall DkimFieldsChange(TObject *Sender);
	void __fastcall DmarcChange(TObject *Sender);
	void __fastcall N10Click(TObject *Sender);
	void __fastcall StringGrid3DrawCell(TObject *Sender, int ACol, int ARow, TRect &Rect,
          TGridDrawState State);
	void __fastcall SpeedButton84Click(TObject *Sender);
	void __fastcall Edit6Change(TObject *Sender);
	void __fastcall Edit7Change(TObject *Sender);
	void __fastcall CheckBox9Click(TObject *Sender);
	void __fastcall CheckBox10Click(TObject *Sender);
	void __fastcall SynEdit1Exit(TObject *Sender);
	void __fastcall SynEdit1Enter(TObject *Sender);
	void __fastcall SynEdit1Change(TObject *Sender);
	void __fastcall SynEdit2Enter(TObject *Sender);
	void __fastcall SynEdit2Exit(TObject *Sender);
	void __fastcall SynEdit2Change(TObject *Sender);
	void __fastcall ComboBox5Select(TObject *Sender);
	void __fastcall SpeedButton22Click(TObject *Sender);
	void __fastcall OpenDialog1CanClose(TObject *Sender, bool &CanClose);
	void __fastcall SpeedButton35Click(TObject *Sender);
	void __fastcall StringGrid3MouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift,
          int X, int Y);
	void __fastcall N11Click(TObject *Sender);
	void __fastcall N12Click(TObject *Sender);
	void __fastcall SpeedButton42Click(TObject *Sender);
	void __fastcall SpeedButton43Click(TObject *Sender);
	void __fastcall CheckBox5Click(TObject *Sender);
	void __fastcall ComboBox7Select(TObject *Sender);
	void __fastcall Edit3KeyPress(TObject *Sender, System::WideChar &Key);
	void __fastcall Edit4KeyPress(TObject *Sender, System::WideChar &Key);





private:	// User declarations
	bool dkimUiLoading;
	void RefreshDkimKeyList(const String &select);
	void UpdateDkimRecords();
	void LoadDmarcOptions();
	void SaveDmarcOptions();
public:		// User declarations
	__fastcall TForm1(TComponent* Owner);
	int nowIndexCompany;
	//TStringList *categories;
	int countCategories;
	String categories[500];
	//TStringList *companies;
	int countCompanies;
	//String BigBase[10000000];
	String Filters[50][100];
	String companies[200];

	int LiveThreadsInCompany[200];
	int CountThreadsInCompany[200];
	bool PauseCompany[200];
	TStringList *Logs[200];
	int CategoriesToCompanies();
	int CreateNewEmptyCompany(String path);
	int LoadListView();
	int ClearCategories();
	int LoadBases(int i);
	int LoadVCL(int i);
	int LoadMessages(int i);
	int LoadHeaders(int i);
	int LoadFilters(int i);
	int LoadCategories();
	int SaveCategories();
	int ClearCompanies();
	int InsertCategories(int i, String text);
	int DeleteCategories(int i);
	int MyCopyFiles(String dir1, String dir2);
	bool Test;
	bool Preview;

	int MyDeleteDir(String dir);

	TIniFile *Ini;
	String PathOfBase;

	typedef struct {
		int statSelect;
		int statSendSuccess;
		int statSendError;
		int statFullBaseCount;
		TDateTime statBeginTime;
		TDateTime statEndTime;
		TDateTime endDate;
		int TimeOut;
		int statThreadsCount;
		int statLifeThread[1000];
		int statMessageAllTime;
		bool StartCompany;
	}Stat;
	Stat StatCompany[200];
	typedef struct {
		TDateTime DateTime;
		int DateSucc;
		int DateErr;
	} DateStat;
	DateStat MyLittleDateStat[200];
	String SMTPServersArray[100000];
	int SMTPServersArrayCount;
	TStringList *FullBase[200];
	TStringList *SaveSendedList[200];
	TStringList *ErrorFilterList[200];
	String ErrorFilterListArray[200][10000];
	int ErrorFilterListArrayCount[200];
	int IncrementAllTime[200];
	String RecipientTest[200];
	int MaxCountFilters[200];
	TStringList *FilterOptions[200];
	bool sleepInThread[200];
	int sleepInThreadTime[200];
	TIniFile *ini;
};
//---------------------------------------------------------------------------
extern PACKAGE TForm1 *Form1;
//---------------------------------------------------------------------------
#endif
