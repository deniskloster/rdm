object Form4: TForm4
  Left = 0
  Top = 0
  BorderStyle = bsDialog
  Caption = #1057#1086#1079#1076#1072#1090#1100' '#1082#1072#1084#1087#1072#1085#1080#1102
  ClientHeight = 268
  ClientWidth = 298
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
    Width = 109
    Height = 13
    Caption = #1042#1099#1073#1077#1088#1080#1090#1077' '#1082#1072#1090#1077#1075#1086#1088#1080#1102
  end
  object Label2: TLabel
    Left = 144
    Top = 31
    Width = 124
    Height = 13
    Caption = #1053#1072#1080#1084#1077#1085#1086#1074#1072#1085#1080#1077' '#1082#1072#1084#1087#1072#1085#1080#1080
  end
  object Label3: TLabel
    Left = 144
    Top = 77
    Width = 99
    Height = 13
    Caption = #1048#1089#1093#1086#1076#1085#1072#1103' '#1082#1072#1084#1087#1072#1085#1080#1103
    Enabled = False
  end
  object SpeedButton1: TSpeedButton
    Left = 144
    Top = 239
    Width = 145
    Height = 22
    Caption = #1044#1086#1073#1072#1074#1080#1090#1100
    OnClick = SpeedButton1Click
  end
  object ListBox1: TListBox
    Left = 8
    Top = 27
    Width = 121
    Height = 234
    ItemHeight = 13
    TabOrder = 0
    OnClick = ListBox1Click
  end
  object RadioButton1: TRadioButton
    Left = 144
    Top = 8
    Width = 57
    Height = 17
    Caption = #1053#1086#1074#1072#1103
    Checked = True
    TabOrder = 1
    TabStop = True
    OnClick = RadioButton1Click
  end
  object RadioButton2: TRadioButton
    Left = 207
    Top = 8
    Width = 58
    Height = 17
    Caption = #1050#1086#1087#1080#1103
    TabOrder = 2
    OnClick = RadioButton2Click
  end
  object Edit1: TEdit
    Left = 144
    Top = 50
    Width = 145
    Height = 21
    TabOrder = 3
  end
  object ListBox2: TListBox
    Left = 144
    Top = 96
    Width = 145
    Height = 137
    ItemHeight = 13
    TabOrder = 4
  end
end
