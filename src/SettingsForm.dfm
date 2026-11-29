object SettingsForm: TSettingsForm
  Left = 0
  Top = 0
  BorderStyle = bsDialog
  Caption = #1053#1072#1089#1090#1088#1086#1081#1082#1080
  ClientHeight = 424
  ClientWidth = 620
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -12
  Font.Name = 'Segoe UI'
  Font.Style = []
  Position = poMainFormCenter
  OnClose = FormClose
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 15
  object Sections: TListBox
    Left = 12
    Top = 12
    Width = 156
    Height = 360
    Style = lbOwnerDrawFixed
    BorderStyle = bsNone
    ItemHeight = 32
    TabOrder = 0
    OnClick = SectionsClick
    OnDrawItem = SectionsDrawItem
  end
  object PageGeneral: TPanel
    Left = 180
    Top = 4
    Width = 432
    Height = 372
    BevelOuter = bvNone
    ShowCaption = False
    TabOrder = 1
    object LangLabel: TLabel
      Left = 16
      Top = 14
      Caption = #1071#1079#1099#1082' '#1080#1085#1090#1077#1088#1092#1077#1081#1089#1072
    end
    object LangBox: TComboBox
      Left = 16
      Top = 34
      Width = 260
      Height = 23
      Style = csDropDownList
      TabOrder = 0
      OnSelect = LangBoxSelect
    end
    object ThemeLabel: TLabel
      Left = 16
      Top = 72
      Caption = #1058#1077#1084#1072' '#1086#1092#1086#1088#1084#1083#1077#1085#1080#1103
    end
    object ThemeBox: TComboBox
      Left = 16
      Top = 92
      Width = 260
      Height = 23
      Style = csDropDownList
      TabOrder = 1
      OnSelect = ThemeBoxSelect
    end
    object GeneralNote: TLabel
      Left = 16
      Top = 134
      Width = 400
      Height = 34
      AutoSize = False
      Caption = #1071#1079#1099#1082' '#1080' '#1090#1077#1084#1091' '#1084#1086#1078#1085#1086' '#1089#1084#1077#1085#1080#1090#1100', '#1082#1086#1075#1076#1072' '#1088#1072#1089#1089#1099#1083#1082#1072' '#1086#1089#1090#1072#1085#1086#1074#1083#1077#1085#1072'.'
      WordWrap = True
    end
  end
  object PageNotify: TPanel
    Left = 180
    Top = 4
    Width = 432
    Height = 372
    BevelOuter = bvNone
    ShowCaption = False
    TabOrder = 2
    Visible = False
    object TgEnabled: TCheckBox
      Left = 16
      Top = 12
      Width = 400
      Height = 19
      Caption = #1054#1090#1087#1088#1072#1074#1083#1103#1090#1100' '#1091#1074#1077#1076#1086#1084#1083#1077#1085#1080#1103' '#1074' Telegram'
      TabOrder = 0
      OnClick = TgChanged
    end
    object TgTokenLabel: TLabel
      Left = 16
      Top = 48
      Caption = #1058#1086#1082#1077#1085' '#1073#1086#1090#1072
    end
    object TgToken: TEdit
      Left = 124
      Top = 44
      Width = 220
      Height = 23
      TabOrder = 1
      PasswordChar = '*'
      OnChange = TgChanged
    end
    object TgShowToken: TCheckBox
      Left = 352
      Top = 46
      Width = 80
      Height = 19
      Caption = #1055#1086#1082#1072#1079#1072#1090#1100
      TabOrder = 2
      OnClick = TgShowTokenClick
    end
    object TgChatLabel: TLabel
      Left = 16
      Top = 82
      Caption = 'Chat ID'
    end
    object TgChat: TEdit
      Left = 124
      Top = 78
      Width = 220
      Height = 23
      TabOrder = 3
      OnChange = TgChanged
    end
    object TgProxyLabel: TLabel
      Left = 16
      Top = 116
      Caption = #1055#1088#1086#1082#1089#1080
    end
    object TgProxy: TEdit
      Left = 124
      Top = 112
      Width = 300
      Height = 23
      TabOrder = 4
      TextHint = 'socks5://'#1083#1086#1075#1080#1085':'#1087#1072#1088#1086#1083#1100'@'#1093#1086#1089#1090':'#1087#1086#1088#1090
      OnChange = TgChanged
    end
    object TgWhenLabel: TLabel
      Left = 16
      Top = 152
      Caption = #1050#1086#1075#1076#1072' '#1086#1090#1087#1088#1072#1074#1083#1103#1090#1100
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -12
      Font.Name = 'Segoe UI Semibold'
      Font.Style = []
      ParentFont = False
    end
    object TgOnStart: TCheckBox
      Left = 16
      Top = 174
      Width = 400
      Height = 19
      Caption = #1056#1072#1089#1089#1099#1083#1082#1072' '#1079#1072#1087#1091#1097#1077#1085#1072
      TabOrder = 5
      OnClick = TgChanged
    end
    object TgOnFinish: TCheckBox
      Left = 16
      Top = 198
      Width = 400
      Height = 19
      Caption = #1056#1072#1089#1089#1099#1083#1082#1072' '#1079#1072#1074#1077#1088#1096#1077#1085#1072' '#1080#1083#1080' '#1086#1089#1090#1072#1085#1086#1074#1083#1077#1085#1072
      TabOrder = 6
      OnClick = TgChanged
    end
    object TgOnProgress: TCheckBox
      Left = 16
      Top = 222
      Width = 120
      Height = 19
      Caption = #1054#1090#1095#1105#1090' '#1082#1072#1078#1076#1099#1077
      TabOrder = 7
      OnClick = TgChanged
    end
    object TgMinutes: TEdit
      Left = 140
      Top = 220
      Width = 44
      Height = 23
      TabOrder = 8
      NumbersOnly = True
      Text = '30'
      OnChange = TgChanged
    end
    object TgMinutesLabel: TLabel
      Left = 192
      Top = 224
      Caption = #1084#1080#1085
    end
    object TgTest: TButton
      Left = 16
      Top = 258
      Width = 150
      Height = 28
      Caption = #1054#1090#1087#1088#1072#1074#1080#1090#1100' '#1090#1077#1089#1090
      TabOrder = 9
      OnClick = TgTestClick
    end
    object TgStatus: TLabel
      Left = 176
      Top = 258
      Width = 250
      Height = 34
      AutoSize = False
      Caption = ''
      WordWrap = True
    end
    object TgHelp: TLabel
      Left = 16
      Top = 300
      Width = 410
      Height = 62
      AutoSize = False
      Caption = #1058#1086#1082#1077#1085' '#1076#1072#1105#1090' @BotFather ('#1082#1086#1084#1072#1085#1076#1072' /newbot). '#1053#1072#1087#1080#1096#1080#1090#1077' '#1089#1074#1086#1077#1084#1091' '#1073#1086#1090#1091' '#1083#1102#1073#1086#1077' '#1089#1086#1086#1073#1097#1077#1085#1080#1077', '#1072' Chat ID '#1091#1079#1085#1072#1081#1090#1077', '#1085#1072#1087#1088#1080#1084#1077#1088', '#1091' @userinfobot. '#1045#1089#1083#1080' api.telegram.org '#1085#1077#1076#1086#1089#1090#1091#1087#1077#1085', '#1091#1082#1072#1078#1080#1090#1077' '#1087#1088#1086#1082#1089#1080'.'
      WordWrap = True
    end
  end
  object CloseBtn: TButton
    Left = 508
    Top = 386
    Width = 100
    Height = 28
    Cancel = True
    Caption = #1047#1072#1082#1088#1099#1090#1100
    Default = True
    ModalResult = 1
    TabOrder = 3
  end
end
