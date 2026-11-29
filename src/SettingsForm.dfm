object SettingsForm: TSettingsForm
  Left = 0
  Top = 0
  BorderStyle = bsNone
  Caption = #1053#1072#1089#1090#1088#1086#1081#1082#1080
  ClientHeight = 424
  ClientWidth = 620
  Color = clBtnFace
  Padding.Left = 10
  Padding.Top = 10
  Padding.Right = 10
  Padding.Bottom = 10
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -12
  Font.Name = 'Segoe UI'
  Font.Style = []
  OnDestroy = FormDestroy
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 15
  object Pages: TPageControl
    Left = 10
    Top = 10
    Width = 600
    Height = 404
    ActivePage = TabGeneral
    Align = alClient
    TabOrder = 0
    OnChange = PagesChange
    object TabGeneral: TTabSheet
      Caption = #1054#1073#1097#1080#1077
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
    object TabNotify: TTabSheet
      Caption = #1059#1074#1077#1076#1086#1084#1083#1077#1085#1080#1103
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
    object TabDkim: TTabSheet
      Caption = 'DKIM'
      object DkimSummary: TPaintBox
        Left = 8
        Top = 8
        Width = 584
        Height = 72
        Cursor = crHandPoint
        AlignWithMargins = True
        Margins.Left = 8
        Margins.Top = 8
        Margins.Right = 8
        Margins.Bottom = 6
        Align = alTop
        OnMouseDown = DkimSummaryMouseDown
        OnPaint = DkimSummaryPaint
      end
      object DkimTools: TPanel
        Left = 8
        Top = 86
        Width = 600
        Height = 34
        Align = alTop
        BevelOuter = bvNone
        ShowCaption = False
        TabOrder = 0
        AlignWithMargins = True
        Margins.Left = 8
        Margins.Top = 0
        Margins.Right = 8
        Margins.Bottom = 0
        object DkimAddBtn: TButton
          Left = 0
          Top = 2
          Width = 140
          Height = 28
          Caption = #1044#1086#1073#1072#1074#1080#1090#1100' '#1076#1086#1084#1077#1085#1099
          TabOrder = 0
          OnClick = DkimAddBtnClick
        end
        object DkimCreateBtn: TButton
          Left = 146
          Top = 2
          Width = 160
          Height = 28
          Caption = #1057#1086#1079#1076#1072#1090#1100' '#1085#1077#1076#1086#1089#1090#1072#1102#1097#1080#1077
          TabOrder = 1
          OnClick = DkimCreateBtnClick
        end
        object DkimCheckBtn: TButton
          Left = 312
          Top = 2
          Width = 130
          Height = 28
          Caption = #1055#1088#1086#1074#1077#1088#1080#1090#1100' DNS'
          TabOrder = 2
          OnClick = DkimCheckBtnClick
        end
        object DkimExportBtn: TButton
          Left = 448
          Top = 2
          Width = 110
          Height = 28
          Caption = #1047#1072#1087#1080#1089#1080' DNS'
          TabOrder = 3
          OnClick = DkimExportBtnClick
        end
        object DkimDeleteBtn: TButton
          Left = 564
          Top = 2
          Width = 90
          Height = 28
          Caption = #1059#1076#1072#1083#1080#1090#1100
          TabOrder = 4
          OnClick = DkimDeleteBtnClick
        end
      end
      object DkimFilter: TPanel
        Left = 8
        Top = 120
        Width = 600
        Height = 34
        Align = alTop
        BevelOuter = bvNone
        ShowCaption = False
        TabOrder = 1
        AlignWithMargins = True
        Margins.Left = 8
        Margins.Top = 0
        Margins.Right = 8
        Margins.Bottom = 0
        object DkimCampaignLabel: TLabel
          Left = 0
          Top = 9
          Caption = #1050#1072#1084#1087#1072#1085#1080#1103
        end
        object DkimCampaign: TComboBox
          Left = 70
          Top = 5
          Width = 180
          Height = 23
          Style = csDropDownList
          DropDownCount = 20
          TabOrder = 0
          OnSelect = DkimFilterChange
        end
        object DkimSearchLabel: TLabel
          Left = 264
          Top = 9
          Caption = #1055#1086#1080#1089#1082
        end
        object DkimSearch: TEdit
          Left = 310
          Top = 5
          Width = 120
          Height = 23
          TabOrder = 1
          OnChange = DkimFilterChange
        end
        object DkimStatus: TLabel
          Left = 442
          Top = 2
          Width = 150
          Height = 30
          Anchors = [akLeft, akTop, akRight]
          AutoSize = False
          Caption = ''
          Layout = tlCenter
          WordWrap = True
        end
      end
      object DkimBottom: TPanel
        Left = 8
        Top = 290
        Width = 584
        Height = 116
        AlignWithMargins = True
        Margins.Left = 8
        Margins.Top = 6
        Margins.Right = 8
        Margins.Bottom = 8
        Align = alBottom
        BevelOuter = bvNone
        ShowCaption = False
        TabOrder = 3
        object DmarcGroup: TGroupBox
          Left = 314
          Top = 0
          Width = 270
          Height = 116
          Align = alRight
          Caption = 'DMARC '#1076#1083#1103' '#1074#1089#1077#1093' '#1076#1086#1084#1077#1085#1086#1074
          TabOrder = 1
          object DmarcPolicyLabel: TLabel
            Left = 10
            Top = 27
            Caption = #1055#1086#1083#1080#1090#1080#1082#1072
          end
          object DmarcPolicy: TComboBox
            Left = 80
            Top = 23
            Width = 178
            Height = 23
            Style = csDropDownList
            TabOrder = 0
            OnSelect = DmarcChange
            Items.Strings = (
      'none - '#1090#1086#1083#1100#1082#1086' '#1086#1090#1095#1105#1090#1099
      'quarantine - '#1074' '#1089#1087#1072#1084
      'reject - '#1086#1090#1082#1083#1086#1085#1103#1090#1100)
          end
          object DmarcRuaLabel: TLabel
            Left = 10
            Top = 57
            Caption = #1054#1090#1095#1105#1090#1099
          end
          object DmarcRua: TEdit
            Left = 80
            Top = 53
            Width = 178
            Height = 23
            TabOrder = 1
            TextHint = 'dmarc@example.com'
            OnChange = DmarcChange
          end
          object DmarcPctLabel: TLabel
            Left = 10
            Top = 87
            Caption = #1055#1088#1086#1094#1077#1085#1090
          end
          object DmarcPct: TEdit
            Left = 80
            Top = 83
            Width = 44
            Height = 23
            NumbersOnly = True
            TabOrder = 2
            Text = '100'
            OnChange = DmarcChange
          end
          object DmarcStrict: TCheckBox
            Left = 134
            Top = 85
            Width = 128
            Height = 19
            Caption = #1057#1090#1088#1086#1075#1086#1077' (s)'
            TabOrder = 3
            OnClick = DmarcChange
          end
        end
        object DkimDetail: TGroupBox
          Left = 0
          Top = 0
          Width = 306
          Height = 116
          AlignWithMargins = True
          Margins.Left = 0
          Margins.Top = 0
          Margins.Right = 8
          Margins.Bottom = 0
          Align = alClient
          Caption = #1042#1099#1073#1088#1072#1085#1085#1099#1081' '#1076#1086#1084#1077#1085
          TabOrder = 0
          object DkimDetailText: TLabel
            Left = 10
            Top = 22
            Width = 286
            Height = 15
            Anchors = [akLeft, akTop, akRight]
            AutoSize = False
            Caption = ''
            EllipsisPosition = epEndEllipsis
          end
          object DkimTxtName: TEdit
            Left = 10
            Top = 45
            Width = 20
            Height = 23
            Anchors = [akLeft, akTop, akRight]
            ReadOnly = True
            TabOrder = 0
          end
          object DkimCopyName: TButton
            Left = 36
            Top = 43
            Width = 120
            Height = 28
            Caption = #1050#1086#1087#1080#1088#1086#1074#1072#1090#1100' '#1080#1084#1103
            TabOrder = 1
            OnClick = DkimCopyNameClick
            Anchors = [akTop, akRight]
          end
          object DkimCopyValue: TButton
            Left = 162
            Top = 43
            Width = 136
            Height = 28
            Caption = #1050#1086#1087#1080#1088#1086#1074#1072#1090#1100' '#1079#1085#1072#1095#1077#1085#1080#1077
            TabOrder = 2
            OnClick = DkimCopyValueClick
            Anchors = [akTop, akRight]
          end
          object DkimNewKeyBtn: TButton
            Left = 10
            Top = 78
            Width = 100
            Height = 28
            Caption = #1053#1086#1074#1099#1081' '#1082#1083#1102#1095
            TabOrder = 3
            OnClick = DkimNewKeyBtnClick
          end
          object DkimSelectorBtn: TButton
            Left = 116
            Top = 78
            Width = 130
            Height = 28
            Caption = #1057#1084#1077#1085#1080#1090#1100' '#1089#1077#1083#1077#1082#1090#1086#1088
            TabOrder = 4
            OnClick = DkimSelectorBtnClick
          end
          object DkimImportBtn: TButton
            Left = 252
            Top = 78
            Width = 140
            Height = 28
            Caption = #1042#1089#1090#1072#1074#1080#1090#1100' '#1089#1074#1086#1081' '#1082#1083#1102#1095
            TabOrder = 5
            OnClick = DkimImportBtnClick
          end
        end
      end
      object DkimGrid: TStringGrid
        Left = 8
        Top = 152
        Width = 584
        Height = 132
        AlignWithMargins = True
        Margins.Left = 8
        Margins.Top = 4
        Margins.Right = 8
        Margins.Bottom = 0
        Align = alClient
        ColCount = 8
        DefaultColWidth = 70
        FixedCols = 0
        RowCount = 2
        Options = [goRangeSelect, goRowSelect, goColSizing, goThumbTracking]
        ScrollBars = ssVertical
        TabOrder = 2
        OnDrawCell = DkimGridDrawCell
        OnSelectCell = DkimGridSelectCell
      end
    end
  end
end
