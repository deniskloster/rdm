// ---------------------------------------------------------------------------
// Theme - dark and light look for RDM. See Theme.h.
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "Theme.h"

#include <memory>
#include <System.IniFiles.hpp>
#include <Vcl.Themes.hpp>
#include <Vcl.Styles.hpp>

namespace theme {

namespace {

Kind g_kind = Dark;
String g_styleDark = "Carbon";
String g_styleLight = "Windows10";
Palette g_pal;
bool g_palReady = false;

String OptionsPath() {
	return ExtractFileDir(ParamStr(0)) + "\\Options.ini";
}

TColor Rgb(unsigned hex) {
	return (TColor)RGB((hex >> 16) & 0xFF, (hex >> 8) & 0xFF, hex & 0xFF);
}

int Red(TColor c) { return ColorToRGB(c) & 0xFF; }
int Green(TColor c) { return (ColorToRGB(c) >> 8) & 0xFF; }
int Blue(TColor c) { return (ColorToRGB(c) >> 16) & 0xFF; }

// a * (1 - t) + b * t
TColor Mix(TColor a, TColor b, double t) {
	return (TColor)RGB((int)(Red(a) + (Red(b) - Red(a)) * t + 0.5),
		(int)(Green(a) + (Green(b) - Green(a)) * t + 0.5),
		(int)(Blue(a) + (Blue(b) - Blue(a)) * t + 0.5));
}

double Luma(TColor c) {
	return (0.2126 * Red(c) + 0.7152 * Green(c) + 0.0722 * Blue(c)) / 255.0;
}

TColor SysColor(TColor c) {
	return Vcl::Themes::StyleServices()->GetSystemColor(c);
}

void BuildPalette() {
	Palette &p = g_pal;
	p.window = SysColor(clWindow);
	p.text = SysColor(clWindowText);
	p.face = SysColor(clBtnFace);
	p.accent = SysColor(clHighlight);
	p.accentText = SysColor(clHighlightText);
	p.dark = Luma(p.window) < 0.5;
	p.muted = Mix(p.text, p.face, 0.45);
	p.line = Mix(p.window, p.text, p.dark ? 0.10 : 0.12);
	p.rowAlt = Mix(p.window, p.accent, p.dark ? 0.20 : 0.12);
	p.ok = p.dark ? Rgb(0x4CC38A) : Rgb(0x1B8A4C);
	p.bad = p.dark ? Rgb(0xF07178) : Rgb(0xC62D3F);
	p.warn = p.dark ? Rgb(0xE5B567) : Rgb(0xA86300);

	p.edBg = p.window;
	p.gutterBg = p.dark ? Mix(p.window, Rgb(0x000000), 0.18) :
		Mix(p.window, p.face, 0.55);
	p.gutterText = Mix(p.text, p.gutterBg, 0.55);
	p.activeLine = Mix(p.window, p.text, p.dark ? 0.06 : 0.045);
	p.selBg = p.accent;
	if (p.dark) {
		p.edText = Rgb(0xD5D9DF);
		p.tag = Rgb(0x6CB6FF);
		p.attr = Rgb(0xC3A6F5);
		p.value = Rgb(0xE6B673);
		p.symbol = Rgb(0x8A949F);
		p.comment = Rgb(0x6D7883);
		p.entity = Rgb(0xEE8E8E);
		p.macroBg = Rgb(0x173F31);
		p.macroText = Rgb(0x7FE3B9);
	}
	else {
		p.edText = Rgb(0x1E2329);
		p.tag = Rgb(0x0A5FC0);
		p.attr = Rgb(0x7B3DB4);
		p.value = Rgb(0x9C540C);
		p.symbol = Rgb(0x68717C);
		p.comment = Rgb(0x8C939B);
		p.entity = Rgb(0xB42A22);
		p.macroBg = Rgb(0xD6F1E3);
		p.macroText = Rgb(0x0B6A44);
	}
	g_palReady = true;
}

void Attr(Synedithighlighter::TSynHighlighterAttributes *a, TColor fg,
	TColor bg, TFontStyles style) {
	if (!a)
		return;
	a->Foreground = fg;
	a->Background = bg;
	a->Style = style;
}

} // namespace

void Init() {
	Kind kind = Dark;
	try {
		std::unique_ptr<TIniFile>ini(new TIniFile(OptionsPath()));
		if (SameText(ini->ReadString("View", "Theme", "Dark"), "Light"))
			kind = Light;
		g_styleDark = ini->ReadString("View", "StyleDark", g_styleDark);
		g_styleLight = ini->ReadString("View", "StyleLight", g_styleLight);
	}
	catch (Exception &) {
		// unreadable Options.ini: keep the defaults
	}
	g_kind = kind;
	if (!TStyleManager::TrySetStyle(StyleName(kind), false))
		TStyleManager::TrySetStyle(StyleName(kind == Dark ? Light : Dark),
		false);
	BuildPalette();
}

Kind Current() {
	return g_kind;
}

String StyleName(Kind kind) {
	return kind == Dark ? g_styleDark : g_styleLight;
}

bool Apply(Kind kind) {
	if (!TStyleManager::TrySetStyle(StyleName(kind), false))
		return false;
	g_kind = kind;
	BuildPalette();
	try {
		std::unique_ptr<TIniFile>ini(new TIniFile(OptionsPath()));
		ini->WriteString("View", "Theme", kind == Dark ? "Dark" : "Light");
	}
	catch (Exception &) {
		// read-only folder: the choice is not remembered
	}
	return true;
}

bool ApplyStyle(const String &styleName) {
	if (!TStyleManager::TrySetStyle(styleName, false))
		return false;
	BuildPalette();
	g_kind = g_pal.dark ? Dark : Light;
	return true;
}

const Palette &Colors() {
	if (!g_palReady)
		BuildPalette();
	return g_pal;
}

String MonoFont() {
	if (Screen->Fonts->IndexOf("Cascadia Mono") >= 0)
		return "Cascadia Mono";
	return "Consolas";
}

String IconFont() {
	if (Screen->Fonts->IndexOf("Segoe Fluent Icons") >= 0)
		return "Segoe Fluent Icons";
	return "Segoe MDL2 Assets";
}

void StyleEditor(Synedit::TSynEdit *editor) {
	if (!editor)
		return;
	const Palette &p = Colors();
	editor->BorderStyle = bsNone;
	editor->Color = p.edBg;
	editor->Font->Name = MonoFont();
	editor->Font->Size = 10;
	editor->Font->Color = p.edText;
	editor->ActiveLineColor = p.activeLine;
	editor->RightEdge = 0;
	editor->SelectedColor->Background = p.selBg;
	editor->SelectedColor->Foreground = p.accentText;
	editor->SelectedColor->Opacity = p.dark ? 110 : 80;

	Syneditmiscclasses::TSynGutter *g = editor->Gutter;
	g->BeginUpdate();
	try {
		// The editors come from an old DFM and are loaded with no gutter
		// bands at all, so nothing (not even line numbers) is drawn. Add the
		// line numbers and a small gap before the text.
		if (g->Bands->Count == 0) {
			Syneditmiscclasses::TSynGutterBand *band =
				static_cast<Syneditmiscclasses::TSynGutterBand*>(g->Bands->Add());
			band->Kind = Syneditmiscclasses::gbkLineNumbers;
			band = static_cast<Syneditmiscclasses::TSynGutterBand*>
				(g->Bands->Add());
			band->Kind = Syneditmiscclasses::gbkMargin;
			band->Width = 10;
			band->Background = Syneditmiscclasses::gbbEditor;
			band->Visible = true;
		}
		g->Visible = true;
		g->ShowLineNumbers = true;
		g->AutoSize = true;
		g->UseFontStyle = true;
		g->DigitCount = 3;
		g->Font->Name = MonoFont();
		g->Font->Size = 9;
		g->Font->Color = p.gutterText;
		g->Font->Style = TFontStyles();
		g->Color = p.gutterBg;
		g->BorderColor = p.gutterBg;
		g->BorderStyle = Syneditmiscclasses::gbsNone;
	}
	__finally {
		g->EndUpdate();
	}
	editor->Invalidate();
}

void StyleHighlighters(Synhighlighterhtml::TSynHTMLSyn *html,
	Synhighlightergeneral::TSynGeneralSyn *macros,
	Synhighlightermulti::TSynMultiSyn *multi) {
	const Palette &p = Colors();
	TFontStyles none, bold, italic;
	bold << fsBold;
	italic << fsItalic;
	if (html) {
		html->BeginUpdate();
		Attr(html->TextAttri, p.edText, clNone, none);
		Attr(html->KeyAttri, p.tag, clNone, none);
		Attr(html->UndefKeyAttri, p.tag, clNone, italic);
		Attr(html->IdentifierAttri, p.attr, clNone, none);
		Attr(html->ValueAttri, p.value, clNone, none);
		Attr(html->SymbolAttri, p.symbol, clNone, none);
		Attr(html->CommentAttri, p.comment, clNone, italic);
		Attr(html->AndAttri, p.entity, clNone, none);
		Attr(html->SpaceAttri, p.edText, clNone, none);
		html->EndUpdate();
	}
	if (macros) {
		// Everything inside {% ... %} sits on one tinted "chip".
		macros->BeginUpdate();
		Attr(macros->KeyAttri, p.macroText, p.macroBg, bold);
		Attr(macros->IdentifierAttri, p.macroText, p.macroBg, none);
		Attr(macros->NumberAttri, p.macroText, p.macroBg, none);
		Attr(macros->StringAttri, p.macroText, p.macroBg, none);
		Attr(macros->SymbolAttri, p.macroText, p.macroBg, none);
		// no background for spaces: the highlighter also uses this attribute
		// for the end of the line, and the chip would run to the right edge
		Attr(macros->SpaceAttri, p.macroText, clNone, none);
		Attr(macros->CommentAttri, p.macroText, p.macroBg, none);
		Attr(macros->PreprocessorAttri, p.macroText, p.macroBg, none);
		macros->EndUpdate();
	}
	if (multi) {
		for (int i = 0; i < multi->Schemes->Count; i++) {
			Synhighlightermulti::TScheme *s =
				static_cast<Synhighlightermulti::TScheme*>(multi->Schemes->Items[i]);
			if (s->Highlighter == macros)
				Attr(s->MarkerAttri, Mix(p.macroText, p.macroBg, 0.35),
				p.macroBg, none);
			else
				Attr(s->MarkerAttri, p.symbol, clNone, none);
		}
	}
}

void StyleRichEdit(TRichEdit *edit) {
	if (!edit || !edit->HandleAllocated())
		return;
	const Palette &p = Colors();
	TNotifyEvent onChange = edit->OnChange;
	edit->OnChange = NULL;
	try {
		edit->Color = p.window;
		edit->DefAttributes->Color = p.text;
		if (edit->GetTextLen() > 0) {
			int selStart = edit->SelStart;
			int selLength = edit->SelLength;
			edit->Lines->BeginUpdate();
			try {
				edit->SelectAll();
				edit->SelAttributes->Color = p.text;
				edit->SelStart = selStart;
				edit->SelLength = selLength;
			}
			__finally {
				edit->Lines->EndUpdate();
			}
		}
	}
	__finally {
		edit->OnChange = onChange;
	}
}

void SetIcon(TSpeedButton *button, int glyph, int pointSize) {
	if (!button)
		return;
	button->Glyph->Assign(NULL);
	button->NumGlyphs = 1;
	button->Flat = true;
	button->Font->Name = IconFont();
	button->Font->Size = pointSize;
	button->Font->Style = TFontStyles();
	button->ParentFont = false;
	button->Caption = String::StringOfChar((wchar_t)glyph, 1);
}

void PrepareGrid(TStringGrid *grid, int rowHeight) {
	if (!grid)
		return;
	grid->DefaultDrawing = false;
	grid->DefaultRowHeight = rowHeight;
	grid->GridLineWidth = 0;
	grid->DrawingStyle = gdsClassic;
	TGridOptions o = grid->Options;
	o >> goVertLine >> goHorzLine >> goFixedVertLine >> goFixedHorzLine;
	grid->Options = o;
	grid->Invalidate();
}

void DrawGridCell(TStringGrid *grid, int col, int row, const TRect &rect,
	TGridDrawState state, bool alignRight, bool highlight, bool bold,
	const String *text) {
	const Palette &p = Colors();
	TCanvas *c = grid->Canvas;
	bool header = row < grid->FixedRows || col < grid->FixedCols;
	bool selected = !header && (state.Contains(gdSelected) ||
		(grid->Options.Contains(goRowSelect) && row == grid->Row));

	TColor bg = header ? p.face : (highlight ? p.rowAlt : p.window);
	TColor fg = header ? p.muted : p.text;
	if (selected) {
		bg = Mix(p.window, p.accent, grid->Focused() ? 0.55 : 0.30);
		fg = grid->Focused() ? p.accentText : p.text;
	}
	c->Brush->Style = bsSolid;
	c->Brush->Color = bg;
	c->FillRect(rect);
	// a hairline under every row
	c->Pen->Color = header ? Mix(p.face, p.text, 0.18) : p.line;
	c->MoveTo(rect.Left, rect.Bottom - 1);
	c->LineTo(rect.Right, rect.Bottom - 1);

	String s = text ? *text : grid->Cells[col][row];
	if (s.IsEmpty())
		return;
	c->Font->Assign(grid->Font);
	c->Font->Color = fg;
	if (header || bold)
		c->Font->Style = TFontStyles() << fsBold;
	TRect r = rect;
	r.Left += 8;
	r.Right -= 8;
	TTextFormat f = TTextFormat() << tfSingleLine << tfVerticalCenter <<
		tfEndEllipsis << tfNoPrefix;
	if (alignRight && !header)
		f << tfRight;
	c->Brush->Style = bsClear;
	c->TextRect(r, s, f);
	c->Brush->Style = bsSolid;
}

namespace {

// One icon with real transparency: the glyph is drawn white on black, the
// grey level becomes the alpha of a solid colour.
void AddGlyph(TImageList *list, int glyph, TColor color, int size) {
	std::unique_ptr<Vcl::Graphics::TBitmap>mask(new Vcl::Graphics::TBitmap());
	mask->PixelFormat = pf24bit;
	mask->SetSize(size, size);
	mask->Canvas->Brush->Color = clBlack;
	mask->Canvas->FillRect(TRect(0, 0, size, size));
	mask->Canvas->Font->Name = IconFont();
	mask->Canvas->Font->Height = -(size * 13 / 16);
	mask->Canvas->Font->Color = clWhite;
	mask->Canvas->Font->Quality = TFontQuality::fqAntialiased;
	mask->Canvas->Brush->Style = bsClear;
	String s = String::StringOfChar((wchar_t)glyph, 1);
	TRect r(0, 0, size, size);
	mask->Canvas->TextRect(r, s, TTextFormat() << tfCenter << tfVerticalCenter
		<< tfSingleLine << tfNoClip);

	std::unique_ptr<Vcl::Graphics::TBitmap>icon(new Vcl::Graphics::TBitmap());
	icon->PixelFormat = pf32bit;
	icon->SetSize(size, size);
	int cr = Red(color), cg = Green(color), cb = Blue(color);
	for (int y = 0; y < size; y++) {
		unsigned char *src = (unsigned char*)mask->ScanLine[y];
		unsigned char *dst = (unsigned char*)icon->ScanLine[y];
		for (int x = 0; x < size; x++) {
			int a = (src[x * 3] + src[x * 3 + 1] + src[x * 3 + 2]) / 3;
			dst[x * 4 + 0] = (unsigned char)cb;
			dst[x * 4 + 1] = (unsigned char)cg;
			dst[x * 4 + 2] = (unsigned char)cr;
			dst[x * 4 + 3] = (unsigned char)a;
		}
	}
	icon->AlphaFormat = afDefined; // premultiplies the pixels
	list->Add(icon.get(), NULL);
}

} // namespace

void FillTreeIcons(TImageList *list) {
	if (!list)
		return;
	const Palette &p = Colors();
	int size = list->Width;
	list->Clear();
	list->ColorDepth = cd32Bit;
	list->DrawingStyle = dsTransparent;
	AddGlyph(list, 0xE8B7, p.muted, size); // folder
	AddGlyph(list, 0xE715, p.text, size); // mail
	// send, green: the campaign is running
	AddGlyph(list, 0xE724, p.ok, size);
}

void RestyleAllRichEdits() {
	for (int i = 0; i < Screen->FormCount; i++) {
		TForm *form = Screen->Forms[i];
		for (int j = 0; j < form->ComponentCount; j++) {
			TRichEdit *edit = dynamic_cast<TRichEdit*>(form->Components[j]);
			if (edit)
				StyleRichEdit(edit);
		}
	}
}

} // namespace theme
