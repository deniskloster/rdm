//---------------------------------------------------------------------------
// RDM - application entry point.
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.

#include <vcl.h>
#pragma hdrstop
#include <tchar.h>
//---------------------------------------------------------------------------
#include <Vcl.Styles.hpp>
#include <Vcl.Themes.hpp>
#include "src\Theme.h"
#include "src\Lang.h"
#include "src\UiShots.h"
#include "src\TlsSocket.h"
#include "src\TlsStore.h"
USEFORM("src\\Unit22.cpp", Form22);
USEFORM("src\\Unit24.cpp", Form24);
USEFORM("src\\Unit23.cpp", Form23);
USEFORM("src\\Unit18.cpp", Form18);
USEFORM("src\\Unit17.cpp", Form17);
USEFORM("src\\Unit2.cpp", Form2);
USEFORM("src\\Unit19.cpp", Form19);
USEFORM("src\\Unit7.cpp", Form7);
USEFORM("src\\Unit6.cpp", Form6);
USEFORM("src\\Unit9.cpp", Form9);
USEFORM("src\\Unit8.cpp", Form8);
USEFORM("src\\Unit5.cpp", Form5);
USEFORM("src\\Unit26.cpp", Form26);
USEFORM("src\\Unit4.cpp", Form4);
USEFORM("src\\Unit3.cpp", Form3);
USEFORM("src\\Unit14.cpp", Form14);
USEFORM("src\\Unit13.cpp", Form13);
USEFORM("src\\Unit16.cpp", Form16);
USEFORM("src\\Unit15.cpp", Form15);
USEFORM("src\\Unit12.cpp", Form12);
USEFORM("src\\Unit1.cpp", Form1);
USEFORM("src\\Unit10.cpp", Form10);
USEFORM("src\\SettingsForm.cpp", SettingsForm);
//---------------------------------------------------------------------------
int WINAPI _tWinMain(HINSTANCE, HINSTANCE, LPTSTR, int)
{
	// OpenSSL 3 (libcrypto-3-x64.dll / libssl-3-x64.dll) is loaded by full path from
	// the program folder (TlsCore). Restrict the DLL search to the application
	// directory and System32 anyway, so no other DLL can be planted.
	typedef BOOL (WINAPI *TSetDefaultDllDirectories)(DWORD);
	TSetDefaultDllDirectories setDefaultDllDirectories = (TSetDefaultDllDirectories)
		GetProcAddress(GetModuleHandle(TEXT("kernel32.dll")), "SetDefaultDllDirectories");
	if (setDefaultDllDirectories)
		setDefaultDllDirectories(0x00001000 /* LOAD_LIBRARY_SEARCH_DEFAULT_DIRS */);
	// 1.0.9: the sending threads are made by CreateThread, not TThread: tell
	// the memory manager there are threads, or it may run without locks.
	IsMultiThread = true;

	try
	{
		Application->Initialize();
		Application->MainFormOnTaskBar = true;
		// Dark or light VCL style from Options.ini, before any form exists.
		theme::Init();
		// English or Russian (Options.ini [View] Language, English by default).
		i18n::Init();
		// OpenSSL 3 for every TLS connection (SMTP, Telegram, HTTPS downloads).
		String tlsError;
		tlssocket::Init(tlsError);
		// First start of 3.6: the default TLS profile "Postfix 3.10 (Debian 13)".
		tlsstore::EnsureDefault();
		// Form1 is created first, so it becomes the main form. Its constructor
		// does not touch other forms; the dialogs are created right after it.
		Application->CreateForm(__classid(TForm1), &Form1);
		Application->CreateForm(__classid(TForm2), &Form2);
		Application->CreateForm(__classid(TForm3), &Form3);
		Application->CreateForm(__classid(TForm4), &Form4);
		Application->CreateForm(__classid(TForm5), &Form5);
		Application->CreateForm(__classid(TForm6), &Form6);
		Application->CreateForm(__classid(TForm7), &Form7);
		Application->CreateForm(__classid(TForm8), &Form8);
		Application->CreateForm(__classid(TForm9), &Form9);
		Application->CreateForm(__classid(TForm10), &Form10);
		Application->CreateForm(__classid(TForm12), &Form12);
		Application->CreateForm(__classid(TForm13), &Form13);
		Application->CreateForm(__classid(TForm14), &Form14);
		Application->CreateForm(__classid(TForm15), &Form15);
		Application->CreateForm(__classid(TForm16), &Form16);
		Application->CreateForm(__classid(TForm17), &Form17);
		Application->CreateForm(__classid(TForm18), &Form18);
		Application->CreateForm(__classid(TForm19), &Form19);
		Application->CreateForm(__classid(TForm22), &Form22);
		Application->CreateForm(__classid(TForm23), &Form23);
		Application->CreateForm(__classid(TForm24), &Form24);
		Application->CreateForm(__classid(TForm26), &Form26);
		Application->CreateForm(__classid(TSettingsForm), &SettingsForm);
		// The forms are written in Russian: translate them all at once.
		i18n::ApplyAll();
		if (UiShotsRequested())
			StartUiShots();
		Application->Run();
	}
	catch (Exception &exception)
	{
		Application->ShowException(&exception);
	}
	catch (...)
	{
		try
		{
			throw Exception("");
		}
		catch (Exception &exception)
		{
			Application->ShowException(&exception);
		}
	}
	return 0;
}
//---------------------------------------------------------------------------
