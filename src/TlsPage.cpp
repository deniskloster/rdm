// ---------------------------------------------------------------------------
// TlsPage - see TlsPage.h.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <atomic>

#include "TlsPage.h"
#include "TlsStore.h"
#include "TlsCore.h"
#include "TlsHello.h"
#include "SmtpTls.h"
#include "Lang.h"
#include "Theme.h"
#include "Unit1.h"
#include <Vcl.Dialogs.hpp>
#include <algorithm>
#include <memory>
#include <random>

#pragma package(smart_init)

namespace {

const int kRow = 30;
const int kLabelW = 190;
const int kFieldX = 196;
const int kFieldW = 270;

String PresetName(const std::string &id) {
	if (id == "compatible")
		return tr("Совместимый");
	if (id == "strict")
		return tr("Строгий");
	std::vector<tlsprofile::PresetInfo> all = tlsprofile::Presets();
	for (size_t i = 0; i < all.size(); i++)
		if (all[i].id == id)
			return all[i].name.c_str();
	return id.c_str();
}

int VersionIndex(int v) {
	return v >= 0x0301 && v <= 0x0304 ? v - 0x0301 : 2;
}

const char *kKeyTypes[] = {"ecdsa-p256", "ecdsa-p384", "rsa-2048", "rsa-4096"};

} // namespace

// ---- connection check in the background -------------------------------------
// The page a check reports to; cleared when the page leaves the check behind
// (language change), so a late result is dropped. Read by the worker, written
// in the main thread.
struct TlsCheckLink {
	std::atomic<TTlsPage*> page;
	TlsCheckLink() : page(NULL) {
	}
};

namespace {
// Checks left to finish on their own; deleted once finished (main thread).
std::vector<TThread*> g_detachedChecks;

void ReapChecks(bool wait) {
	for (size_t i = 0; i < g_detachedChecks.size();) {
		TThread *t = g_detachedChecks[i];
		if (wait || t->Finished) {
			t->WaitFor();
			delete t;
			g_detachedChecks.erase(g_detachedChecks.begin() + i);
		}
		else
			i++;
	}
}
} // namespace

class TTlsCheckThread : public TThread {
public:
	__fastcall TTlsCheckThread(std::shared_ptr<TlsCheckLink> link,
		std::shared_ptr<tlscore::Context> ctx, const String &host,
		const String &port, bool implicitTls)
		: TThread(true), link_(link), ctx_(ctx), host_(host), port_(port),
		implicit_(implicitTls) {
		FreeOnTerminate = false;
	}

protected:
	void __fastcall Execute() {
		std::vector<String> log;
		Blcksock::TTCPBlockSocket *tcp = new Blcksock::TTCPBlockSocket();
		try {
			tcp->SetTimeout(20000);
			SmtpOpenParams p;
			p.tcp = tcp;
			p.tls = ctx_;
			p.host = host_;
			p.port = port_;
			p.implicitTls = implicit_;
			p.heloMode = 2;
			p.heloName = "mail.example.org";
			p.certName = p.heloName;
			p.inspect = true; // the report shows whether the certificate is fine
			p.timeout = 20000;
			p.log = [&log](const String &line) { log.push_back(line); };
			SmtpOpenInfo info;
			String reply;
			SmtpOpenResult r = SmtpOpen(p, info, reply);
			String t;
			if (r == SmtpOpenConnectError)
				t += tr("Подключение: ошибка") + " - " + reply + "\r\n";
			else
				t += tr("Подключение: успешно") + "\r\n";
			for (size_t i = 0; i < log.size(); i++)
				t += log[i] + "\r\n";
			if (info.encrypted) {
				const tlscore::Info &i = info.tls;
				t += tr("Шифрование") + ": " + i.version.c_str() + ", " +
					i.cipher.c_str() + (i.group.empty() ? String() :
					", " + String(i.group.c_str())) + "\r\n";
				t += tr("Сертификат сервера") + ": " + i.peerSubject.c_str() + "\r\n";
				t += tr("Выдан") + ": " + i.peerIssuer.c_str() + "\r\n";
				t += tr("Действует до") + ": " + i.peerNotAfter.c_str() + "\r\n";
				t += tr("Проверка сертификата") + ": " + (i.verified ?
					tr("в порядке") : String(i.verifyError.c_str())) + "\r\n";
				t += tr("Сессия") + ": " + (i.resumed ? tr("повторена") :
					tr("новая")) + "\r\n";
			}
			else if (r != SmtpOpenConnectError)
				t += tr("Без шифрования") + (info.reason.IsEmpty() ? String() :
					" (" + info.reason + ")") + "\r\n";
			tlshello::Hello h;
			std::string e;
			if (!info.tls.clientHello.empty() &&
				tlshello::Parse(info.tls.clientHello, h, e))
				t += tr("Отправленное приветствие") + ": JA3 " +
					tlshello::Ja3(h).c_str() + ", JA4 " + tlshello::Ja4(h).c_str() +
					"\r\n";
			if (r != SmtpOpenConnectError)
				t += tr("Ответ сервера") + ":\r\n" + (info.ehloReply.IsEmpty() ?
					reply : info.ehloReply) + "\r\n";
			if (r == SmtpOpenOk) {
				tcp->SendString("QUIT\r\n");
				tcp->RecvString(5000);
			}
			text_ = t;
		}
		catch (Exception &ex) {
			text_ = ex.Message;
		}
		catch (...) {
			text_ = "?";
		}
		tcp->CloseSocket();
		delete tcp;
		if (!Terminated && link_->page.load())
			Synchronize(&Deliver);
	}

private:
	std::shared_ptr<TlsCheckLink> link_;
	std::shared_ptr<tlscore::Context> ctx_;
	String host_, port_, text_;
	bool implicit_;

	void __fastcall Deliver() {
		TTlsPage *page = link_->page.load();
		if (page)
			page->CheckDone(text_);
	}
};

// ---- page --------------------------------------------------------------------
__fastcall TTlsPage::TTlsPage(TComponent *owner, TWinControl *parent)
	: TComponent(owner), parent_(parent), loading_(false), check_(NULL),
	checkRunning_(false) {
	link_ = std::make_shared<TlsCheckLink>();
	link_->page = this;
	Build();
}

__fastcall TTlsPage::~TTlsPage() {
	Shutdown();
}

void TTlsPage::Shutdown(bool wait) {
	if (check_) {
		if (wait) {
			check_->Terminate();
			check_->WaitFor();
			delete check_;
		}
		else {
			// Leave it: it ends by its own time limits, its result is dropped.
			link_->page = NULL;
			link_ = std::make_shared<TlsCheckLink>();
			link_->page = this;
			g_detachedChecks.push_back(check_);
		}
		check_ = NULL;
	}
	ReapChecks(wait);
	checkRunning_ = false;
}

void TTlsPage::Clear() {
	while (parent_->ControlCount > 0)
		delete parent_->Controls[0];
}

TTabSheet *TTlsPage::AddSheet(const String &caption) {
	TTabSheet *t = new TTabSheet(this);
	t->PageControl = Sub;
	t->Caption = caption;
	t->BorderWidth = 8;
	return t;
}

namespace {

TLabel *L(TComponent *o, TWinControl *p, int x, int y, int w, const String &s) {
	TLabel *l = new TLabel(o);
	l->Parent = p;
	l->AutoSize = false;
	l->SetBounds(x, y + 4, w, 17);
	l->Caption = s;
	l->EllipsisPosition = epEndEllipsis;
	return l;
}

TComboBox *C(TComponent *o, TWinControl *p, int x, int y, int w,
	TNotifyEvent ev) {
	TComboBox *c = new TComboBox(o);
	c->Parent = p;
	c->Style = csDropDownList;
	c->SetBounds(x, y, w, 23);
	c->OnSelect = ev;
	return c;
}

TCheckBox *K(TComponent *o, TWinControl *p, int x, int y, int w,
	const String &s, TNotifyEvent ev) {
	TCheckBox *k = new TCheckBox(o);
	k->Parent = p;
	k->SetBounds(x, y + 2, w, 19);
	k->Caption = s;
	k->OnClick = ev;
	return k;
}

TEdit *E(TComponent *o, TWinControl *p, int x, int y, int w, TNotifyEvent ev) {
	TEdit *e = new TEdit(o);
	e->Parent = p;
	e->SetBounds(x, y, w, 23);
	e->OnChange = ev;
	return e;
}

TButton *B(TComponent *o, TWinControl *p, int x, int y, int w,
	const String &s, TNotifyEvent ev) {
	TButton *b = new TButton(o);
	b->Parent = p;
	b->SetBounds(x, y, w, 26);
	b->Caption = s;
	b->OnClick = ev;
	return b;
}

TPanel *P(TComponent *o, TWinControl *p, TAlign align, int size) {
	TPanel *x = new TPanel(o);
	x->Parent = p;
	x->BevelOuter = bvNone;
	x->Caption = "";
	x->ParentBackground = true;
	x->Align = align;
	if (align == alLeft || align == alRight)
		x->Width = size;
	else if (align == alTop || align == alBottom)
		x->Height = size;
	return x;
}

} // namespace

void TTlsPage::BuildEditor(Editor &e, TWinControl *p, const String &caption,
	const String &shuffleText, bool groups) {
	e.groups = groups;
	TLabel *l = new TLabel(this);
	l->Parent = p;
	l->Align = alTop;
	l->Caption = caption;
	l->AlignWithMargins = true;
	TPanel *bottom = P(this, p, alBottom, 90);
	e.list = new TCheckListBox(this);
	e.list->Parent = p;
	e.list->Align = alClient;
	e.list->OnClickCheck = EditorCheck;
	B(this, bottom, 0, 4, 30, L"\x2191", EditorUp);
	B(this, bottom, 34, 4, 30, L"\x2193", EditorDown);
	B(this, bottom, 68, 4, 52, tr("Все"), EditorAll);
	B(this, bottom, 124, 4, 70, tr("Ничего"), EditorNone);
	B(this, bottom, 0, 34, 104, tr("Перемешать"), EditorShuffle);
	if (groups)
		e.keyBtn = B(this, bottom, 108, 34, 104, tr("Ключ сразу"), EditorKey);
	int y = 64;
	e.shuffle = K(this, bottom, 0, y, 240, shuffleText, AnyChange);
	// Every button of the editor knows its list.
	for (int i = 0; i < bottom->ControlCount; i++)
		bottom->Controls[i]->Tag = (NativeInt)&e;
	e.list->Tag = (NativeInt)&e;
}

TTlsPage::Editor *TTlsPage::EditorOf(TObject *sender) {
	TControl *c = dynamic_cast<TControl*>(sender);
	return c ? reinterpret_cast<Editor*>(c->Tag) : NULL;
}

void TTlsPage::Build() {
	loading_ = true;
	Clear();
	// Left: the profiles.
	TPanel *left = P(this, parent_, alLeft, 196);
	TLabel *pl = new TLabel(this);
	pl->Parent = left;
	pl->Align = alTop;
	pl->Caption = tr("Профили");
	pl->AlignWithMargins = true;
	TPanel *buttons = P(this, left, alBottom, 96);
	List = new TListBox(this);
	List->Parent = left;
	List->Align = alClient;
	List->OnClick = ListClick;
	NewBtn = B(this, buttons, 0, 6, 92, tr("Создать"), NewClick);
	CopyBtn = B(this, buttons, 98, 6, 92, tr("Копия"), CopyClick);
	RenameBtn = B(this, buttons, 0, 36, 92, tr("Переименовать"), RenameClick);
	DeleteBtn = B(this, buttons, 98, 36, 92, tr("Удалить"), DeleteClick);
	DefaultBtn = B(this, buttons, 0, 66, 190, tr("По умолчанию"), DefaultClick);
	P(this, parent_, alLeft, 10);
	// Right: header, editor pages, footer.
	TPanel *right = P(this, parent_, alClient, 0);
	TPanel *head = P(this, right, alTop, 58);
	title_ = new TLabel(this);
	title_->Parent = head;
	title_->AutoSize = false;
	title_->WordWrap = true;
	title_->Align = alTop;
	title_->Height = 36;
	status_ = new TLabel(this);
	status_->Parent = head;
	status_->AutoSize = false;
	status_->Align = alTop;
	status_->Height = 18;
	status_->Top = 40;
	status_->StyleElements = TStyleElements() << seClient << seBorder;
	TPanel *foot = P(this, right, alBottom, 64);
	L(this, foot, 0, 6, 34, "JA3");
	ja3_ = E(this, foot, 36, 6, 290, NULL);
	ja3_->ReadOnly = true;
	L(this, foot, 0, 36, 34, "JA4");
	ja4_ = E(this, foot, 36, 36, 290, NULL);
	ja4_->ReadOnly = true;
	campaigns_ = L(this, foot, 336, 6, 260, "");
	ResetBtn = B(this, foot, 336, 34, 180, tr("Сбросить к пресету"), ResetClick);
	Sub = new TPageControl(this);
	Sub->Parent = right;
	Sub->Align = alClient;

	// 1. Main.
	TTabSheet *t = AddSheet(tr("Основное"));
	int y = 0;
	L(this, t, 0, y, kLabelW, tr("STARTTLS (сервер без «SSL: Да»)"));
	startTls_ = C(this, t, kFieldX, y, kFieldW, AnyChange);
	startTls_->Items->Add(tr("Шифровать, если сервер предлагает"));
	startTls_->Items->Add(tr("Только с шифрованием"));
	startTls_->Items->Add(tr("Без шифрования"));
	y += kRow;
	fallback_ = K(this, t, 0, y, kFieldX + kFieldW,
		tr("Если шифрование не поднялось — отправить без него"), AnyChange);
	y += kRow;
	L(this, t, 0, y, kLabelW, tr("Версия TLS: от"));
	minVer_ = C(this, t, kFieldX, y, 90, AnyChange);
	L(this, t, kFieldX + 100, y, 30, tr("до"));
	maxVer_ = C(this, t, kFieldX + 134, y, 90, AnyChange);
	for (int v = 0; v < 4; v++) {
		String n = "TLS 1." + IntToStr(v);
		minVer_->Items->Add(n);
		maxVer_->Items->Add(n);
	}
	y += kRow;
	L(this, t, 0, y, kLabelW, tr("Уровень безопасности OpenSSL"));
	secLevel_ = C(this, t, kFieldX, y, 190, AnyChange);
	secLevel_->Items->Add(tr("По умолчанию OpenSSL"));
	for (int v = 0; v <= 5; v++)
		secLevel_->Items->Add(IntToStr(v));
	y += kRow;
	L(this, t, 0, y, kLabelW, tr("Имя сервера (SNI)"));
	sni_ = C(this, t, kFieldX, y, kFieldW, AnyChange);
	sni_->Items->Add(tr("Имя сервера, к которому подключаемся"));
	sni_->Items->Add(tr("Своё значение"));
	sni_->Items->Add(tr("Не отправлять"));
	y += kRow;
	sniValue_ = E(this, t, kFieldX, y, kFieldW, AnyChange);
	y += kRow;
	L(this, t, 0, y, kLabelW, tr("Сертификат сервера"));
	verify_ = C(this, t, kFieldX, y, kFieldW, AnyChange);
	verify_->Items->Add(tr("Не проверять (как почтовые серверы)"));
	verify_->Items->Add(tr("Проверять цепочку и имя"));

	// 2. Ciphers.
	t = AddSheet(tr("Шифры"));
	TPanel *a = NULL, *b = NULL;
	{
		TGridPanel *g = new TGridPanel(this);
		g->Parent = t;
		g->Align = alClient;
		g->BevelOuter = bvNone;
		g->Caption = "";
		g->ParentBackground = true;
		g->RowCollection->BeginUpdate();
		g->RowCollection->Clear();
		TRowItem *row = static_cast<TRowItem*>(g->RowCollection->Add());
		row->SizeStyle = ssPercent;
		row->Value = 100;
		g->RowCollection->EndUpdate();
		a = new TPanel(this);
		a->Parent = g;
		b = new TPanel(this);
		b->Parent = g;
		TPanel *cells[] = {a, b};
		for (int i = 0; i < 2; i++) {
			cells[i]->BevelOuter = bvNone;
			cells[i]->Caption = "";
			cells[i]->ParentBackground = true;
			cells[i]->Align = alClient;
			cells[i]->AlignWithMargins = true;
			cells[i]->Margins->SetBounds(0, 0, i == 0 ? 6 : 0, 0);
		}
	}
	BuildEditor(c13_, a, tr("Шифры TLS 1.3"),
		tr("Перемешивать каждый раз"), false);
	BuildEditor(c12_, b, tr("Шифры TLS 1.2 и ниже"),
		tr("Перемешивать каждый раз"), false);

	// 3. Groups and signatures.
	t = AddSheet(tr("Группы и подписи"));
	{
		TGridPanel *g = new TGridPanel(this);
		g->Parent = t;
		g->Align = alClient;
		g->BevelOuter = bvNone;
		g->Caption = "";
		g->ParentBackground = true;
		g->RowCollection->BeginUpdate();
		g->RowCollection->Clear();
		TRowItem *row = static_cast<TRowItem*>(g->RowCollection->Add());
		row->SizeStyle = ssPercent;
		row->Value = 100;
		g->RowCollection->EndUpdate();
		a = new TPanel(this);
		a->Parent = g;
		b = new TPanel(this);
		b->Parent = g;
		TPanel *cells[] = {a, b};
		for (int i = 0; i < 2; i++) {
			cells[i]->BevelOuter = bvNone;
			cells[i]->Caption = "";
			cells[i]->ParentBackground = true;
			cells[i]->Align = alClient;
			cells[i]->AlignWithMargins = true;
			cells[i]->Margins->SetBounds(0, 0, i == 0 ? 6 : 0, 0);
		}
	}
	BuildEditor(groups_, a, tr("Группы (обмен ключами)"),
		tr("Перемешивать каждый раз"), true);
	BuildEditor(sigalgs_, b, tr("Алгоритмы подписи"),
		tr("Перемешивать каждый раз"), false);

	// 4. Extensions and sessions.
	t = AddSheet(tr("Расширения и сессии"));
	y = 0;
	ticket_ = K(this, t, 0, y, 330, tr("Билет сессии (session_ticket)"), AnyChange);
	y += 26;
	etm_ = K(this, t, 0, y, 330, "Encrypt-then-MAC", AnyChange);
	y += 26;
	ems_ = K(this, t, 0, y, 330, "Extended master secret", AnyChange);
	y += 26;
	ocsp_ = K(this, t, 0, y, 330, tr("Запрос OCSP (status_request)"), AnyChange);
	y += 26;
	pha_ = K(this, t, 0, y, 330, "Post-handshake auth", AnyChange);
	y += 26;
	padding_ = K(this, t, 0, y, 330, tr("Дополнение до 512 байт (padding)"),
		AnyChange);
	y += 26;
	compress_ = K(this, t, 0, y, 330, tr("Сжатие сертификатов (zlib, zstd)"),
		AnyChange);
	y += 32;
	L(this, t, 0, y, kLabelW, tr("Максимальный фрагмент"));
	maxFrag_ = C(this, t, kFieldX, y, 100, AnyChange);
	maxFrag_->Items->Add(tr("Нет"));
	maxFrag_->Items->Add("512");
	maxFrag_->Items->Add("1024");
	maxFrag_->Items->Add("2048");
	maxFrag_->Items->Add("4096");
	y += kRow;
	L(this, t, 0, y, kLabelW, tr("ALPN (через запятую)"));
	alpn_ = E(this, t, kFieldX, y, 200, AnyChange);
	y += kRow + 6;
	resume_ = K(this, t, 0, y, 330, tr("Повторять сессии"), AnyChange);
	y += kRow;
	L(this, t, 0, y, kLabelW, tr("Сессий в памяти"));
	cacheSize_ = E(this, t, kFieldX, y, 80, AnyChange);
	y += kRow;
	L(this, t, 0, y, kLabelW, tr("Срок, минут"));
	minutes_ = E(this, t, kFieldX, y, 80, AnyChange);

	// 5. Client certificate.
	t = AddSheet(tr("Сертификаты"));
	y = 0;
	L(this, t, 0, y, kLabelW, tr("Сертификат клиента"));
	certMode_ = C(this, t, kFieldX, y, 220, AnyChange);
	certMode_->Items->Add(tr("Не отправлять"));
	certMode_->Items->Add(tr("Самоподписанный"));
	certMode_->Items->Add(tr("Из файла (PEM)"));
	y += kRow;
	L(this, t, 0, y, kLabelW, tr("Тип ключа"));
	certKey_ = C(this, t, kFieldX, y, 140, AnyChange);
	certKey_->Items->Add("ECDSA P-256");
	certKey_->Items->Add("ECDSA P-384");
	certKey_->Items->Add("RSA 2048");
	certKey_->Items->Add("RSA 4096");
	y += kRow;
	L(this, t, 0, y, kLabelW, tr("Срок, дней"));
	certDays_ = E(this, t, kFieldX, y, 80, AnyChange);
	y += kRow;
	L(this, t, 0, y, kLabelW, tr("Организация"));
	certOrg_ = E(this, t, kFieldX, y, 220, AnyChange);
	y += kRow;
	L(this, t, 0, y, kLabelW, tr("Страна (2 буквы)"));
	certCountry_ = E(this, t, kFieldX, y, 50, AnyChange);
	y += kRow;
	L(this, t, 0, y, kLabelW, tr("Файл"));
	certFile_ = E(this, t, kFieldX, y, 220, AnyChange);
	B(this, t, kFieldX + 226, y - 1, 80, tr("Обзор..."), BrowseClick);
	y += kRow + 4;
	TLabel *note = L(this, t, 0, y, 520, tr("Самоподписанный сертификат выпускается на имя из EHLO и отправляется, только если сервер его просит."));
	note->WordWrap = true;
	note->Height = 36;

	// 6. Check.
	t = AddSheet(tr("Проверка"));
	TPanel *ct = P(this, t, alTop, 70);
	L(this, ct, 0, 0, 60, tr("Сервер"));
	checkHost_ = E(this, ct, 64, 0, 200, NULL);
	checkHost_->Text = "smtp.gmail.com";
	L(this, ct, 274, 0, 44, tr("Порт"));
	checkPort_ = E(this, ct, 320, 0, 60, NULL);
	checkPort_->Text = "587";
	L(this, ct, 0, 32, 60, tr("Способ"));
	checkMode_ = C(this, ct, 64, 32, 200, NULL);
	checkMode_->Items->Add("STARTTLS");
	checkMode_->Items->Add(tr("Сразу TLS (порт 465)"));
	checkMode_->ItemIndex = 0;
	CheckBtn = B(this, ct, 274, 31, 140, tr("Проверить"), CheckClick);
	checkOut_ = new TMemo(this);
	checkOut_->Parent = t;
	checkOut_->Align = alClient;
	checkOut_->ReadOnly = true;
	checkOut_->ScrollBars = ssBoth;
	checkOut_->WordWrap = false;
	Sub->ActivePageIndex = 0;
	loading_ = false;
}

void TTlsPage::RefreshTexts() {
	int page = Sub ? Sub->ActivePageIndex : 0;
	Shutdown(false); // a language change does not wait for a running check
	Build();
	Load();
	if (page >= 0 && page < Sub->PageCount)
		Sub->ActivePageIndex = page;
}

void TTlsPage::Load() {
	loading_ = true;
	profiles_ = tlsstore::List();
	String def = tlsstore::DefaultId();
	List->Items->BeginUpdate();
	List->Items->Clear();
	int select = 0;
	for (size_t i = 0; i < profiles_.size(); i++) {
		String id = tlsstore::FromU8(profiles_[i].id);
		List->Items->Add((id == def ? L"\x2605 " : L"   ") +
			tlsstore::FromU8(profiles_[i].name));
		if (id == selectedId_)
			select = (int)i;
	}
	List->Items->EndUpdate();
	loading_ = false;
	SelectIndex(profiles_.empty() ? -1 : select);
}

void TTlsPage::SelectIndex(int index) {
	if (index < 0 || index >= (int)profiles_.size())
		return;
	List->ItemIndex = index;
	current_ = profiles_[index];
	selectedId_ = tlsstore::FromU8(current_.id);
	ToUi();
	status_->Caption = "";
}

void TTlsPage::FillEditor(Editor &e, const std::vector<tlsprofile::Item> &have,
	const std::vector<std::string> &known) {
	e.items = have;
	for (size_t i = 0; i < known.size(); i++) {
		bool found = false;
		for (size_t k = 0; k < have.size() && !found; k++)
			found = have[k].name == known[i];
		if (!found)
			e.items.push_back(tlsprofile::Item(known[i], false, false));
	}
	ShowEditor(e, -1);
}

void TTlsPage::ShowEditor(Editor &e, int select) {
	bool was = loading_;
	loading_ = true;
	int top = e.list->TopIndex;
	e.list->Items->BeginUpdate();
	e.list->Items->Clear();
	for (size_t i = 0; i < e.items.size(); i++) {
		String text = e.items[i].name.c_str();
		if (e.groups && e.items[i].keyShare)
			text += "   [" + tr("ключ") + "]";
		e.list->Items->Add(text);
		e.list->Checked[(int)i] = e.items[i].on;
	}
	e.list->Items->EndUpdate();
	if (select >= 0 && select < e.list->Items->Count)
		e.list->ItemIndex = select;
	e.list->TopIndex = top;
	loading_ = was;
}

void TTlsPage::ToUi() {
	loading_ = true;
	const tlsprofile::Profile &p = current_;
	startTls_->ItemIndex = p.startTls;
	fallback_->Checked = p.fallbackPlain;
	minVer_->ItemIndex = VersionIndex(p.minVersion);
	maxVer_->ItemIndex = VersionIndex(p.maxVersion);
	secLevel_->ItemIndex = p.securityLevel < 0 ? 0 : p.securityLevel + 1;
	sni_->ItemIndex = p.sni;
	sniValue_->Text = tlsstore::FromU8(p.sniValue);
	sniValue_->Enabled = p.sni == tlsprofile::SniCustom;
	verify_->ItemIndex = p.verify;
	FillEditor(c13_, p.ciphers13, tlsprofile::KnownCiphers13());
	FillEditor(c12_, p.ciphers12, tlscore::Ciphers12Available());
	FillEditor(groups_, p.groups, tlsprofile::KnownGroups());
	FillEditor(sigalgs_, p.sigalgs, tlsprofile::KnownSigalgs());
	c13_.shuffle->Checked = p.shuffleCiphers13;
	c12_.shuffle->Checked = p.shuffleCiphers12;
	groups_.shuffle->Checked = p.shuffleGroups;
	sigalgs_.shuffle->Checked = p.shuffleSigalgs;
	ticket_->Checked = p.sessionTicket;
	etm_->Checked = p.encryptThenMac;
	ems_->Checked = p.extendedMasterSecret;
	ocsp_->Checked = p.statusRequest;
	pha_->Checked = p.postHandshakeAuth;
	padding_->Checked = p.padding;
	compress_->Checked = p.certCompression;
	int mf[] = {0, 512, 1024, 2048, 4096};
	maxFrag_->ItemIndex = 0;
	for (int i = 0; i < 5; i++)
		if (mf[i] == p.maxFragment)
			maxFrag_->ItemIndex = i;
	String alpn;
	for (size_t i = 0; i < p.alpn.size(); i++)
		alpn += (i ? "," : "") + String(p.alpn[i].c_str());
	alpn_->Text = alpn;
	resume_->Checked = p.resume;
	cacheSize_->Text = IntToStr(p.resumeCacheSize);
	minutes_->Text = IntToStr(p.resumeMinutes);
	certMode_->ItemIndex = p.clientCert;
	certKey_->ItemIndex = 0;
	for (int i = 0; i < 4; i++)
		if (p.certKeyType == kKeyTypes[i])
			certKey_->ItemIndex = i;
	certDays_->Text = IntToStr(p.certDays);
	certOrg_->Text = tlsstore::FromU8(p.certOrg);
	certCountry_->Text = tlsstore::FromU8(p.certCountry);
	certFile_->Text = tlsstore::FromU8(p.certFile);
	ResetBtn->Enabled = !p.preset.empty();
	loading_ = false;
	UpdateFooter();
}

void TTlsPage::FromUi() {
	tlsprofile::Profile &p = current_;
	p.startTls = std::max(0, startTls_->ItemIndex);
	p.fallbackPlain = fallback_->Checked;
	p.minVersion = 0x0301 + std::max(0, minVer_->ItemIndex);
	p.maxVersion = 0x0301 + std::max(0, maxVer_->ItemIndex);
	p.securityLevel = secLevel_->ItemIndex <= 0 ? -1 : secLevel_->ItemIndex - 1;
	p.sni = std::max(0, sni_->ItemIndex);
	p.sniValue = tlsstore::U8(sniValue_->Text.Trim());
	sniValue_->Enabled = p.sni == tlsprofile::SniCustom;
	p.verify = std::max(0, verify_->ItemIndex);
	p.ciphers13 = c13_.items;
	p.ciphers12 = c12_.items;
	p.groups = groups_.items;
	p.sigalgs = sigalgs_.items;
	p.shuffleCiphers13 = c13_.shuffle->Checked;
	p.shuffleCiphers12 = c12_.shuffle->Checked;
	p.shuffleGroups = groups_.shuffle->Checked;
	p.shuffleSigalgs = sigalgs_.shuffle->Checked;
	p.sessionTicket = ticket_->Checked;
	p.encryptThenMac = etm_->Checked;
	p.extendedMasterSecret = ems_->Checked;
	p.statusRequest = ocsp_->Checked;
	p.postHandshakeAuth = pha_->Checked;
	p.padding = padding_->Checked;
	p.certCompression = compress_->Checked;
	int mf[] = {0, 512, 1024, 2048, 4096};
	p.maxFragment = mf[std::max(0, maxFrag_->ItemIndex)];
	p.alpn.clear();
	std::unique_ptr<TStringList> parts(new TStringList);
	parts->CommaText = alpn_->Text;
	for (int i = 0; i < parts->Count; i++)
		if (!parts->Strings[i].Trim().IsEmpty())
			p.alpn.push_back(tlsstore::U8(parts->Strings[i].Trim()));
	p.resume = resume_->Checked;
	p.resumeCacheSize = StrToIntDef(cacheSize_->Text, 0);
	p.resumeMinutes = StrToIntDef(minutes_->Text, 0);
	p.clientCert = std::max(0, certMode_->ItemIndex);
	p.certKeyType = kKeyTypes[std::max(0, certKey_->ItemIndex)];
	p.certDays = StrToIntDef(certDays_->Text, 0);
	p.certOrg = tlsstore::U8(certOrg_->Text.Trim());
	p.certCountry = tlsstore::U8(certCountry_->Text.Trim().UpperCase());
	p.certFile = tlsstore::U8(certFile_->Text.Trim());
}

void TTlsPage::UpdateFooter() {
	const tlsprofile::Profile &p = current_;
	String id = tlsstore::FromU8(p.id);
	bool isDefault = id == tlsstore::DefaultId();
	String t = tlsstore::FromU8(p.name);
	if (isDefault)
		t += " - " + tr("по умолчанию");
	t += "\r\n";
	if (!p.preset.empty()) {
		t += tr("Основан на пресете") + " «" + PresetName(p.preset) + "»";
		std::vector<tlsprofile::PresetInfo> all = tlsprofile::Presets();
		for (size_t i = 0; i < all.size(); i++)
			if (all[i].id == p.preset && all[i].accuracy == "exact") {
				tlsprofile::Profile base;
				tlsprofile::FromPreset(p.preset, base);
				base.id = p.id;
				base.name = p.name;
				base.unknown = p.unknown;
				t += tlsprofile::Save(base) == tlsprofile::Save(p) ?
					tr(" - точная копия настоящего сервера") :
					tr(" - изменён: отпечаток может отличаться от настоящего сервера");
			}
	}
	else
		t += tr("Свой профиль");
	title_->Caption = t;
	std::vector<uint8_t> hello;
	std::string error;
	tlshello::Hello h;
	if (tlscore::PreviewHello(p, "mx.example.org", hello, error) &&
		tlshello::Parse(hello, h, error)) {
		ja3_->Text = tlshello::Ja3(h).c_str();
		ja4_->Text = tlshello::Ja4(h).c_str();
	}
	else {
		ja3_->Text = error.c_str();
		ja4_->Text = "";
	}
	campaigns_->Caption = tr("Кампаний с профилем: ") +
		IntToStr((int)tlsstore::CampaignsUsing(id).size());
}

void TTlsPage::Changed() {
	if (loading_)
		return;
	FromUi();
	std::vector<std::string> problems = tlsprofile::Validate(current_);
	const theme::Palette &pal = theme::Colors();
	if (!problems.empty()) {
		status_->Font->Color = pal.bad;
		status_->Caption = tr("Не сохранено: ") + problems[0].c_str();
		UpdateFooter();
		return;
	}
	String error;
	if (!tlsstore::Save(current_, error)) {
		status_->Font->Color = pal.bad;
		status_->Caption = tr("Не сохранено: ") + error;
		return;
	}
	for (size_t i = 0; i < profiles_.size(); i++)
		if (profiles_[i].id == current_.id)
			profiles_[i] = current_;
	status_->Font->Color = pal.ok;
	status_->Caption = tr("Сохранено");
	UpdateFooter();
}

// ---- events ------------------------------------------------------------------
void __fastcall TTlsPage::ListClick(TObject *Sender) {
	if (!loading_)
		SelectIndex(List->ItemIndex);
}

void __fastcall TTlsPage::AnyChange(TObject *Sender) {
	Changed();
}

void __fastcall TTlsPage::EditorCheck(TObject *Sender) {
	Editor *e = EditorOf(Sender);
	if (!e || loading_)
		return;
	for (int i = 0; i < e->list->Items->Count && i < (int)e->items.size(); i++)
		e->items[i].on = e->list->Checked[i];
	for (size_t i = 0; i < e->items.size(); i++)
		if (!e->items[i].on)
			e->items[i].keyShare = false;
	ShowEditor(*e, e->list->ItemIndex);
	Changed();
}

void __fastcall TTlsPage::EditorUp(TObject *Sender) {
	Editor *e = EditorOf(Sender);
	int i = e ? e->list->ItemIndex : -1;
	if (i <= 0)
		return;
	std::swap(e->items[i], e->items[i - 1]);
	ShowEditor(*e, i - 1);
	Changed();
}

void __fastcall TTlsPage::EditorDown(TObject *Sender) {
	Editor *e = EditorOf(Sender);
	int i = e ? e->list->ItemIndex : -1;
	if (i < 0 || i + 1 >= (int)e->items.size())
		return;
	std::swap(e->items[i], e->items[i + 1]);
	ShowEditor(*e, i + 1);
	Changed();
}

void __fastcall TTlsPage::EditorAll(TObject *Sender) {
	Editor *e = EditorOf(Sender);
	if (!e)
		return;
	for (size_t i = 0; i < e->items.size(); i++)
		e->items[i].on = true;
	ShowEditor(*e, e->list->ItemIndex);
	Changed();
}

void __fastcall TTlsPage::EditorNone(TObject *Sender) {
	Editor *e = EditorOf(Sender);
	if (!e)
		return;
	for (size_t i = 0; i < e->items.size(); i++) {
		e->items[i].on = false;
		e->items[i].keyShare = false;
	}
	ShowEditor(*e, e->list->ItemIndex);
	Changed();
}

void __fastcall TTlsPage::EditorShuffle(TObject *Sender) {
	Editor *e = EditorOf(Sender);
	if (!e)
		return;
	// Enabled items get a new order; disabled ones stay at the end.
	std::vector<tlsprofile::Item> on, off;
	for (size_t i = 0; i < e->items.size(); i++)
		(e->items[i].on ? on : off).push_back(e->items[i]);
	std::random_device rd;
	std::mt19937 rng(rd() ^ (unsigned)GetTickCount());
	std::shuffle(on.begin(), on.end(), rng);
	e->items = on;
	e->items.insert(e->items.end(), off.begin(), off.end());
	ShowEditor(*e, -1);
	Changed();
}

void __fastcall TTlsPage::EditorKey(TObject *Sender) {
	Editor *e = EditorOf(Sender);
	int i = e ? e->list->ItemIndex : -1;
	if (i < 0 || i >= (int)e->items.size())
		return;
	e->items[i].keyShare = !e->items[i].keyShare;
	if (e->items[i].keyShare)
		e->items[i].on = true;
	ShowEditor(*e, i);
	Changed();
}

namespace {

// Preset (for a new profile) and name.
bool AskProfile(const String &caption, bool withPreset, std::string &preset,
	String &name) {
	std::unique_ptr<TForm> f(new TForm(Application, 0));
	f->Caption = caption;
	f->BorderStyle = bsDialog;
	f->Position = poMainFormCenter;
	f->Font->Name = "Segoe UI";
	f->Font->Height = -12;
	f->ClientWidth = 420;
	int y = 12;
	TComboBox *presets = NULL;
	std::vector<tlsprofile::PresetInfo> all = tlsprofile::Presets();
	if (withPreset) {
		L(f.get(), f.get(), 12, y, 110, tr("Пресет"));
		presets = C(f.get(), f.get(), 130, y, 278, NULL);
		for (size_t i = 0; i < all.size(); i++)
			presets->Items->Add(PresetName(all[i].id));
		presets->ItemIndex = 0;
		y += 34;
	}
	L(f.get(), f.get(), 12, y, 110, tr("Название"));
	TEdit *edit = E(f.get(), f.get(), 130, y, 278, NULL);
	edit->Text = name;
	y += 40;
	TButton *ok = B(f.get(), f.get(), 222, y, 100, tr("Создать"), NULL);
	ok->Default = true;
	ok->ModalResult = mrOk;
	TButton *cancel = B(f.get(), f.get(), 328, y, 80, tr("Отмена"), NULL);
	cancel->Cancel = true;
	cancel->ModalResult = mrCancel;
	f->ClientHeight = y + 40;
	f->ActiveControl = edit;
	// Without a typed name the profile is named after its preset.
	String autoName;
	if (presets) {
		autoName = PresetName(all[0].id);
		edit->Text = autoName;
	}
	if (f->ShowModal() != mrOk)
		return false;
	if (presets && presets->ItemIndex >= 0) {
		preset = all[presets->ItemIndex].id;
		if (edit->Text.Trim().IsEmpty() || edit->Text.Trim() == autoName)
			edit->Text = PresetName(preset);
	}
	name = edit->Text.Trim();
	return !name.IsEmpty();
}

} // namespace

void __fastcall TTlsPage::NewClick(TObject *Sender) {
	std::string preset;
	String name;
	if (!AskProfile(tr("Новый профиль"), true, preset, name))
		return;
	tlsprofile::Profile p;
	tlsprofile::FromPreset(preset, p);
	p.name = tlsstore::U8(name);
	String error;
	if (!tlsstore::Save(p, error)) {
		status_->Font->Color = theme::Colors().bad;
		status_->Caption = tr("Не сохранено: ") + error;
		return;
	}
	selectedId_ = tlsstore::FromU8(p.id);
	Load();
	Form1->FillTlsProfiles();
}

void __fastcall TTlsPage::CopyClick(TObject *Sender) {
	std::string preset;
	String name = tlsstore::FromU8(current_.name) + " 2";
	if (!AskProfile(tr("Копия профиля"), false, preset, name))
		return;
	tlsprofile::Profile p = current_;
	p.id.clear();
	p.name = tlsstore::U8(name);
	String error;
	if (!tlsstore::Save(p, error)) {
		status_->Font->Color = theme::Colors().bad;
		status_->Caption = tr("Не сохранено: ") + error;
		return;
	}
	selectedId_ = tlsstore::FromU8(p.id);
	Load();
	Form1->FillTlsProfiles();
}

void __fastcall TTlsPage::RenameClick(TObject *Sender) {
	String name = tlsstore::FromU8(current_.name);
	if (!InputQuery(tr("Переименовать профиль"), tr("Название:"), name) ||
		name.Trim().IsEmpty())
		return;
	tlsprofile::Profile p = current_;
	p.name = tlsstore::U8(name.Trim());
	String error;
	if (!tlsstore::Save(p, error)) {
		status_->Font->Color = theme::Colors().bad;
		status_->Caption = tr("Не сохранено: ") + error;
		return;
	}
	Load();
	Form1->FillTlsProfiles();
}

String TlsDeleteWarning(const String &name, const std::vector<String> &users) {
	String text = tr("Удалить профиль") + " «" + name + "»?";
	if (!users.empty()) {
		// The campaigns by name (up to ten), not only how many there are.
		text += "\r\n" + tr("Кампании с этим профилем:");
		for (size_t k = 0; k < users.size() && k < 10; k++)
			text += "\r\n    " + users[k];
		if (users.size() > 10)
			text += "\r\n    " + StringReplace(tr("и ещё %d"), "%d",
				IntToStr((int)users.size() - 10), TReplaceFlags());
		text += "\r\n" + tr("Они перейдут на профиль по умолчанию.");
	}
	return text;
}

void __fastcall TTlsPage::DeleteClick(TObject *Sender) {
	if (profiles_.size() <= 1) {
		status_->Font->Color = theme::Colors().bad;
		status_->Caption = tr("Нельзя удалить последний профиль.");
		return;
	}
	String id = tlsstore::FromU8(current_.id);
	String text = TlsDeleteWarning(tlsstore::FromU8(current_.name),
		tlsstore::CampaignsUsing(id));
	if (MessageDlg(text, mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0) !=
		mrYes)
		return;
	tlsstore::Remove(id);
	selectedId_ = "";
	Load();
	Form1->FillTlsProfiles();
}

void __fastcall TTlsPage::DefaultClick(TObject *Sender) {
	tlsstore::SetDefaultId(tlsstore::FromU8(current_.id));
	Load();
	Form1->FillTlsProfiles();
}

void __fastcall TTlsPage::ResetClick(TObject *Sender) {
	if (current_.preset.empty())
		return;
	tlsprofile::Profile p;
	if (!tlsprofile::FromPreset(current_.preset, p))
		return;
	p.id = current_.id;
	p.name = current_.name;
	current_ = p;
	ToUi();
	loading_ = false;
	String error;
	if (tlsstore::Save(current_, error)) {
		status_->Font->Color = theme::Colors().ok;
		status_->Caption = tr("Сохранено");
	}
	Load();
}

void __fastcall TTlsPage::BrowseClick(TObject *Sender) {
	std::unique_ptr<TOpenDialog> d(new TOpenDialog(NULL));
	d->Filter = "PEM (*.pem;*.crt)|*.pem;*.crt|*.*|*.*";
	if (d->Execute()) {
		certFile_->Text = d->FileName;
		Changed();
	}
}

void __fastcall TTlsPage::CheckClick(TObject *Sender) {
	if (checkRunning_)
		return;
	Shutdown();
	std::string why;
	std::shared_ptr<tlscore::Context> ctx = tlscore::Context::Create(current_,
		tlsstore::U8(tlsstore::CertFolder()), why);
	if (!ctx) {
		checkOut_->Text = tr("Не сохранено: ") + why.c_str();
		return;
	}
	checkOut_->Text = tr("Проверяем...");
	CheckBtn->Enabled = false;
	checkRunning_ = true;
	check_ = new TTlsCheckThread(link_, ctx, checkHost_->Text.Trim(),
		checkPort_->Text.Trim(), checkMode_->ItemIndex == 1);
	check_->Start();
}

void TTlsPage::SetCheckTarget(const String &host, const String &port,
	bool implicitTls) {
	checkHost_->Text = host;
	checkPort_->Text = port;
	checkMode_->ItemIndex = implicitTls ? 1 : 0;
}

void TTlsPage::CheckDone(const String &text) {
	checkRunning_ = false;
	checkOut_->Text = text;
	CheckBtn->Enabled = true;
}
