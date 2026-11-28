object Form16: TForm16
  Left = 0
  Top = 0
  BorderStyle = bsDialog
  Caption = #1040#1074#1090#1086#1089#1090#1086#1087
  ClientHeight = 303
  ClientWidth = 214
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
    AlignWithMargins = True
    Left = 10
    Top = 10
    Width = 194
    Height = 13
    Margins.Left = 10
    Margins.Top = 10
    Margins.Right = 10
    Margins.Bottom = 10
    Align = alTop
    Caption = #1042#1099#1073#1077#1088#1077#1090#1077' '#1092#1080#1083#1100#1090#1088
    ExplicitWidth = 91
  end
  object Panel1: TPanel
    Left = 0
    Top = 218
    Width = 214
    Height = 85
    Align = alBottom
    BevelOuter = bvNone
    TabOrder = 0
    object SpeedButton1: TSpeedButton
      Left = 119
      Top = 50
      Width = 82
      Height = 22
      Caption = #1055#1088#1080#1084#1077#1085#1080#1090#1100
      OnClick = SpeedButton1Click
    end
    object SpeedButton2: TSpeedButton
      Left = 10
      Top = 3
      Width = 103
      Height = 22
      Caption = #1042#1099#1076#1077#1083#1080#1090#1100' '#1074#1089#1077
      OnClick = SpeedButton2Click
    end
    object SpeedButton3: TSpeedButton
      Left = 119
      Top = 3
      Width = 82
      Height = 22
      Caption = #1057#1085#1103#1090#1100' '#1074#1089#1077
      OnClick = SpeedButton3Click
    end
    object Label2: TLabel
      Left = 10
      Top = 31
      Width = 159
      Height = 13
      Caption = #1050#1086#1083#1080#1095#1077#1089#1090#1074#1086' '#1087#1080#1089#1077#1084' '#1079#1072' 10 '#1089#1077#1082#1091#1085#1076
    end
    object Edit1: TEdit
      Left = 10
      Top = 50
      Width = 95
      Height = 21
      TabOrder = 0
      Text = '50'
    end
  end
  object CheckListBox1: TCheckListBox
    AlignWithMargins = True
    Left = 10
    Top = 33
    Width = 194
    Height = 175
    Margins.Left = 10
    Margins.Top = 0
    Margins.Right = 10
    Margins.Bottom = 10
    Align = alClient
    ItemHeight = 13
    TabOrder = 1
  end
end
