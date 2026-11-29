// ---------------------------------------------------------------------------
// UiShots - developer tool for checking the look of every screen.
//
//   RDM.exe /uishots <folder> [style name ...]
//
// After the main window opens, selects the first campaign, then for every
// style (default: the dark and the light theme) saves PNG screenshots of every
// tab of the main window and of the dialogs into <folder>, writes
// <folder>\uishots.log and closes the program. Nothing is sent, no campaign
// files are changed (dialogs that would write files are shown without their
// OnShow handler).
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#ifndef UiShotsH
#define UiShotsH

// true when the command line asks for screenshots; then call StartUiShots()
// after the forms are created.
bool UiShotsRequested();
void StartUiShots();

#endif
