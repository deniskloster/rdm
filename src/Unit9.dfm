object Form9: TForm9
  Left = 0
  Top = 0
  Caption = #1055#1088#1077#1076#1087#1088#1086#1089#1084#1086#1090#1088
  ClientHeight = 540
  ClientWidth = 780
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -12
  Font.Name = 'Segoe UI'
  Font.Style = []
  Menu = MainMenu1
  Position = poMainFormCenter
  PixelsPerInch = 96
  TextHeight = 13
  object PageControl1: TPageControl
    Left = 0
    Top = 0
    Width = 635
    Height = 300
    ActivePage = TabSheet2
    Align = alClient
    TabOrder = 0
    AlignWithMargins = True
    Margins.Left = 8
    Margins.Top = 8
    Margins.Right = 8
    Margins.Bottom = 8
    object TabSheet1: TTabSheet
      Caption = #1058#1077#1083#1086' '#1087#1080#1089#1100#1084#1072
      ExplicitLeft = 0
      ExplicitTop = 0
      ExplicitWidth = 0
      ExplicitHeight = 0
      object WebBrowser1: TMemo
        Left = 0
        Top = 0
        Width = 627
        Height = 272
        Align = alClient
        TabOrder = 0
        ExplicitLeft = 144
        ExplicitTop = 72
        ExplicitWidth = 300
        ExplicitHeight = 150
        ParentFont = False
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Consolas'
        Font.Style = []
        BorderStyle = bsNone
      end
    end
    object TabSheet2: TTabSheet
      Caption = #1047#1072#1075#1086#1083#1086#1074#1086#1082
      ImageIndex = 1
      object Label1: TLabel
        Left = 0
        Top = 259
        Width = 627
        Height = 13
        Align = alBottom
        Caption = #1042#1077#1089':'
        ExplicitWidth = 21
        AlignWithMargins = True
        Margins.Left = 8
        Margins.Top = 6
        Margins.Right = 8
        Margins.Bottom = 6
      end
      object RichEdit1: TRichEdit
        Left = 0
        Top = 0
        Width = 627
        Height = 259
        Align = alClient
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Consolas'
        Font.Style = []
        ParentFont = False
        ScrollBars = ssBoth
        TabOrder = 0
        Zoom = 100
        BorderStyle = bsNone
      end
    end
  end
  object MainMenu1: TMainMenu
    Left = 544
    Top = 104
    object N1: TMenuItem
      Caption = #1054#1073#1085#1086#1074#1080#1090#1100
      OnClick = N1Click
    end
  end
end
