object Form26: TForm26
  Left = 0
  Top = 0
  Caption = #1046#1091#1088#1085#1072#1083#1099
  ClientHeight = 440
  ClientWidth = 760
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -12
  Font.Name = 'Segoe UI'
  Font.Style = []
  Menu = MainMenu1
  Position = poMainFormCenter
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 13
  object ListBox1: TListBox
    Left = 0
    Top = 0
    Width = 201
    Height = 365
    Align = alLeft
    ItemHeight = 13
    TabOrder = 0
    AlignWithMargins = True
    Margins.Left = 8
    Margins.Top = 8
    Margins.Right = 0
    Margins.Bottom = 8
    OnClick = ListBox1Click
  end
  object StringGrid1: TStringGrid
    Left = 201
    Top = 0
    Width = 508
    Height = 365
    Align = alClient
    ColCount = 7
    DefaultRowHeight = 24
    FixedCols = 0
    Options = [goFixedVertLine, goFixedHorzLine, goVertLine, goHorzLine, goRangeSelect, goColSizing, goRowSelect]
    TabOrder = 1
    AlignWithMargins = True
    Margins.Left = 8
    Margins.Top = 8
    Margins.Right = 8
    Margins.Bottom = 8
    DefaultDrawing = False
    DrawingStyle = gdsClassic
    GridLineWidth = 0
    OnDrawCell = StringGrid1DrawCell
    OnMouseUp = StringGrid1MouseUp
  end
  object MainMenu1: TMainMenu
    Left = 360
    Top = 248
    object N1: TMenuItem
      Caption = #1054#1095#1080#1089#1090#1080#1090#1100
      OnClick = N1Click
    end
  end
end
