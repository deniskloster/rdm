//---------------------------------------------------------------------------

#ifndef Unit25H
#define Unit25H
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.CategoryButtons.hpp>
#include <Vcl.ButtonGroup.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.Buttons.hpp>
//---------------------------------------------------------------------------
class TForm25 : public TForm
{
__published:	// IDE-managed Components
	TGroupBox *GroupBox1;
	TListBox *ListBox1;
	TGroupBox *GroupBox2;
	TCategoryButtons *CategoryButtons1;
	TPanel *Panel1;
	TSpeedButton *SpeedButton7;
	TSpeedButton *SpeedButton2;
	TLabeledEdit *LabeledEdit3;
	TLabeledEdit *LabeledEdit1;
	TSpeedButton *SpeedButton3;
	TSpeedButton *SpeedButton6;
	TSpeedButton *SpeedButton4;
	TSpeedButton *SpeedButton5;
	TSpeedButton *SpeedButton1;
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall FormShow(TObject *Sender);
	void __fastcall ListBox1Click(TObject *Sender);
	void __fastcall CategoryButtons1CancelEdit(TObject *Sender, TBaseItem * const Item);
	void __fastcall SpeedButton7Click(TObject *Sender);
	void __fastcall CategoryButtons1Click(TObject *Sender);
	void __fastcall SpeedButton6Click(TObject *Sender);
	void __fastcall SpeedButton3Click(TObject *Sender);
	void __fastcall SpeedButton5Click(TObject *Sender);
	void __fastcall SpeedButton2Click(TObject *Sender);
	void __fastcall SpeedButton4Click(TObject *Sender);
	void __fastcall SpeedButton1Click(TObject *Sender);




private:	// User declarations
public:		// User declarations
	__fastcall TForm25(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TForm25 *Form25;
//---------------------------------------------------------------------------
#endif
