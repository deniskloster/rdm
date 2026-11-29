object Form6: TForm6
  Left = 0
  Top = 0
  Caption = #1056#1077#1076#1072#1082#1090#1080#1088#1086#1074#1072#1085#1080#1077
  ClientHeight = 460
  ClientWidth = 540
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
  object Label3: TLabel
    AlignWithMargins = True
    Left = 10
    Top = 233
    Width = 311
    Height = 13
    Margins.Left = 12
    Margins.Right = 12
    Align = alBottom
    Caption = #1055#1088#1072#1074#1080#1083#1072
    ExplicitWidth = 43
    Margins.Top = 8
    Margins.Bottom = 4
  end
  object Panel1: TPanel
    Left = 0
    Top = 0
    Width = 331
    Height = 72
    Align = alTop
    BevelOuter = bvNone
    TabOrder = 0
    object SpeedButton1: TButton
      Left = 12
      Top = 10
      Width = 104
      Height = 26
      Caption = #1057#1086#1093#1088#1072#1085#1080#1090#1100
      OnClick = SpeedButton1Click
    end
    object SpeedButton2: TButton
      Left = 122
      Top = 10
      Width = 90
      Height = 26
      Caption = #1054#1090#1084#1077#1085#1072
      OnClick = SpeedButton2Click
    end
    object SpeedButton3: TButton
      Left = 218
      Top = 10
      Width = 100
      Height = 26
      Caption = #1048#1079' '#1092#1072#1081#1083#1072
      OnClick = SpeedButton3Click
    end
    object Label1: TLabel
      Left = 12
      Top = 46
      Caption = #1050#1086#1083#1080#1095#1077#1089#1090#1074#1086' '#1089#1090#1088#1086#1082
    end
    object Label2: TLabel
      Left = 120
      Top = 46
      Caption = '0'
    end
    object CheckBox1: TCheckBox
      Left = 330
      Top = 14
      Width = 150
      Height = 17
      Caption = #1055#1077#1088#1077#1074#1086#1076' '#1089#1090#1088#1086#1082#1080
      Checked = True
      State = cbChecked
      TabOrder = 0
      OnClick = CheckBox1Click
    end
  end
  object RichEdit1: TRichEdit
    Left = 0
    Top = 57
    Width = 331
    Height = 173
    Align = alClient
    Font.Charset = RUSSIAN_CHARSET
    Font.Color = clWindowText
    Font.Height = -12
    Font.Name = 'Segoe UI'
    Font.Style = []
    ParentFont = False
    ScrollBars = ssBoth
    TabOrder = 1
    Zoom = 100
    AlignWithMargins = True
    Margins.Left = 12
    Margins.Top = 0
    Margins.Right = 12
    Margins.Bottom = 0
    OnChange = RichEdit1Change
  end
  object CheckListBox1: TCheckListBox
    Left = 0
    Top = 249
    Width = 331
    Height = 110
    AlignWithMargins = True
    Margins.Left = 12
    Margins.Top = 0
    Margins.Right = 12
    Margins.Bottom = 12
    OnClickCheck = CheckListBox1ClickCheck
    Align = alBottom
    ItemHeight = 13
    Items.Strings = (
      #1059#1076#1072#1083#1080#1090#1100' '#1072#1082#1082#1072#1091#1085#1090)
    TabOrder = 2
  end
  object OpenDialog1: TOpenDialog
    OnCanClose = OpenDialog1CanClose
    Left = 232
    Top = 112
  end
end
