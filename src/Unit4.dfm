object Form4: TForm4
  Left = 0
  Top = 0
  BorderStyle = bsDialog
  Caption = #1057#1086#1079#1076#1072#1090#1100' '#1082#1072#1084#1087#1072#1085#1080#1102
  ClientHeight = 340
  ClientWidth = 480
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
    Caption = #1050#1072#1090#1077#1075#1086#1088#1080#1103
  end
  object Label2: TLabel
    Left = 214
    Top = 42
    Caption = #1053#1072#1079#1074#1072#1085#1080#1077' '#1082#1072#1084#1087#1072#1085#1080#1080
  end
  object Label3: TLabel
    Left = 214
    Top = 96
    Caption = #1050#1086#1087#1080#1088#1086#1074#1072#1090#1100' '#1080#1079
    Enabled = False
  end
  object SpeedButton1: TButton
    Left = 352
    Top = 302
    Width = 116
    Height = 26
    Caption = #1057#1086#1079#1076#1072#1090#1100
    OnClick = SpeedButton1Click
  end
  object ListBox1: TListBox
    Left = 12
    Top = 32
    Width = 190
    Height = 258
    ItemHeight = 13
    TabOrder = 0
    OnClick = ListBox1Click
  end
  object RadioButton1: TRadioButton
    Left = 214
    Top = 12
    Width = 80
    Height = 17
    Caption = #1053#1086#1074#1072#1103
    Checked = True
    TabOrder = 1
    TabStop = True
    OnClick = RadioButton1Click
  end
  object RadioButton2: TRadioButton
    Left = 304
    Top = 12
    Width = 120
    Height = 17
    Caption = #1050#1086#1087#1080#1103' '#1082#1072#1084#1087#1072#1085#1080#1080
    TabOrder = 2
    OnClick = RadioButton2Click
  end
  object Edit1: TEdit
    Left = 214
    Top = 62
    Width = 254
    Height = 23
    TabOrder = 3
  end
  object ListBox2: TListBox
    Left = 214
    Top = 116
    Width = 254
    Height = 174
    ItemHeight = 13
    TabOrder = 4
  end
end
