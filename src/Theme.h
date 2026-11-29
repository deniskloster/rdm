// ---------------------------------------------------------------------------
// Theme - dark and light look for RDM.
//
// The base look comes from two VCL styles that are linked into the exe from
// RAD Studio ($(BDS)\Redist\styles\vcl, see Custom_Styles in RDM.cbproj).
// This unit switches between them and paints what a style does not paint:
// the template editors (SynEdit + highlighters), owner-drawn tables, rich
// edits and icon buttons (glyphs of the Segoe Fluent Icons / Segoe MDL2
// Assets font, so they follow the text colour of the theme).
//
// The choice is stored in Options.ini, section [View]:
//   Theme=Dark|Light, StyleDark=<style name>, StyleLight=<style name>
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#ifndef ThemeH
#define ThemeH

#include <System.Classes.hpp>
#include <Vcl.Graphics.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.Grids.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ImgList.hpp>
#include "SynEdit.hpp"
#include "SynHighlighterGeneral.hpp"
#include "SynHighlighterHtml.hpp"
#include "SynHighlighterMulti.hpp"

namespace theme {

enum Kind { Dark = 0, Light = 1 };

struct Palette {
	bool dark;
	TColor window;     // background of inputs and lists
	TColor text;       // main text
	TColor face;       // background of panels
	TColor muted;      // secondary text: labels, line numbers
	TColor line;       // separators
	TColor accent;     // selection, focus
	TColor accentText; // text on accent
	TColor rowAlt;     // tinted row (categories in tables)
	TColor ok, bad, warn; // status text: done, error, needs attention
	// template editor
	TColor edBg, edText, gutterBg, gutterText, activeLine, selBg;
	TColor tag, attr, value, symbol, comment, entity;
	TColor macroBg, macroText;
};

// Reads [View] from Options.ini next to the exe and sets the style. Call
// before the forms are created.
void Init();

Kind Current();
String StyleName(Kind kind);

// Switches the VCL style and saves the choice. false when the style is not
// linked into the exe (then the current look stays).
bool Apply(Kind kind);

// Sets a style by name (used by the screenshot tool); updates the palette.
bool ApplyStyle(const String &styleName);

// Colours for the current style.
const Palette &Colors();

// Monospace font for the editors: Cascadia Mono when installed, else Consolas.
String MonoFont();

// Icon font: Segoe Fluent Icons (Windows 11) or Segoe MDL2 Assets (Windows 10).
String IconFont();

void StyleEditor(Synedit::TSynEdit *editor);
void StyleHighlighters(Synhighlighterhtml::TSynHTMLSyn *html,
	Synhighlightergeneral::TSynGeneralSyn *macros,
	Synhighlightermulti::TSynMultiSyn *multi);

// Recolours the text of a rich edit for the current theme. OnChange is not
// fired.
void StyleRichEdit(TRichEdit *edit);

// Turns a speed button into an icon button with a font glyph.
void SetIcon(TSpeedButton *button, int glyph, int pointSize = 12);

// Flat table look for string grids drawn with DefaultDrawing = false.
// highlight = tinted row (e.g. a category). Numbers are right aligned when
// alignRight is true. text replaces the cell text on screen (the cell
// itself must not be changed while painting: that repaints forever).
void DrawGridCell(TStringGrid *grid, int col, int row, const TRect &rect,
	TGridDrawState state, bool alignRight, bool highlight = false,
	bool bold = false, const String *text = NULL);

// Applies table settings shared by all grids: row height, lines, drawing.
void PrepareGrid(TStringGrid *grid, int rowHeight = 24);

// Refills an image list with font icons for the campaign tree:
// 0 = category (folder), 1 = campaign, 2 = campaign that is sending.
void FillTreeIcons(TImageList *list);

// Restyles every rich edit of every form (after a style change).
void RestyleAllRichEdits();

} // namespace theme

#endif
