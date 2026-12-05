//---------------------------------------------------------------------------
// The "Macros" window (3.8) - see Unit10.h.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <IniFiles.hpp>
#include <Vcl.Clipbrd.hpp>
#include <memory>
#include "Unit10.h"
#include "Lang.h"
#include "Theme.h"
#include "MacroGen.h"
#include "MacroCatalog.h"
#include "Unit17.h"
#include "MacroEdit.h"
#include "Unit1.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm10 *Form10;

namespace {

// Number of the latest "Check request" of GET; older answers are dropped.
int g_getRequest = 0;

String S(const std::wstring &w) {
	return String(w.c_str());
}

String S(const std::string &a) {
	return String(a.c_str());
}

std::wstring W(const String &s) {
	return std::wstring(s.c_str());
}

std::string A(const String &s) {
	return std::string(AnsiString(s).c_str());
}

TPanel *Panel(TComponent *o, TWinControl *p, TAlign align, int size) {
	TPanel *x = new TPanel(o);
	x->Parent = p;
	x->BevelOuter = bvNone;
	x->Caption = "";
	x->ParentBackground = true;
	if (align == alTop)
		x->Top = 100000; // below the panels already on top
	if (align == alBottom)
		x->Top = -100000;
	x->Align = align;
	if (align == alLeft || align == alRight)
		x->Width = size;
	else if (align == alTop || align == alBottom)
		x->Height = size;
	return x;
}

TButton *Button(TComponent *o, TWinControl *p, int x, int y, int w,
	TNotifyEvent ev) {
	TButton *b = new TButton(o);
	b->Parent = p;
	b->SetBounds(x, y, w, 26);
	b->OnClick = ev;
	return b;
}

TLabel *Label(TComponent *o, TWinControl *p, int x, int y, int w) {
	TLabel *l = new TLabel(o);
	l->Parent = p;
	l->AutoSize = false;
	l->SetBounds(x, y, w, 17);
	l->EllipsisPosition = epEndEllipsis;
	return l;
}

TEdit *Edit(TComponent *o, TWinControl *p, int x, int y, int w) {
	TEdit *e = new TEdit(o);
	e->Parent = p;
	e->SetBounds(x, y, w, 23);
	return e;
}

// ---- texts of the catalog -------------------------------------------------

String GroupName(macrocat::Group g) {
	switch (g) {
	case macrocat::GLetter:
		return tr("Письмо");
	case macrocat::GRecipient:
		return tr("Получатель");
	case macrocat::GRandom:
		return tr("Случайные значения");
	case macrocat::GDate:
		return tr("Дата и время");
	case macrocat::GText:
		return tr("Текст и HTML");
	case macrocat::GEncode:
		return tr("Кодирование");
	default:
		return tr("Сеть");
	}
}

String MacroTitle(const std::string &n) {
	if (n == "FROM_NAME")
		return tr("Имя отправителя");
	if (n == "FROM_ADDRESS")
		return tr("Адрес отправителя");
	if (n == "SUBJECT")
		return tr("Тема письма");
	if (n == "MESSAGE")
		return tr("Текст письма");
	if (n == "MESSAGE_TEXT")
		return tr("Текст письма без HTML");
	if (n == "TIMEZONE")
		return tr("Часовой пояс");
	if (n == "QP")
		return tr("Кодирование quoted-printable");
	if (n == "MIMEWORD")
		return tr("Кодирование для заголовка (RFC 2047)");
	if (n == "ENCODING")
		return tr("Кодировка");
	if (n == "BOUNDARY")
		return tr("Граница частей письма (boundary)");
	if (n == "MESSAGE_ID")
		return tr("Message-ID как у почтовой программы");
	if (n == "EMAIL")
		return tr("Адрес получателя");
	if (n == "LOGIN")
		return tr("Имя ящика получателя");
	if (n == "DOMAIN")
		return tr("Домен получателя");
	if (n == "RECIPIENT_NAME")
		return tr("Имя получателя");
	if (n == "RECIPIENTS")
		return tr("Все получатели письма");
	if (n == "RND_ALL")
		return tr("Случайная строка");
	if (n == "RANGE")
		return tr("Случайное число");
	if (n == "OR")
		return tr("Случайный вариант");
	if (n == "RND_IP")
		return tr("Случайный IP-адрес");
	if (n == "RND_SYMBOLS")
		return tr("Случайные значки");
	if (n == "UUID")
		return tr("Уникальный идентификатор (UUID)");
	if (n == "MULTI")
		return tr("Повтор текста");
	if (n == "DATE")
		return tr("Дата");
	if (n == "DATE_TIME")
		return tr("Дата для заголовка Date");
	if (n == "TAG")
		return tr("Случайные теги <b>, <i>, <u>");
	if (n == "STR")
		return tr("Перемешать строки");
	if (n == "STR_INVIS")
		return tr("Скрыть строку в половине писем");
	if (n == "RESYM")
		return tr("Похожие латинские буквы");
	if (n == "URL")
		return tr("Кодирование для ссылки");
	if (n == "BASE64")
		return tr("Кодирование Base64");
	if (n == "HEX")
		return tr("Символ по коду");
	if (n == "PROXY")
		return tr("Адрес прокси");
	if (n == "GET")
		return tr("Текст со страницы сайта (GET)");
	return S(n);
}

String MacroDesc(const std::string &n) {
	if (n == "FROM_NAME")
		return tr("Имя отправителя этого письма (поле «Имя отправителя» на вкладке «Тело письма»).");
	if (n == "FROM_ADDRESS")
		return tr("Адрес отправителя этого письма.");
	if (n == "SUBJECT")
		return tr("Тема этого письма.");
	if (n == "MESSAGE")
		return tr("Текст письма с вкладки «Тело письма». Ставится только в заголовок, туда, где начинается текст.");
	if (n == "MESSAGE_TEXT")
		return tr("Текст письма с вкладки «Тело письма» без HTML-тегов: для части text/plain письма из двух частей (multipart/alternative). Ставится только в заголовок.");
	if (n == "TIMEZONE")
		return tr("Часовой пояс этого компьютера для заголовка Date, например +0300: Date: {%DATE_TIME(0)%} {%TIMEZONE%}");
	if (n == "QP")
		return tr("Кодирует текст части письма в quoted-printable, как почтовые программы: строки не длиннее 76 знаков, кодировка — из charset этой части (или ENCODING). «Вставить» оборачивает выделенный текст.");
	if (n == "MIMEWORD")
		return tr("Кодирует русский текст в заголовке (тема, имя отправителя) по RFC 2047: =?windows-1251?B?…?=. Латиница остаётся как есть. «Вставить» оборачивает выделенный текст.");
	if (n == "ENCODING")
		return tr("Кодировка из списка кампании (ниже). Например: Content-Type: text/plain; charset={%ENCODING%}");
	if (n == "BOUNDARY")
		return tr("Граница между частями письма. В каждом письме 9 разных значений: {%BOUNDARY%} первое, {%BOUNDARY2%}…{%BOUNDARY9%} остальные. Формат для всей кампании выбирается ниже.");
	if (n == "MESSAGE_ID")
		return tr("Уникальный идентификатор письма в угловых скобках, как его делает выбранная программа; домен берётся из адреса отправителя. Только в заголовок: Message-ID: {%MESSAGE_ID(outlook)%}");
	if (n == "EMAIL")
		return tr("Адрес получателя целиком (если получателей в письме несколько, то первого).");
	if (n == "LOGIN")
		return tr("Часть адреса получателя до «@».");
	if (n == "DOMAIN")
		return tr("Часть адреса получателя после «@».");
	if (n == "RECIPIENT_NAME")
		return tr("Имя из базы, записанное после адреса через «;»: user@mail.ru;Алексей. Если имени нет, подставится текст из поля ниже (или ничего).");
	if (n == "RECIPIENTS")
		return tr("Адреса всех получателей этого письма через запятую.");
	if (n == "RND_ALL")
		return tr("Строка случайной длины из отмеченных символов.");
	if (n == "RANGE")
		return tr("Целое число в заданных границах.");
	if (n == "OR")
		return tr("Один из вариантов наугад. Варианты пишутся по одному в строке, в них можно ставить другие макросы.");
	if (n == "RND_IP")
		return tr("IPv4-адрес: в каждом поле число от 0 до 255 или * (случайное число).");
	if (n == "RND_SYMBOLS")
		return tr("Строка из декоративных значков (звёздочки, сердечки, цветы).");
	if (n == "UUID")
		return tr("Случайный уникальный идентификатор, например для ссылок.");
	if (n == "MULTI")
		return tr("Текст, повторённый случайное число раз. В тексте можно ставить макросы.");
	if (n == "DATE")
		return tr("Дата компьютера в нужном виде со сдвигом в днях. dd — день, mm — месяц, mmmm — месяц словом («декабря»), yyyy — год, hh:nn:ss — время. Буквы d и m в формате всегда заменяются.");
	if (n == "DATE_TIME")
		return tr("Дата и время для заголовка Date: «Mon, 30 Nov 2026 14:05:09», без часового пояса. Пояс компьютера даёт макрос TIMEZONE: Date: {%DATE_TIME(0)%} {%TIMEZONE%}");
	if (n == "TAG")
		return tr("Расставляет внутри текста случайные HTML-теги жирного, курсива и подчёркивания. «Вставить» оборачивает выделенный текст.");
	if (n == "STR")
		return tr("Перемешивает строки от OPEN до CLOSE (строки с самими макросами тоже). «Вставить» оборачивает выделенные строки.");
	if (n == "STR_INVIS")
		return tr("В половине писем убирает строку, в начале которой стоит. Вставляется в начало строки.");
	if (n == "RESYM")
		return tr("Заменяет русские буквы похожими латинскими (а на a, е на e, о на o и т. д.). «Вставить» оборачивает выделенный текст.");
	if (n == "URL")
		return tr("Кодирует текст для адреса ссылки (URL encode). «Вставить» оборачивает выделенный текст.");
	if (n == "BASE64")
		return tr("Кодирует текст в Base64. «Вставить» оборачивает выделенный текст.");
	if (n == "HEX")
		return tr("Вставляет один символ с указанным кодом (1–255).");
	if (n == "PROXY")
		return tr("Адрес прокси, через который уходит письмо.");
	if (n == "GET")
		return tr("При отправке каждого письма загружает страницу и вставляет её текст. В примерах запрос не делается: нажмите «Проверить запрос».");
	return String();
}

// Label at the start of a row (the first param of the row).
String RowLabel(const macrocat::Def &d, const macrocat::Param &p) {
	const std::string &n = d.name, &id = p.id;
	if (id == "digits" || id == "kind")
		return tr("Символы");
	if (id == "from")
		return n == "RANGE" ? tr("Число: от") : n == "MULTI" ? tr("Сколько раз: от") :
			tr("Длина: от");
	if (id == "a")
		return tr("IP-адрес");
	if (id == "number")
		return tr("Номер (1–9)");
	if (id == "client")
		return tr("Почтовая программа");
	if (id == "default")
		return tr("Если имени нет");
	if (id == "variants")
		return tr("Варианты, по одному в строке");
	if (id == "text")
		return tr("Текст");
	if (id == "format")
		return tr("Формат");
	if (id == "offset")
		return tr("Сдвиг, дней");
	if (id == "time")
		return tr("Время");
	if (id == "sample")
		return tr("Текст для примера");
	if (id == "code")
		return tr("Код символа");
	if (id == "url")
		return tr("Адрес страницы");
	return S(id);
}

String FlagCaption(const std::string &id) {
	if (id == "digits")
		return tr("Цифры");
	if (id == "latin_lower")
		return "a–z";
	if (id == "latin_upper")
		return "A–Z";
	if (id == "cyr_lower")
		return tr("а–я");
	return tr("А–Я");
}

String ChoiceText(const std::string &id, const std::string &key) {
	if (id == "client") {
		if (key == "random")
			return tr("Случайный формат");
		if (key == "yandex")
			return tr("Яндекс");
		const std::vector<macrogen::Client> &c = macrogen::MessageIdClients();
		for (size_t i = 0; i < c.size(); i++)
			if (key == c[i].key)
				return S(c[i].name);
	}
	if (id == "kind")
		return key == "same" ? tr("Один значок повторяется") : tr("Разные значки");
	if (id == "time")
		return key == "now" ? tr("Текущее") : tr("Случайное сегодня");
	return S(key);
}

String ProblemText(const macrocat::Def &d, const macrocat::Problem &p) {
	switch (p.err) {
	case macrocat::ErrRequired:
		return tr("Заполните поле.");
	case macrocat::ErrNotNumber:
		return tr("Нужно целое число.");
	case macrocat::ErrRange:
		if (p.param >= 0 && p.param < (int)d.params.size() &&
			d.params[p.param].kind == macrocat::KInt)
			return tr("Число от ") + IntToStr(d.params[p.param].min) + tr(" до ") +
				IntToStr(d.params[p.param].max) + ".";
		return tr("Значение не подходит.");
	case macrocat::ErrFromTo:
		return tr("«до» не может быть меньше «от».");
	case macrocat::ErrNoFlags:
		return tr("Отметьте хотя бы один набор символов.");
	case macrocat::ErrPipe:
		return tr("В варианте не может быть знака |.");
	case macrocat::ErrFewVariants:
		return tr("Нужно хотя бы два варианта.");
	case macrocat::ErrOctet:
		return tr("В каждом поле IP число от 0 до 255 или *.");
	case macrocat::ErrUrl:
		return tr("Адрес начинается с http:// или https://.");
	case macrocat::ErrBadChar:
		return tr("Нельзя использовать знаки ( ) ; % { } | и пробелы в адресе.");
	case macrocat::ErrMacroBraces:
		return tr("Макрос в тексте должен быть целым: от {% до %}.");
	case macrocat::ErrPercentEdge:
		return tr("Знак % не может стоять в начале или в конце текста или варианта.");
	case macrocat::ErrMacroInUrl:
		return tr("В адресе нельзя ставить макросы: при отправке они не подставляются.");
	default:
		return String();
	}
}

// Characters that need boundary="..." in quotes (RFC 2045 tspecials).
bool NeedsQuotes(const String &b) {
	const String special = "()<>@,;:\\\"/[]?= ";
	for (int i = 1; i <= b.Length(); i++)
		if (special.Pos(b[i]) > 0)
			return true;
	return false;
}

int PresetIndex(const String &tpl) {
	const std::vector<macrogen::Client> &c = macrogen::BoundaryClients();
	for (size_t i = 0; i < c.size(); i++)
		if (tpl == "{%RND_BOUNDARY(" + S(c[i].key) + ")%}")
			return (int)i + 1;
	return 0;
}

// Lines of a user macro file without reading it into a string list: a file
// of 100 000 lines is counted at once (UTF-16 with BOM or 8-bit).
int MacroFileLines(const String &file) {
	int lines = 0;
	try {
		std::unique_ptr<TFileStream>f(new TFileStream(file, fmOpenRead |
			fmShareDenyNone));
		static unsigned char buf[65536];
		bool utf16 = false, first = true, any = false;
		unsigned char last = 0, lastHigh = 0;
		int read;
		while ((read = f->Read(buf, (int)sizeof(buf))) > 0) {
			int start = 0;
			if (first) {
				first = false;
				if (read >= 2 && buf[0] == 0xFF && buf[1] == 0xFE) {
					utf16 = true;
					start = 2;
				}
				else if (read >= 3 && buf[0] == 0xEF && buf[1] == 0xBB &&
					buf[2] == 0xBF)
					start = 3;
			}
			int step = utf16 ? 2 : 1;
			for (int i = start; i + step - 1 < read; i += step) {
				unsigned char c = buf[i], high = utf16 ? buf[i + 1] : 0;
				any = true;
				if (c == '\n' && high == 0)
					lines++;
				last = c;
				lastHigh = high;
			}
		}
		if (any && !(last == '\n' && lastHigh == 0))
			lines++;
	}
	catch (Exception &) {
		return 0;
	}
	return lines;
}

} // namespace

String MacroGroupText(int group) {
	return GroupName((macrocat::Group)group);
}

String MacroTitleText(const std::string &name) {
	return MacroTitle(name);
}

//---------------------------------------------------------------------------
// GET check in the background: the window waits for nobody.
static int g_getDone = 0; // checks finished (main thread)

int MacrosGetChecksDone() {
	return g_getDone;
}

class TGetCheckThread : public TThread {
	String FUrl, FText;
	int FRequest;

	void __fastcall Finish() {
		g_getDone++;
		if (Form10)
			Form10->ShowGetResult(FRequest, FText);
	}

protected:
	void __fastcall Execute() {
		try {
			FText = MacrosGet(FUrl);
		}
		catch (...) {
			FText = "";
		}
		Synchronize(&Finish);
	}

public:
	__fastcall TGetCheckThread(const String &url, int request) : TThread(true),
		FUrl(url), FRequest(request) {
		FreeOnTerminate = true;
	}
};

//---------------------------------------------------------------------------
__fastcall TForm10::TForm10(TComponent* Owner)
	: TForm(Owner), indexCompany(-1), AutoConfirm(false), target_(0),
	current_(-1), building_(false), replace_(false), replaceUser_(false),
	userLoading_(false), placed_(false), textsDone_(false), homeParent_(NULL),
	edit11Change_(NULL) {
	userNames_ = new TStringList;
	userNames_->Sorted = true;
	userNames_->CaseSensitive = false;

	// the bar at the bottom: where to insert, Copy, Insert, Close
	TPanel *bar = Panel(this, this, alBottom, 46);
	TargetLabel = Label(this, bar, 12, 15, 90);
	ToBody = new TRadioButton(this);
	ToBody->Parent = bar;
	ToBody->SetBounds(106, 14, 130, 19);
	ToBody->OnClick = TargetClick;
	ToHeader = new TRadioButton(this);
	ToHeader->Parent = bar;
	ToHeader->SetBounds(240, 14, 130, 19);
	ToHeader->OnClick = TargetClick;
	CloseBtn = Button(this, bar, ClientWidth - 112, 10, 100, CloseClick);
	InsertBtn = Button(this, bar, ClientWidth - 222, 10, 104, InsertClick);
	CopyBtn = Button(this, bar, ClientWidth - 332, 10, 104, CopyClick);
	CloseBtn->Anchors = TAnchors() << akTop << akRight;
	InsertBtn->Anchors = TAnchors() << akTop << akRight;
	CopyBtn->Anchors = TAnchors() << akTop << akRight;

	Pages = new TPageControl(this);
	Pages->Parent = this;
	Pages->Align = alClient;
	Pages->AlignWithMargins = true;
	Pages->Margins->SetBounds(8, 8, 8, 0);
	Pages->OnChange = PagesChange;
	SystemTab = new TTabSheet(this);
	SystemTab->PageControl = Pages;
	SystemTab->BorderWidth = 8;
	UserTab = new TTabSheet(this);
	UserTab->PageControl = Pages;
	UserTab->BorderWidth = 8;

	// ---- system macros ----
	TPanel *left = Panel(this, SystemTab, alLeft, 230);
	Search = new TEdit(this);
	Search->Parent = left;
	Search->Top = -1000;
	Search->Align = alTop;
	Search->OnChange = SearchChange;
	List = new TListBox(this);
	List->Parent = left;
	List->Align = alClient;
	List->AlignWithMargins = true;
	List->Margins->SetBounds(0, 6, 0, 0);
	List->Style = lbOwnerDrawFixed;
	List->ItemHeight = 22;
	List->OnDrawItem = ListDrawItem;
	List->OnClick = ListClick;
	List->OnDblClick = InsertClick;
	List->OnKeyDown = ListKeyDown;

	TPanel *right = Panel(this, SystemTab, alClient, 0);
	right->AlignWithMargins = true;
	right->Margins->SetBounds(14, 0, 0, 0);
	// Title and description take the height of their text.
	Title = new TLabel(this);
	Title->Parent = right;
	Title->Top = 100000;
	Title->Align = alTop;
	Title->ParentFont = false;
	Title->Font->Size = 11;
	Title->Font->Style = TFontStyles() << fsBold;
	Title->AlignWithMargins = true;
	Title->Margins->SetBounds(0, 0, 0, 4);
	Desc = new TLabel(this);
	Desc->Parent = right;
	Desc->Top = 100000;
	Desc->Align = alTop;
	Desc->WordWrap = true;
	Desc->AlignWithMargins = true;
	Desc->Margins->SetBounds(0, 0, 0, 12);
	// panels on top are never hidden and never 0 high: VCL orders panels on
	// top by their Top, and a hidden or empty one can change its place
	ParamPanel = Panel(this, right, alTop, 1);
	SettingsPanel = Panel(this, right, alTop, 1);
	TPanel *errorRow = Panel(this, right, alTop, 24);
	ErrorText = new TLabel(this);
	ErrorText->Parent = errorRow;
	ErrorText->Align = alClient;
	ErrorText->Layout = tlCenter;
	ErrorText->StyleElements = TStyleElements() << seClient << seBorder;
	TPanel *codeRow = Panel(this, right, alTop, 32);
	CodeLabel = Label(this, codeRow, 0, 7, 110);
	CodeEdit = new TEdit(this);
	CodeEdit->Parent = codeRow;
	CodeEdit->Align = alClient;
	CodeEdit->AlignWithMargins = true;
	CodeEdit->Margins->SetBounds(116, 3, 0, 4);
	CodeEdit->ReadOnly = true;
	CodeEdit->ParentFont = false;
	CodeEdit->Font->Name = theme::MonoFont();
	CodeEdit->Font->Size = 10;
	TPanel *sampleRow = Panel(this, right, alTop, 34);
	SampleLabel = Label(this, sampleRow, 0, 9, 110);
	MoreBtn = Button(this, sampleRow, 116, 4, 150, MoreClick);
	GetBtn = Button(this, sampleRow, 116, 4, 170, GetClick);
	SampleMemo = new TMemo(this);
	SampleMemo->Parent = right;
	SampleMemo->Align = alClient;
	SampleMemo->ReadOnly = true;
	SampleMemo->ScrollBars = ssVertical;
	SampleMemo->ParentFont = false;
	SampleMemo->Font->Name = theme::MonoFont();
	SampleMemo->Font->Size = 10;

	// campaign settings of BOUNDARY and ENCODING: the controls of Form1's
	// old "Macros" tab move here (their handlers and loading stay as they are)
	BoundaryLabel = Label(this, SettingsPanel, 0, 8, 150);
	BoundaryBox = new TComboBox(this);
	BoundaryBox->Parent = SettingsPanel;
	BoundaryBox->Style = csDropDownList;
	BoundaryBox->SetBounds(156, 4, 230, 23);
	BoundaryBox->DropDownCount = 14;
	BoundaryBox->OnChange = BoundaryBoxChange;
	TemplateLabel = Label(this, SettingsPanel, 0, 40, 150);
	BoundaryHint = Label(this, SettingsPanel, 0, 70, 560);
	BoundaryWarn = Label(this, SettingsPanel, 0, 92, 560);
	BoundaryWarn->StyleElements = TStyleElements() << seClient << seBorder;
	EncodingLabel = Label(this, SettingsPanel, 0, 8, 150);
	EncodingHint = Label(this, SettingsPanel, 0, 40, 560);
	EncodingHint->EllipsisPosition = epNone;
	EncodingHint->WordWrap = true;
	EncodingHint->Height = 36;
	if (Form1) {
		homeParent_ = Form1->Edit11->Parent;
		Form1->Edit11->Parent = SettingsPanel;
		Form1->Edit11->SetBounds(156, 36, 404, 23);
		Form1->Edit11->Anchors = TAnchors() << akLeft << akTop;
		edit11Change_ = Form1->Edit11->OnChange;
		Form1->Edit11->OnChange = Edit11Changed;
		Form1->ComboBox7->Parent = SettingsPanel;
		Form1->ComboBox7->SetBounds(156, 4, 200, 23);
		Form1->SpeedButton43->Parent = SettingsPanel;
		Form1->SpeedButton43->SetBounds(362, 2, 28, 28);
		Form1->CheckBox5->Parent = SettingsPanel;
		Form1->CheckBox5->SetBounds(400, 7, 140, 17);
	}

	// ---- user macros ----
	TPanel *uleft = Panel(this, UserTab, alLeft, 230);
	MemoryBox = new TCheckBox(this);
	MemoryBox->Parent = uleft;
	MemoryBox->Top = 100000;
	MemoryBox->Align = alBottom;
	MemoryBox->Height = 24;
	MemoryBox->OnClick = MemoryClick;
	TPanel *ubtns = Panel(this, uleft, alBottom, 70);
	NewBtn = Button(this, ubtns, 0, 6, 112, NewUserClick);
	FileBtn = Button(this, ubtns, 118, 6, 112, FileUserClick);
	DeleteBtn = Button(this, ubtns, 0, 38, 112, DeleteUserClick);
	CopyToBtn = Button(this, ubtns, 118, 38, 112, CopyToClick);
	UserList = new TListBox(this);
	UserList->Parent = uleft;
	UserList->Align = alClient;
	UserList->OnClick = UserListClick;
	UserList->OnDblClick = InsertClick;

	TPanel *uright = Panel(this, UserTab, alClient, 0);
	uright->AlignWithMargins = true;
	uright->Margins->SetBounds(14, 0, 0, 0);
	TPanel *utop = Panel(this, uright, alTop, 70);
	NameLabel = Label(this, utop, 0, 8, 110);
	NameEdit = Edit(this, utop, 116, 4, 240);
	NameEdit->OnChange = UserEditChange;
	LinesLabel = Label(this, utop, 366, 8, 190);
	SaveBtn = Button(this, utop, 116, 38, 110, SaveUserClick);
	RevertBtn = Button(this, utop, 232, 38, 150, RevertUserClick);
	RunningLabel = Label(this, utop, 390, 43, 170);
	RunningLabel->StyleElements = TStyleElements() << seClient << seBorder;
	TPanel *ubottom = Panel(this, uright, alBottom, 176);
	ModeLabel = Label(this, ubottom, 0, 14, 110);
	ModeBox = new TComboBox(this);
	ModeBox->Parent = ubottom;
	ModeBox->Style = csDropDownList;
	ModeBox->SetBounds(116, 10, 330, 23);
	ModeBox->OnChange = UserParamChange;
	RepeatLabel = Label(this, ubottom, 0, 46, 110);
	RepeatEdit = Edit(this, ubottom, 116, 42, 70);
	RepeatEdit->Text = "1";
	RepeatEdit->OnChange = UserParamChange;
	UserCodeLabel = Label(this, ubottom, 0, 78, 110);
	UserCodeEdit = Edit(this, ubottom, 116, 74, 444);
	UserCodeEdit->ReadOnly = true;
	UserCodeEdit->ParentFont = false;
	UserCodeEdit->Font->Name = theme::MonoFont();
	UserCodeEdit->Font->Size = 10;
	UserSampleLabel = Label(this, ubottom, 0, 110, 110);
	UserSampleMemo = new TMemo(this);
	UserSampleMemo->Parent = ubottom;
	UserSampleMemo->SetBounds(116, 106, 444, 68);
	UserSampleMemo->ReadOnly = true;
	UserSampleMemo->ParentFont = false;
	UserSampleMemo->Font->Name = theme::MonoFont();
	UserSampleMemo->Font->Size = 10;
	UserEditor = new Synedit::TSynEdit(this);
	UserEditor->Parent = uright;
	UserEditor->Align = alClient;
	UserEditor->OnChange = UserEditChange;
	theme::StyleEditor(UserEditor);
	OpenDialog = new TOpenDialog(this);

	Pages->ActivePage = SystemTab;
	OnResize = FormResize;
}

// Widths that follow the window (anchors to the right would keep the size
// the parent had while it was being built).
void TForm10::LayoutWidths() {
	int w = SettingsPanel->ClientWidth;
	if (w > 300) {
		if (Form1)
			Form1->Edit11->Width = w - 156;
		BoundaryHint->Width = w;
		BoundaryWarn->Width = w;
		EncodingHint->Width = w;
	}
	int uw = UserCodeEdit->Parent->ClientWidth;
	if (uw > 300) {
		UserCodeEdit->Width = uw - 116;
		UserSampleMemo->Width = uw - 116;
		RunningLabel->Width = RunningLabel->Parent->ClientWidth -
			RunningLabel->Left;
	}
}

void __fastcall TForm10::FormResize(TObject *Sender) {
	LayoutWidths();
}

//---------------------------------------------------------------------------
void __fastcall TForm10::FormDestroy(TObject *Sender) {
	// Form10 goes before Form1: Form1's controls go back to their tab, or
	// they would be destroyed with this window.
	if (Form1 && homeParent_) {
		Form1->Edit11->OnChange = edit11Change_;
		Form1->Edit11->Parent = homeParent_;
		Form1->ComboBox7->Parent = homeParent_;
		Form1->SpeedButton43->Parent = homeParent_;
		Form1->CheckBox5->Parent = homeParent_;
	}
	delete userNames_;
	userNames_ = NULL;
	// a GET check still running looks for the window through Form10
	if (Form10 == this)
		Form10 = NULL;
}

//---------------------------------------------------------------------------
void TForm10::RefreshTexts() {
	textsDone_ = true;
	SystemTab->Caption = tr("Системные");
	UserTab->Caption = tr("Мои макросы");
	Search->TextHint = tr("Поиск");
	TargetLabel->Caption = tr("Вставить в:");
	ToBody->Caption = tr("Тело письма");
	ToHeader->Caption = tr("Заголовок");
	CopyBtn->Caption = tr("Копировать");
	CloseBtn->Caption = tr("Закрыть");
	CodeLabel->Caption = tr("Код");
	SampleLabel->Caption = tr("Примеры");
	MoreBtn->Caption = tr("Ещё примеры");
	GetBtn->Caption = tr("Проверить запрос");
	BoundaryLabel->Caption = tr("Формат кампании");
	TemplateLabel->Caption = tr("Шаблон");
	BoundaryHint->Caption = tr("В заголовке берите значение в кавычки: boundary=\"{%BOUNDARY%}\"");
	EncodingLabel->Caption = tr("Кодировки кампании");
	EncodingHint->Caption = tr("Макрос подставляет выбранную кодировку, а с галочкой «Случайно» — любую из списка. Список меняется карандашом.");
	NameLabel->Caption = tr("Название");
	SaveBtn->Caption = tr("Сохранить");
	RevertBtn->Caption = tr("Отменить изменения");
	NewBtn->Caption = tr("Создать");
	FileBtn->Caption = tr("Из файла…");
	DeleteBtn->Caption = tr("Удалить");
	CopyToBtn->Caption = tr("В кампании…");
	MemoryBox->Caption = tr("Держать списки в памяти");
	MemoryBox->Hint = tr("Быстрее для больших файлов: строки читаются один раз при старте.");
	MemoryBox->ShowHint = true;
	ModeLabel->Caption = tr("Порядок строк");
	RepeatLabel->Caption = tr("Строка на писем");
	UserCodeLabel->Caption = tr("Код");
	UserSampleLabel->Caption = tr("Примеры");
	RunningLabel->Caption = tr("Идёт рассылка: менять нельзя");
	OpenDialog->Filter = tr("Текстовые файлы (*.txt)|*.txt|Все файлы (*.*)|*.*");
	int mode = ModeBox->ItemIndex;
	ModeBox->Items->BeginUpdate();
	ModeBox->Items->Clear();
	ModeBox->Items->Add(tr("По порядку"));
	ModeBox->Items->Add(tr("Случайно"));
	ModeBox->Items->Add(tr("По порядку, удаляя использованную строку"));
	ModeBox->Items->EndUpdate();
	ModeBox->ItemIndex = mode < 0 ? 1 : mode;
	int preset = BoundaryBox->ItemIndex;
	BoundaryBox->Items->BeginUpdate();
	BoundaryBox->Items->Clear();
	BoundaryBox->Items->Add(tr("Свой шаблон"));
	const std::vector<macrogen::Client> &c = macrogen::BoundaryClients();
	for (size_t i = 0; i < c.size(); i++)
		BoundaryBox->Items->Add(std::string(c[i].key) == "random" ?
			tr("Случайный формат") : std::string(c[i].key) == "yandex" ? tr("Яндекс") :
			S(c[i].name));
	BoundaryBox->Items->EndUpdate();
	BoundaryBox->ItemIndex = preset;
	String campaign = CampaignName();
	Caption = campaign.IsEmpty() ? tr("Макросы") : tr("Макросы") + " — " + campaign;
	int keep = current_;
	std::vector<std::wstring> values = ReadParams();
	BuildList();
	if (keep >= 0)
		ShowMacro(keep, &values);
	UpdateButtons();
	RefreshUserCode();
}

void TForm10::ApplyTheme() {
	TNotifyEvent change = UserEditor->OnChange;
	UserEditor->OnChange = NULL;
	try {
		theme::StyleEditor(UserEditor);
	}
	__finally {
		UserEditor->OnChange = change;
	}
	ErrorText->Font->Color = theme::Colors().bad;
	BoundaryWarn->Font->Color = theme::Colors().warn;
	RunningLabel->Font->Color = theme::Colors().warn;
	List->Invalidate();
}

String TForm10::CampaignName() {
	return Form1 && Form1->nowIndexCompany >= 0 ?
		Form1->companies[Form1->nowIndexCompany] : String();
}

String TForm10::MacrosDir() {
	return ExtractFileDir(ParamStr(0)) + "\\Categories\\" + campaign_ + "\\Macros";
}

bool TForm10::IsRunning() {
	if (!Form1 || campaign_.IsEmpty())
		return false;
	for (int i = 0; i < Form1->countCompanies && i < 200; i++)
		if (Form1->companies[i] == campaign_)
			return Form1->StatCompany[i].StartCompany;
	return false;
}

bool TForm10::Confirm(const String &text) {
	if (AutoConfirm)
		return true;
	return MessageDlg(text, mtConfirmation, TMsgDlgButtons() << mbYes << mbNo,
		0) == mrYes;
}

void TForm10::Message(const String &text) {
	if (AutoConfirm)
		return;
	MessageDlg(text, mtInformation, TMsgDlgButtons() << mbOK, 0);
}

//---------------------------------------------------------------------------
void TForm10::PlaceWindow() {
	if (placed_)
		return;
	placed_ = true;
	try {
		std::unique_ptr<TIniFile>ini(new TIniFile(ExtractFileDir(ParamStr(0)) +
			"\\Options.ini"));
		String b = ini->ReadString("View", "MacrosBounds", "");
		TStringList *p = new TStringList;
		p->CommaText = b;
		if (p->Count == 4) {
			int l = StrToIntDef(p->Strings[0], 0), t = StrToIntDef(p->Strings[1], 0);
			int w = StrToIntDef(p->Strings[2], Width), h = StrToIntDef(p->Strings[3],
				Height);
			TRect r(l, t, l + w, t + h);
			TRect wa = Screen->WorkAreaRect;
			if (r.Left >= wa.Left && r.Top >= wa.Top && r.Right <= wa.Right &&
				r.Bottom <= wa.Bottom) {
				Position = poDesigned;
				SetBounds(l, t, w, h);
			}
		}
		delete p;
	}
	catch (Exception &) {
	}
}

void TForm10::OpenFor(int target) {
	PopupMode = pmExplicit;
	PopupParent = Form1;
	PlaceWindow();
	SetTarget(target);
	Show();
	BringToFront();
	CheckSelection(true);
}

void TForm10::SetTarget(int target) {
	target_ = target == 1 ? 1 : 0;
	ToBody->OnClick = NULL;
	ToHeader->OnClick = NULL;
	ToBody->Checked = target_ == 0;
	ToHeader->Checked = target_ == 1;
	ToBody->OnClick = TargetClick;
	ToHeader->OnClick = TargetClick;
}

void __fastcall TForm10::FormShow(TObject *Sender) {
	LayoutWidths();
	SetTarget(target_); // the radio buttons show the target
	if (!textsDone_)
		RefreshTexts();
	ApplyTheme();
	CampaignChanged();
	if (current_ < 0)
		SelectMacro("RND_ALL");
}

void __fastcall TForm10::FormClose(TObject *Sender, TCloseAction &Action) {
	if (!UserBeforeSwitch(false)) { // the save failed: the window stays
		Action = caNone;
		return;
	}
	SavePlace();
}

void TForm10::SavePlace() {
	// maximized or minimized: the normal place saved before stays
	if (WindowState != wsNormal)
		return;
	try {
		std::unique_ptr<TIniFile>ini(new TIniFile(ExtractFileDir(ParamStr(0)) +
			"\\Options.ini"));
		ini->WriteString("View", "MacrosBounds", IntToStr(Left) + "," +
			IntToStr(Top) + "," + IntToStr(Width) + "," + IntToStr(Height));
	}
	catch (Exception &) {
	}
}

void __fastcall TForm10::FormActivate(TObject *Sender) {
	UpdateButtons();
	CheckSelection();
}

void __fastcall TForm10::CloseClick(TObject *Sender) {
	Close();
}

void __fastcall TForm10::TargetClick(TObject *Sender) {
	target_ = ToHeader->Checked ? 1 : 0;
	CheckSelection(true);
}

void __fastcall TForm10::PagesChange(TObject *Sender) {
	replace_ = false;
	replaceUser_ = false;
	UpdateButtons();
}

//---------------------------------------------------------------------------
void TForm10::CampaignChanged() {
	String now = CampaignName();
	if (now != campaign_) {
		campaign_ = now;
		LoadUserList("");
	}
	MemoryBox->OnClick = NULL;
	MemoryBox->Checked = Form1 && Form1->nowIndexCompany >= 0 &&
		Form1->Ini->ReadBool("Form10", "CheckBox1", false);
	MemoryBox->OnClick = MemoryClick;
	Caption = now.IsEmpty() ? tr("Макросы") : tr("Макросы") + " — " + now;
	UpdateSettings();
	Rebuild();
	UpdateButtons();
}

//---------------------------------------------------------------------------
// ---- the list of system macros ----
// Item data: catalog index + 1, 0 for a group row (LB_ERR is -1, so a
// stored -1 reads as an error).
int TForm10::ItemMacro(int item) {
	return (int)(NativeInt)List->Items->Objects[item] - 1;
}

void TForm10::BuildList() {
	String filter = Search->Text.Trim().LowerCase();
	List->Items->BeginUpdate();
	List->Items->Clear();
	const std::vector<macrocat::Def> &c = macrocat::Catalog();
	int group = -1;
	for (size_t i = 0; i < c.size(); i++) {
		String name = S(c[i].name);
		if (!filter.IsEmpty() && name.LowerCase().Pos(filter) == 0 &&
			MacroTitle(c[i].name).LowerCase().Pos(filter) == 0 &&
			MacroDesc(c[i].name).LowerCase().Pos(filter) == 0)
			continue;
		if ((int)c[i].group != group) {
			group = c[i].group;
			List->Items->AddObject(GroupName(c[i].group), (TObject *)0);
		}
		String shown = c[i].pair ? name + "_OPEN … " + name + "_CLOSE" : name;
		List->Items->AddObject(shown, (TObject *)(NativeInt)(i + 1));
	}
	List->Items->EndUpdate();
	List->ItemIndex = -1;
	for (int i = 0; i < List->Items->Count; i++)
		if (ItemMacro(i) == current_ && current_ >= 0)
			List->ItemIndex = i;
}

void __fastcall TForm10::ListDrawItem(TWinControl *Control, int Index,
	const TRect &Rect, TOwnerDrawState State) {
	TCanvas *cv = List->Canvas;
	const theme::Palette &p = theme::Colors();
	bool header = ItemMacro(Index) < 0;
	bool selected = State.Contains(odSelected) && !header;
	cv->Brush->Color = selected ? p.accent : p.window;
	cv->FillRect(Rect);
	cv->Font->Color = selected ? p.accentText : header ? p.muted : p.text;
	cv->Font->Style = header ? TFontStyles() << fsBold : TFontStyles();
	int indent = header ? 4 : 16;
	cv->TextOut(Rect.Left + indent, Rect.Top + (Rect.Height() -
		cv->TextHeight("Wg")) / 2, List->Items->Strings[Index]);
}

void __fastcall TForm10::ListClick(TObject *Sender) {
	int i = List->ItemIndex;
	if (i < 0)
		return;
	if (ItemMacro(i) < 0) { // a group: its first macro
		if (i + 1 < List->Items->Count)
			List->ItemIndex = i + 1;
		i = List->ItemIndex;
		if (ItemMacro(i) < 0)
			return;
	}
	int index = ItemMacro(i);
	if (index != current_) {
		replace_ = false;
		ShowMacro(index, NULL);
	}
}

// Up over a group row goes on to the last macro of the group above (a click
// on a group row takes its first macro, so plain Up would come back). With
// nothing chosen (the search hides the shown macro) Up takes the first macro.
void __fastcall TForm10::ListKeyDown(TObject *Sender, WORD &Key,
	TShiftState Shift) {
	if (Key != VK_UP)
		return;
	Key = 0;
	int i;
	if (List->ItemIndex < 0) {
		i = 0;
		while (i < List->Items->Count && ItemMacro(i) < 0)
			i++;
		if (i >= List->Items->Count)
			return;
	}
	else {
		i = List->ItemIndex - 1;
		while (i >= 0 && ItemMacro(i) < 0)
			i--;
		if (i < 0)
			return;
	}
	List->ItemIndex = i;
	ListClick(List);
}

void __fastcall TForm10::SearchChange(TObject *Sender) {
	BuildList();
}

bool TForm10::SelectMacro(const String &name) {
	int index = macrocat::Find(A(name));
	if (index < 0)
		return false;
	Pages->ActivePage = SystemTab;
	ShowMacro(index, NULL);
	return true;
}

//---------------------------------------------------------------------------
// ---- the constructor ----
void TForm10::ClearParams() {
	for (size_t i = 0; i < params_.size(); i++)
		delete params_[i];
	for (size_t i = 0; i < paramDeco_.size(); i++)
		delete paramDeco_[i];
	params_.clear();
	paramDeco_.clear();
}

void TForm10::ShowMacro(int index, const std::vector<std::wstring> *values) {
	const std::vector<macrocat::Def> &c = macrocat::Catalog();
	if (index < 0 || index >= (int)c.size())
		return;
	building_ = true;
	current_ = index;
	const macrocat::Def &d = c[index];
	std::vector<std::wstring> v = values && values->size() == d.params.size() ?
		*values : macrocat::Defaults(d);
	Title->Caption = S(d.name) + " — " + MacroTitle(d.name);
	Desc->Caption = MacroDesc(d.name);
	ClearParams();
	int y = 0, x = 0, rowHeight = 0;
	for (size_t i = 0; i < d.params.size(); i++) {
		const macrocat::Param &p = d.params[i];
		if (!p.sameRow || i == 0) {
			y += rowHeight;
			rowHeight = p.kind == macrocat::KLines ? 100 : 32;
			TLabel *l = Label(this, ParamPanel, 0, y + 6, 156);
			l->Caption = RowLabel(d, p);
			if (p.kind == macrocat::KLines) {
				l->SetBounds(0, y + 2, 156, 34);
				l->WordWrap = true;
				l->EllipsisPosition = epNone;
			}
			paramDeco_.push_back(l);
			x = 162;
		}
		else if (p.kind == macrocat::KInt || p.kind == macrocat::KOctet) {
			TLabel *l = Label(this, ParamPanel, x, y + 6, p.id == "to" ? 22 : 8);
			l->Caption = p.id == "to" ? tr("до") : String(".");
			paramDeco_.push_back(l);
			x += l->Width + 4;
		}
		TControl *ctl = NULL;
		String value = S(v[i]);
		switch (p.kind) {
		case macrocat::KFlag: {
			TCheckBox *b = new TCheckBox(this);
			b->Parent = ParamPanel;
			b->Caption = FlagCaption(p.id);
			// as wide as its text (English captions are longer)
			int bw = Canvas->TextWidth(b->Caption) + 26;
			b->SetBounds(x, y + 6, bw, 19);
			b->Checked = value == "1";
			b->OnClick = ParamChange;
			ctl = b;
			x += bw + 6;
			break;
		}
		case macrocat::KInt:
		case macrocat::KOctet: {
			TEdit *e = Edit(this, ParamPanel, x, y + 2, p.kind == macrocat::KOctet ?
				46 : 80);
			e->Text = value;
			e->OnChange = ParamChange;
			ctl = e;
			x += e->Width + 8;
			break;
		}
		case macrocat::KChoice:
		case macrocat::KEditChoice: {
			TComboBox *b = new TComboBox(this);
			b->Parent = ParamPanel;
			b->Style = p.kind == macrocat::KChoice ? csDropDownList : csDropDown;
			b->SetBounds(x, y + 2, 260, 23);
			b->DropDownCount = 16;
			for (size_t k = 0; k < p.choices.size(); k++)
				b->Items->Add(p.kind == macrocat::KChoice ?
					ChoiceText(p.id, p.choices[k]) : S(p.choices[k]));
			if (p.kind == macrocat::KChoice) {
				for (size_t k = 0; k < p.choices.size(); k++)
					if (S(p.choices[k]) == value)
						b->ItemIndex = (int)k;
			}
			else
				b->Text = value;
			b->OnChange = ParamChange;
			ctl = b;
			x += 268;
			break;
		}
		case macrocat::KLines: {
			TMemo *m = new TMemo(this);
			m->Parent = ParamPanel;
			m->SetBounds(x, y + 2, 300, 92);
			m->ScrollBars = ssVertical;
			m->WordWrap = false;
			// the catalog keeps lines with "\n"; a memo needs CRLF
			m->Text = StringReplace(StringReplace(value, "\r\n", "\n",
				TReplaceFlags() << rfReplaceAll), "\n", "\r\n",
				TReplaceFlags() << rfReplaceAll);
			m->OnChange = ParamChange;
			ctl = m;
			x += 308;
			break;
		}
		default: {
			TEdit *e = Edit(this, ParamPanel, x, y + 2, 380);
			e->Text = value;
			e->OnChange = ParamChange;
			ctl = e;
			x += 388;
			break;
		}
		}
		params_.push_back(ctl);
	}
	y += rowHeight;
	ParamPanel->Height = y > 0 ? y : 1;
	building_ = false;
	for (int i = 0; i < List->Items->Count; i++)
		if (ItemMacro(i) == index)
			List->ItemIndex = i;
	UpdateSettings();
	Rebuild();
}

std::vector<std::wstring> TForm10::ReadParams() {
	std::vector<std::wstring> v;
	if (current_ < 0)
		return v;
	const macrocat::Def &d = macrocat::Catalog()[current_];
	for (size_t i = 0; i < params_.size() && i < d.params.size(); i++) {
		const macrocat::Param &p = d.params[i];
		TControl *c = params_[i];
		if (TCheckBox *b = dynamic_cast<TCheckBox *>(c))
			v.push_back(b->Checked ? L"1" : L"0");
		else if (TComboBox *b = dynamic_cast<TComboBox *>(c)) {
			if (p.kind == macrocat::KChoice)
				v.push_back(b->ItemIndex >= 0 &&
					b->ItemIndex < (int)p.choices.size() ?
					W(S(p.choices[b->ItemIndex])) : std::wstring());
			else
				v.push_back(W(b->Text));
		}
		else if (TMemo *m = dynamic_cast<TMemo *>(c))
			v.push_back(W(m->Text));
		else if (TEdit *e = dynamic_cast<TEdit *>(c))
			v.push_back(W(e->Text));
		else
			v.push_back(std::wstring());
	}
	return v;
}

void __fastcall TForm10::ParamChange(TObject *Sender) {
	if (!building_)
		Rebuild();
}

void TForm10::SetParam(const String &id, const String &value) {
	if (current_ < 0)
		return;
	const macrocat::Def &d = macrocat::Catalog()[current_];
	for (size_t i = 0; i < d.params.size() && i < params_.size(); i++) {
		if (S(d.params[i].id) != id)
			continue;
		TControl *c = params_[i];
		if (TCheckBox *b = dynamic_cast<TCheckBox *>(c))
			b->Checked = value == "1";
		else if (TComboBox *b = dynamic_cast<TComboBox *>(c)) {
			if (d.params[i].kind == macrocat::KChoice) {
				for (size_t k = 0; k < d.params[i].choices.size(); k++)
					if (S(d.params[i].choices[k]) == value)
						b->ItemIndex = (int)k;
			}
			else
				b->Text = value;
		}
		else if (TMemo *m = dynamic_cast<TMemo *>(c))
			m->Text = StringReplace(StringReplace(value, "\r\n", "\n",
				TReplaceFlags() << rfReplaceAll), "\n", "\r\n",
				TReplaceFlags() << rfReplaceAll);
		else if (TEdit *e = dynamic_cast<TEdit *>(c))
			e->Text = value;
	}
	Rebuild();
}

void TForm10::Rebuild() {
	if (current_ < 0 || building_)
		return;
	const macrocat::Def &d = macrocat::Catalog()[current_];
	std::wstring code, close;
	macrocat::Problem problem;
	if (macrocat::Build(d, ReadParams(), code, close, problem)) {
		ErrorText->Caption = "";
		CodeEdit->Text = close.empty() ? S(code) : S(code) + " … " + S(close);
	}
	else {
		ErrorText->Caption = ProblemText(d, problem);
		CodeEdit->Text = "";
	}
	RefreshSamples();
	UpdateButtons();
}

String TForm10::Code() {
	return CodeEdit->Text;
}

String TForm10::Samples() {
	return SampleMemo->Text;
}

bool TForm10::ReplaceMode() {
	return replace_ || replaceUser_;
}

void TForm10::RefreshSamples() {
	SampleMemo->Lines->BeginUpdate();
	SampleMemo->Clear();
	bool get = current_ >= 0 && macrocat::Catalog()[current_].name == "GET";
	MoreBtn->Visible = !get;
	GetBtn->Visible = get;
	if (current_ >= 0 && ErrorText->Caption.IsEmpty() && Form1 &&
		Form1->nowIndexCompany >= 0) {
		const macrocat::Def &d = macrocat::Catalog()[current_];
		std::vector<std::wstring> v = ReadParams();
		std::wstring code, close;
		macrocat::Problem problem;
		macrocat::Build(d, v, code, close, problem);
		if (get)
			SampleMemo->Lines->Add(tr("Запрос делается при отправке. Нажмите «Проверить запрос», чтобы увидеть ответ сейчас."));
		else {
			String text = S(code);
			if (d.pair)
				text = S(code) + (replace_ ? replaceInner_ : S(v[0])) + S(close);
			else if (d.lineStart)
				text = S(code) + tr("Эта строка видна в половине писем") + "\r\n" +
					tr("Эта строка видна всегда");
			for (int k = 0; k < 3; k++) {
				String s = ExpandMacroSample(text, Form1->nowIndexCompany,
					SamplePreview);
				if (k > 0 && (s.Pos("\n") > 0 || d.lineStart || d.pair))
					SampleMemo->Lines->Add("");
				SampleMemo->Lines->Add(s);
			}
		}
	}
	SampleMemo->Lines->EndUpdate();
	SampleMemo->SelStart = 0;
}

void __fastcall TForm10::MoreClick(TObject *Sender) {
	RefreshSamples();
}

void __fastcall TForm10::GetClick(TObject *Sender) {
	std::vector<std::wstring> v = ReadParams();
	if (v.empty() || !ErrorText->Caption.IsEmpty())
		return;
	int request = ++g_getRequest;
	SampleMemo->Lines->Text = tr("Запрос…");
	(new TGetCheckThread(S(v[0]).Trim(), request))->Start();
}

void TForm10::ShowGetResult(int request, const String &text) {
	if (request != g_getRequest || current_ < 0 ||
		macrocat::Catalog()[current_].name != "GET")
		return;
	SampleMemo->Lines->Text = text.IsEmpty() ?
		tr("Пустой ответ или страница недоступна.") : text;
}

//---------------------------------------------------------------------------
// ---- BOUNDARY and ENCODING of the campaign ----
void TForm10::UpdateSettings() {
	std::string settings = current_ >= 0 ? macrocat::Catalog()[current_].settings :
		std::string();
	bool boundary = settings == "boundary", encoding = settings == "encoding";
	BoundaryLabel->Visible = boundary;
	BoundaryBox->Visible = boundary;
	TemplateLabel->Visible = boundary;
	BoundaryHint->Visible = boundary;
	EncodingLabel->Visible = encoding;
	EncodingHint->Visible = encoding;
	if (Form1) {
		Form1->Edit11->Visible = boundary;
		Form1->ComboBox7->Visible = encoding;
		Form1->SpeedButton43->Visible = encoding;
		Form1->CheckBox5->Visible = encoding;
	}
	BoundaryWarn->Visible = false;
	if (boundary && Form1) {
		BoundaryBox->OnChange = NULL;
		BoundaryBox->ItemIndex = PresetIndex(Form1->Edit11->Text);
		BoundaryBox->OnChange = BoundaryBoxChange;
		String header = Form1->SynEdit2->Text.LowerCase();
		String sample = Form1->nowIndexCompany >= 0 ?
			ExpandMacroSample("{%BOUNDARY%}", Form1->nowIndexCompany, SamplePreview) :
			String();
		if (header.Pos("boundary={%boundary") > 0 && NeedsQuotes(sample)) {
			BoundaryWarn->Caption = tr("В заголовке boundary без кавычек, а в этом формате есть знаки, которым кавычки нужны.");
			BoundaryWarn->Visible = true;
		}
	}
	SettingsPanel->Height = boundary ? (BoundaryWarn->Visible ? 116 : 94) :
		encoding ? 80 : 1;
	LayoutWidths();
}

void __fastcall TForm10::BoundaryBoxChange(TObject *Sender) {
	int i = BoundaryBox->ItemIndex;
	const std::vector<macrogen::Client> &c = macrogen::BoundaryClients();
	if (!Form1)
		return;
	String now = Form1->Edit11->Text;
	// the own template is kept, so "Own template" can bring it back
	if (PresetIndex(now) == 0 && !now.Trim().IsEmpty())
		Form1->Ini->WriteString("Edit", "11Own", now);
	if (i >= 1 && i <= (int)c.size())
		Form1->Edit11->Text = "{%RND_BOUNDARY(" + S(c[i - 1].key) + ")%}";
	else if (i == 0 && PresetIndex(now) > 0) {
		String own = Form1->Ini->ReadString("Edit", "11Own", "");
		if (!own.IsEmpty())
			Form1->Edit11->Text = own;
	}
}

void __fastcall TForm10::Edit11Changed(TObject *Sender) {
	if (edit11Change_)
		edit11Change_(Sender); // Form1 writes it to the campaign
	if (Visible && current_ >= 0 &&
		macrocat::Catalog()[current_].settings == "boundary") {
		UpdateSettings();
		RefreshSamples();
	}
}

//---------------------------------------------------------------------------
// ---- inserting ----
Synedit::TSynEdit *TForm10::TargetEditor() {
	return target_ == 1 ? Form1->SynEdit2 : Form1->SynEdit1;
}

bool TForm10::TemplateSelected() {
	return target_ == 1 ? Form1->CheckListBox2->ItemIndex >= 0 :
		Form1->CheckListBox1->ItemIndex >= 0;
}

void TForm10::CheckSelection(bool force) {
	if (!Form1 || Form1->nowIndexCompany < 0)
		return;
	// Only a new selection is read: coming back to the window keeps what the
	// user changed in the constructor (final review #5).
	Synedit::TSynEdit *ed = TargetEditor();
	String sel = ed->SelText;
	String key = IntToStr(target_) + ":" + IntToStr(ed->SelStart) + ":" + sel;
	if (!force && key == lastSelection_) {
		UpdateButtons();
		return;
	}
	lastSelection_ = key;
	replace_ = false;
	replaceUser_ = false;
	if (!sel.Trim().IsEmpty()) {
		int index = -1;
		std::vector<std::wstring> values;
		std::wstring name;
		int mode = 0, repeat = 1;
		if (macrocat::Parse(W(sel), index, values)) {
			Pages->ActivePage = SystemTab;
			const macrocat::Def &d = macrocat::Catalog()[index];
			replaceInner_ = d.pair ? S(values[0]) : String();
			replace_ = true;
			ShowMacro(index, &values);
		}
		else if (macrocat::ParseUser(W(sel), name, mode, repeat) &&
			userNames_->IndexOf(S(name)) >= 0) {
			SelectUserMacro(S(name));
			ModeBox->ItemIndex = mode;
			RepeatEdit->Text = IntToStr(repeat < 1 ? 1 : repeat);
			replaceUser_ = true;
			RefreshUserCode();
		}
	}
	UpdateButtons();
}

void TForm10::UpdateButtons() {
	bool user = Pages->ActivePage == UserTab;
	bool can = user ? !UserCodeEdit->Text.IsEmpty() : !CodeEdit->Text.IsEmpty();
	InsertBtn->Enabled = can;
	CopyBtn->Enabled = can;
	InsertBtn->Caption = (user ? replaceUser_ : replace_) ? tr("Заменить") :
		tr("Вставить");
	bool running = IsRunning();
	RunningLabel->Visible = running;
	bool has = !userSavedName_.IsEmpty();
	SaveBtn->Enabled = !running && UserDirty();
	RevertBtn->Enabled = UserDirty();
	DeleteBtn->Enabled = !running && has;
	CopyToBtn->Enabled = !running && has;
	NameEdit->ReadOnly = running;
	UserEditor->ReadOnly = running;
	NewBtn->Enabled = !running && !campaign_.IsEmpty();
	FileBtn->Enabled = !running && !campaign_.IsEmpty();
}

void TForm10::InsertText(const String &code, const String &close,
	bool lineStart) {
	if (!Form1 || Form1->nowIndexCompany < 0)
		return;
	if (!TemplateSelected()) {
		Message(target_ == 1 ?
			tr("Выберите заголовок в списке справа на вкладке «Заголовок».") :
			tr("Выберите письмо в списке справа на вкладке «Тело письма»."));
		return;
	}
	Form1->ShowView(0);
	Form1->PageControl2->ActivePageIndex = target_ == 1 ? 1 : 0;
	Synedit::TSynEdit *ed = TargetEditor();
	ed->ReadOnly = false;
	try {
		if (Form1->Visible && ed->CanFocus())
			ed->SetFocus();
	}
	catch (Exception &) {
	}
	// 1.0.9: the same code puts macros from the right-click menu
	PutMacroCode(ed, code, close, lineStart, replace_ ? &replaceInner_ : NULL);
	replace_ = false;
	replaceUser_ = false;
	UpdateButtons();
}

void __fastcall TForm10::InsertClick(TObject *Sender) {
	if (Pages->ActivePage == UserTab) {
		if (UserDirty() && !UserBeforeSwitch(false))
			return;
		RefreshUserCode();
		if (!UserCodeEdit->Text.IsEmpty())
			InsertText(UserCodeEdit->Text, "", false);
		return;
	}
	if (current_ < 0 || CodeEdit->Text.IsEmpty())
		return;
	const macrocat::Def &d = macrocat::Catalog()[current_];
	std::wstring code, close;
	macrocat::Problem problem;
	if (!macrocat::Build(d, ReadParams(), code, close, problem))
		return;
	InsertText(S(code), S(close), d.lineStart);
}

void __fastcall TForm10::CopyClick(TObject *Sender) {
	String text;
	if (Pages->ActivePage == UserTab)
		text = UserCodeEdit->Text;
	else if (current_ >= 0) {
		std::wstring code, close;
		macrocat::Problem problem;
		if (macrocat::Build(macrocat::Catalog()[current_], ReadParams(), code,
			close, problem))
			text = S(code) + S(close);
	}
	if (!text.IsEmpty())
		Clipboard()->AsText = text;
}

//---------------------------------------------------------------------------
// ---- user macros ----
void TForm10::LoadUserList(const String &select) {
	userNames_->Clear();
	UserList->Items->BeginUpdate();
	UserList->Items->Clear();
	if (!campaign_.IsEmpty()) {
		TSearchRec sr;
		if (FindFirst(MacrosDir() + "\\*", faAnyFile, sr) == 0) {
			do {
				if ((sr.Attr & faDirectory) || sr.Name == "TempBase.txt" ||
					ExtractFileExt(sr.Name).LowerCase() == ".rdmtmp")
					continue;
				userNames_->Add(sr.Name);
			}
			while (FindNext(sr) == 0);
			FindClose(sr);
		}
	}
	for (int i = 0; i < userNames_->Count; i++)
		UserList->Items->Add(userNames_->Strings[i] + "  (" +
			IntToStr(MacroFileLines(MacrosDir() + "\\" + userNames_->Strings[i])) + ")");
	UserList->Items->EndUpdate();
	int index = select.IsEmpty() ? (userNames_->Count ? 0 : -1) :
		userNames_->IndexOf(select);
	UserList->ItemIndex = index;
	LoadUser(index >= 0 ? userNames_->Strings[index] : String());
}

void TForm10::LoadUser(const String &name) {
	userLoading_ = true;
	String text;
	if (!name.IsEmpty()) {
		TStringList *l = new TStringList;
		try {
			l->LoadFromFile(MacrosDir() + "\\" + name);
			text = l->Text;
			if (text.Length() >= 2 && text.SubString(text.Length() - 1, 2) == "\r\n")
				text.Delete(text.Length() - 1, 2);
		}
		catch (Exception &) {
		}
		delete l;
	}
	userSavedName_ = name;
	NameEdit->Text = name;
	UserEditor->Text = text;
	userSaved_ = UserEditor->Text;
	userLoading_ = false;
	LinesLabel->Caption = tr("Строк: ") + IntToStr(UserEditor->Lines->Count);
	RefreshUserCode();
	UpdateButtons();
}

void TForm10::RefreshUserList() {
	LoadUserList(userSavedName_);
}

bool TForm10::SelectUserMacro(const String &name) {
	int index = userNames_->IndexOf(name);
	if (index < 0)
		return false;
	Pages->ActivePage = UserTab;
	if (userSavedName_ != userNames_->Strings[index]) {
		if (!UserBeforeSwitch(false))
			return false;
		index = userNames_->IndexOf(name);
		if (index < 0)
			return false;
		UserList->ItemIndex = index;
		LoadUser(userNames_->Strings[index]);
	}
	return true;
}

bool TForm10::UserDirty() {
	return !userLoading_ && (UserEditor->Text != userSaved_ ||
		NameEdit->Text != userSavedName_);
}

bool TForm10::UserBeforeSwitch(bool forced) {
	if (!UserDirty())
		return true;
	String name = NameEdit->Text.Trim().IsEmpty() ? tr("без названия") :
		NameEdit->Text.Trim();
	bool yes = !IsRunning() && Confirm(Format(tr("Сохранить изменения макроса «%s»?"),
		ARRAYOFCONST((name))));
	if (yes && SaveUser())
		return true;
	// "yes" but the save failed (the message said why): an action inside the
	// window stops and the edit stays; a forced switch drops it
	if (yes && !forced)
		return false;
	LoadUser(userSavedName_);
	return true;
}

void __fastcall TForm10::UserListClick(TObject *Sender) {
	int index = UserList->ItemIndex;
	if (index < 0 || index >= userNames_->Count)
		return;
	String name = userNames_->Strings[index];
	if (name == userSavedName_ && !UserDirty())
		return;
	if (!UserBeforeSwitch(false)) { // the edit stays selected
		UserList->ItemIndex = userNames_->IndexOf(userSavedName_);
		return;
	}
	// saving may have refreshed the list
	index = userNames_->IndexOf(name);
	UserList->ItemIndex = index;
	if (index >= 0)
		LoadUser(name);
	replaceUser_ = false;
	UpdateButtons();
}

void __fastcall TForm10::UserEditChange(TObject *Sender) {
	if (userLoading_)
		return;
	LinesLabel->Caption = tr("Строк: ") + IntToStr(UserEditor->Lines->Count);
	RefreshUserCode();
	UpdateButtons();
}

void __fastcall TForm10::UserParamChange(TObject *Sender) {
	RefreshUserCode();
	UpdateButtons();
}

void TForm10::RefreshUserCode() {
	String name = userSavedName_.IsEmpty() ? NameEdit->Text.Trim() :
		userSavedName_;
	int repeat = StrToIntDef(RepeatEdit->Text.Trim(), 0);
	int mode = ModeBox->ItemIndex;
	UserSampleMemo->Clear();
	if (name.IsEmpty() || repeat < 1 || repeat > 1000 || mode < 0) {
		UserCodeEdit->Text = "";
		return;
	}
	UserCodeEdit->Text = S(macrocat::BuildUser(W(name), mode, repeat));
	std::vector<std::wstring> lines;
	for (int i = 0; i < UserEditor->Lines->Count; i++)
		lines.push_back(W(UserEditor->Lines->Strings[i]));
	std::vector<std::wstring> s = macrocat::UserSamples(lines, mode, repeat, 3,
		[]() { return (unsigned)rand(); });
	for (size_t i = 0; i < s.size(); i++)
		UserSampleMemo->Lines->Add(S(s[i]));
	if (mode == 2)
		UserSampleMemo->Lines->Add(tr("(при отправке использованная строка удаляется из файла)"));
	UserSampleMemo->SelStart = 0; // the first sample on top
}

bool TForm10::SaveUser() {
	if (campaign_.IsEmpty())
		return false;
	if (IsRunning()) {
		Message(tr("Идёт рассылка этой кампании: свои макросы сейчас менять нельзя."));
		return false;
	}
	String name = NameEdit->Text.Trim();
	bool renamed = name != userSavedName_;
	if (renamed && !macrocat::ValidUserName(W(name))) {
		Message(tr("Название: только буквы, цифры и знак _, не длиннее 64 знаков."));
		return false;
	}
	if (renamed && userNames_->IndexOf(name) >= 0 &&
		name.CompareIC(userSavedName_) != 0) {
		Message(Format(tr("Макрос «%s» уже есть."), ARRAYOFCONST((name))));
		return false;
	}
	if (UserEditor->Text.Trim().IsEmpty()) {
		Message(tr("Добавьте хотя бы одну строку."));
		return false;
	}
	String campaignDir = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
		campaign_;
	if (!DirectoryExists(campaignDir)) {
		Message(tr("Кампании больше нет: макрос не сохранён."));
		return false;
	}
	ForceDirectories(MacrosDir());
	String file = MacrosDir() + "\\" + name, tmp = file + ".rdmtmp";
	TStringList *l = new TStringList;
	bool ok = false;
	try {
		l->Text = UserEditor->Text;
		l->SaveToFile(tmp, TEncoding::Unicode);
		ok = MoveFileExW(tmp.c_str(), file.c_str(), MOVEFILE_REPLACE_EXISTING |
			MOVEFILE_WRITE_THROUGH) != 0;
	}
	catch (Exception &) {
		ok = false;
	}
	delete l;
	if (!ok) {
		DeleteFile(tmp);
		Message(tr("Не удалось записать файл макроса."));
		return false;
	}
	if (renamed && !userSavedName_.IsEmpty() &&
		userSavedName_.CompareIC(name) != 0)
		DeleteFile(MacrosDir() + "\\" + userSavedName_);
	LoadUserList(name);
	return true;
}

void __fastcall TForm10::SaveUserClick(TObject *Sender) {
	SaveUser();
	UpdateButtons();
}

void __fastcall TForm10::RevertUserClick(TObject *Sender) {
	LoadUser(userSavedName_);
}

void __fastcall TForm10::NewUserClick(TObject *Sender) {
	if (!UserBeforeSwitch(false))
		return;
	UserList->ItemIndex = -1;
	LoadUser("");
	Pages->ActivePage = UserTab;
	if (Visible && NameEdit->CanFocus())
		NameEdit->SetFocus();
}

void __fastcall TForm10::FileUserClick(TObject *Sender) {
	if (!UserBeforeSwitch(false))
		return;
	if (!OpenDialog->Execute())
		return;
	TStringList *l = new TStringList;
	String text;
	try {
		l->LoadFromFile(OpenDialog->FileName);
		text = l->Text;
	}
	catch (Exception &e) {
		delete l;
		Message(e.Message);
		return;
	}
	delete l;
	UserList->ItemIndex = -1;
	LoadUser("");
	NameEdit->Text = S(macrocat::CleanUserName(W(ChangeFileExt(ExtractFileName(
		OpenDialog->FileName), ""))));
	UserEditor->Text = text;
}

void __fastcall TForm10::DeleteUserClick(TObject *Sender) {
	if (userSavedName_.IsEmpty() || IsRunning())
		return;
	if (!Confirm(Format(tr("Удалить макрос «%s»? Файл удалится насовсем."),
		ARRAYOFCONST((userSavedName_)))))
		return;
	DeleteFile(MacrosDir() + "\\" + userSavedName_);
	userSaved_ = "";
	userSavedName_ = "";
	LoadUserList("");
}

void __fastcall TForm10::CopyToClick(TObject *Sender) {
	if (userSavedName_.IsEmpty() || !Form1)
		return;
	if (!UserBeforeSwitch(false))
		return;
	Form17->OpenFor(Form1->nowIndexCompany, userSavedName_);
}

void __fastcall TForm10::MemoryClick(TObject *Sender) {
	if (Form1 && Form1->nowIndexCompany >= 0)
		Form1->Ini->WriteBool("Form10", "CheckBox1", MemoryBox->Checked);
}

bool TForm10::CreateUserMacro(const String &name, const String &text) {
	NewUserClick(NULL);
	NameEdit->Text = name;
	UserEditor->Text = text;
	return SaveUser();
}
//---------------------------------------------------------------------------
