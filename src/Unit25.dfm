object Form25: TForm25
  Left = 0
  Top = 0
  Caption = #1055#1088#1086#1092#1080#1083#1080
  ClientHeight = 381
  ClientWidth = 607
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -12
  Font.Name = 'Arial'
  Font.Style = []
  OldCreateOrder = False
  Position = poScreenCenter
  OnClose = FormClose
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 15
  object GroupBox1: TGroupBox
    AlignWithMargins = True
    Left = 3
    Top = 3
    Width = 185
    Height = 375
    Align = alLeft
    Caption = #1057#1087#1080#1089#1086#1082' '#1087#1088#1086#1092#1080#1083#1077#1081
    TabOrder = 0
    object ListBox1: TListBox
      AlignWithMargins = True
      Left = 5
      Top = 20
      Width = 175
      Height = 350
      Align = alClient
      BorderStyle = bsNone
      Color = clBtnFace
      ItemHeight = 15
      TabOrder = 0
      OnClick = ListBox1Click
    end
  end
  object GroupBox2: TGroupBox
    Left = 191
    Top = 0
    Width = 416
    Height = 381
    Align = alClient
    Caption = #1055#1072#1088#1072#1084#1077#1090#1088#1099' '#1087#1088#1086#1092#1080#1083#1103
    TabOrder = 1
    object CategoryButtons1: TCategoryButtons
      AlignWithMargins = True
      Left = 19
      Top = 147
      Width = 378
      Height = 222
      Margins.Left = 17
      Margins.Top = 10
      Margins.Right = 17
      Margins.Bottom = 10
      Align = alClient
      BevelInner = bvLowered
      ButtonFlow = cbfVertical
      ButtonOptions = [boAllowReorder, boAllowCopyingButtons, boFullSize, boGradientFill, boShowCaptions, boBoldCaptions, boUsePlusMinus, boCaptionOnlyBorder]
      Categories = <>
      DoubleBuffered = False
      ParentDoubleBuffered = False
      RegularButtonColor = clWhite
      SelectedButtonColor = 15132390
      TabOrder = 0
      OnCancelEdit = CategoryButtons1CancelEdit
      OnClick = CategoryButtons1Click
    end
    object Panel1: TPanel
      Left = 2
      Top = 17
      Width = 412
      Height = 120
      Align = alTop
      BevelOuter = bvNone
      TabOrder = 1
      object SpeedButton7: TSpeedButton
        Left = 303
        Top = 90
        Width = 89
        Height = 23
        Caption = #1054#1095#1080#1089#1090#1080#1090#1100
        OnClick = SpeedButton7Click
      end
      object SpeedButton2: TSpeedButton
        Left = 208
        Top = 61
        Width = 89
        Height = 23
        Caption = #1044#1086#1073#1072#1074#1080#1090#1100
        OnClick = SpeedButton2Click
      end
      object SpeedButton3: TSpeedButton
        Left = 17
        Top = 61
        Width = 89
        Height = 23
        Caption = #1044#1086#1073#1072#1074#1080#1090#1100
        OnClick = SpeedButton3Click
      end
      object SpeedButton6: TSpeedButton
        Left = 17
        Top = 90
        Width = 89
        Height = 23
        Caption = #1057#1086#1093#1088#1072#1085#1080#1090#1100
        OnClick = SpeedButton6Click
      end
      object SpeedButton4: TSpeedButton
        Left = 208
        Top = 90
        Width = 89
        Height = 23
        Caption = #1059#1076#1072#1083#1080#1090#1100
        OnClick = SpeedButton4Click
      end
      object SpeedButton5: TSpeedButton
        Left = 303
        Top = 61
        Width = 89
        Height = 23
        Caption = #1048#1079#1084#1077#1085#1080#1090#1100
        OnClick = SpeedButton5Click
      end
      object SpeedButton1: TSpeedButton
        Left = 112
        Top = 61
        Width = 89
        Height = 23
        Caption = #1059#1076#1072#1083#1080#1090#1100
        OnClick = SpeedButton1Click
      end
      object LabeledEdit3: TLabeledEdit
        Left = 208
        Top = 32
        Width = 185
        Height = 23
        EditLabel.Width = 147
        EditLabel.Height = 15
        EditLabel.Caption = #1053#1072#1080#1084#1077#1085#1086#1074#1072#1085#1080#1077' '#1082#1072#1090#1077#1075#1086#1088#1080#1080
        TabOrder = 0
      end
      object LabeledEdit1: TLabeledEdit
        Left = 17
        Top = 32
        Width = 185
        Height = 23
        EditLabel.Width = 141
        EditLabel.Height = 15
        EditLabel.Caption = #1053#1072#1080#1084#1077#1085#1086#1074#1072#1085#1080#1077' '#1087#1088#1086#1092#1080#1083#1103
        TabOrder = 1
      end
    end
  end
end
