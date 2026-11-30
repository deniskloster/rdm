//---------------------------------------------------------------------------

#ifndef Unit17H
#define Unit17H
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.CheckLst.hpp>
//---------------------------------------------------------------------------
class TForm17 : public TForm
{
__published:	// IDE-managed Components
	TLabel *Label1;
	TLabel *Label2;
	TCheckListBox *CheckListBox1;
	TCheckListBox *CheckListBox2;
	TComboBox *ComboBox1;
	TButton *SpeedButton1;
	void __fastcall FormShow(TObject *Sender);
	void __fastcall ComboBox1Change(TObject *Sender);
	void __fastcall SpeedButton1Click(TObject *Sender);
private:	// User declarations
	String checked_;
	void FillMacros();
public:		// User declarations
	__fastcall TForm17(TComponent* Owner);
	int indexCompany;
	bool AutoConfirm; // /uishots: no questions, same names are replaced
	// Shows the window for the campaign with checkedMacro already checked.
	void OpenFor(int company, const String &checkedMacro);
	// Copies the checked macros into the checked campaigns; files copied.
	int CopyChecked();
};
//---------------------------------------------------------------------------
extern PACKAGE TForm17 *Form17;
//---------------------------------------------------------------------------
#endif
