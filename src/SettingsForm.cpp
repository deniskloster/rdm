// ---------------------------------------------------------------------------
// SettingsForm - program settings: language, theme, Telegram notifications.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "SettingsForm.h"
#include "Unit1.h"
#include "Lang.h"
#include "Theme.h"
#include "Telegram.h"
// ---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TSettingsForm *SettingsForm;

// ---------------------------------------------------------------------------
__fastcall TSettingsForm::TSettingsForm(TComponent *Owner)
	: TForm(Owner), FLoading(false) {
}

// ---------------------------------------------------------------------------
void TSettingsForm::RefreshTexts() {
	bool loading = FLoading;
	FLoading = true;
	LangBox->Items->Clear();
	LangBox->Items->Add("English");
	LangBox->Items->Add(cp("Русский"));
	LangBox->ItemIndex = i18n::Current() == i18n::Ru ? 1 : 0;
	ThemeBox->Items->Clear();
	ThemeBox->Items->Add(tr("Тёмная"));
	ThemeBox->Items->Add(tr("Светлая"));
	ThemeBox->ItemIndex = theme::Current() == theme::Light ? 1 : 0;
	FLoading = loading;
}

// ---------------------------------------------------------------------------
void TSettingsForm::ShowPage(int index) {
	if (index >= 0 && index < Pages->PageCount)
		Pages->ActivePageIndex = index;
}

// ---------------------------------------------------------------------------
void __fastcall TSettingsForm::FormShow(TObject *Sender) {
	FLoading = true;
	RefreshTexts();
	telegram::Config c = telegram::Load();
	TgEnabled->Checked = c.enabled;
	TgToken->Text = c.token;
	TgChat->Text = c.chatId;
	TgProxy->Text = c.proxy;
	TgOnStart->Checked = c.onStart;
	TgOnFinish->Checked = c.onFinish;
	TgOnProgress->Checked = c.onProgress;
	TgMinutes->Text = IntToStr(c.progressMinutes);
	TgShowToken->Checked = false;
	TgToken->PasswordChar = L'*';
	TgStatus->Caption = "";
	TgTest->Enabled = true;
	FLoading = false;
}

// ---------------------------------------------------------------------------
void __fastcall TSettingsForm::LangBoxSelect(TObject *Sender) {
	if (FLoading)
		return;
	i18n::Lang wanted = LangBox->ItemIndex == 1 ? i18n::Ru : i18n::En;
	if (wanted != i18n::Current())
		Form1->ChangeLanguage(wanted == i18n::Ru ? 1 : 0);
	RefreshTexts();
}

// ---------------------------------------------------------------------------
void __fastcall TSettingsForm::ThemeBoxSelect(TObject *Sender) {
	if (FLoading)
		return;
	int wanted = ThemeBox->ItemIndex == 1 ? theme::Light : theme::Dark;
	if (wanted != theme::Current())
		Form1->ChangeTheme(wanted);
	RefreshTexts();
}

// ---------------------------------------------------------------------------
void TSettingsForm::SaveTelegram() {
	if (FLoading)
		return;
	telegram::Config c;
	c.enabled = TgEnabled->Checked;
	c.token = TgToken->Text.Trim();
	c.chatId = TgChat->Text.Trim();
	c.proxy = TgProxy->Text.Trim();
	c.onStart = TgOnStart->Checked;
	c.onFinish = TgOnFinish->Checked;
	c.onProgress = TgOnProgress->Checked;
	c.progressMinutes = StrToIntDef(TgMinutes->Text, 30);
	if (c.progressMinutes < 1)
		c.progressMinutes = 1;
	if (c.progressMinutes > 1440)
		c.progressMinutes = 1440;
	try {
		telegram::Save(c);
	}
	catch (Exception &e) {
		TgStatus->Caption = e.Message;
	}
}

// ---------------------------------------------------------------------------
void __fastcall TSettingsForm::TgChanged(TObject *Sender) {
	SaveTelegram();
}

// ---------------------------------------------------------------------------
void __fastcall TSettingsForm::TgShowTokenClick(TObject *Sender) {
	TgToken->PasswordChar = TgShowToken->Checked ? L'\0' : L'*';
}

// ---------------------------------------------------------------------------
void __fastcall TSettingsForm::TgTestClick(TObject *Sender) {
	SaveTelegram();
	telegram::Config c = telegram::Load();
	if (c.token.IsEmpty() || c.chatId.IsEmpty()) {
		TgStatus->Caption = tr("Укажите токен бота и Chat ID.");
		return;
	}
	TgTest->Enabled = false;
	TgStatus->Caption = tr("Отправляю...");
	telegram::SendAsync(c, "<b>RDM</b>: " +
		telegram::Html(tr("тестовое сообщение, уведомления работают.")), TestDone);
}

// ---------------------------------------------------------------------------
void __fastcall TSettingsForm::TestDone(bool ok, const String error) {
	TgTest->Enabled = true;
	TgStatus->Caption = ok ? tr("Сообщение отправлено.") : tr("Не отправлено: ") + error;
}
// ---------------------------------------------------------------------------
