object Form1: TForm1
  Left = 0
  Top = 0
  Caption = 'RDM'
  ClientHeight = 567
  ClientWidth = 945
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -12
  Font.Name = 'Segoe UI'
  Font.Style = []
  OnCanResize = FormCanResize
  OnClose = FormClose
  OnCreate = FormCreate
  OnResize = FormResize
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 15
  object Panel1: TPanel
    Left = 0
    Top = 0
    Width = 216
    Height = 567
    Align = alLeft
    TabOrder = 0
    BevelOuter = bvNone
    object Panel2: TPanel
      Left = 1
      Top = 1
      Width = 207
      Height = 46
      Align = alTop
      TabOrder = 0
      BevelOuter = bvNone
      object SpeedButton1: TSpeedButton
        Left = 48
        Top = 7
        Width = 32
        Height = 32
        Hint = #1057#1090#1072#1090#1080#1089#1090#1080#1082#1072
        Align = alCustom
        Flat = True
        ParentShowHint = False
        ShowHint = True
        OnClick = SpeedButton1Click
      end
      object SpeedButton46: TSpeedButton
        Left = 86
        Top = 7
        Width = 32
        Height = 32
        Hint = #1052#1072#1089#1090#1077#1088
        Align = alCustom
        Flat = True
        ParentShowHint = False
        ShowHint = True
        OnClick = SpeedButton46Click
      end
      object SpeedButton60: TSpeedButton
        Left = 10
        Top = 7
        Width = 32
        Height = 32
        Hint = #1059#1074#1077#1076#1086#1084#1083#1077#1085#1080#1077
        Align = alCustom
        Flat = True
        ParentShowHint = False
        ShowHint = True
        OnClick = SpeedButton60Click
      end
    end
    object StringGrid1: TStringGrid
      Left = 1
      Top = 334
      Width = 207
      Height = 272
      Align = alBottom
      ColCount = 2
      DefaultColWidth = 106
      DefaultRowHeight = 22
      DoubleBuffered = True
      RowCount = 12
      FixedRows = 0
      ParentDoubleBuffered = False
      PopupMenu = PopupMenuSpeed
      ScrollBars = ssNone
      TabOrder = 1
      BorderStyle = bsNone
      FixedCols = 0
      Options = []
      OnDrawCell = StringGrid1DrawCell
    end
    object TreeView1: TTreeView
      Left = 1
      Top = 43
      Width = 207
      Height = 291
      Align = alClient
      DoubleBuffered = True
      HideSelection = False
      Images = ImageList1
      Indent = 16
      ParentDoubleBuffered = False
      PopupMenu = PopupMenu1
      TabOrder = 2
      BorderStyle = bsNone
      RowSelect = True
      ShowLines = False
      OnClick = TreeView1Click
      OnEdited = TreeView1Edited
    end
  end
  object Panel3: TPanel
    Left = 209
    Top = 0
    Width = 736
    Height = 567
    Align = alClient
    TabOrder = 1
    BevelOuter = bvNone
    object Panel4: TPanel
      AlignWithMargins = True
      Left = 11
      Top = 508
      Width = 714
      Height = 34
      Margins.Left = 10
      Margins.Top = 0
      Margins.Right = 10
      Margins.Bottom = 8
      Align = alBottom
      BevelOuter = bvNone
      TabOrder = 0
      object SpeedButton9: TButton
        Left = 0
        Top = 4
        Width = 92
        Height = 26
        Caption = #1057#1090#1072#1088#1090
        ParentFont = False
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -12
        Font.Name = 'Segoe UI Semibold'
        Font.Style = []
        OnClick = SpeedButton9Click
      end
      object SpeedButton10: TButton
        Left = 98
        Top = 4
        Width = 112
        Height = 26
        Caption = #1055#1088#1086#1076#1086#1083#1078#1080#1090#1100
        OnClick = SpeedButton10Click
      end
      object SpeedButton11: TButton
        Left = 216
        Top = 4
        Width = 82
        Height = 26
        Caption = #1057#1090#1086#1087
        OnClick = SpeedButton11Click
      end
      object SpeedButton12: TButton
        Left = 304
        Top = 4
        Width = 82
        Height = 26
        Caption = #1058#1077#1089#1090
        OnClick = SpeedButton12Click
      end
      object SpeedButton18: TSpeedButton
        Left = 602
        Top = 3
        Width = 30
        Height = 30
        Hint = #1048#1079#1084#1077#1085#1080#1090#1100
        Flat = True
        ParentShowHint = False
        ShowHint = True
        OnClick = SpeedButton18Click
      end
      object SpeedButton35: TSpeedButton
        Left = 650
        Top = 3
        Width = 30
        Height = 30
        Flat = True
        Anchors = [akTop, akRight]
        OnClick = SpeedButton35Click
      end
      object ThemeBtn: TSpeedButton
        Left = 682
        Top = 3
        Width = 30
        Height = 30
        Flat = True
        ParentShowHint = False
        ShowHint = True
        Anchors = [akTop, akRight]
        OnClick = ThemeBtnClick
      end
      object ComboBox4: TComboBox
        Left = 398
        Top = 5
        Width = 200
        Height = 23
        Style = csDropDownList
        TabOrder = 0
        TextHint = #1058#1077#1089#1090#1086#1074#1099#1081' '#1103#1097#1080#1082
        OnSelect = ComboBox4Select
      end
      object RichEdit9: TRichEdit
        Left = 537
        Top = 3
        Width = 22
        Height = 17
        Font.Charset = RUSSIAN_CHARSET
        Font.Color = clWindowText
        Font.Height = -12
        Font.Name = 'Segoe UI'
        Font.Style = []
        Lines.Strings = (
          
            #10045#10046#10047#10021#10048#10049#10051#10052#10053#10054#10055#10056#10057#10058#10018#10019#10020#10059#10033#10034#10035#10036#10038#10039#10040#10041#10042#10043#10044#8258#9800#9801#9802#9803#9804#9805#9806#9807#9808#9809#9810#9811#10026#9733#9734#10027#10028#10029#10030#10031#10032#8902#10023#10025#10037#10022#9825#9826#9827#9828#9829#9830#9831#9825 +
            #4326#10085#10084#9829#10083#10082#10086#10087#9769#9768#9766#10009#10010#10011#10012#10013#10014#10016#8224#9535)
        ParentFont = False
        TabOrder = 1
        Visible = False
        WordWrap = False
        Zoom = 100
      end
    end
    object PageControl2: TPageControl
      AlignWithMargins = True
      Left = 11
      Top = 11
      Width = 714
      Height = 487
      Margins.Left = 10
      Margins.Top = 10
      Margins.Right = 10
      Margins.Bottom = 10
      ActivePage = TabSheet9
      Align = alClient
      MultiLine = True
      TabOrder = 1
      object TabSheet1: TTabSheet
        Caption = #1058#1077#1083#1086' '#1087#1080#1089#1100#1084#1072
        object Panel5: TPanel
          Left = 0
          Top = 0
          Width = 706
          Height = 106
          Align = alTop
          ParentBackground = False
          TabOrder = 0
          BevelOuter = bvNone
          object Label1: TLabel
            Left = 12
            Top = 16
            Width = 100
            Height = 15
            Caption = #1048#1084#1103' '#1086#1090#1087#1088#1072#1074#1080#1090#1077#1083#1103
          end
          object Label2: TLabel
            Left = 12
            Top = 47
            Width = 109
            Height = 15
            Caption = #1040#1076#1088#1077#1089' '#1086#1090#1087#1088#1072#1074#1080#1090#1077#1083#1103
          end
          object Label3: TLabel
            Left = 12
            Top = 78
            Width = 29
            Height = 15
            Caption = #1058#1077#1084#1072
          end
          object SpeedButton4: TSpeedButton
            Left = 438
            Top = 10
            Width = 28
            Height = 28
            Hint = #1048#1079#1084#1077#1085#1080#1090#1100
            Flat = True
            ParentShowHint = False
            ShowHint = True
            Anchors = [akTop, akRight]
            OnClick = SpeedButton4Click
          end
          object SpeedButton5: TSpeedButton
            Left = 438
            Top = 41
            Width = 28
            Height = 28
            Hint = #1048#1079#1084#1077#1085#1080#1090#1100
            Flat = True
            ParentShowHint = False
            ShowHint = True
            Anchors = [akTop, akRight]
            OnClick = SpeedButton5Click
          end
          object SpeedButton6: TSpeedButton
            Left = 438
            Top = 72
            Width = 28
            Height = 28
            Hint = #1048#1079#1084#1077#1085#1080#1090#1100
            Flat = True
            ParentShowHint = False
            ShowHint = True
            Anchors = [akTop, akRight]
            OnClick = SpeedButton6Click
          end
          object SpeedButton7: TButton
            Left = 570
            Top = 11
            Width = 124
            Height = 26
            Caption = #1052#1072#1082#1088#1086#1089#1099
            Anchors = [akTop, akRight]
            OnClick = SpeedButton7Click
          end
          object SpeedButton8: TButton
            Left = 570
            Top = 42
            Width = 124
            Height = 26
            Caption = #1055#1088#1077#1076#1087#1088#1086#1089#1084#1086#1090#1088
            Anchors = [akTop, akRight]
            OnClick = SpeedButton8Click
          end
          object ComboBox1: TComboBox
            Left = 140
            Top = 12
            Width = 294
            Height = 23
            Style = csDropDownList
            TabOrder = 0
            Anchors = [akLeft, akTop, akRight]
            OnSelect = ComboBox1Select
          end
          object ComboBox2: TComboBox
            Left = 140
            Top = 43
            Width = 294
            Height = 23
            Style = csDropDownList
            TabOrder = 1
            Anchors = [akLeft, akTop, akRight]
            OnSelect = ComboBox2Select
          end
          object ComboBox3: TComboBox
            Left = 140
            Top = 74
            Width = 294
            Height = 23
            Style = csDropDownList
            TabOrder = 2
            Anchors = [akLeft, akTop, akRight]
            OnSelect = ComboBox3Select
          end
          object CheckBox1: TCheckBox
            Left = 472
            Top = 15
            Width = 84
            Height = 17
            Caption = #1057#1083#1091#1095#1072#1081#1085#1086
            TabOrder = 3
            Anchors = [akTop, akRight]
            OnClick = CheckBox1Click
          end
          object CheckBox2: TCheckBox
            Left = 472
            Top = 46
            Width = 84
            Height = 17
            Caption = #1057#1083#1091#1095#1072#1081#1085#1086
            TabOrder = 4
            Anchors = [akTop, akRight]
            OnClick = CheckBox2Click
          end
          object CheckBox3: TCheckBox
            Left = 472
            Top = 77
            Width = 84
            Height = 17
            Caption = #1057#1083#1091#1095#1072#1081#1085#1086
            TabOrder = 5
            Anchors = [akTop, akRight]
            OnClick = CheckBox3Click
          end
        end
        object Panel6: TPanel
          Left = 544
          Top = 97
          Width = 188
          Height = 360
          Align = alRight
          ParentBackground = False
          TabOrder = 1
          BevelOuter = bvNone
          AlignWithMargins = True
          Margins.Left = 8
          Margins.Top = 0
          Margins.Right = 0
          Margins.Bottom = 0
          object Panel7: TPanel
            Left = 1
            Top = 272
            Width = 160
            Height = 98
            Align = alBottom
            TabOrder = 0
            BevelOuter = bvNone
            object Label54: TLabel
              AlignWithMargins = True
              Left = 4
              Top = 4
              Width = 152
              Height = 15
              Align = alTop
              Caption = #1053#1072#1079#1074#1072#1085#1080#1077' '#1096#1072#1073#1083#1086#1085#1072
              ExplicitWidth = 87
              Margins.Left = 0
              Margins.Top = 8
              Margins.Right = 0
              Margins.Bottom = 0
            end
            object Panel32: TPanel
              Left = 1
              Top = 56
              Width = 158
              Height = 34
              Align = alBottom
              BevelOuter = bvNone
              TabOrder = 0
              object SpeedButton2: TButton
                Left = 96
                Top = 6
                Width = 88
                Height = 26
                Caption = #1059#1076#1072#1083#1080#1090#1100
                OnClick = SpeedButton2Click
              end
              object SpeedButton3: TButton
                Left = 0
                Top = 6
                Width = 88
                Height = 26
                Caption = #1044#1086#1073#1072#1074#1080#1090#1100
                OnClick = SpeedButton3Click
              end
            end
            object Edit3: TEdit
              AlignWithMargins = True
              Left = 4
              Top = 25
              Width = 152
              Height = 23
              Align = alTop
              TabOrder = 1
              Margins.Left = 0
              Margins.Top = 4
              Margins.Right = 0
              Margins.Bottom = 0
              OnKeyPress = Edit3KeyPress
            end
          end
          object CheckListBox1: TCheckListBox
            Left = 1
            Top = 1
            Width = 160
            Height = 271
            BorderStyle = bsSingle
            OnClickCheck = CheckListBox1ClickCheck
            Align = alClient
            ItemHeight = 20
            TabOrder = 1
            OnClick = CheckListBox1Click
          end
        end
        object SynEdit1: TSynEdit
          Left = 0
          Top = 97
          Width = 544
          Height = 360
          Align = alClient
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -12
          Font.Name = 'Courier New'
          Font.Style = []
          TabOrder = 2
          BookMarkOptions.DrawBookmarksFirst = False
          BookMarkOptions.EnableKeys = False
          BookMarkOptions.GlyphsVisible = False
          Gutter.Font.Charset = DEFAULT_CHARSET
          Gutter.Font.Color = clWindowText
          Gutter.Font.Height = -11
          Gutter.Font.Name = 'Courier New'
          Gutter.Font.Style = []
          Gutter.ShowLineNumbers = True
          Highlighter = SynMultiSyn1
          Options = [eoAutoIndent, eoDragDropEditing, eoEnhanceEndKey, eoGroupUndo, eoSmartTabDelete, eoSmartTabs, eoTabsToSpaces]
          ScrollOptions = [eoHideShowScrollbars, eoShowScrollHint]
          RightEdge = 0
          WordWrap = True
          OnChange = SynEdit1Change
        end
      end
      object TabSheet2: TTabSheet
        Caption = #1047#1072#1075#1086#1083#1086#1074#1086#1082
        ImageIndex = 1
        object Panel8: TPanel
          Left = 0
          Top = 0
          Width = 706
          Height = 46
          Align = alTop
          ParentBackground = False
          TabOrder = 0
          BevelOuter = bvNone
          object SpeedButton15: TButton
            Left = 12
            Top = 10
            Width = 110
            Height = 26
            Caption = #1052#1072#1082#1088#1086#1089#1099
            OnClick = SpeedButton15Click
          end
          object SpeedButton16: TButton
            Left = 130
            Top = 10
            Width = 124
            Height = 26
            Caption = #1055#1088#1077#1076#1087#1088#1086#1089#1084#1086#1090#1088
            OnClick = SpeedButton16Click
          end
        end
        object Panel9: TPanel
          Left = 544
          Top = 49
          Width = 188
          Height = 408
          Align = alRight
          ParentBackground = False
          TabOrder = 1
          BevelOuter = bvNone
          AlignWithMargins = True
          Margins.Left = 8
          Margins.Top = 0
          Margins.Right = 0
          Margins.Bottom = 0
          object Panel10: TPanel
            Left = 1
            Top = 320
            Width = 160
            Height = 98
            Align = alBottom
            TabOrder = 0
            BevelOuter = bvNone
            object Label55: TLabel
              AlignWithMargins = True
              Left = 4
              Top = 4
              Width = 152
              Height = 15
              Align = alTop
              Caption = #1053#1072#1079#1074#1072#1085#1080#1077' '#1096#1072#1073#1083#1086#1085#1072
              ExplicitWidth = 87
              Margins.Left = 0
              Margins.Top = 8
              Margins.Right = 0
              Margins.Bottom = 0
            end
            object Panel33: TPanel
              Left = 1
              Top = 56
              Width = 158
              Height = 34
              Align = alBottom
              BevelOuter = bvNone
              TabOrder = 0
              object SpeedButton13: TButton
                Left = 0
                Top = 6
                Width = 88
                Height = 26
                Caption = #1044#1086#1073#1072#1074#1080#1090#1100
                OnClick = SpeedButton13Click
              end
              object SpeedButton14: TButton
                Left = 96
                Top = 6
                Width = 88
                Height = 26
                Caption = #1059#1076#1072#1083#1080#1090#1100
                OnClick = SpeedButton14Click
              end
            end
            object Edit4: TEdit
              AlignWithMargins = True
              Left = 4
              Top = 25
              Width = 152
              Height = 23
              Align = alTop
              TabOrder = 1
              Margins.Left = 0
              Margins.Top = 4
              Margins.Right = 0
              Margins.Bottom = 0
              OnKeyPress = Edit4KeyPress
            end
          end
          object CheckListBox2: TCheckListBox
            Left = 1
            Top = 1
            Width = 160
            Height = 319
            BorderStyle = bsSingle
            OnClickCheck = CheckListBox2ClickCheck
            Align = alClient
            ItemHeight = 20
            TabOrder = 1
            OnClick = CheckListBox2Click
          end
        end
        object SynEdit2: TSynEdit
          Left = 0
          Top = 49
          Width = 544
          Height = 408
          Align = alClient
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -12
          Font.Name = 'Courier New'
          Font.Style = []
          TabOrder = 2
          BookMarkOptions.DrawBookmarksFirst = False
          BookMarkOptions.EnableKeys = False
          BookMarkOptions.GlyphsVisible = False
          Gutter.Font.Charset = DEFAULT_CHARSET
          Gutter.Font.Color = clWindowText
          Gutter.Font.Height = -11
          Gutter.Font.Name = 'Courier New'
          Gutter.Font.Style = []
          Gutter.ShowLineNumbers = True
          Highlighter = SynMultiSyn1
          Options = [eoAutoIndent, eoDragDropEditing, eoEnhanceEndKey, eoGroupUndo, eoSmartTabDelete, eoSmartTabs, eoTabsToSpaces]
          ScrollOptions = [eoHideShowScrollbars, eoShowScrollHint]
          RightEdge = 0
          WordWrap = True
          OnChange = SynEdit2Change
        end
      end
      object TabSheet3: TTabSheet
        Caption = #1053#1072#1089#1090#1088#1086#1081#1082#1080
        ImageIndex = 2
        object Panel11: TPanel
          Left = 0
          Top = 0
          Width = 706
          Height = 457
          Align = alClient
          ParentBackground = False
          TabOrder = 0
          BevelOuter = bvNone
          object PageControl1: TPageControl
            AlignWithMargins = True
            Left = 11
            Top = 11
            Width = 684
            Height = 435
            Margins.Left = 10
            Margins.Top = 10
            Margins.Right = 10
            Margins.Bottom = 10
            ActivePage = TabSheet6
            Align = alClient
            Style = tsButtons
            TabOrder = 0
            object TabSheet6: TTabSheet
              Caption = #1055#1080#1089#1100#1084#1086
              object GroupBox20: TGroupBox
                Left = 8
                Top = 8
                Width = 320
                Height = 178
                Caption = #1055#1072#1088#1072#1084#1077#1090#1088#1099
                TabOrder = 0
                object Label61: TLabel
                  Left = 14
                  Top = 90
                  Width = 74
                  Height = 15
                  Caption = #1055#1086#1083#1091#1095#1072#1090#1077#1083#1077#1081
                end
                object Label33: TLabel
                  Left = 14
                  Top = 60
                  Width = 47
                  Height = 15
                  Caption = #1055#1086#1090#1086#1082#1086#1074
                end
                object Label51: TLabel
                  Left = 14
                  Top = 30
                  Width = 45
                  Height = 15
                  Caption = #1058#1072#1081#1084'-'#1072#1091#1090
                end
                object Label7: TLabel
                  Left = 14
                  Top = 120
                  Width = 61
                  Height = 15
                  Caption = 'HELO-'#1080#1084#1103
                end
                object Edit1: TEdit
                  Left = 120
                  Top = 86
                  Width = 89
                  Height = 23
                  TabOrder = 2
                  OnChange = Edit1Change
                end
                object Edit2: TEdit
                  Left = 217
                  Top = 86
                  Width = 89
                  Height = 23
                  TabOrder = 3
                  OnChange = Edit2Change
                end
                object Edit8: TEdit
                  Left = 120
                  Top = 56
                  Width = 186
                  Height = 23
                  TabOrder = 1
                  OnChange = Edit8Change
                end
                object Edit39: TEdit
                  Left = 120
                  Top = 26
                  Width = 186
                  Height = 23
                  TabOrder = 0
                  OnChange = Edit39Change
                end
                object CheckBox10: TCheckBox
                  Left = 14
                  Top = 149
                  Width = 120
                  Height = 17
                  Caption = #1059#1076#1072#1083#1105#1085#1085#1099#1081' DNS'
                  TabOrder = 4
                  OnClick = CheckBox10Click
                end
                object ComboBox5: TComboBox
                  Left = 166
                  Top = 146
                  Width = 140
                  Height = 23
                  Style = csDropDownList
                  ItemIndex = 0
                  TabOrder = 5
                  Text = #1041#1077#1079' HELO/EHLO'
                  OnSelect = ComboBox5Select
                  Items.Strings = (
                    #1041#1077#1079' HELO/EHLO'
                    'HELO'
                    'EHLO')
                end
                object Edit5: TEdit
                  Left = 120
                  Top = 116
                  Width = 186
                  Height = 23
                  TabOrder = 6
                  OnChange = Edit5Change
                end
              end
              object GroupBox12: TGroupBox
                Left = 336
                Top = 132
                Width = 300
                Height = 116
                Caption = 'MX-'#1089#1077#1088#1074#1077#1088
                TabOrder = 1
                object SpeedButton34: TButton
                  Left = 14
                  Top = 82
                  Width = 140
                  Height = 26
                  Caption = #1048#1079#1084#1077#1085#1080#1090#1100' '#1089#1087#1080#1089#1086#1082
                  OnClick = SpeedButton34Click
                end
                object CheckBox12: TCheckBox
                  Left = 14
                  Top = 26
                  Width = 200
                  Height = 17
                  Caption = #1040#1074#1090#1086#1086#1087#1088#1077#1076#1077#1083#1077#1085#1080#1077
                  TabOrder = 0
                  OnClick = CheckBox12Click
                end
                object ComboBox13: TComboBox
                  Left = 14
                  Top = 52
                  Width = 272
                  Height = 23
                  Style = csDropDownList
                  TabOrder = 1
                  OnSelect = ComboBox13Select
                end
              end
              object GroupBox1: TGroupBox
                Left = 336
                Top = 8
                Width = 300
                Height = 116
                Caption = #1055#1072#1091#1079#1072
                TabOrder = 2
                object Label10: TLabel
                  Left = 102
                  Top = 56
                  Width = 104
                  Height = 15
                  Caption = #1087#1080#1089#1077#1084' '#1076#1086' '#1087#1072#1091#1079#1099
                end
                object Label11: TLabel
                  Left = 102
                  Top = 86
                  Width = 137
                  Height = 15
                  Caption = #1076#1083#1080#1090#1077#1083#1100#1085#1086#1089#1090#1100' '#1087#1072#1091#1079#1099', '#1084#1080#1085
                end
                object CheckBox9: TCheckBox
                  Left = 14
                  Top = 26
                  Width = 200
                  Height = 17
                  Caption = #1048#1089#1087#1086#1083#1100#1079#1086#1074#1072#1090#1100
                  TabOrder = 0
                  OnClick = CheckBox9Click
                end
                object Edit6: TEdit
                  Left = 14
                  Top = 52
                  Width = 80
                  Height = 23
                  TabOrder = 1
                  OnChange = Edit6Change
                end
                object Edit7: TEdit
                  Left = 14
                  Top = 82
                  Width = 80
                  Height = 23
                  TabOrder = 2
                  OnChange = Edit7Change
                end
              end
            end
            object TabSheet7: TTabSheet
              AlignWithMargins = True
              Margins.Left = 0
              Margins.Top = 10
              Margins.Right = 0
              Margins.Bottom = 0
              Caption = #1057#1086#1077#1076#1080#1085#1077#1085#1080#1077
              ImageIndex = 1
              object Panel12: TPanel
                Left = 0
                Top = 0
                Width = 676
                Height = 69
                Align = alTop
                BevelOuter = bvNone
                TabOrder = 0
                object Label72: TLabel
                  Left = 12
                  Top = 10
                  Width = 90
                  Height = 15
                  Caption = #1052#1077#1090#1086#1076' '#1086#1090#1087#1088#1072#1074#1082#1080
                end
                object SpeedButton74: TButton
                  Left = 308
                  Top = 5
                  Width = 180
                  Height = 26
                  Caption = #1057#1087#1080#1089#1086#1082' SMTP-'#1089#1077#1088#1074#1077#1088#1086#1074
                  OnClick = SpeedButton74Click
                end
                object ComboBox22: TComboBox
                  Left = 130
                  Top = 6
                  Width = 170
                  Height = 23
                  Style = csDropDownList
                  ItemIndex = 0
                  TabOrder = 0
                  Text = 'SMTP '#1072#1082#1082#1072#1091#1085#1090#1099
                  OnChange = ComboBox22Change
                  OnSelect = ComboBox22Select
                  Items.Strings = (
                    'SMTP '#1072#1082#1082#1072#1091#1085#1090#1099
                    'Socks')
                end
                object CheckBox14: TCheckBox
                  Left = 12
                  Top = 40
                  Width = 200
                  Height = 17
                  Caption = #1048#1089#1087#1086#1083#1100#1079#1086#1074#1072#1090#1100' '#1087#1088#1086#1082#1089#1080
                  TabOrder = 1
                  OnClick = CheckBox14Click
                end
              end
              object GroupBox5: TGroupBox
                AlignWithMargins = True
                Left = 3
                Top = 72
                Width = 330
                Height = 317
                Align = alLeft
                Caption = #1057#1087#1080#1089#1086#1082' '#1072#1082#1082#1072#1091#1085#1090#1086#1074
                TabOrder = 1
                Margins.Left = 8
                Margins.Top = 4
                Margins.Right = 0
                Margins.Bottom = 8
                object Panel13: TPanel
                  Left = 2
                  Top = 17
                  Width = 306
                  Height = 52
                  Align = alTop
                  BevelOuter = bvNone
                  TabOrder = 0
                  object Label12: TLabel
                    Left = 10
                    Top = 30
                    Width = 102
                    Height = 15
                    Caption = #1050#1086#1083#1080#1095#1077#1089#1090#1074#1086' '#1089#1090#1088#1086#1082':'
                  end
                  object RadioButton3: TRadioButton
                    Left = 10
                    Top = 8
                    Width = 90
                    Height = 17
                    Caption = #1057#1083#1091#1095#1072#1081#1085#1086
                    Checked = True
                    TabOrder = 0
                    TabStop = True
                    OnClick = RadioButton3Click
                  end
                  object RadioButton4: TRadioButton
                    Left = 110
                    Top = 8
                    Width = 150
                    Height = 17
                    Caption = #1055#1086#1089#1083#1077#1076#1086#1074#1072#1090#1077#1083#1100#1085#1086
                    TabOrder = 1
                    OnClick = RadioButton4Click
                  end
                end
                object Panel14: TPanel
                  Left = 2
                  Top = 280
                  Width = 306
                  Height = 40
                  Align = alBottom
                  BevelOuter = bvNone
                  TabOrder = 1
                  object SpeedButton77: TButton
                    Left = 8
                    Top = 7
                    Width = 76
                    Height = 26
                    Caption = #1048#1084#1087#1086#1088#1090
                    OnClick = SpeedButton77Click
                  end
                  object SpeedButton80: TButton
                    Left = 90
                    Top = 7
                    Width = 100
                    Height = 26
                    Caption = #1055#1077#1088#1077#1084#1077#1096#1072#1090#1100
                    OnClick = SpeedButton80Click
                  end
                  object SpeedButton19: TButton
                    Left = 196
                    Top = 7
                    Width = 140
                    Height = 26
                    Caption = #1059#1076#1072#1083#1080#1090#1100' '#1085#1077#1088#1072#1073#1086#1095#1080#1077
                    OnClick = SpeedButton19Click
                  end
                end
                object RichEdit5: TRichEdit
                  AlignWithMargins = True
                  Left = 5
                  Top = 68
                  Width = 300
                  Height = 209
                  Align = alClient
                  Font.Charset = RUSSIAN_CHARSET
                  Font.Color = clWindowText
                  Font.Height = -12
                  Font.Name = 'Segoe UI'
                  Font.Style = []
                  MaxLength = 104857600
                  ParentFont = False
                  ScrollBars = ssBoth
                  TabOrder = 2
                  WordWrap = False
                  Zoom = 100
                  OnChange = RichEdit5Change
                end
              end
              object GroupBox4: TGroupBox
                AlignWithMargins = True
                Left = 319
                Top = 72
                Width = 314
                Height = 317
                Align = alClient
                Caption = #1057#1087#1080#1089#1086#1082' '#1087#1088#1086#1082#1089#1080
                TabOrder = 2
                Margins.Left = 8
                Margins.Top = 4
                Margins.Right = 8
                Margins.Bottom = 8
                object Panel15: TPanel
                  Left = 2
                  Top = 17
                  Width = 310
                  Height = 52
                  Align = alTop
                  BevelOuter = bvNone
                  TabOrder = 0
                  object Label13: TLabel
                    Left = 10
                    Top = 30
                    Width = 102
                    Height = 15
                    Caption = #1050#1086#1083#1080#1095#1077#1089#1090#1074#1086' '#1089#1090#1088#1086#1082':'
                  end
                  object RadioButton1: TRadioButton
                    Left = 10
                    Top = 8
                    Width = 90
                    Height = 17
                    Caption = #1057#1083#1091#1095#1072#1081#1085#1086
                    Checked = True
                    TabOrder = 0
                    TabStop = True
                    OnClick = RadioButton1Click
                  end
                  object RadioButton2: TRadioButton
                    Left = 110
                    Top = 8
                    Width = 150
                    Height = 17
                    Caption = #1055#1086#1089#1083#1077#1076#1086#1074#1072#1090#1077#1083#1100#1085#1086
                    TabOrder = 1
                    OnClick = RadioButton2Click
                  end
                end
                object Panel16: TPanel
                  Left = 2
                  Top = 253
                  Width = 310
                  Height = 72
                  Align = alBottom
                  BevelOuter = bvNone
                  TabOrder = 1
                  object SpeedButton78: TButton
                    Left = 8
                    Top = 7
                    Width = 76
                    Height = 26
                    Caption = #1048#1084#1087#1086#1088#1090
                    OnClick = SpeedButton78Click
                  end
                  object SpeedButton81: TButton
                    Left = 90
                    Top = 7
                    Width = 100
                    Height = 26
                    Caption = #1055#1077#1088#1077#1084#1077#1096#1072#1090#1100
                    OnClick = SpeedButton81Click
                  end
                  object SpeedButton79: TButton
                    Left = 196
                    Top = 7
                    Width = 100
                    Height = 26
                    Caption = #1042#1099#1075#1088#1091#1079#1080#1090#1100
                    OnClick = SpeedButton79Click
                  end
                  object CheckBox25: TCheckBox
                    Left = 246
                    Top = 44
                    Width = 70
                    Height = 17
                    Caption = #1057' URL'
                    TabOrder = 0
                    Anchors = [akTop, akRight]
                    OnClick = CheckBox25Click
                  end
                  object Edit60: TEdit
                    Left = 8
                    Top = 41
                    Width = 230
                    Height = 23
                    TabOrder = 1
                    Text = 'http://'
                    Anchors = [akLeft, akTop, akRight]
                    OnChange = Edit60Change
                  end
                end
                object RichEdit4: TRichEdit
                  AlignWithMargins = True
                  Left = 5
                  Top = 68
                  Width = 304
                  Height = 182
                  Align = alClient
                  Font.Charset = RUSSIAN_CHARSET
                  Font.Color = clWindowText
                  Font.Height = -12
                  Font.Name = 'Segoe UI'
                  Font.Style = []
                  MaxLength = 104857600
                  ParentFont = False
                  ScrollBars = ssBoth
                  TabOrder = 2
                  WordWrap = False
                  Zoom = 100
                  OnChange = RichEdit4Change
                end
              end
            end
            object TabSheet30: TTabSheet
              Caption = 'DKIM'
              ImageIndex = 3
              object CheckBox21: TCheckBox
                Left = 12
                Top = 10
                Width = 300
                Height = 17
                Caption = #1055#1086#1076#1087#1080#1089#1099#1074#1072#1090#1100' '#1087#1080#1089#1100#1084#1072' DKIM'
                TabOrder = 0
                OnClick = CheckBox21Click
              end
              object LabelDkimKeys: TLabel
                Left = 12
                Top = 44
                Caption = #1057#1086#1093#1088#1072#1085#1105#1085#1085#1099#1077' '#1082#1083#1102#1095#1080
              end
              object DkimKeyList: TComboBox
                Left = 136
                Top = 40
                Width = 220
                Height = 23
                Style = csDropDownList
                TabOrder = 1
                OnSelect = DkimKeyListSelect
              end
              object DkimDeleteBtn: TButton
                Left = 362
                Top = 39
                Width = 120
                Height = 26
                Caption = #1059#1076#1072#1083#1080#1090#1100' '#1082#1083#1102#1095
                OnClick = DkimDeleteBtnClick
              end
              object Label32: TLabel
                Left = 12
                Top = 76
                Caption = #1044#1086#1084#1077#1085
              end
              object Edit59: TEdit
                Left = 136
                Top = 72
                Width = 220
                Height = 23
                TabOrder = 2
                OnChange = DkimFieldsChange
              end
              object Label53: TLabel
                Left = 370
                Top = 76
                Caption = #1057#1077#1083#1077#1082#1090#1086#1088
              end
              object Edit35: TEdit
                Left = 432
                Top = 72
                Width = 120
                Height = 23
                TabOrder = 3
                OnChange = DkimFieldsChange
              end
              object LabelDkimBits: TLabel
                Left = 12
                Top = 108
                Caption = #1044#1083#1080#1085#1072' '#1082#1083#1102#1095#1072
              end
              object DkimBits: TComboBox
                Left = 136
                Top = 104
                Width = 90
                Height = 23
                Style = csDropDownList
                ItemIndex = 1
                TabOrder = 4
                Text = '2048'
                Items.Strings = (
                  '1024'
                  '2048'
                  '4096')
              end
              object SpeedButton75: TButton
                Left = 234
                Top = 103
                Width = 120
                Height = 26
                Caption = #1057#1086#1079#1076#1072#1090#1100' '#1082#1083#1102#1095
                OnClick = SpeedButton75Click
              end
              object SpeedButton76: TButton
                Left = 360
                Top = 103
                Width = 100
                Height = 26
                Caption = #1057#1086#1093#1088#1072#1085#1080#1090#1100
                OnClick = SpeedButton76Click
              end
              object DkimCheckBtn: TButton
                Left = 466
                Top = 103
                Width = 100
                Height = 26
                Caption = #1055#1088#1086#1074#1077#1088#1080#1090#1100
                OnClick = DkimCheckBtnClick
              end
              object GroupBox8: TGroupBox
                Left = 8
                Top = 138
                Width = 336
                Height = 144
                Caption = #1047#1072#1082#1088#1099#1090#1099#1081' '#1082#1083#1102#1095' (PEM)'
                TabOrder = 5
                object RichEdit8: TRichEdit
                  AlignWithMargins = True
                  Left = 5
                  Top = 20
                  Width = 326
                  Height = 117
                  Align = alClient
                  Font.Charset = DEFAULT_CHARSET
                  Font.Color = clWindowText
                  Font.Height = -12
                  Font.Name = 'Consolas'
                  Font.Style = []
                  ParentFont = False
                  PlainText = True
                  ScrollBars = ssVertical
                  TabOrder = 0
                  Zoom = 100
                  OnChange = DkimFieldsChange
                end
              end
              object DmarcGroup: TGroupBox
                Left = 352
                Top = 138
                Width = 320
                Height = 144
                Caption = 'DMARC'
                TabOrder = 6
                Anchors = [akLeft, akTop, akRight]
                object LabelDmarcPolicy: TLabel
                  Left = 12
                  Top = 28
                  Caption = #1055#1086#1083#1080#1090#1080#1082#1072
                end
                object DmarcPolicy: TComboBox
                  Left = 110
                  Top = 24
                  Width = 190
                  Height = 23
                  Style = csDropDownList
                  ItemIndex = 0
                  TabOrder = 0
                  Text = 'none - '#1090#1086#1083#1100#1082#1086' '#1086#1090#1095#1105#1090#1099
                  Anchors = [akLeft, akTop, akRight]
                  OnSelect = DmarcChange
                  Items.Strings = (
                    'none - '#1090#1086#1083#1100#1082#1086' '#1086#1090#1095#1105#1090#1099
                    'quarantine - '#1074' '#1089#1087#1072#1084
                    'reject - '#1086#1090#1082#1083#1086#1085#1103#1090#1100)
                end
                object LabelDmarcRua: TLabel
                  Left = 12
                  Top = 60
                  Caption = #1054#1090#1095#1105#1090#1099' (rua)'
                end
                object DmarcRua: TEdit
                  Left = 110
                  Top = 56
                  Width = 190
                  Height = 23
                  TabOrder = 1
                  TextHint = 'dmarc@'#1074#1072#1096'-'#1076#1086#1084#1077#1085
                  Anchors = [akLeft, akTop, akRight]
                  OnChange = DmarcChange
                end
                object LabelDmarcPct: TLabel
                  Left = 12
                  Top = 92
                  Caption = #1055#1088#1086#1094#1077#1085#1090' (pct)'
                end
                object DmarcPct: TEdit
                  Left = 110
                  Top = 88
                  Width = 60
                  Height = 23
                  NumbersOnly = True
                  TabOrder = 2
                  Text = '100'
                  OnChange = DmarcChange
                end
                object DmarcStrict: TCheckBox
                  Left = 12
                  Top = 118
                  Width = 300
                  Height = 17
                  Caption = #1057#1090#1088#1086#1075#1086#1077' '#1074#1099#1088#1072#1074#1085#1080#1074#1072#1085#1080#1077' (adkim=s, aspf=s)'
                  TabOrder = 3
                  OnClick = DmarcChange
                end
              end
              object DkimDnsGroup: TGroupBox
                Left = 8
                Top = 290
                Width = 664
                Height = 100
                Anchors = [akLeft, akTop, akRight, akBottom]
                Caption = 'DNS-'#1079#1072#1087#1080#1089#1080' '#1080' '#1087#1088#1086#1074#1077#1088#1082#1072
                TabOrder = 7
                object DkimDnsMemo: TMemo
                  AlignWithMargins = True
                  Left = 5
                  Top = 20
                  Width = 662
                  Height = 101
                  Align = alClient
                  Font.Charset = DEFAULT_CHARSET
                  Font.Color = clWindowText
                  Font.Height = -12
                  Font.Name = 'Consolas'
                  Font.Style = []
                  ParentFont = False
                  ReadOnly = True
                  ScrollBars = ssBoth
                  TabOrder = 0
                  WordWrap = False
                end
              end
            end
          end
        end
      end
      object TabSheet4: TTabSheet
        Caption = #1046#1091#1088#1085#1072#1083
        ImageIndex = 3
        object Panel17: TPanel
          Left = 0
          Top = 0
          Width = 706
          Height = 457
          Align = alClient
          ParentBackground = False
          TabOrder = 0
          BevelOuter = bvNone
          object Panel18: TPanel
            Left = 1
            Top = 1
            Width = 704
            Height = 250
            Align = alTop
            BevelOuter = bvNone
            TabOrder = 0
            object StringGrid2: TStringGrid
              Left = 12
              Top = 12
              Width = 220
              Height = 230
              ColCount = 2
              DefaultColWidth = 113
              DefaultRowHeight = 24
              FixedCols = 0
              RowCount = 1
              FixedRows = 0
              Options = [goFixedVertLine, goFixedHorzLine, goVertLine, goHorzLine, goColSizing, goRowSelect]
              ScrollBars = ssVertical
              TabOrder = 0
              OnMouseUp = StringGrid2MouseUp
              OnDrawCell = StringGrid2DrawCell
            end
            object GroupBox17: TGroupBox
              Left = 240
              Top = 6
              Width = 150
              Height = 236
              Caption = #1060#1080#1083#1100#1090#1088#1099
              TabOrder = 1
              object SpeedButton26: TButton
                Left = 12
                Top = 24
                Width = 126
                Height = 26
                Caption = #1044#1086#1073#1072#1074#1080#1090#1100
                OnClick = SpeedButton26Click
              end
              object SpeedButton27: TButton
                Left = 12
                Top = 54
                Width = 126
                Height = 26
                Caption = #1048#1079#1084#1077#1085#1080#1090#1100
                OnClick = SpeedButton27Click
              end
              object SpeedButton29: TButton
                Left = 12
                Top = 84
                Width = 126
                Height = 26
                Caption = #1055#1086#1082#1072#1079#1072#1090#1100
                OnClick = SpeedButton29Click
              end
              object SpeedButton28: TButton
                Left = 12
                Top = 114
                Width = 126
                Height = 26
                Caption = #1059#1076#1072#1083#1080#1090#1100
                OnClick = SpeedButton28Click
              end
              object SpeedButton36: TButton
                Left = 12
                Top = 144
                Width = 82
                Height = 26
                Caption = #1054#1095#1080#1089#1090#1080#1090#1100
                OnClick = SpeedButton36Click
              end
              object SpeedButton57: TButton
                Left = 98
                Top = 144
                Width = 40
                Height = 26
                Caption = #1042#1089#1077
                OnClick = SpeedButton57Click
              end
              object SpeedButton56: TButton
                Left = 12
                Top = 174
                Width = 126
                Height = 26
                Caption = #1042' '#1073#1072#1079#1091
                OnClick = SpeedButton56Click
              end
            end
            object GroupBox18: TGroupBox
              Left = 398
              Top = 146
              Width = 296
              Height = 96
              Caption = #1046#1091#1088#1085#1072#1083
              TabOrder = 2
              Anchors = [akLeft, akTop, akRight]
              object SpeedButton31: TButton
                Left = 12
                Top = 24
                Width = 86
                Height = 26
                Caption = #1054#1095#1080#1089#1090#1080#1090#1100
                OnClick = SpeedButton31Click
              end
              object SpeedButton30: TButton
                Left = 104
                Top = 24
                Width = 86
                Height = 26
                Caption = #1057#1086#1093#1088#1072#1085#1080#1090#1100
                OnClick = SpeedButton30Click
              end
              object SpeedButton66: TButton
                Left = 196
                Top = 24
                Width = 86
                Height = 26
                Caption = #1054#1073#1085#1086#1074#1080#1090#1100
                OnClick = SpeedButton66Click
              end
              object CheckBox24: TCheckBox
                Left = 12
                Top = 62
                Width = 160
                Height = 17
                Caption = #1040#1074#1090#1086#1086#1073#1085#1086#1074#1083#1077#1085#1080#1077
                TabOrder = 0
                OnClick = CheckBox24Click
              end
            end
            object GroupBox25: TGroupBox
              Left = 398
              Top = 6
              Width = 296
              Height = 62
              Caption = #1044#1086#1087#1086#1083#1085#1080#1090#1077#1083#1100#1085#1086
              TabOrder = 3
              Anchors = [akLeft, akTop, akRight]
              object SpeedButton59: TButton
                Left = 12
                Top = 24
                Width = 92
                Height = 26
                Caption = #1040#1074#1090#1086#1089#1090#1086#1087
                OnClick = SpeedButton59Click
              end
              object Label34: TLabel
                Left = 112
                Top = 29
                Width = 97
                Height = 15
                Caption = #1047#1072#1084#1086#1088#1086#1079#1082#1072', '#1084#1080#1085
              end
              object Edit64: TEdit
                Left = 228
                Top = 25
                Width = 56
                Height = 23
                TabOrder = 0
                Anchors = [akTop, akRight]
                OnChange = Edit64Change
              end
            end
            object GroupBox2: TGroupBox
              Left = 398
              Top = 76
              Width = 296
              Height = 62
              Caption = #1058#1072#1073#1083#1080#1095#1085#1099#1081' '#1074#1080#1076
              TabOrder = 4
              Anchors = [akLeft, akTop, akRight]
              object SpeedButton42: TButton
                Left = 12
                Top = 24
                Width = 180
                Height = 26
                Caption = #1054#1090#1082#1088#1099#1090#1100' '#1089#1086#1093#1088#1072#1085#1105#1085#1085#1099#1077
                OnClick = SpeedButton42Click
              end
            end
          end
          object Memo1: TMemo
            AlignWithMargins = True
            Left = 11
            Top = 235
            Width = 684
            Height = 211
            Margins.Left = 10
            Margins.Top = 10
            Margins.Right = 10
            Margins.Bottom = 10
            Align = alClient
            ReadOnly = True
            ScrollBars = ssVertical
            TabOrder = 1
          end
        end
      end
      object TabSheet5: TTabSheet
        Caption = #1041#1072#1079#1099' '#1088#1072#1089#1089#1099#1083#1082#1080
        ImageIndex = 4
        object Panel19: TPanel
          Left = 0
          Top = 0
          Width = 706
          Height = 457
          Align = alClient
          ParentBackground = False
          TabOrder = 0
          BevelOuter = bvNone
          Padding.Left = 0
          object Label36: TLabel
            Left = 12
            Top = 14
            Width = 84
            Height = 15
            Caption = #1057#1077#1081#1095#1072#1089' '#1074' '#1073#1072#1079#1077':'
          end
          object Label46: TLabel
            Left = 104
            Top = 14
            Width = 3
            Height = 15
            Font.Style = [fsBold]
            ParentFont = False
            Font.Charset = DEFAULT_CHARSET
            Font.Name = 'Segoe UI'
            Font.Height = -12
            Font.Color = clWindowText
          end
          object SpeedButton65: TButton
            Left = 584
            Top = 34
            Width = 110
            Height = 26
            Caption = #1055#1077#1088#1077#1089#1095#1080#1090#1072#1090#1100
            Anchors = [akTop, akRight]
            OnClick = SpeedButton65Click
          end
          object SpeedButton33: TButton
            Left = 480
            Top = 34
            Width = 96
            Height = 26
            Caption = #1054#1090#1082#1088#1099#1090#1100
            Anchors = [akTop, akRight]
            OnClick = SpeedButton33Click
          end
          object Edit12: TEdit
            Left = 12
            Top = 35
            Width = 460
            Height = 23
            TabOrder = 0
            Anchors = [akLeft, akTop, akRight]
            OnChange = Edit12Change
          end
          object StringGrid4: TStringGrid
            Left = 12
            Top = 90
            Width = 478
            Height = 163
            ColCount = 3
            DefaultColWidth = 95
            DefaultRowHeight = 24
            FixedCols = 0
            RowCount = 2
            Options = [goFixedVertLine, goFixedHorzLine, goVertLine, goHorzLine, goRangeSelect, goRowSelect]
            ScrollBars = ssVertical
            TabOrder = 1
            Anchors = [akLeft, akTop, akRight, akBottom]
            OnDblClick = StringGrid4DblClick
            OnDrawCell = StringGrid4DrawCell
          end
          object GroupBox19: TGroupBox
            Left = 12
            Top = 295
            Width = 682
            Height = 150
            Caption = #1054#1087#1077#1088#1072#1094#1080#1080' '#1089' '#1073#1072#1079#1086#1081
            TabOrder = 2
            Anchors = [akLeft, akRight, akBottom]
            object SpeedButton17: TButton
              Left = 194
              Top = 26
              Width = 140
              Height = 26
              Caption = #1042#1099#1073#1088#1072#1090#1100' '#1080#1079' '#1073#1072#1079#1099
              OnClick = SpeedButton17Click
            end
            object SpeedButton32: TButton
              Left = 558
              Top = 60
              Width = 110
              Height = 26
              Caption = #1042#1099#1095#1077#1089#1090#1100
              Anchors = [akTop, akRight]
              OnClick = SpeedButton32Click
            end
            object SpeedButton38: TButton
              Left = 400
              Top = 60
              Width = 90
              Height = 26
              Caption = #1054#1073#1079#1086#1088
              Anchors = [akTop, akRight]
              OnClick = SpeedButton38Click
            end
            object SpeedButton40: TButton
              Left = 538
              Top = 26
              Width = 130
              Height = 26
              Caption = #1055#1077#1088#1077#1084#1077#1096#1072#1090#1100
              Anchors = [akTop, akRight]
              OnClick = SpeedButton40Click
            end
            object Edit36: TEdit
              Left = 96
              Top = 27
              Width = 90
              Height = 23
              TabOrder = 0
              OnChange = Edit36Change
            end
            object CheckBox15: TCheckBox
              Left = 498
              Top = 64
              Width = 52
              Height = 17
              Caption = 'URL'
              TabOrder = 1
              Anchors = [akTop, akRight]
              OnClick = CheckBox15Click
            end
            object Edit33: TEdit
              Left = 96
              Top = 61
              Width = 296
              Height = 23
              TabOrder = 2
              Anchors = [akLeft, akTop, akRight]
              TextHint = #1060#1072#1081#1083' '#1080#1083#1080' '#1072#1076#1088#1077#1089' '#1089#1086' '#1089#1087#1080#1089#1082#1086#1084' '#1076#1083#1103' '#1074#1099#1095#1080#1090#1072#1085#1080#1103
              OnChange = Edit33Change
            end
            object ProgressBar1: TProgressBar
              Left = 14
              Top = 98
              Width = 654
              Height = 8
              Smooth = True
              Step = 1
              TabOrder = 3
              Anchors = [akLeft, akTop, akRight]
            end
            object Label42: TLabel
              Left = 14
              Top = 114
              Width = 654
              Height = 17
              AutoSize = False
              EllipsisPosition = epEndEllipsis
              ShowHint = True
              Anchors = [akLeft, akTop, akRight]
            end
            object LabelTake: TLabel
              Left = 14
              Top = 31
              Caption = #1042#1079#1103#1090#1100' '#1089#1090#1088#1086#1082
            end
            object LabelSubtract: TLabel
              Left = 14
              Top = 65
              Caption = #1042#1099#1095#1077#1089#1090#1100
            end
          end
          object GroupBox10: TGroupBox
            Left = 498
            Top = 64
            Width = 196
            Height = 189
            Caption = #1054#1089#1090#1072#1083#1086#1089#1100' '#1086#1090#1087#1088#1072#1074#1080#1090#1100
            TabOrder = 3
            Anchors = [akTop, akRight]
            object Label80: TLabel
              Left = 14
              Top = 30
              Width = 7
              Height = 15
              Caption = '0'
              ParentFont = False
              Font.Charset = DEFAULT_CHARSET
              Font.Name = 'Segoe UI Semibold'
              Font.Height = -24
              Font.Style = []
              Font.Color = clWindowText
            end
            object SpeedButton84: TButton
              Left = 14
              Top = 108
              Width = 168
              Height = 26
              Caption = #1055#1077#1088#1077#1089#1095#1080#1090#1072#1090#1100
              OnClick = SpeedButton84Click
            end
          end
          object LabelBasesList: TLabel
            Left = 12
            Top = 70
            Caption = #1041#1072#1079#1099' '#1082#1072#1084#1087#1072#1085#1080#1080
          end
          object SpeedButton22: TButton
            Left = 12
            Top = 261
            Width = 100
            Height = 26
            Caption = #1044#1086#1073#1072#1074#1080#1090#1100
            Anchors = [akLeft, akBottom]
            OnClick = SpeedButton22Click
          end
          object SpeedButton39: TButton
            Left = 120
            Top = 261
            Width = 100
            Height = 26
            Caption = #1059#1076#1072#1083#1080#1090#1100
            Anchors = [akLeft, akBottom]
            OnClick = SpeedButton39Click
          end
          object SpeedButton49: TButton
            Left = 228
            Top = 261
            Width = 110
            Height = 26
            Caption = #1055#1077#1088#1077#1089#1095#1080#1090#1072#1090#1100
            Anchors = [akLeft, akBottom]
            OnClick = SpeedButton49Click
          end
        end
      end
      object TabSheet9: TTabSheet
        Caption = #1057#1090#1072#1090#1080#1089#1090#1080#1082#1072
        ImageIndex = 5
        object Panel20: TPanel
          Left = 0
          Top = 0
          Width = 706
          Height = 457
          Align = alClient
          ParentBackground = False
          TabOrder = 0
          BevelOuter = bvNone
          object Panel21: TPanel
            Left = 520
            Top = 1
            Width = 200
            Height = 455
            Align = alRight
            TabOrder = 0
            BevelOuter = bvNone
            object Label39: TLabel
              Left = 12
              Top = 184
              Width = 90
              Height = 15
              Caption = #1054#1090' '#1082#1072#1082#1086#1075#1086' '#1095#1080#1089#1083#1072
            end
            object Label40: TLabel
              Left = 12
              Top = 234
              Width = 91
              Height = 15
              Caption = #1044#1086' '#1082#1072#1082#1086#1075#1086' '#1095#1080#1089#1083#1072
            end
            object SpeedButton50: TButton
              Left = 12
              Top = 288
              Width = 176
              Height = 26
              Caption = #1055#1088#1080#1084#1077#1085#1080#1090#1100' '#1092#1080#1083#1100#1090#1088
              OnClick = SpeedButton50Click
            end
            object SpeedButton47: TButton
              Left = 12
              Top = 320
              Width = 176
              Height = 26
              Caption = #1054#1073#1085#1086#1074#1080#1090#1100
              OnClick = SpeedButton47Click
            end
            object SpeedButton48: TButton
              Left = 12
              Top = 352
              Width = 176
              Height = 26
              Caption = #1054#1095#1080#1089#1090#1080#1090#1100
              OnClick = SpeedButton48Click
            end
            object Label49: TLabel
              Left = 12
              Top = 390
              Width = 78
              Height = 15
              Caption = #1050#1083#1102#1095' '#1086#1092#1092#1077#1088#1072
            end
            object MonthCalendar1: TMonthCalendar
              Left = 12
              Top = 12
              Width = 167
              Height = 160
              Date = 41963.467593599540000000
              TabOrder = 0
              OnClick = MonthCalendar1Click
            end
            object Edit37: TEdit
              Left = 12
              Top = 202
              Width = 176
              Height = 23
              TabOrder = 1
              OnChange = Edit37Change
            end
            object Edit38: TEdit
              Left = 12
              Top = 252
              Width = 176
              Height = 23
              TabOrder = 2
              OnChange = Edit38Change
            end
          end
          object DateBaseTable: TStringGrid
            Left = 1
            Top = 1
            Width = 519
            Height = 455
            Align = alClient
            ColCount = 6
            DefaultColWidth = 80
            DefaultRowHeight = 24
            FixedCols = 0
            RowCount = 2
            Options = [goFixedVertLine, goFixedHorzLine, goVertLine, goHorzLine, goColSizing, goRowSelect]
            ScrollBars = ssVertical
            TabOrder = 1
            AlignWithMargins = True
            Margins.Left = 0
            Margins.Top = 0
            Margins.Right = 0
            Margins.Bottom = 0
            OnDrawCell = DateBaseTableDrawCell
          end
        end
      end
      object TabSheet15: TTabSheet
        Caption = #1052#1072#1082#1088#1086#1089#1099
        ImageIndex = 6
        object Panel31: TPanel
          Left = 0
          Top = 0
          Width = 706
          Height = 457
          Align = alClient
          BevelOuter = bvNone
          ParentBackground = False
          TabOrder = 0
          object Label77: TLabel
            Left = 14
            Top = 18
            Width = 52
            Height = 15
            Caption = 'Boundary'
          end
          object Label9: TLabel
            Left = 14
            Top = 50
            Width = 61
            Height = 15
            Caption = #1050#1086#1076#1080#1088#1086#1074#1082#1072
          end
          object SpeedButton43: TSpeedButton
            Left = 314
            Top = 43
            Width = 28
            Height = 28
            Flat = True
            OnClick = SpeedButton43Click
          end
          object Edit11: TEdit
            Left = 110
            Top = 14
            Width = 300
            Height = 23
            TabOrder = 0
            OnChange = Edit11Change
          end
          object ComboBox7: TComboBox
            Left = 110
            Top = 46
            Width = 200
            Height = 23
            Style = csDropDownList
            TabOrder = 1
            OnSelect = ComboBox7Select
          end
          object CheckBox5: TCheckBox
            Left = 350
            Top = 49
            Width = 100
            Height = 17
            Caption = #1057#1083#1091#1095#1072#1081#1085#1086
            TabOrder = 2
            OnClick = CheckBox5Click
          end
        end
      end
    end
    object StatusBar1: TStatusBar
      Left = 1
      Top = 547
      Width = 734
      Height = 19
      Panels = <
        item
          Width = 255
        end>
    end
    object StringGrid3: TStringGrid
      Left = 576
      Top = 511
      Width = 24
      Height = 32
      ColCount = 9
      Ctl3D = True
      DefaultColWidth = 80
      DefaultRowHeight = 18
      DoubleBuffered = True
      FixedCols = 0
      Options = [goFixedVertLine, goFixedHorzLine, goVertLine, goHorzLine, goColSizing, goRowSelect]
      ParentCtl3D = False
      ParentDoubleBuffered = False
      TabOrder = 3
      Visible = False
      OnDrawCell = StringGrid3DrawCell
      OnMouseUp = StringGrid3MouseUp
    end
    object RichEdit3: TRichEdit
      Left = 707
      Top = 511
      Width = 23
      Height = 30
      Font.Charset = RUSSIAN_CHARSET
      Font.Color = clWindowText
      Font.Height = -12
      Font.Name = 'Segoe UI'
      Font.Style = []
      Lines.Strings = (
        'invalid mailbox'
        'User unknown'
        'No such user'
        'Recipient unknown'
        'Mailbox unavailable'
        'Not a valid mailbox'
        'User not found'
        'No mailbox here by that name'
        'Unknown user account'
        'Unknown pop3 account'
        'No such mail drop defined'
        'Mailbox disabled for this recipient'
        'not have receive mail privilege'
        'email account has been suspended'
        'unknown user'
        'no such email in domain'
        'unknown local part'
        'deleted'
        '5.7.1'
        'Recipient address rejected'
        'blocked'
        'Unroutable sender address'
        'Sender address rejected'
        'spam message'
        'SMTP server custom timeout error'
        '451 Try again later'
        '421 Ratelimit exceeded'
        'try again later'
        'utf-8'
        'base-64'
        'windows-1251'
        'windows-1252'
        'koi8-r'
        'quoted-printable'
        '7bit'
        '8bit'
        'base64'
        'text/html'
        'text/plain'
        'multipart/alternative')
      ParentFont = False
      TabOrder = 4
      Visible = False
      WordWrap = False
      Zoom = 100
    end
  end
  object Panel30: TPanel
    Left = 845
    Top = 511
    Width = 38
    Height = 30
    Padding.Left = 10
    Padding.Top = 10
    Padding.Right = 10
    Padding.Bottom = 10
    ParentBackground = False
    TabOrder = 2
    Visible = False
    BevelOuter = bvNone
    object PageControl4: TPageControl
      Left = 11
      Top = 11
      Width = 16
      Height = 8
      ActivePage = TabSheet13
      Align = alClient
      TabOrder = 0
      object TabSheet13: TTabSheet
        Caption = #1054#1073#1085#1086#1074#1083#1077#1085#1080#1077
        object RichEdit1: TRichEdit
          AlignWithMargins = True
          Left = 3
          Top = 3
          Width = 2
          Height = 0
          Align = alClient
          Alignment = taCenter
          BevelInner = bvNone
          BevelOuter = bvNone
          BorderStyle = bsNone
          Font.Charset = RUSSIAN_CHARSET
          Font.Color = clWindowText
          Font.Height = -12
          Font.Name = 'Segoe UI'
          Font.Style = []
          ParentFont = False
          ReadOnly = True
          ScrollBars = ssVertical
          TabOrder = 0
          Zoom = 100
        end
      end
    end
  end
  object LanguagesList: TRichEdit
    Left = 889
    Top = 511
    Width = 21
    Height = 25
    Font.Charset = RUSSIAN_CHARSET
    Font.Color = clWindowText
    Font.Height = -12
    Font.Name = 'Segoe UI'
    Font.Style = []
    ParentFont = False
    TabOrder = 4
    Visible = False
    WordWrap = False
    Zoom = 100
  end
  object SystemsMacros: TRichEdit
    Left = 904
    Top = 522
    Width = 18
    Height = 21
    Font.Charset = RUSSIAN_CHARSET
    Font.Color = clWindowText
    Font.Height = -12
    Font.Name = 'Segoe UI'
    Font.Style = []
    Lines.Strings = (
      'FROM_NAME'
      'FROM_ADDRESS'
      'SUBJECT'
      'BOUNDARY'
      'PROXY'
      'LOGIN'
      'DOMAIN'
      'RND_ALL'
      'RND_IP'
      'DATE_TIME'
      'OR'
      'RANGE'
      'TAG_OPEN'
      'TAG_CLOSE'
      'STR_OPEN'
      'STR_CLOSE'
      'RESYM_OPEN'
      'RESYM_CLOSE'
      'STR_INVIS'
      'MESSAGE'
      'USER_'
      'RND_SYMBOLS'
      'RECIPIENT_NAME'
      'MULTI'
      'URL_OPEN'
      'URL_CLOSE'
      'BASE64_OPEN'
      'BASE64_CLOSE'
      'GET'
      'HEX'
      'RECIPIENTS'
      'ENCODING')
    ParentFont = False
    PlainText = True
    TabOrder = 5
    Visible = False
    WordWrap = False
    Zoom = 100
  end
  object PopupMenu1: TPopupMenu
    Left = 48
    Top = 256
    object N1: TMenuItem
      Caption = #1050#1072#1090#1077#1075#1086#1088#1080#1080
      object N3: TMenuItem
        Caption = #1044#1086#1073#1072#1074#1080#1090#1100
        OnClick = N3Click
      end
      object N4: TMenuItem
        Caption = #1059#1076#1072#1083#1080#1090#1100
        OnClick = N4Click
      end
    end
    object N2: TMenuItem
      Caption = #1050#1072#1084#1087#1072#1085#1080#1080
      object N5: TMenuItem
        Caption = #1044#1086#1073#1072#1074#1080#1090#1100
        OnClick = N5Click
      end
      object N6: TMenuItem
        Caption = #1059#1076#1072#1083#1080#1090#1100
        OnClick = N6Click
      end
    end
  end
  object SaveDialog1: TSaveDialog
    OnCanClose = SaveDialog1CanClose
    Left = 680
    Top = 373
  end
  object OpenBase: TOpenDialog
    OnCanClose = OpenBaseCanClose
    Left = 888
    Top = 372
  end
  object Timer1: TTimer
    Enabled = False
    OnTimer = Timer1Timer
    Left = 728
    Top = 325
  end
  object BlackListOpen: TOpenDialog
    OnCanClose = BlackListOpenCanClose
    Left = 888
    Top = 285
  end
  object PopupMenu2: TPopupMenu
    Left = 88
    Top = 253
    object N7: TMenuItem
      Caption = #1055#1077#1088#1077#1080#1084#1077#1085#1086#1074#1072#1090#1100
      OnClick = N7Click
    end
    object N9: TMenuItem
      Caption = #1055#1077#1088#1077#1084#1077#1096#1072#1090#1100
      OnClick = N9Click
    end
  end
  object OpenAllBase: TOpenDialog
    Left = 888
    Top = 245
  end
  object OpenUpdateBase: TOpenDialog
    Left = 888
    Top = 206
  end
  object PopupAllBases: TPopupMenu
    Left = 128
    Top = 253
    object N8: TMenuItem
      Caption = #1055#1077#1088#1077#1080#1084#1077#1085#1086#1074#1072#1090#1100
    end
  end
  object DateTimer: TTimer
    Enabled = False
    Interval = 10000
    OnTimer = DateTimerTimer
    Left = 688
    Top = 325
  end
  object OpenAuthAccount: TOpenDialog
    OnCanClose = OpenAuthAccountCanClose
    Left = 886
    Top = 163
  end
  object OpenProxy: TOpenDialog
    OnCanClose = OpenProxyCanClose
    Left = 886
    Top = 123
  end
  object PopupMenuStat: TPopupMenu
    Left = 168
    Top = 256
    object N10: TMenuItem
      Caption = #1054#1073#1085#1091#1083#1080#1090#1100
      OnClick = N10Click
    end
  end
  object ImageList1: TImageList
    Left = 758
    Top = 373
    Bitmap = {
      494C010103000800D00110001000FFFFFFFFFF10FFFFFFFFFFFFFFFF424D3600
      0000000000003600000028000000400000001000000001002000000000000010
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      00000000000000000000000000000000000000000000CC8760BFC0612DFFE0B1
      9680FBF5F1100000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000066AA7E9933884FCC3388
      4FCC33884FCC33884FCC33884FCC33884FCC33884FCC33884FCC33884FCC3388
      4FCC33884FCC33884FCC66AA7E99000000000000000000000000E4B49780CF6D
      32FFD37033FFD77434FFECBA99800000000000000000E4B49780CF6D32FFD370
      33FFD77434FFECBA9980000000000000000000000000BD5F2DFFE0854CFFD57B
      42FFCF7B49DFEFD0BE5000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      00000000000000000000000000000000000000000000339F61CC6CD9A3FF65D2
      9CFF65D29CFF55C78EFF3DB87BFF3AB779FF3BBA7BFF3CBD7DFF3DC07FFF3EC2
      80FF3EC582FF48CE8BFF339F61CC000000000000000000000000C96930FFE38E
      56FFEDA266FFF3AF6FFFD87434FF0000000000000000C96930FFE38E56FFEDA2
      66FFF3AF6FFFD87434FF000000000000000000000000BE602DFFDF7E42FFE081
      43FFE59154FFD67A3EFFDE9366BFF9EDE5200000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000033AE6DCC7FEBB5FF7BE8
      B2FF7BE8B2FF7BE8B2FF75E4ADFF62DC9FFF59DB9AFF58DC9AFF59DE9CFF59DF
      9CFF5AE19DFF5EE6A2FF33AE6DCC000000000000000000000000C86830FFE187
      50FFE07D39FFECA165FFD47133FF0000000000000000C86830FFE18750FFE07D
      39FFECA165FFD47133FF000000000000000000000000BF612DFFDF7A3FFFDB73
      32FFE17F3DFFEA9959FFE79758FFDC7C3CFFEDBA9980FCF6F210000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000066CA979933B975CC33B9
      75CC33B975CC33B975CC33B975CC33B975CC33B975CC33B975CC33B975CC33B9
      75CC33B975CC33B975CC66CA9799000000000000000000000000C5662FFFDE7D
      47FFD86E2EFFE48F57FFCF6E32FF0000000000000000C5662FFFDE7D47FFD86E
      2EFFE48F57FFCF6E32FF000000000000000000000000BF602DFFDE763BFFDA71
      30FFDF7A37FFE3833EFFEA944FFFF0A765FFE89553FFDD874EDFF2D3BF500000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000C3642EFFDC76
      3FFFD36326FFDE814BFFCB6A31FF0000000000000000C3642EFFDC763FFFD363
      26FFDE814BFFCB6A31FF000000000000000000000000BE602DFFDC7137FFD96E
      2EFFDD7734FFE17F3AFFE58741FFE99048FFEFA15BFFEFA867FFDB8042FFDB92
      65BFF8ECE5200000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      00000000000000000000000000000000000000000000BC965FA0A16E2BD4A16E
      2BD4A16E2BD4A16E2BD4A16E2BD4A16E2BD4A16E2BD4A16E2BD4A16E2BD4A16E
      2BD4A16E2BD4A16E2BD4BC965FA0000000000000000000000000C0612DFFDB71
      39FFD26125FFDC7A45FFC7672FFF0000000000000000C0612DFFDB7139FFD261
      25FFDC7A45FFC7672FFF000000000000000000000000BC5F2CFFDB6C32FFD76A
      2BFFDB7231FFDE7936FFE2803BFFE58640FFE78B44FFE9914AFFEEA260FFE494
      56FFCE7137FFE2B2968000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      00000000000000000000000000000000000000000000B48227D8E7BE5FFFE0B7
      58FFE0B758FFE0B758FFE0B758FFD8AC47FFCC9C2EFFCD9D2CFFD09F2DFFD2A1
      2DFFD6A32EFFDFAD37FFB48227D8000000000000000000000000BC5F2CFFDB6C
      34FFD26125FFDC763FFFC3642EFF0000000000000000BC5F2CFFDB6B33FFD261
      25FFDC763FFFC3642EFF000000000000000000000000BB5D2CFFDC713AFFD567
      29FFD86D2DFFDB7332FFDE7936FFE17E3AFFE3823DFFE3833EFFE3833EFFE58B
      48FFE69659FFD17940FFE4BAA370000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      00000000000000000000000000000000000000000000C08D23DCF9D071FFF6CD
      6EFFF6CD6EFFF6CD6EFFF6CD6EFFF6CD6EFFF3C968FFEEC054FFEFBD49FFF0BE
      49FFF2BF49FFF7C44EFFC08D23DC000000000000000000000000B95C2BFFE07C
      48FFD4682EFFDB7139FFBE602DFF0000000000000000B95C2BFFDB6B33FFD261
      25FFDB7139FFBE602DFF000000000000000000000000B85C2BFFDD7845FFD770
      37FFD66B2EFFD86C2DFFDB7131FFDD7634FFDE7936FFDF7A37FFDF7A37FFE081
      40FFE59458FFCF763FFFE2B9A270000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      00000000000000000000000000000000000000000000D6B059A6C99721DEC997
      21DEC99721DEC99721DEC99721DEC99721DEC99721DEC99721DEC99721DEC997
      21DEC99721DEC99721DED6B059A6000000000000000000000000B5592AFFE184
      52FFD8743DFFDF7A45FFBA5D2CFF0000000000000000B5592AFFDC723CFFD261
      25FFDB6B33FFBA5D2CFF000000000000000000000000B65A2AFFDC7A48FFD66F
      38FFD7723AFFD97439FFD97134FFD97132FFDA7030FFDC7434FFE18447FFDC85
      4CFFC56833FFDBA6898FFAF5F110000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000B15629FFE18B
      5BFFD9753EFFE07D49FFB5592AFF0000000000000000B15629FFDF824FFFD56A
      30FFDD743EFFB5592AFF000000000000000000000000B3582AFFDC7C4CFFD46C
      37FFD66F38FFD77139FFD8733AFFD9753BFFDE7D45FFDF844DFFCB6D37FFCF88
      61BFF2E1D7300000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      000000000000000000000000000000000000000000006666BE993333A3CC3333
      A3CC3333A3CC3333A3CC3333A3CC3333A3CC3333A3CC3333A3CC3333A3CC3333
      A3CC3333A3CC3333A3CC6666BE99000000000000000000000000AD5328FFE390
      62FFD97740FFE18452FFB15629FF0000000000000000AD5328FFE18A5BFFD770
      38FFE07F4CFFB15629FF000000000000000000000000B05529FFDB7D4FFFD36A
      36FFD46C37FFD56E38FFD8713BFFDF7A45FFCF703CFFC36A3CEFE6C2AF600000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      000000000000000000000000000000000000000000003333B6CC5D50E9FF4A38
      E4FF4A38E4FF4A38E4FF4A38E4FF4A38E4FF4A38E4FF3926DEFF200AD7FF1C06
      D8FF1D06DBFF3523E2FF3333B6CC000000000000000000000000AA5129FFE395
      68FFDC7F4BFFE18B5BFFAD5228FF0000000000000000A95128FFE18F61FFDA79
      43FFE08756FFAD5228FF000000000000000000000000AD5328FFDB7E52FFD168
      35FFD36B38FFDA7645FFD47140FFBD5F2EFFD7A3888FFAF4F110000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      000000000000000000000000000000000000000000003333C2CC817AFCFF7468
      FBFF7468FBFF7468FBFF7468FBFF7468FBFF7468FBFF7468FBFF6E61FAFF5B4D
      F7FF5244F9FF6159FAFF3333C2CC000000000000000000000000A64E28FFDF93
      67FFE39568FFDF8D5FFFA84F27FF0000000000000000A54E27FFDE8E61FFE290
      62FFDE895AFFA84F27FF000000000000000000000000AA5027FFDA8055FFD674
      46FFD77B4FFFBF6336FFC6815FBFF1DFD6300000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      000000000000000000000000000000000000000000006666D6993333CACC3333
      CACC3333CACC3333CACC3333CACC3333CACC3333CACC3333CACC3333CACC3333
      CACC3333CACC3333CACC6666D699000000000000000000000000D0A49180A34B
      25FFA34B25FFA44C25FFD1A591800000000000000000D0A49180A34B25FFA34B
      25FFA44C25FFD1A59180000000000000000000000000A64D26FFDE8B62FFC770
      46FFB46038EFE0BEAE6000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      00000000000000000000000000000000000000000000BF8369AFA54C26FFC890
      779FF9F4F1100000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      000000000000000000000000000000000000424D3E000000000000003E000000
      2800000040000000100000000100010000000000800000000000000000000000
      000000000000000000000000FFFFFF00FFFFFFFF87FF00008001C18383FF0000
      8001C18380FF00008001C183803F00008001C183801F0000FFFFC18380070000
      8001C183800300008001C183800100008001C183800100008001C18380010000
      FFFFC183800700008001C183801F00008001C183803F00008001C18380FF0000
      8001C18383FF0000FFFFFFFF87FF000000000000000000000000000000000000
      000000000000}
  end
  object IdEncoderMIME1: TIdEncoderMIME
    FillChar = '='
    Left = 840
    Top = 302
  end
  object SynCompletionProposal1: TSynCompletionProposal
    Options = [scoLimitToMatchedText, scoUseInsertList, scoEndCharCompletion, scoCompleteWithTab, scoCompleteWithEnter]
    ItemList.Strings = (
      'FROM_NAME'
      'FROM_ADDRESS'
      'SUBJECT'
      'BOUNDARY'
      'PROXY'
      'LOGIN'
      'DOMAIN'
      'RND_ALL'
      'RND_IP'
      'DATE_TIME'
      'OR'
      'RANGE'
      'TAG_OPEN'
      'TAG_CLOSE'
      'STR_OPEN'
      'STR_CLOSE'
      'RESYM_OPEN'
      'RESYM_CLOSE'
      'STR_INVIS'
      'MESSAGE'
      'USER_'
      'RND_SYMBOLS'
      'RECIPIENT_NAME'
      'MULTI'
      'URL_OPEN'
      'URL_CLOSE'
      'BASE64_OPEN'
      'BASE64_CLOSE'
      'GET'
      'HEX'
      'RECIPIENTS'
      'ENCODING')
    InsertList.Strings = (
      '{%FROM_NAME%}'
      '{%FROM_ADDRESS%}'
      '{%SUBJECT%}'
      '{%BOUNDARY%}'
      '{%PROXY%}'
      '{%LOGIN%}'
      '{%DOMAIN%}'
      '{%RND_ALL(1;1;1;0;0;10-15)%}'
      '{%RND_IP(192.168.*.*)%}'
      '{%DATE_TIME(0)%}'
      '{%OR{1|2}%}'
      '{%RANGE(1800-2500)%}'
      '{%TAG_OPEN%}'
      '{%TAG_CLOSE%}'
      '{%STR_OPEN%}'
      '{%STR_CLOSE%}'
      '{%RESYM_OPEN%}'
      '{%RESYM_CLOSE%}'
      '{%STR_INVIS%}'
      '{%MESSAGE%}'
      '{%USER_MACROSNAME(1;1)%}'
      '{%RND_SYMBOLS(1;5-10)%}'
      '{%RECIPIENT_NAME%}'
      '{%MULTI{text/5-10}%}'
      '{%URL_OPEN%}'
      '{%URL_CLOSE%}'
      '{%BASE64_OPEN%}'
      '{%BASE64_CLOSE%}'
      '{%GET(http://)%}'
      '{%HEX(189)%}'
      '{%RECIPIENTS%}'
      '{%ENCODING%}')
    EndOfTokenChr = '()[]. {}'
    TriggerChars = '.'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -12
    Font.Name = 'Segoe UI'
    Font.Style = []
    TitleFont.Charset = DEFAULT_CHARSET
    TitleFont.Color = clBtnText
    TitleFont.Height = -12
    TitleFont.Name = 'Segoe UI'
    TitleFont.Style = [fsBold]
    Columns = <>
    ShortCut = 16416
    Editor = SynEdit1
    Left = 549
    Top = 198
  end
  object SynCompletionProposal2: TSynCompletionProposal
    Options = [scoLimitToMatchedText, scoUseInsertList, scoEndCharCompletion, scoCompleteWithTab, scoCompleteWithEnter]
    ItemList.Strings = (
      'FROM_NAME'
      'FROM_ADDRESS'
      'SUBJECT'
      'BOUNDARY'
      'PROXY'
      'LOGIN'
      'DOMAIN'
      'RND_ALL'
      'RND_IP'
      'DATE_TIME'
      'OR'
      'RANGE'
      'TAG_OPEN'
      'TAG_CLOSE'
      'STR_OPEN'
      'STR_CLOSE'
      'RESYM_OPEN'
      'RESYM_CLOSE'
      'STR_INVIS'
      'MESSAGE'
      'USER_'
      'RND_SYMBOLS'
      'RECIPIENT_NAME'
      'MULTI'
      'URL_OPEN'
      'URL_CLOSE'
      'BASE64_OPEN'
      'BASE64_CLOSE'
      'GET'
      'HEX'
      'RECIPIENTS'
      'ENCODING')
    InsertList.Strings = (
      '{%FROM_NAME%}'
      '{%FROM_ADDRESS%}'
      '{%SUBJECT%}'
      '{%BOUNDARY%}'
      '{%PROXY%}'
      '{%LOGIN%}'
      '{%DOMAIN%}'
      '{%RND_ALL(1;1;1;0;0;10-15)%}'
      '{%RND_IP(192.168.*.*)%}'
      '{%DATE_TIME(0)%}'
      '{%OR{1|2}%}'
      '{%RANGE(1800-2500)%}'
      '{%TAG_OPEN%}'
      '{%TAG_CLOSE%}'
      '{%STR_OPEN%}'
      '{%STR_CLOSE%}'
      '{%RESYM_OPEN%}'
      '{%RESYM_CLOSE%}'
      '{%STR_INVIS%}'
      '{%MESSAGE%}'
      '{%USER_MACROSNAME(1;1)%}'
      '{%RND_SYMBOLS(1;5-10)%}'
      '{%RECIPIENT_NAME%}'
      '{%MULTI{text/5-10}%}'
      '{%URL_OPEN%}'
      '{%URL_CLOSE%}'
      '{%BASE64_OPEN%}'
      '{%BASE64_CLOSE%}'
      '{%GET(http://)%}'
      '{%HEX(189)%}'
      '{%RECIPIENTS%}'
      '{%ENCODING%}')
    EndOfTokenChr = '()[]. '
    TriggerChars = '.'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -12
    Font.Name = 'Segoe UI'
    Font.Style = []
    TitleFont.Charset = DEFAULT_CHARSET
    TitleFont.Color = clBtnText
    TitleFont.Height = -12
    TitleFont.Name = 'Segoe UI'
    TitleFont.Style = [fsBold]
    Columns = <>
    ShortCut = 16416
    Editor = SynEdit2
    Left = 677
    Top = 238
  end
  object SynGeneralSyn1: TSynGeneralSyn
    CommentAttri.Foreground = clHotLight
    DetectPreprocessor = True
    KeyAttri.Foreground = clHotLight
    KeyWords.Strings = (
      'BASE64_CLOSE'
      'BASE64_OPEN'
      'BOUNDARY'
      'DATE_TIME'
      'DOMAIN'
      'ENCODING'
      'FROM_ADDRESS'
      'FROM_NAME'
      'HEX'
      'LOGIN'
      'MESSAGE'
      'MULTI'
      'OR'
      'PROXY'
      'RANGE'
      'RECIPIENT_NAME'
      'RECIPIENTS'
      'RESYM_CLOSE'
      'RESYM_OPEN'
      'RND_ALL'
      'RND_IP'
      'RND_SYMBOLS'
      'STR_CLOSE'
      'STR_INVIS'
      'STR_OPEN'
      'SUBJECT'
      'TAG_CLOSE'
      'TAG_OPEN'
      'URL'
      'URL_CLOSE'
      'URL_OPEN'
      'USER_')
    NumberAttri.Foreground = clHotLight
    PreprocessorAttri.Foreground = clHotLight
    SpaceAttri.Foreground = clHotLight
    StringAttri.Foreground = clHotLight
    SymbolAttri.Foreground = clHotLight
    Left = 456
    Top = 405
  end
  object OpenDialog1: TOpenDialog
    OnCanClose = OpenDialog1CanClose
    Left = 888
    Top = 421
  end
  object IdDecoderMIME1: TIdDecoderMIME
    FillChar = '='
    Left = 781
    Top = 262
  end
  object IdEncoderMIME2: TIdEncoderMIME
    FillChar = '='
    Left = 608
    Top = 317
  end
  object PopupMenuSpeed: TPopupMenu
    Left = 136
    Top = 408
    object N11: TMenuItem
      Caption = #1087#1080#1089#1077#1084'/'#1095#1072#1089
      Checked = True
      RadioItem = True
      OnClick = N11Click
    end
    object N12: TMenuItem
      Caption = #1087#1080#1089#1077#1084'/'#1084#1080#1085#1091#1090#1091
      RadioItem = True
      OnClick = N12Click
    end
  end
  object SynMultiSyn1: TSynMultiSyn
    Schemes = <
      item
        StartExpr = '{%'
        EndExpr = '%}'
        Highlighter = SynGeneralSyn1
        MarkerAttri.Background = clNone
        MarkerAttri.Foreground = clHighlight
        SchemeName = 'macros'
      end
      item
        CaseSensitive = False
        Highlighter = SynHTMLSyn1
        MarkerAttri.Background = clNone
        MarkerAttri.Style = []
        SchemeName = 'html'
      end>
    DefaultHighlighter = SynHTMLSyn1
    Left = 280
    Top = 389
  end
  object SynHTMLSyn1: TSynHTMLSyn
    Left = 368
    Top = 365
  end
end
