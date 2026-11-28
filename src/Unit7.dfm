object Form7: TForm7
  Left = 0
  Top = 0
  BorderStyle = bsDialog
  Caption = #1044#1086#1073#1072#1074#1080#1090#1100' '#1092#1080#1083#1100#1090#1088
  ClientHeight = 372
  ClientWidth = 290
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
  object Label2: TLabel
    AlignWithMargins = True
    Left = 5
    Top = 70
    Width = 280
    Height = 13
    Margins.Left = 5
    Margins.Top = 5
    Margins.Right = 5
    Margins.Bottom = 5
    Align = alTop
    Caption = #1052#1072#1089#1082#1080' '#1076#1083#1103' '#1092#1080#1083#1100#1090#1088#1072
    ExplicitWidth = 100
  end
  object Label3: TLabel
    AlignWithMargins = True
    Left = 5
    Top = 262
    Width = 280
    Height = 13
    Margins.Left = 5
    Margins.Top = 5
    Margins.Right = 5
    Margins.Bottom = 5
    Align = alTop
    Caption = #1055#1088#1072#1074#1080#1083#1072
    ExplicitWidth = 43
  end
  object RichEdit1: TRichEdit
    Left = 0
    Top = 88
    Width = 290
    Height = 169
    Align = alTop
    Font.Charset = RUSSIAN_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'Tahoma'
    Font.Style = []
    ParentFont = False
    ScrollBars = ssBoth
    TabOrder = 0
    Zoom = 100
  end
  object Panel1: TPanel
    Left = 0
    Top = 0
    Width = 290
    Height = 65
    Align = alTop
    BevelOuter = bvNone
    TabOrder = 1
    object Label1: TLabel
      Left = 8
      Top = 8
      Width = 120
      Height = 13
      Caption = #1053#1072#1080#1084#1077#1085#1086#1074#1072#1085#1080#1077' '#1092#1080#1083#1100#1090#1088#1072
    end
    object SpeedButton1: TSpeedButton
      Left = 200
      Top = 8
      Width = 81
      Height = 22
      Caption = #1054#1095#1080#1089#1090#1080#1090#1100
      OnClick = SpeedButton1Click
    end
    object SpeedButton2: TSpeedButton
      Left = 200
      Top = 36
      Width = 81
      Height = 22
      Caption = #1044#1086#1073#1072#1074#1080#1090#1100
      OnClick = SpeedButton2Click
    end
    object Edit1: TEdit
      Left = 8
      Top = 27
      Width = 177
      Height = 21
      TabOrder = 0
    end
  end
  object CheckListBox1: TCheckListBox
    Left = 0
    Top = 280
    Width = 290
    Height = 92
    Align = alClient
    ItemHeight = 13
    Items.Strings = (
      #1059#1076#1072#1083#1080#1090#1100' '#1072#1082#1082#1072#1091#1085#1090)
    TabOrder = 2
  end
end
