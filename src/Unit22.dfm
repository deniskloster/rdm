object Form22: TForm22
  Left = 0
  Top = 0
  BorderStyle = bsDialog
  Caption = #1058#1077#1089#1090#1086#1074#1099#1077' '#1103#1097#1080#1082#1080
  ClientHeight = 364
  ClientWidth = 228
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
  object Panel1: TPanel
    Left = 0
    Top = 0
    Width = 228
    Height = 153
    Align = alTop
    BevelOuter = bvNone
    TabOrder = 0
    object SpeedButton1: TSpeedButton
      Left = 8
      Top = 8
      Width = 73
      Height = 22
      Caption = #1057#1086#1093#1088#1072#1085#1080#1090#1100
      OnClick = SpeedButton1Click
    end
    object SpeedButton2: TSpeedButton
      Left = 87
      Top = 8
      Width = 58
      Height = 22
      Caption = #1054#1090#1084#1077#1085#1072
      OnClick = SpeedButton2Click
    end
    object SpeedButton3: TSpeedButton
      Left = 151
      Top = 10
      Width = 66
      Height = 22
      Caption = #1048#1079' '#1092#1072#1081#1083#1072
      OnClick = SpeedButton3Click
    end
    object Label1: TLabel
      Left = 8
      Top = 132
      Width = 96
      Height = 13
      Caption = #1050#1086#1083#1080#1095#1077#1089#1090#1074#1086' '#1089#1090#1088#1086#1082':'
    end
    object Edit1: TEdit
      Left = 8
      Top = 36
      Width = 73
      Height = 21
      TabOrder = 0
      OnChange = Edit1Change
    end
    object CheckBox1: TCheckBox
      Left = 87
      Top = 38
      Width = 97
      Height = 17
      Caption = #1048#1089#1087#1086#1083#1100#1079#1086#1074#1072#1090#1100
      TabOrder = 1
      OnClick = CheckBox1Click
    end
    object RadioButton1: TRadioButton
      Left = 8
      Top = 63
      Width = 113
      Height = 17
      Caption = #1055#1086#1089#1083#1077#1076#1086#1074#1072#1090#1077#1083#1100#1085#1086
      TabOrder = 2
      OnClick = RadioButton1Click
    end
    object RadioButton2: TRadioButton
      Left = 8
      Top = 86
      Width = 113
      Height = 17
      Caption = #1057#1083#1091#1095#1072#1081#1085#1086
      TabOrder = 3
      OnClick = RadioButton2Click
    end
    object RadioButton3: TRadioButton
      Left = 8
      Top = 109
      Width = 113
      Height = 17
      Caption = #1042#1099#1073#1088#1072#1085#1085#1099#1081
      TabOrder = 4
      OnClick = RadioButton3Click
    end
  end
  object RichEdit1: TRichEdit
    Left = 0
    Top = 153
    Width = 228
    Height = 211
    Align = alClient
    Font.Charset = RUSSIAN_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'Tahoma'
    Font.Style = []
    ParentFont = False
    ScrollBars = ssBoth
    TabOrder = 1
    Zoom = 100
    OnChange = RichEdit1Change
  end
  object OpenDialog1: TOpenDialog
    OnCanClose = OpenDialog1CanClose
    Left = 144
    Top = 96
  end
end
