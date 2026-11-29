object Form17: TForm17
  Left = 0
  Top = 0
  BorderStyle = bsDialog
  Caption = #1050#1086#1087#1080#1088#1086#1074#1072#1085#1080#1077' '#1084#1072#1082#1088#1086#1089#1086#1074' '#1074' '#1082#1072#1084#1087#1072#1085#1080#1080
  ClientHeight = 380
  ClientWidth = 500
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -12
  Font.Name = 'Segoe UI'
  Font.Style = []
  Position = poMainFormCenter
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 13
  object Label1: TLabel
    Left = 12
    Top = 12
    Caption = #1052#1072#1082#1088#1086#1089#1099
  end
  object Label2: TLabel
    Left = 256
    Top = 12
    Caption = #1042' '#1082#1072#1084#1087#1072#1085#1080#1080
  end
  object SpeedButton1: TButton
    Left = 368
    Top = 342
    Width = 120
    Height = 26
    Caption = #1050#1086#1087#1080#1088#1086#1074#1072#1090#1100
    OnClick = SpeedButton1Click
  end
  object CheckListBox1: TCheckListBox
    Left = 12
    Top = 32
    Width = 232
    Height = 298
    ItemHeight = 13
    TabOrder = 0
  end
  object CheckListBox2: TCheckListBox
    Left = 256
    Top = 32
    Width = 232
    Height = 298
    ItemHeight = 13
    TabOrder = 1
  end
  object ComboBox1: TComboBox
    Left = 12
    Top = 344
    Width = 232
    Height = 23
    Style = csDropDownList
    TabOrder = 2
    OnChange = ComboBox1Change
  end
end
