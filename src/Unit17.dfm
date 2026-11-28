object Form17: TForm17
  Left = 0
  Top = 0
  BorderStyle = bsDialog
  Caption = #1050#1086#1087#1080#1088#1086#1074#1072#1085#1080#1077' '#1084#1072#1082#1088#1086#1089#1086#1074' '#1074' '#1082#1072#1084#1087#1072#1085#1080#1080
  ClientHeight = 300
  ClientWidth = 378
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  OldCreateOrder = False
  Position = poScreenCenter
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 13
  object Label1: TLabel
    Left = 8
    Top = 8
    Width = 91
    Height = 13
    Caption = #1059#1082#1072#1078#1080#1090#1077' '#1084#1072#1082#1088#1086#1089#1099
  end
  object Label2: TLabel
    Left = 193
    Top = 8
    Width = 96
    Height = 13
    Caption = #1059#1082#1072#1078#1080#1090#1077' '#1082#1072#1084#1087#1072#1085#1080#1080
  end
  object SpeedButton1: TSpeedButton
    Left = 193
    Top = 271
    Width = 177
    Height = 22
    Caption = #1050#1086#1087#1080#1088#1086#1074#1072#1090#1100
    OnClick = SpeedButton1Click
  end
  object CheckListBox1: TCheckListBox
    Left = 8
    Top = 27
    Width = 177
    Height = 238
    ItemHeight = 13
    TabOrder = 0
  end
  object CheckListBox2: TCheckListBox
    Left = 193
    Top = 27
    Width = 177
    Height = 238
    ItemHeight = 13
    TabOrder = 1
  end
  object ComboBox1: TComboBox
    Left = 8
    Top = 271
    Width = 177
    Height = 21
    Style = csDropDownList
    TabOrder = 2
    OnChange = ComboBox1Change
  end
end
