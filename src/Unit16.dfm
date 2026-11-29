object Form16: TForm16
  Left = 0
  Top = 0
  BorderStyle = bsDialog
  Caption = #1040#1074#1090#1086#1089#1090#1086#1087
  ClientHeight = 400
  ClientWidth = 340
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
    AlignWithMargins = True
    Left = 10
    Top = 10
    Width = 194
    Height = 13
    Margins.Left = 12
    Margins.Top = 12
    Margins.Right = 12
    Margins.Bottom = 4
    Align = alTop
    Caption = #1054#1090#1084#1077#1090#1100#1090#1077' '#1092#1080#1083#1100#1090#1088#1099
    ExplicitWidth = 91
  end
  object Panel1: TPanel
    Left = 0
    Top = 218
    Width = 214
    Height = 104
    Align = alBottom
    BevelOuter = bvNone
    TabOrder = 0
    object SpeedButton1: TButton
      Left = 218
      Top = 63
      Width = 110
      Height = 26
      Caption = #1055#1088#1080#1084#1077#1085#1080#1090#1100
      OnClick = SpeedButton1Click
    end
    object SpeedButton2: TButton
      Left = 12
      Top = 8
      Width = 100
      Height = 26
      Caption = #1042#1099#1076#1077#1083#1080#1090#1100' '#1074#1089#1077
      OnClick = SpeedButton2Click
    end
    object SpeedButton3: TButton
      Left = 118
      Top = 8
      Width = 90
      Height = 26
      Caption = #1057#1085#1103#1090#1100' '#1074#1089#1077
      OnClick = SpeedButton3Click
    end
    object Label2: TLabel
      Left = 12
      Top = 44
      Caption = #1055#1080#1089#1077#1084' '#1079#1072' 10 '#1089#1077#1082#1091#1085#1076
    end
    object Edit1: TEdit
      Left = 12
      Top = 64
      Width = 90
      Height = 23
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
    Margins.Left = 12
    Margins.Top = 0
    Margins.Right = 12
    Margins.Bottom = 0
    Align = alClient
    ItemHeight = 13
    TabOrder = 1
  end
end
