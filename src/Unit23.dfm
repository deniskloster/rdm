object Form23: TForm23
  Left = 0
  Top = 0
  Caption = #1057#1087#1080#1089#1086#1082' smtp '#1089#1077#1088#1074#1077#1088#1086#1074
  ClientHeight = 320
  ClientWidth = 573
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
  object Panel1: TPanel
    Left = 0
    Top = 0
    Width = 573
    Height = 89
    Align = alTop
    TabOrder = 0
    object SpeedButton1: TSpeedButton
      Left = 8
      Top = 8
      Width = 73
      Height = 22
      Caption = #1044#1086#1073#1072#1074#1080#1090#1100
      OnClick = SpeedButton1Click
    end
    object SpeedButton2: TSpeedButton
      Left = 87
      Top = 8
      Width = 73
      Height = 22
      Caption = #1059#1076#1072#1083#1080#1090#1100
      OnClick = SpeedButton2Click
    end
    object Label1: TLabel
      Left = 8
      Top = 36
      Width = 36
      Height = 13
      Caption = #1044#1086#1084#1077#1085':'
    end
    object Label2: TLabel
      Left = 119
      Top = 36
      Width = 35
      Height = 13
      Caption = #1040#1076#1088#1077#1089':'
    end
    object Label3: TLabel
      Left = 255
      Top = 36
      Width = 29
      Height = 13
      Caption = #1055#1086#1088#1090':'
    end
    object SpeedButton3: TSpeedButton
      Left = 166
      Top = 8
      Width = 75
      Height = 22
      Caption = #1048#1079#1084#1077#1085#1080#1090#1100
      OnClick = SpeedButton3Click
    end
    object Label4: TLabel
      Left = 328
      Top = 36
      Width = 30
      Height = 13
      Caption = 'HELO:'
    end
    object Edit1: TEdit
      Left = 8
      Top = 56
      Width = 105
      Height = 21
      TabOrder = 0
    end
    object Edit2: TEdit
      Left = 119
      Top = 56
      Width = 130
      Height = 21
      TabOrder = 1
    end
    object Edit3: TEdit
      Left = 255
      Top = 56
      Width = 58
      Height = 21
      TabOrder = 2
      Text = '25'
    end
    object CheckBox1: TCheckBox
      Left = 255
      Top = 11
      Width = 97
      Height = 17
      Caption = 'SSL'
      TabOrder = 3
    end
    object CheckBox2: TCheckBox
      Left = 319
      Top = 11
      Width = 81
      Height = 17
      Caption = #1041#1077#1079' '#1076#1086#1084#1077#1085#1072
      TabOrder = 4
    end
    object ComboBox1: TComboBox
      Left = 319
      Top = 56
      Width = 90
      Height = 21
      Style = csDropDownList
      Ctl3D = True
      ItemIndex = 0
      ParentCtl3D = False
      TabOrder = 5
      Text = #1053#1077#1090
      Items.Strings = (
        #1053#1077#1090
        'HELO'
        'EHLO')
    end
  end
  object StringGrid1: TStringGrid
    Left = 0
    Top = 89
    Width = 573
    Height = 231
    Align = alClient
    ColCount = 6
    DefaultRowHeight = 18
    FixedCols = 0
    RowCount = 2
    Options = [goFixedVertLine, goFixedHorzLine, goVertLine, goHorzLine, goRowSelect]
    TabOrder = 1
    OnSelectCell = StringGrid1SelectCell
    ColWidths = (
      64
      64
      64
      64
      64
      64)
  end
end
