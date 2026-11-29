object Form7: TForm7
  Left = 0
  Top = 0
  BorderStyle = bsDialog
  Caption = #1044#1086#1073#1072#1074#1080#1090#1100' '#1092#1080#1083#1100#1090#1088
  ClientHeight = 480
  ClientWidth = 400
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
  object Label2: TLabel
    AlignWithMargins = True
    Left = 5
    Top = 70
    Width = 280
    Height = 13
    Margins.Left = 12
    Margins.Top = 4
    Margins.Right = 12
    Margins.Bottom = 4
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
    Margins.Left = 12
    Margins.Top = 8
    Margins.Right = 12
    Margins.Bottom = 4
    Align = alTop
    Caption = #1055#1088#1072#1074#1080#1083#1072
    ExplicitWidth = 43
  end
  object RichEdit1: TRichEdit
    Left = 0
    Top = 88
    Width = 290
    Height = 200
    Align = alTop
    Font.Charset = RUSSIAN_CHARSET
    Font.Color = clWindowText
    Font.Height = -12
    Font.Name = 'Segoe UI'
    Font.Style = []
    ParentFont = False
    ScrollBars = ssBoth
    TabOrder = 0
    Zoom = 100
    AlignWithMargins = True
    Margins.Left = 12
    Margins.Top = 0
    Margins.Right = 12
    Margins.Bottom = 0
  end
  object Panel1: TPanel
    Left = 0
    Top = 0
    Width = 290
    Height = 66
    Align = alTop
    BevelOuter = bvNone
    TabOrder = 1
    object Label1: TLabel
      Left = 12
      Top = 10
      Caption = #1053#1072#1079#1074#1072#1085#1080#1077' '#1092#1080#1083#1100#1090#1088#1072
    end
    object SpeedButton1: TButton
      Left = 190
      Top = 29
      Width = 96
      Height = 26
      Caption = #1054#1095#1080#1089#1090#1080#1090#1100
      OnClick = SpeedButton1Click
    end
    object SpeedButton2: TButton
      Left = 292
      Top = 29
      Width = 96
      Height = 26
      Caption = #1044#1086#1073#1072#1074#1080#1090#1100
      OnClick = SpeedButton2Click
    end
    object Edit1: TEdit
      Left = 12
      Top = 30
      Width = 172
      Height = 23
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
    AlignWithMargins = True
    Margins.Left = 12
    Margins.Top = 0
    Margins.Right = 12
    Margins.Bottom = 12
  end
end
