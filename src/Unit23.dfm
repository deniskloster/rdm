object Form23: TForm23
  Left = 0
  Top = 0
  Caption = 'SMTP-'#1089#1077#1088#1074#1077#1088#1099
  ClientHeight = 420
  ClientWidth = 660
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
    Width = 573
    Height = 100
    Align = alTop
    TabOrder = 0
    BevelOuter = bvNone
    object SpeedButton1: TButton
      Left = 12
      Top = 64
      Width = 100
      Height = 26
      Caption = #1044#1086#1073#1072#1074#1080#1090#1100
      OnClick = SpeedButton1Click
    end
    object SpeedButton2: TButton
      Left = 224
      Top = 64
      Width = 100
      Height = 26
      Caption = #1059#1076#1072#1083#1080#1090#1100
      OnClick = SpeedButton2Click
    end
    object Label1: TLabel
      Left = 12
      Top = 10
      Caption = #1044#1086#1084#1077#1085
    end
    object Label2: TLabel
      Left = 170
      Top = 10
      Caption = #1040#1076#1088#1077#1089
    end
    object Label3: TLabel
      Left = 398
      Top = 10
      Caption = #1055#1086#1088#1090
    end
    object SpeedButton3: TButton
      Left = 118
      Top = 64
      Width = 100
      Height = 26
      Caption = #1048#1079#1084#1077#1085#1080#1090#1100
      OnClick = SpeedButton3Click
    end
    object Label4: TLabel
      Left = 476
      Top = 10
      Caption = 'HELO'
    end
    object Edit1: TEdit
      Left = 12
      Top = 30
      Width = 150
      Height = 23
      TabOrder = 0
    end
    object Edit2: TEdit
      Left = 170
      Top = 30
      Width = 220
      Height = 23
      TabOrder = 1
    end
    object Edit3: TEdit
      Left = 398
      Top = 30
      Width = 70
      Height = 23
      TabOrder = 2
      Text = '25'
    end
    object CheckBox1: TCheckBox
      Left = 342
      Top = 69
      Width = 60
      Height = 17
      Caption = 'SSL'
      TabOrder = 3
    end
    object CheckBox2: TCheckBox
      Left = 412
      Top = 69
      Width = 130
      Height = 17
      Caption = #1041#1077#1079' '#1076#1086#1084#1077#1085#1072
      TabOrder = 4
    end
    object ComboBox1: TComboBox
      Left = 476
      Top = 30
      Width = 120
      Height = 23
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
    DefaultRowHeight = 24
    FixedCols = 0
    RowCount = 2
    Options = [goFixedVertLine, goFixedHorzLine, goVertLine, goHorzLine, goRowSelect]
    TabOrder = 1
    AlignWithMargins = True
    Margins.Left = 12
    Margins.Top = 0
    Margins.Right = 12
    Margins.Bottom = 12
    DefaultDrawing = False
    DrawingStyle = gdsClassic
    GridLineWidth = 0
    OnDrawCell = StringGrid1DrawCell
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
