object Form22: TForm22
  Left = 0
  Top = 0
  BorderStyle = bsDialog
  Caption = #1058#1077#1089#1090#1086#1074#1099#1077' '#1103#1097#1080#1082#1080
  ClientHeight = 480
  ClientWidth = 380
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
  object Panel1: TPanel
    Left = 0
    Top = 0
    Width = 228
    Height = 138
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
      Top = 112
      Caption = #1050#1086#1083#1080#1095#1077#1089#1090#1074#1086' '#1089#1090#1088#1086#1082':'
    end
    object Edit1: TEdit
      Left = 12
      Top = 48
      Width = 80
      Height = 23
      TabOrder = 0
      OnChange = Edit1Change
    end
    object CheckBox1: TCheckBox
      Left = 104
      Top = 51
      Width = 140
      Height = 17
      Caption = #1048#1089#1087#1086#1083#1100#1079#1086#1074#1072#1090#1100
      TabOrder = 1
      OnClick = CheckBox1Click
    end
    object RadioButton1: TRadioButton
      Left = 12
      Top = 84
      Width = 140
      Height = 17
      Caption = #1055#1086#1089#1083#1077#1076#1086#1074#1072#1090#1077#1083#1100#1085#1086
      TabOrder = 2
      OnClick = RadioButton1Click
    end
    object RadioButton2: TRadioButton
      Left = 158
      Top = 84
      Width = 90
      Height = 17
      Caption = #1057#1083#1091#1095#1072#1081#1085#1086
      TabOrder = 3
      OnClick = RadioButton2Click
    end
    object RadioButton3: TRadioButton
      Left = 254
      Top = 84
      Width = 110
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
    Margins.Bottom = 12
    OnChange = RichEdit1Change
  end
  object OpenDialog1: TOpenDialog
    OnCanClose = OpenDialog1CanClose
    Left = 144
    Top = 96
  end
end
