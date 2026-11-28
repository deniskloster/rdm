// ---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

USEFORM("Unit24.cpp", Form24);
#include "Unit1.h"
#include "Unit2.h"
#include "Unit3.h"
#include "Unit4.h"
#include "Unit5.h"
#include "Unit6.h"
#include "Unit7.h"
#include "Unit8.h"
#include "Unit9.h"
#include "Unit10.h"
#include "Unit11.h"
#include "Unit12.h"
#include "Unit13.h"
#include "Unit14.h"
#include "Unit15.h"
#include "Unit16.h"
#include "Unit18.h"
#include "Unit19.h"
#include "Unit20.h"
#include "Unit21.h"
#include "Unit22.h"
#include "Unit23.h"
#include "Unit24.h"
#include "Unit26.h"
#include <IniFiles.hpp>
#include <string>
#include <jpeg.hpp>
#include "GIFImg.hpp"
#include <Graphics.hpp>
#include <Windns.h>
#include <iostream>
#include <fstream>
#include "FileCtrl.hpp"

#include <iphlpapi.h>
#include "openssl/bio.h"
#include "openssl/buffer.h"
#include "openssl/ssl.h"
#include "httpsend.hpp"
#include "time.h"
#include <mmsystem.h>

// #pragma comment (lib, "Dnsapi.lib")

// ---------------------------------------------------------------------------
#pragma package(smart_init)

#pragma link "SynCompletionProposal"
#pragma link "SynEdit"
#pragma link "SynEditHighlighter"
#pragma link "SynHighlighterGeneral"
#pragma link "SynHighlighterHtml"
#pragma link "SynHighlighterMulti"
#pragma resource "*.dfm"
TForm1 *Form1;

// подключаем стандартное пространство имен
using namespace std;

typedef struct {
	char *key;
	char *value;
} stringpair;

HANDLE hMutex[201][60]; // объявляем мьютекс 201й общий
HANDLE MacrosMutex[200][100]; // Мьютекс для пользовательских макросов
TStringList *MacrosMemory[200][100];
TPicture *picture = new TPicture();
String CheckLang[108], Form1Lang[100];
TStringList *tableInsideCompany[200];
TStringList *tableAllBases;
TPicture *MemoryPic[200];
int timerSpeedMin[200][60];
int indexTimerSpeedMin[200];
String GeneratedNameLogs[200];
int IndexCompanyLogs;
// НОВЫЕ ПЕРЕМЕННЫЕ
TStringList *proxyList[200];
TStringList *authList[200];
int globalIndexAuthAccount[200];
int globalIndexProxy[200];
int globalIndexFullBase[200];
int DeleteAuthAccount(int i, String login, String pass, String email);

typedef struct {
	String SMSLogin;
	String SMSPass;
	String SMSPhoneNumber;
	String SMSNameSender;
	String SMSParams;
} SMSOptions;

typedef struct {
	String tFromName[1000];
	String tFromAddress[1000];
	String tSubject[1000];
	TStringList *tEncodingList;
	int tCountFromName;
	int tCountFromAddress;
	int tCountSubject;
	bool tRandomFromName;
	bool tRandomFromAddress;
	bool tRandomSubject;
	String tBoundary;
	String tEncoderFromName;
	String tEncoderSubject;
	String tDecoderFromName;
	String tDecoderSubject;
	bool tUseEncodingMessage;
	int tEncodingMessage;
	String tUserMacrosName[1000];
	String tUserMacrosPath[1000];
	int tUserMacrosCount;
	int tUserMacrosIndex[1000];
	int tSkipUserMacros[1000];
	int tRandomUserMacros[1000];
	String tRecipientName;
} HeaderSettings;

typedef struct {
	int liveThread[200];
	int countThread[200];
	int countBase[200];
	int err[200];
	int succ[200];
	TDateTime startTime[200];
	bool start[200];
	int select[200];
	int timeOut[200];
	TDateTime endTime[200];
	int allTime[200];
} TStatistics;

typedef struct {
	String Pic;
	String Link;
	int PatternWidthOt;
	int PatternWidthDo;
	int PatternHeightOt;
	int PatternHeightDo;
	int ImageWidthOt;
	int ImageWidthDo;
	int MoveXOt;
	int MoveXDo;
	int MoveYOt;
	int MoveYDo;
	int CompressOt;
	int CompressDo;
	int CutOt;
	int CutDo;
	String Contetns;
	int pixelFormat;
	String fonts[1000];
	int countFonts;
	String text[100];
	int countText;
	String GIFPath;
	String GIFLink;
	int GIFFrom;
	int GIFDo;
	int GIFCompressFrom;
	int GIFCompressDo;
} ImageMacros;

typedef struct {
	/* bool UseChangeProxy;
	 int CountChangeProxy;
	 String AutoDetectedServer;
	 int CountSelectBase;
	 int SkipBase;
	 int CountConnect;
	 bool PauseBetweenMesseges;
	 int PauseBetweenMessegesCount;
	 int PauseBetweenMessegesTime;
	 bool UseProxyOnMx;
	 int indexTOBCC;
	 int sendMethod;
	 bool reconnect;
	 int reconnectCount;
	 String reconnectError;
	 int reconnectTime;
	 int reSendCount;
	 int SessionsPerConnection;
	 bool useLogs;
	 String DecodingBoundary;
	 int limitAutoReg; */
	// Можно будет изменить
	HeaderSettings tHeaderSettings;
	String userAgent;
	// Точно нужные
	bool UseProxy;
	bool UseAuth;
	bool HeloNameUseDigit;
	bool HeloNameUseLittle;
	bool HeloNameUseBig;
	int HeloNameLengthFirst;
	int HeloNameLengthLast;
	String HeloNameStatic;
	bool ProxyRandom;
	bool AuthRandom;
	int NumberOfThread;
	int ThreadsCount;
	String Messages[9];
	String Headers[9];
	int CountMessages;
	int CountHeaders;
	int IndexCompany;
	ImageMacros Img;
	int TOBCCOt;
	int TOBCCDo;
	String nameCompany;
	int timeout;
	SMSOptions SMSParams;
	String testUsers[100];
	int countTestUser;
	String testRecipient;
	String smtpServers[1000];
	int smtpServersCount;
	bool UseDKIM;
	bool sleepFilter;
	int sleepFilterTime;
	bool sendTestUser;
	int rsetCount;
	bool sleep;
	bool sleeped;
	int sleepTime;
	int sleepMessage;
	int indexHeloEhlo; // для smtp
	bool socksResolver;
	int heloEhloIndex; // для MX
	String recipients;
	bool gifFileOrFolder;
	bool picFileOrFolder;
	int indexCutMode; // тип разреза у image
	String idImageGen1;
	String idImageGen2;
	String nameImageGen;
	bool Autodetected;
	String SelectMx;
	String FilterText[50][100];
	String FilterOptions[50];
	int CountFiltes;
	int CountInFilter[50];
	String FiltersName[50];
	String Path;
	String tCheckLang[108];
	int MessageOfAllTime;
	int CountFullBase;
	bool DynLoadUserMacros;
	bool deleteAcc;
	bool sound;
} ThreadData;

typedef struct {
	String Path;
} DataFromServer;



ThreadData *globalTd[200][1000];
TStatistics *globalStats;
TStringList *invalidAccounts;

// Функции

stringpair **relaxed_header_canon(stringpair * *headers, int headerc);
char *relaxed_body_canon(char*body);
char *relaxed_body_canon_line(char*line);

char *rtrim_lines(char*str);
char *rtrim(char*str);
char *ltrim(char*str);
char *wrap(char*str, int len);
int rsa_read_pem(RSA * *rsa, char*buff, int len);
char *base64_encode(const unsigned char*input, int length);

String MyTimeString(TDateTime time) {
	String ret = "";
	unsigned short hh, mm, ss, ms;
	DecodeTime(time, hh, mm, ss, ms);
	if (hh < 10) {
		ret += "0";
	}
	ret += IntToStr(hh);
	ret += ":";
	if (mm < 10) {
		ret += "0";
	}
	ret += IntToStr(mm);
	ret += ":";
	if (ss < 10) {
		ret += "0";
	}
	ret += IntToStr(ss);
	return ret;
}

String MyDateString(TDateTime date) {
	String ret = "";
	unsigned short YY, MM, DD;
	DecodeDate(date, YY, MM, DD);
	if (DD < 10) {
		ret += "0";
	}
	ret += IntToStr(DD);
	ret += ".";
	if (MM < 10) {
		ret += "0";
	}
	ret += IntToStr(MM);
	ret += ".";
	ret += IntToStr(YY);
	return ret;
}

String MyDateTimeString(TDateTime datetime) {
	String ret = "";
	unsigned short YY, MM, DD;
	unsigned short hh, mm, ss, ms;
	DecodeDate(datetime, YY, MM, DD);
	DecodeTime(datetime, hh, mm, ss, ms);
	if (DD < 10) {
		ret += "0";
	}
	ret += IntToStr(DD);
	ret += ".";
	if (MM < 10) {
		ret += "0";
	}
	ret += IntToStr(MM);
	ret += ".";
	ret += IntToStr(YY);
	ret += " ";
	if (hh < 10) {
		ret += "0";
	}
	ret += IntToStr(hh);
	ret += ":";
	if (mm < 10) {
		ret += "0";
	}
	ret += IntToStr(mm);
	ret += ":";
	if (ss < 10) {
		ret += "0";
	}
	ret += IntToStr(ss);
	return ret;
}

// ФУНКЦИИ DKIM
stringpair **relaxed_header_canon(stringpair **headers, int headerc) {
	int i = 0;
	int e = 0;

	/* Copy all headers */
	stringpair **new_headers =
		(stringpair * *)malloc(sizeof(stringpair*)*headerc + 1);

	for (i = 0; i < headerc; ++i) {
		int key_len = strlen(headers[i]->key);
		int val_len = strlen(headers[i]->value);

		new_headers[i] = (stringpair*)malloc(sizeof(stringpair));
		new_headers[i]->key = (char*)malloc(key_len + 1);
		new_headers[i]->value = (char*)malloc(val_len + 1);

		memcpy(new_headers[i]->key, headers[i]->key, key_len + 1);
		memcpy(new_headers[i]->value, headers[i]->value, val_len + 1);
	}

	/* Convert all header field names (not the header field values) to
	 lowercase.  For example, convert "SUBJect: AbC" to "subject: AbC". */
	for (i = 0; i < headerc; ++i) {
		int key_len = strlen(new_headers[i]->key);

		for (e = 0; e < key_len; ++e) {
			new_headers[i]->key[e] = tolower(new_headers[i]->key[e]);
		}
	}

	/* Unfold all header field continuation lines as described in
	 [RFC2822]; in particular, lines with terminators embedded in
	 continued header field values (that is, CRLF sequences followed by
	 WSP) MUST be interpreted without the CRLF.  Implementations MUST
	 NOT remove the CRLF at the end of the header field value. */
	for (i = 0; i < headerc; ++i) {
		int val_len = strlen(new_headers[i]->value);
		int new_len = 0;

		for (e = 0; e < val_len; ++e) {
			if (e < val_len + 1) {
				if (!(new_headers[i]->value[e] == '\r' && new_headers[i]->value
					[e + 1] == '\n')) {
					new_headers[i]->value[new_len++] = new_headers[i]->value[e];
				}
				else {
					++e;
				}
			}
			else {
				new_headers[i]->value[new_len++] = new_headers[i]->value[e];
			}
		}

		new_headers[i]->value[new_len] = '\0';
	}

	/* Convert all sequences of one or more WSP characters to a single SP
	 character.  WSP characters here include those before and after a
	 line folding boundary. */
	for (i = 0; i < headerc; ++i) {
		int val_len = strlen(new_headers[i]->value);
		int new_len = 0;

		for (e = 0; e < val_len; ++e) {
			if (new_headers[i]->value[e] == '\t') {
				new_headers[i]->value[e] = ' ';
			}

			if (e > 0) {
				if (!(new_headers[i]->value[e - 1] == ' ' && new_headers[i]
					->value[e] == ' ')) {
					new_headers[i]->value[new_len++] = new_headers[i]->value[e];
				}
			}
			else {
				new_headers[i]->value[new_len++] = new_headers[i]->value[e];
			}
		}

		new_headers[i]->value[new_len] = '\0';
	}

	/* Delete all WSP characters at the end of each unfolded header field
	 value. */
	/* Delete any WSP characters remaining before and after the colon
	 separating the header field name from the header field value.  The
	 colon separator MUST be retained. */
	for (i = 0; i < headerc; ++i) {
		new_headers[i]->value = rtrim(new_headers[i]->value);
		new_headers[i]->value = ltrim(new_headers[i]->value);
	}

	return new_headers;
}

/* The "relaxed" Body Canonicalization Algorithm */
char *relaxed_body_canon(char *body) {
	int i = 0;
	int offset = 0;
	int body_len = strlen(body);

	char *new_body = (char*)malloc(body_len * 2 + 3);
	int new_body_len = 0;

	for (i = 0; i < body_len; ++i) {
		int is_r = 0;

		if (body[i] == '\n') {
			if (i > 0) {
				if (body[i - 1] == '\r') {
					i--;
					is_r = 1;
				}
			}

			char *line = (char*)malloc(i - offset + 1);
			memcpy(line, body + offset, i - offset);
			line[i - offset] = '\0';

			relaxed_body_canon_line(line);

			int line_len = strlen(line);
			memcpy(new_body + new_body_len, line, line_len);
			memcpy(new_body + new_body_len + line_len, "\r\n", 2);
			new_body_len += line_len + 2;

			if (is_r) {
				i++;
			}

			offset = i + 1;
			free(line);
		}
	}

	if (offset < body_len) {
		char *line = (char*)malloc(i - offset + 1);
		memcpy(line, body + offset, i - offset);
		line[i - offset] = '\0';

		relaxed_body_canon_line(line);

		int line_len = strlen(line);
		memcpy(new_body + new_body_len, line, line_len);
		memcpy(new_body + new_body_len + line_len, "\r\n", 2);
		new_body_len += line_len + 2;

		free(line);
	}

	memcpy(new_body + new_body_len, "\0", 1);

	/* Ignores all empty lines at the end of the message body.  "Empty
	 line" is defined in Section 3.4.3. */
	new_body = rtrim_lines(new_body);

	/* Note that a completely empty or missing body is canonicalized as a
	 single "CRLF"; that is, the canonicalized length will be 2 octets. */
	new_body_len = strlen(new_body);
	new_body[new_body_len++] = '\r';
	new_body[new_body_len++] = '\n';
	new_body[new_body_len] = '\0';

	return new_body;
}

/* The "relaxed" Body Canonicalization Algorithm, per line */
char *relaxed_body_canon_line(char *line) {
	int line_len = 0;
	int i;

	/* Ignores all whitespace at the end of lines.  Implementations MUST
	 NOT remove the CRLF at the end of the line. */
	rtrim(line);

	/* Reduces all sequences of WSP within a line to a single SP
	 character. */
	line_len = strlen(line);
	int new_len = 0;

	for (i = 0; i < line_len; ++i) {
		if (line[i] == '\t') {
			line[i] = ' ';
		}

		if (i > 0) {
			if (!(line[i - 1] == ' ' && line[i] == ' ')) {
				line[new_len++] = line[i];
			}
		}
		else {
			line[new_len++] = line[i];
		}
	}

	line[new_len] = '\0';

	return line;
}

/* rtrim function for lines */
char *rtrim_lines(char *str) {
	char *end;
	int len = strlen(str);

	while (*str && len) {
		end = str + len - 1;

		if (*end == '\r' || *end == '\n') {
			*end = '\0';
		}
		else {
			break;
		}

		len = strlen(str);
	}

	return str;
}

/* rtrim function */
char *rtrim(char *str) {
	char *end;
	int len = strlen(str);

	while (*str && len) {
		end = str + len - 1;

		if (*end == ' ' || *end == '\t') {
			*end = '\0';
		}
		else {
			break;
		}

		len = strlen(str);
	}

	return str;
}

/* ltrim function */
char *ltrim(char *str) {
	char *start = str;
	int len = strlen(str);

	while (*start && len) {
		if (*start == ' ' || *start == '\t') {
			start++;
		}
		else {
			break;
		}

		len = strlen(start);
	}

	char *n = (char*)malloc(strlen(start) + 1);
	memcpy(n, start, strlen(start) + 1);
	free(str);

	return n;
}

/* very simple word wrap function for headers */
char *wrap(char *str, int len) {
	char *tmp = (char*)malloc(len * 3 + 1);
	int tmp_len = 0;
	int i;
	int lcount = 0;

	for (i = 0; i < len; ++i) {
		if (str[i] == ' ' || lcount == 75) {
			tmp[tmp_len++] = str[i];
			tmp[tmp_len++] = '\r';
			tmp[tmp_len++] = '\n';
			tmp[tmp_len++] = '\t';
			lcount = 0;
		}
		else {
			tmp[tmp_len++] = str[i];
			++lcount;
		}
	}

	tmp[tmp_len] = '\0';
	free(str);

	return tmp;
}

/* load an RSA key in PEM format from buff */
int rsa_read_pem(RSA **rsa, char *buff, int len) {
	BIO *mem;

	BIO *(*Message1)(char*, int);
	HINSTANCE dllp = LoadLibrary(("libeay32.DLL"));
	if (dllp) {
		Message1 = (BIO * (*)(char*, int))GetProcAddress(dllp,
		"BIO_new_mem_buf");
		if (Message1)
			mem = Message1(buff, len);
	}

	// if ((mem = BIO_new_mem_buf(buff, len)) == NULL) {
	// goto err;
	// }

	RSA *(*Message2)(BIO*, RSA * *, pem_password_cb, void*);
	if (dllp) {
		Message2 = (RSA * (*)(BIO*, RSA * *, pem_password_cb, void*))
			GetProcAddress(dllp, "PEM_read_bio_RSAPrivateKey");
		if (Message2)
			* rsa = Message2(mem, NULL, NULL, NULL);
	}

	// *rsa = PEM_read_bio_RSAPrivateKey(mem, NULL, NULL, NULL);
	void *(*Message3)(BIO*);
	if (dllp) {
		Message3 = (void*(*)(BIO*))GetProcAddress(dllp, "BIO_free");
		if (Message3)
			Message3(mem);
	}
	// BIO_free(mem);

	if (*rsa == NULL) {
		goto err;
	}
	FreeLibrary(dllp);
	return 0;

err:
	return -1;
}

/* Base64 encode algorithm using openssl */
char *base64_encode(const unsigned char *input, int length) {
	BIO *bmem, *b64;
	BUF_MEM *bptr;

	BIO *(*MessageBIO_new)(bio_method_st*);
	bio_method_st *(*MessageBIO_f_base64)();
	HINSTANCE dllp = LoadLibrary(("libeay32.dll"));
	if (dllp) {
		MessageBIO_new = (BIO * (*)(bio_method_st*))GetProcAddress(dllp,
			"BIO_new");
		MessageBIO_f_base64 = (bio_method_st * (*)())GetProcAddress(dllp,
			"BIO_f_base64");
		if (MessageBIO_new && MessageBIO_f_base64)
			b64 = MessageBIO_new(MessageBIO_f_base64());
	}

	// b64 = BIO_new( BIO_f_base64());

	BIO *(*MessageBIO_new1)(bio_method_st*);
	bio_method_st *(*MessageBIO_s_mem)();
	if (dllp) {
		MessageBIO_new1 = (BIO * (*)(bio_method_st*))GetProcAddress(dllp,
			"BIO_new");
		MessageBIO_s_mem = (bio_method_st * (*)())GetProcAddress(dllp,
			"BIO_s_mem");
		if (MessageBIO_new1 && MessageBIO_s_mem)
			bmem = MessageBIO_new1(MessageBIO_s_mem());
	}

	// bmem = BIO_new(BIO_s_mem());

	BIO *(*MessageBIO_push)(BIO*, BIO*);
	if (dllp) {
		MessageBIO_push = (BIO * (*)(BIO*, BIO*))GetProcAddress(dllp,
		"BIO_push");
		if (MessageBIO_push)
			b64 = MessageBIO_push(b64, bmem);
	}

	// b64 = BIO_push(b64, bmem);

	void *(*MessageBIO_write)(BIO*, const void*, int);
	if (dllp) {
		MessageBIO_write = (void*(*)(BIO*, const void*, int))GetProcAddress
			(dllp, "BIO_write");
		if (MessageBIO_write)
			MessageBIO_write(b64, input, length);
	};

	// BIO_write (b64, input, length);
	void *(*MessageBIO_ctrl)(BIO*, int, long, void*);
	if (dllp) {
		MessageBIO_ctrl = (void*(*)(BIO*, int, long, void*))GetProcAddress(dllp,
			"BIO_ctrl");
		if (MessageBIO_ctrl)
			MessageBIO_ctrl(b64, BIO_CTRL_FLUSH, 0, NULL);
	};
	// BIO_ctrl(b,BIO_CTRL_FLUSH,0,NULL)
	// long	BIO_ctrl(BIO *bp,int cmd,long larg,void *parg);
	// BIO_flush (b64);

	if (dllp) {
		MessageBIO_ctrl = (void*(*)(BIO*, int, long, void*))GetProcAddress(dllp,
			"BIO_ctrl");
		if (MessageBIO_ctrl)
			MessageBIO_ctrl(b64, BIO_C_GET_BUF_MEM_PTR, 0, &bptr);
	};
	// BIO_ctrl(b,BIO_C_GET_BUF_MEM_PTR,0,(char *)pp)
	// BIO_get_mem_ptr( b64, &bptr);

	char *buff = (char*)malloc(bptr->length);
	memcpy(buff, bptr->data, bptr->length - 1);
	buff[bptr->length - 1] = '\0';

	void *(*MessageBIO_free_all)(BIO*);
	if (dllp) {
		MessageBIO_free_all = (void*(*)(BIO*))GetProcAddress(dllp,
			"BIO_free_all");
		if (MessageBIO_free_all)
			MessageBIO_free_all(b64);
	};

	// BIO_free_all(b64);

	int buff_len = strlen(buff);
	int i, cur = 0;
	for (i = 0; i < buff_len; ++i) {
		if (buff[i] != '\r' && buff[i] != '\n') {
			buff[cur++] = buff[i];
		}
	}
	buff[cur] = '\0';
	FreeLibrary(dllp);
	return buff;
}

char *dkim_create(stringpair **headers, int headerc, char * body, char * pkey,
	String domain, String selector, int v) {
	int i = 0;
	RSA *rsa_private = NULL;

	if (v)
		printf(" * Loading rsa key...\n");

	// ВМЕСТО ФУНКЦИИ
	BIO *mem;
	char * PKEY = pkey;
	BIO *(*Message01)(char*, int);
	HINSTANCE dllp = LoadLibrary(("libeay32.DLL"));
	if (dllp) {
		Message01 = (BIO * (*)(char*, int))GetProcAddress(dllp,
			"BIO_new_mem_buf");
		if (Message01)
			mem = Message01(PKEY, strlen(PKEY));
	}

	RSA *(*Message02)(BIO*, RSA * *, pem_password_cb, void*);
	if (dllp) {
		Message02 = (RSA * (*)(BIO*, RSA * *, pem_password_cb, void*))
			GetProcAddress(dllp, "PEM_read_bio_RSAPrivateKey");
		if (Message02)
			rsa_private = Message02(mem, NULL, NULL, NULL);
	}

	// *rsa = PEM_read_bio_RSAPrivateKey(mem, NULL, NULL, NULL);
	void *(*Message03)(BIO*);
	if (dllp) {
		Message03 = (void*(*)(BIO*))GetProcAddress(dllp, "BIO_free");
		if (Message03)
			Message03(mem);
	}

	// FreeLibrary(dllp);
	// ВМЕСТО ФУНКЦИИ КОНЕЦ

	if (v)
		printf(" * 'Relaxing' headers...\n");
	stringpair **new_headers = relaxed_header_canon(headers, headerc);

	if (v)
		printf(" * 'Relaxing' body...\n");
	char *new_body = relaxed_body_canon(body);
	int new_body_len = strlen(new_body);

	time_t ts = time(NULL);

	if (v)
		printf(" * Hashing 'relaxed' body...\n");
	unsigned char *uhash = (unsigned char*)malloc(SHA_DIGEST_LENGTH);

	void *(*Message1)(const unsigned char*, unsigned int, unsigned char*);
	dllp = LoadLibrary(("libeay32.DLL"));
	if (dllp) {
		Message1 = (void*(*)(const unsigned char*, unsigned int,
		unsigned char*))GetProcAddress(dllp, "SHA1");
		if (Message1)
			Message1((unsigned char*)new_body, new_body_len, uhash);
	}

	// SHA1 ( (unsigned char*)new_body, new_body_len, uhash);

	char *bh = base64_encode(uhash, SHA_DIGEST_LENGTH);
	free(uhash);

	if (v)
		printf(" * Creating header list...\n");
	char *header_list = (char*)malloc(headerc * 200);
	int header_list_len = 0;
	for (i = 0; i < headerc; ++i) {
		if (header_list_len != 0) {
			header_list_len += sprintf(header_list + header_list_len, ":");
		}

		header_list_len += sprintf(header_list + header_list_len, "%s",
			new_headers[i]->key);
	}

	if (v)
		printf(" * Creating a DKIM header...\n");
	char *dkim_string =
		"v=1; a=rsa-sha1; s=%s; d=%s; l=%d; t=%d; c=relaxed/relaxed; h=%s; bh=%s; b=";
	char *dkim = (char*)malloc(strlen(dkim_string) + selector.Length() +
		domain.Length() + 16 + 16 + strlen(header_list) + strlen(bh) + 1);
	int dkim_len = sprintf(dkim, dkim_string, AnsiString(selector).c_str(),
		AnsiString(domain).c_str(), new_body_len, ts, header_list, bh);

	if (v)
		printf(" * Freeing some memory...\n");
	free(new_body);
	free(header_list);
	free(bh);

	if (v)
		printf(" * Adding the dkim header to headers...\n");
	new_headers[headerc] = (stringpair*)malloc(sizeof(stringpair));
	new_headers[headerc]->key = "dkim-signature";
	new_headers[headerc]->value = dkim;
	headerc++;

	if (v)
		printf(" * Making a string of all headers...\n");
	char *header_str = (char*)malloc(1500 * headerc);
	int header_str_len = 0;

	for (i = 0; i < headerc; ++i) {
		int key_len = strlen(new_headers[i]->key);
		int value_len = strlen(new_headers[i]->value);

		memcpy(header_str + header_str_len, new_headers[i]->key, key_len);
		header_str_len += key_len;

		memcpy(header_str + header_str_len, ":", 1);
		header_str_len++;

		memcpy(header_str + header_str_len, new_headers[i]->value, value_len);
		header_str_len += value_len;

		if (i < headerc - 1) {
			memcpy(header_str + header_str_len, "\r\n", 3);
			header_str_len += 2;
		}
	}

	if (v)
		printf(" * Hashing headers...\n");
	unsigned char *hash = (unsigned char*)malloc(SHA_DIGEST_LENGTH);

	if (dllp) {
		Message1 = (void*(*)(const unsigned char*, unsigned int,
		unsigned char*))GetProcAddress(dllp, "SHA1");
		if (Message1)
			Message1((unsigned char*)header_str, header_str_len, hash);
	}

	// SHA1 ((unsigned char*)header_str, header_str_len, hash);

	if (v)
		printf(" * Signing the header hash with the rsa key...\n");
	unsigned char *sig;

	int(*Message2)(const RSA*);
	if (dllp) {
		Message2 = (int(*)(const RSA*))GetProcAddress(dllp, "RSA_size");
		if (Message2) {
			unsigned int temp = Message2((const RSA*)rsa_private);
			sig = (unsigned char*)malloc(temp);
		};
	}

	// sig = (unsigned char*)malloc(RSA_size(rsa_private));
	unsigned int sig_len;
	int prov;

	unsigned int(*Message3)(int, const unsigned char*, unsigned int,
		unsigned char*, unsigned int*, RSA*);
	if (dllp) {
		Message3 = (unsigned int(*)(int, const unsigned char*, unsigned int,
			unsigned char*, unsigned int*, RSA*))GetProcAddress(dllp,
		"RSA_sign");
		if (Message3)
			prov = Message3(NID_sha1, hash, SHA_DIGEST_LENGTH, sig, &sig_len,
			rsa_private);
	};
	if (prov == 0) {

		// printf (" * ERROR RSA_sign(): %s\n", ERR_error_string(ERR_get_error(), NULL));
		printf(" * ERROR RSA_sign()");
		free(hash);
		free(new_headers);
		free(header_str);
		free(sig);

		void *(*MessageRSA_free)(RSA*);
		if (dllp) {
			MessageRSA_free = (void*(*)(RSA*))GetProcAddress(dllp, "RSA_free");
			if (MessageRSA_free)
				MessageRSA_free(rsa_private);
		}

		// RSA_free(rsa_private);
		return NULL;
	}

	free(hash);

	if (v)
		printf(" * Base64 encoding the signature...\n");
	char *sig_b64 = base64_encode(sig, sig_len);
	int sig_b64_len = strlen(sig_b64);

	if (v)
		printf(" * Adding the signature to the dkim header...\n");
	dkim = (char*)realloc(dkim, dkim_len + sig_b64_len + 1);
	memcpy(dkim + dkim_len, sig_b64, sig_b64_len + 1);
	dkim_len += sig_b64_len;

	if (v)
		printf(" * Wrapping the header...\n");
	dkim = wrap(dkim, dkim_len);

	if (v)
		printf(" * Freeing some more memory...\n");
	for (i = 0; i < headerc; ++i) {
		if (i < headerc - 1)
			free(new_headers[i]->key);
		if (i < headerc - 1)
			free(new_headers[i]->value);
		free(new_headers[i]);
	}
	free(new_headers);
	free(header_str);
	free(sig);
	free(sig_b64);

	if (v)
		printf(" * Freeing the rsa key...\n");
	void *(*MessageRSA_free)(RSA*);
	if (dllp) {
		MessageRSA_free = (void*(*)(RSA*))GetProcAddress(dllp, "RSA_free");
		if (MessageRSA_free)
			MessageRSA_free(rsa_private);
	}
	// RSA_free (rsa_private);
	FreeLibrary(dllp);

	if (v)
		printf(" * Done, returning...\n");
	return dkim;
}

String DeleteRN(String text) {
	String temp = text;
	int find = temp.Pos("\r");
	while (find > 0) {
		temp.Delete(find, 1);
		find = temp.Pos("\r");
	}
	find = temp.Pos("\n");
	while (find > 0) {
		temp.Delete(find, 1);
		find = temp.Pos("\n");
	}
	return temp;
}

int ShowProccessTree() {
	String temp;
	TTreeNode *bigNode;
	TTreeNode *littleNode;
	int count = 0;
	try {
		bigNode = Form1->TreeView1->Items->GetFirstNode();
		count = 1;
	}
	catch (...) {
		//
	}
	int index = 0;
	bool tStart;
	try {
		if (count > 0) {
			while (bigNode = bigNode->getNextSibling()) {
				temp = bigNode->Text;
				count++;
			};
			for (int a = 0; a < count; a++) {
				if (a == 0) {
					bigNode = Form1->TreeView1->Items->GetFirstNode();
				}
				else {
					bigNode = bigNode->getNextSibling();
				};
				bigNode->ImageIndex = 0;
				bigNode->SelectedIndex = 0;
				String big = bigNode->Text;
				int count1 = bigNode->Count;
				for (int b = 0; b < count1; b++) {
					if (b == 0) {
						littleNode = bigNode->getFirstChild();
					}
					else {
						littleNode = bigNode->GetNextChild(littleNode);
					};
					String temporal = littleNode->Text;
					WaitForSingleObject(hMutex[index][1], INFINITE);
					tStart = Form1->StatCompany[index].StartCompany;
					ReleaseMutex(hMutex[index][1]);
					if (tStart == true) {
						littleNode->ImageIndex = 2;
						littleNode->SelectedIndex = 2;
					}
					else {
						littleNode->ImageIndex = 1;
						littleNode->SelectedIndex = 1;
					};
					index++;
				};
			};
		};
	}
	catch (...) {
		ShowMessage("Проблема в функции ShowProccessTree");
	}
	return 0;
}

int InfoAboutPicture() {
	int pWOt;
	int pWDo;
	float pW, pH;
	try {
		pW = picture->Width;
		pH = picture->Height;
		pWOt = StrToInt(Form1->Edit23->Text);
		pWDo = StrToInt(Form1->Edit24->Text);
		Form1->Label35->Caption = IntToStr(picture->Width) + "x" +
			IntToStr(picture->Height);
		Form1->Label37->Caption = IntToStr(pWOt) + "x" +
			IntToStr((int)(pH / pW * pWOt));
		Form1->Label38->Caption = IntToStr(pWDo) + "x" +
			IntToStr((int)(pH / pW * pWDo));
	}
	catch (...) {
		//
	}
	return 0;
}

String Translate(String a) {
	String b;
	for (int i = 0; i < a.Length(); i++) {
		if (a.SubString(i + 1, 1).Compare("А") == 0 || a.SubString(i + 1,
			1).Compare("а") == 0)
			b += "A";
		if (a.SubString(i + 1, 1).Compare("Б") == 0 || a.SubString(i + 1,
			1).Compare("б") == 0)
			b += "B";
		if (a.SubString(i + 1, 1).Compare("В") == 0 || a.SubString(i + 1,
			1).Compare("в") == 0)
			b += "V";
		if (a.SubString(i + 1, 1).Compare("Г") == 0 || a.SubString(i + 1,
			1).Compare("г") == 0)
			b += "G";
		if (a.SubString(i + 1, 1).Compare("Д") == 0 || a.SubString(i + 1,
			1).Compare("д") == 0)
			b += "D";
		if (a.SubString(i + 1, 1).Compare("Е") == 0 || a.SubString(i + 1,
			1).Compare("е") == 0)
			b += "E";
		if (a.SubString(i + 1, 1).Compare("Ё") == 0 || a.SubString(i + 1,
			1).Compare("ё") == 0)
			b += "E";
		if (a.SubString(i + 1, 1).Compare("Ж") == 0 || a.SubString(i + 1,
			1).Compare("ж") == 0)
			b += "J";
		if (a.SubString(i + 1, 1).Compare("З") == 0 || a.SubString(i + 1,
			1).Compare("з") == 0)
			b += "Z";
		if (a.SubString(i + 1, 1).Compare("И") == 0 || a.SubString(i + 1,
			1).Compare("и") == 0)
			b += "I";
		if (a.SubString(i + 1, 1).Compare("Й") == 0 || a.SubString(i + 1,
			1).Compare("й") == 0)
			b += "Y";
		if (a.SubString(i + 1, 1).Compare("К") == 0 || a.SubString(i + 1,
			1).Compare("к") == 0)
			b += "K";
		if (a.SubString(i + 1, 1).Compare("Л") == 0 || a.SubString(i + 1,
			1).Compare("л") == 0)
			b += "L";
		if (a.SubString(i + 1, 1).Compare("М") == 0 || a.SubString(i + 1,
			1).Compare("м") == 0)
			b += "M";
		if (a.SubString(i + 1, 1).Compare("Н") == 0 || a.SubString(i + 1,
			1).Compare("н") == 0)
			b += "N";
		if (a.SubString(i + 1, 1).Compare("О") == 0 || a.SubString(i + 1,
			1).Compare("о") == 0)
			b += "O";
		if (a.SubString(i + 1, 1).Compare("П") == 0 || a.SubString(i + 1,
			1).Compare("п") == 0)
			b += "P";
		if (a.SubString(i + 1, 1).Compare("Р") == 0 || a.SubString(i + 1,
			1).Compare("р") == 0)
			b += "R";
		if (a.SubString(i + 1, 1).Compare("С") == 0 || a.SubString(i + 1,
			1).Compare("с") == 0)
			b += "S";
		if (a.SubString(i + 1, 1).Compare("Т") == 0 || a.SubString(i + 1,
			1).Compare("т") == 0)
			b += "T";
		if (a.SubString(i + 1, 1).Compare("У") == 0 || a.SubString(i + 1,
			1).Compare("у") == 0)
			b += "U";
		if (a.SubString(i + 1, 1).Compare("Ф") == 0 || a.SubString(i + 1,
			1).Compare("ф") == 0)
			b += "F";
		if (a.SubString(i + 1, 1).Compare("Х") == 0 || a.SubString(i + 1,
			1).Compare("х") == 0)
			b += "H";
		if (a.SubString(i + 1, 1).Compare("Ц") == 0 || a.SubString(i + 1,
			1).Compare("ц") == 0)
			b += "C";
		if (a.SubString(i + 1, 1).Compare("Ч") == 0 || a.SubString(i + 1,
			1).Compare("ч") == 0)
			b += "CH";
		if (a.SubString(i + 1, 1).Compare("Ш") == 0 || a.SubString(i + 1,
			1).Compare("ш") == 0)
			b += "SH";
		if (a.SubString(i + 1, 1).Compare("Щ") == 0 || a.SubString(i + 1,
			1).Compare("щ") == 0)
			b += "SH'";
		if (a.SubString(i + 1, 1).Compare("Ъ") == 0 || a.SubString(i + 1,
			1).Compare("ъ") == 0)
			b += "";
		if (a.SubString(i + 1, 1).Compare("Ы") == 0 || a.SubString(i + 1,
			1).Compare("ы") == 0)
			b += "I";
		if (a.SubString(i + 1, 1).Compare("Ь") == 0 || a.SubString(i + 1,
			1).Compare("ь") == 0)
			b += "'";
		if (a.SubString(i + 1, 1).Compare("Э") == 0 || a.SubString(i + 1,
			1).Compare("э") == 0)
			b += "E";
		if (a.SubString(i + 1, 1).Compare("Ю") == 0 || a.SubString(i + 1,
			1).Compare("ю") == 0)
			b += "Y";
		if (a.SubString(i + 1, 1).Compare("Я") == 0 || a.SubString(i + 1,
			1).Compare("я") == 0)
			b += "YA";
	};
	return b;
}

String __fastcall SHA1(const String Text) {
	String result;
	UnicodeString qwe = Text;

	try {

		result = "idsha256->HashStringAsHex( qwe,TEncoding::UTF8)";
	}
	__finally {
	}
	return result;
}

int myRand(int countBase) {
	int i;
	try {

		String number;
		String out = "";

		number = IntToStr(countBase);
		int countRand = countBase / 32767 - 1;
		if (countRand < 1) {
			countRand = 1;
		}
		else {
			countRand = 1 + rand() % countRand;
		};
		i = 0;
		for (int a = 0; a < countRand; a++) {
			i += rand() % 32767;
		};
		while (i >= countBase) {
			i -= rand() % 32767;
			while (i < 0) {
				i += rand() % 32767;
			}
		};
	}
	catch (...) {
		WaitForSingleObject(hMutex[200][0], INFINITE);
		try {
			Form1->Memo1->Lines->Append("Ошибка в функции myRand");
		}
		catch (...) {
			//
		}
		ReleaseMutex(hMutex[200][0]);
	}
	return i;
}

int ShowButtons(bool start, bool pause, int i, int time) {
	// 9
	// 10
	// 11
	// 12
	try {
		if (time > 0) {
			WaitForSingleObject(hMutex[i][25], INFINITE);
			Form1->sleepInThread[i] = true;
			Form1->sleepInThreadTime[i] = time;
			ReleaseMutex(hMutex[i][25]);
		}
		else {
			WaitForSingleObject(hMutex[i][1], INFINITE);
			Form1->StatCompany[i].StartCompany = start;
			ReleaseMutex(hMutex[i][1]);

			if (start == true) {
				Form1->SpeedButton9->Enabled = false;
				Form1->SpeedButton10->Enabled = false;
				Form1->SpeedButton11->Enabled = true;
				// Form1->SpeedButton12->Enabled = false;
			}
			else {
				Form1->SpeedButton9->Enabled = true;
				Form1->SpeedButton10->Enabled = true;
				Form1->SpeedButton11->Enabled = false;
				// Form1->SpeedButton12->Enabled = true;
			};
		};
	}
	catch (...) {
		WaitForSingleObject(hMutex[200][0], INFINITE);
		try {
			Form1->Memo1->Lines->Append("Ошибка в функции ShowButtons");
		}
		catch (...) {
			//
		}
		ReleaseMutex(hMutex[200][0]);
	}
	return 0;
}

// функция обратного вызова
static int writer(char *data, size_t size, size_t nmemb, string *buffer) {
	// переменная - результат, по умолчанию нулевая
	int result = 0;
	// проверяем буфер
	if (buffer != NULL) {
		// добавляем к буферу строки из data, в количестве nmemb
		buffer->append(data, size * nmemb);
		// вычисляем объем принятых данных
		result = size * nmemb;
	}
	// вовзращаем результат
	return result;
}

String USER(HeaderSettings &hSettings, int k, int rez, int skip, bool dyn,
	int index) {
	String out = "";
	TStringList *temp = new TStringList;
	try {
		if (rez == 1) {
			try {
				if (dyn == false) {
					try {
						temp->LoadFromFile(hSettings.tUserMacrosPath[k]);
					}
					catch (...) {
						out = "";
					}
				}
				else {
					temp->Text = MacrosMemory[index][k]->Text;
				}
				if (temp->Count > 0) {
					String number;
					int i = hSettings.tRandomUserMacros[k];
					if (i < 0) {
						int countBase = temp->Count;
						number = IntToStr(countBase);
						int countRand = countBase / 32767 - 1;
						if (countRand < 1) {
							countRand = 1;
						}
						else {
							countRand = 1 + rand() % countRand;
						};
						i = 0;
						for (int a = 0; a < countRand; a++) {
							i += rand() % 32767;
						};
						while (i >= countBase) {
							i -= rand() % 32767;
							while (i < 0) {
								i += rand() % 32767;
							}
						};
						hSettings.tRandomUserMacros[k] = i;
					}
					else {
						hSettings.tSkipUserMacros[k]++;
						if (hSettings.tSkipUserMacros[k] > skip) {
							int countBase = temp->Count;
							number = IntToStr(countBase);
							int countRand = countBase / 32767 - 1;
							if (countRand < 1) {
								countRand = 1;
							}
							else {
								countRand = 1 + rand() % countRand;
							};
							i = 0;
							for (int a = 0; a < countRand; a++) {
								i += rand() % 32767;
							};
							while (i >= countBase) {
								i -= rand() % 32767;
								while (i < 0) {
									i += rand() % 32767;
								}
							};
							hSettings.tRandomUserMacros[k] = i;
							hSettings.tSkipUserMacros[k] = 1;
						};
					};
					out = temp->operator[](i);
				}
				else {
					out = "";
				}
			}
			catch (...) {
				out = "";
			}
		}
		else if (rez == 0) {
			bool end = true;
			int a = 0;
			int b = 0;
			if (dyn == false) {
				try {
					temp->LoadFromFile(hSettings.tUserMacrosPath[k]);
				}
				catch (...) {
					out = "";
				}
			}
			else {
				temp->Text = MacrosMemory[index][k]->Text;
			}
			if (temp->Count > 0) {
				try {
					out = temp->operator[](hSettings.tUserMacrosIndex[k]);
					hSettings.tSkipUserMacros[k]++;
					if (hSettings.tSkipUserMacros[k] > skip) {
						hSettings.tUserMacrosIndex[k]++;
						hSettings.tSkipUserMacros[k] = 1;
					};
				}
				catch (...) {
					hSettings.tUserMacrosIndex[k] = 0;
					hSettings.tSkipUserMacros[k] = 1;
					out = temp->operator[](hSettings.tUserMacrosIndex[k]);
				}
			}
			else {
				out = "";
			}

		}
		else if (rez == 2) {
			try {
				if (dyn == false) {
					try {
						temp->LoadFromFile(hSettings.tUserMacrosPath[k]);
					}
					catch (...) {
						out = "";
					}
				}
				else {
					temp->Text = MacrosMemory[index][k]->Text;
				}
				if (temp->Count > 0) {
					out = temp->operator[](0);
					hSettings.tSkipUserMacros[k]++;
					if (hSettings.tSkipUserMacros[k] > skip) {
						temp->Delete(0);
						temp->SaveToFile(hSettings.tUserMacrosPath[k],
							TEncoding::Unicode);
						hSettings.tSkipUserMacros[k] = 1;
					};
				}
				else {
					out = "";
				}
			}
			catch (...) {
				out = "";
			}
		};
	}
	catch (...) {
		WaitForSingleObject(hMutex[200][0], INFINITE);
		try {
			Form1->Memo1->Lines->Append("Ошибка в функции USER");
		}
		catch (...) {
			//
		}
		ReleaseMutex(hMutex[200][0]);
	}
	delete temp;
	return out;
}

String Check() {
	String error = "";
	return error;
}

String RANGE(String Text) {
	int forRand;
	int first, last;
	String ret;
	try {
		int find = Text.Pos("-");
		first = StrToInt(Text.SubString(1, find - 1));
		Text.Delete(1, find);
		last = StrToInt(Text);
		forRand = last - first + 1;
		ret = IntToStr(first + myRand(forRand));
	}
	catch (...) {
		//
	}
	return ret;
}

String OR(String Text) {
	String array[100];
	int indexArray = 0;
	try {
		Text.Delete(1, 1);
		int find = Text.Pos("|");
		while (find > 0) {
			array[indexArray] = Text.SubString(1, find - 1);
			indexArray++;
			Text.Delete(1, find);
			find = Text.Pos("|");
		};
		find = Text.Pos("}");
		if (find > 0) {
			array[indexArray] = Text.SubString(1, find - 1);
			indexArray++;
			Text.Delete(1, find);
		};
	}
	catch (...) {
		//
	}
	String ret;
	try {
		ret = array[rand() % indexArray];
	}
	catch (...) {
		//
	}
	return ret;
}

char HEX(String Text) {
	String text = Text;
	char ret;
	int dec;
	int hex;
	try {
		dec = StrToInt(text);
		ret = dec;
	}
	catch (...) {
		ret = ' ';
	}
	return ret;
}

String MacrosGet(String url) {
	String ret;
	THTTPSend *http = new THTTPSend;
	TStringList *text = new TStringList;
	if (http->HTTPMethod("GET", url) == true) {
		http->Document->Position = 0;
		text->LoadFromStream(http->Document);
		ret = text->Text;
	}
	else {
		ret = "";
	}
	delete http;
	delete text;
	return ret;
}

String DATE_TIME(String Text) {
	int in;
	try {
		in = StrToInt(Text);
	}
	catch (...) {
		in = 0;
	}
	TDateTime tempDate, tempTime;
	unsigned short yy, mm, dd;
	String dateTime = "";
	String weekString, time, mounthString, dayString;
	int week;
	try {
		if (in == 1) {
			tempTime = EncodeTime(rand() % 24, rand() % 60, rand() % 60,
				rand() % 1000);
		}
		else {
			tempTime = Now();
		};

		tempDate = Now();
		DecodeDate(tempDate, yy, mm, dd);
		week = tempDate.DayOfWeek() - 1;
		if (week == 1)
			weekString = "Mon";
		if (week == 2)
			weekString = "Tue";
		if (week == 3)
			weekString = "Wed";
		if (week == 4)
			weekString = "Thu";
		if (week == 5)
			weekString = "Fri";
		if (week == 6)
			weekString = "Sat";
		if (week == 7)
			weekString = "Sun";
		if (mm == 1)
			mounthString = "Jan";
		if (mm == 2)
			mounthString = "Feb";
		if (mm == 3)
			mounthString = "Mar";
		if (mm == 4)
			mounthString = "Apr";
		if (mm == 5)
			mounthString = "May";
		if (mm == 6)
			mounthString = "June";
		if (mm == 7)
			mounthString = "July";
		if (mm == 8)
			mounthString = "Aug";
		if (mm == 9)
			mounthString = "Sep";
		if (mm == 10)
			mounthString = "Oct";
		if (mm == 11)
			mounthString = "Nov";
		if (mm == 12)
			mounthString = "Dec";

		if (dd < 10) {
			dayString = "0" + IntToStr(dd);
		}
		else {
			dayString = IntToStr(dd);
		};
		Text = weekString + ", " + dayString + " " + mounthString + " " +
			IntToStr(yy) + " " + MyTimeString(tempTime);
	}
	catch (...) {
		WaitForSingleObject(hMutex[200][0], INFINITE);
		try {
			Form1->Memo1->Lines->Append("Ошибка в функции DateTime");
		}
		catch (...) {
			//
		}
		ReleaseMutex(hMutex[200][0]);
	}
	return Text;
}

String RND_IP(String text1) {
	String text = text1;
	String backUp = text;
	int find;
	String ip1, ip2, ip3, ip4;
	bool good = true;
	try {
		find = text.Pos("."); // Ищем первое число
		if (find < 1) {
			good = false;
		}
		else {
			if (text.SubString(1, find - 1).Compare("*") == 0) {
				ip1 = IntToStr(rand() % 256);
			}
			else {
				ip1 = text.SubString(1, find - 1);
			};

			text.Delete(1, find);
			find = text.Pos("."); // Ищем второе число
			if (find < 1) {
				good = false;
			}
			else {

				if (text.SubString(1, find - 1).Compare("*") == 0) {
					ip2 = IntToStr(rand() % 256);
				}
				else {
					ip2 = text.SubString(1, find - 1);
				};
				text.Delete(1, find);
				find = text.Pos("."); // Ищем третье число
				if (find < 1) {
					good = false;
				}
				else {
					if (text.SubString(1, find - 1).Compare("*") == 0) {
						ip3 = IntToStr(rand() % 256);
					}
					else {
						ip3 = text.SubString(1, find - 1);
					};
					text.Delete(1, find);
					// Ищем третье число
					if (text.Compare("*") == 0) {
						ip4 = IntToStr(rand() % 256);
					}
					else {
						ip4 = text;
					};
					text = ip1 + "." + ip2 + "." + ip3 + "." + ip4;
				};
			};
		};
	}
	catch (...) {
		WaitForSingleObject(hMutex[200][0], INFINITE);
		try {
			Form1->Memo1->Lines->Append("Ошибка в функции RND_IP");
		}
		catch (...) {
			//
		}
		ReleaseMutex(hMutex[200][0]);
	}
	if (good == false)
		text = backUp;
	return text;
}

String RND_ALL(String Text) {
	String backUp = Text; // 1;1;1;1;1;10-50
	int find1;
	int inDigit, inLittleEng, inBigEng, inLittleRus, inBigRus;
	int first, end;
	String Digit = "0123456789";
	String LittleEng = "qwertyuiopasdfghjklmnbvcxz";
	String BigEng = "QWERTYUIOPLKJHGFDSAZXCVBNM";
	String LittleRus = "ёйцукенгшщзхъэждлорпавыфячсмитьбю";
	String BigRus = "ЁЙЦУКЕНГШЩЗХЪЭЖДЛОРПАВЫФЯЧСМИТЬБЮ";
	String all = "";
	bool good = true;
	try {
		inDigit = StrToInt(Text.SubString(1, 1));
		inLittleEng = StrToInt(Text.SubString(3, 1));
		inBigEng = StrToInt(Text.SubString(5, 1));
		inLittleRus = StrToInt(Text.SubString(7, 1));
		inBigRus = StrToInt(Text.SubString(9, 1));
		find1 = Text.Pos("-");
		if (find1 > 0) {
			first = StrToInt(Text.SubString(11, find1 - 11));
			end = StrToInt(Text.SubString(find1 + 1, Text.Length() - find1));
			if (inDigit + inLittleEng + inBigEng + inLittleRus + inBigRus < 1) {
				return backUp;
			}
			else {
				if (first < 1) {
					return backUp;
				}
				else {
					if (end < first) {
						return backUp;
					}
					else {
						if (inDigit > 0)
							all += Digit;
						if (inLittleEng > 0)
							all += LittleEng;
						if (inBigEng > 0)
							all += BigEng;
						if (inLittleRus > 0)
							all += LittleRus;
						if (inBigRus > 0)
							all += BigRus;
						Text = "";
						int count = rand() % (end - first + 1);
						for (int i = 0; i < first + count; i++) {
							Text += all.SubString(1 + rand() % all.Length(), 1);
						};
					};
				};
			};
		}
		else {
			return backUp;
		};
	}
	catch (...) {
		WaitForSingleObject(hMutex[200][0], INFINITE);
		try {
			Form1->Memo1->Lines->Append("Ошибка в функции RND_ALL");
		}
		catch (...) {
			//
		}
		ReleaseMutex(hMutex[200][0]);
	}
	return Text;
}

String RND_SYMBOLS(String Text) {
	String backUp = Text;
	int find;
	int first, end;
	int key;
	String mass;
	WaitForSingleObject(hMutex[200][18], INFINITE);
	mass = Form1->RichEdit9->Lines->operator[](0);
	ReleaseMutex(hMutex[200][18]);
	String text = Text;
	String all = "";
	bool good = true;
	try {
		key = StrToInt(text.SubString(1, 1));
		text.Delete(1, 2);
		find = text.Pos("-");
		if (find > 0) {
			first = StrToInt(text.SubString(1, find - 1));
			text.Delete(1, find);
			end = StrToInt(text);
			if (first > end)
				first = end;
			if (key == 0) {
				int randInt = first + rand() % (end - first + 1);
				int randItem = 1 + rand() % mass.Length();
				for (int i = 0; i < randInt; i++) {
					all += IntToStr(randItem);
					all += mass[randItem];
				};
			}
			else {
				int randInt = first + rand() % (end - first + 1);
				int randItem;
				int len;
				for (int i = 0; i < randInt; i++) {
					len = mass.Length();
					randItem = 1 + rand() % len;
					// all+=IntToStr(len);
					// all+=";";
					// all+=IntToStr(randItem);
					all += mass[randItem];
				};
			};
		}
		else {
			return backUp;
		}
	}
	catch (...) {
		return backUp;
	}
	return all;
}

String MULTI(String a) {
	String params = a;
	String text;
	String out = "";
	int RangeBegin, RangeEnd;
	int find;
	find = params.Pos("/");
	if (find > 0) {
		text = params.SubString(1, find - 1);
		params.Delete(1, find);
		find = params.Pos("-");
		if (find > 0) {
			try {
				RangeBegin = StrToInt(params.SubString(1, find - 1));
				params.Delete(1, find);
				RangeEnd = StrToInt(params);
				if (RangeBegin > RangeEnd)
					RangeBegin = RangeEnd;
				int randDigit =
					RangeBegin + rand() % (RangeEnd - RangeBegin + 1);
				for (int i = 0; i < randDigit; i++) {
					out += text;
				}
				return out;
			}
			catch (...) {
				return "";
			}
		}
		else {
			return "";
		}
	}
	else {
		return "";
	}
};

int WriteLog(int i, String name, String text) {
	WaitForSingleObject(hMutex[i][17], INFINITE);
	try{
		Form1->Logs[i]->Append("[" + name + "]: " + text);
	} catch(...) {
		//
    }
	ReleaseMutex(hMutex[i][17]);
	return 0;
}

String DecodingMacros(UnicodeString Text, UnicodeString DecodingMessage,
	UnicodeString DecodingFromName, UnicodeString DecodingFromAddress,
	UnicodeString DecodingSubject, UnicodeString DecodingEncoding,
	UnicodeString DecodingBoundary[9], UnicodeString ProxyHost,
	UnicodeString recipient, ThreadData *td);

String CreateImage(String inText, int Encoding, String inFromName,
	String inFromAddress, String inSubject, String inBoundary, String inProxy,
	String inLogin, ImageMacros ImageM, HeaderSettings hSettings,
	ThreadData *td) {
	TStringList *kaka = new TStringList; // Для макроса IMAGE
	Graphics::TBitmap *bmp;
	Graphics::TBitmap *bmp1;
	Graphics::TBitmap *bmp3;
	TPicture *pic;
	TJPEGImage *jpegi;
	TMemoryStream *stream;
	TMemoryStream *buffer;
	String link;
	TRect rect;
	int mode = td->indexCutMode;
	String cm = "error"; // текст наш
	String cm2[100][100];
	int widthImage, compress, moveX, moveY, widthCanvas, heightCanvas, rezatNa,
		cutCount2;
	double W, H;
	int metka = 0;

	try {
		jpegi = new TJPEGImage();
		stream = new TMemoryStream;
		buffer = new TMemoryStream;
		bmp = new Graphics::TBitmap;
		bmp3 = new Graphics::TBitmap;
		metka = 1;
		// Левый верхний угол картинки
		moveX = ImageM.MoveXOt + rand() % (ImageM.MoveXDo - ImageM.MoveXOt + 1);
		moveY = ImageM.MoveYOt + rand() % (ImageM.MoveYDo - ImageM.MoveYOt + 1);
		rect.Left = moveX;
		rect.Top = moveY;
		// Правый нижний угол картинки
		widthCanvas = ImageM.PatternWidthOt +
			rand() % (ImageM.PatternWidthDo - ImageM.PatternWidthOt + 1);
		heightCanvas = ImageM.PatternHeightOt +
			rand() % (ImageM.PatternHeightDo - ImageM.PatternHeightOt + 1);
		pic = new TPicture();
		metka = 2;
		WaitForSingleObject(hMutex[td->IndexCompany][4], INFINITE);
		if (td->picFileOrFolder == true) {
			// pic->Assign(MemoryPic[td->IndexCompany]);
			jpegi->Assign(MemoryPic[td->IndexCompany]);
			// jpegi->SaveToFile("1.jpg");
			bmp3->Assign(jpegi);
			// bmp3->SaveToFile("2.jpg");

			// pic->LoadFromFile(ImageM.Pic);
		}
		else {
			kaka->Clear();
			TSearchRec Search;
			AnsiString Path = ImageM.Pic;
			if (FindFirst(Path + "\\*", faDirectory, Search) == 0) {
				do {
					if (Search.Name == "." || Search.Name == "..")
						continue;
					if (Search.FindData.dwFileAttributes &
						FILE_ATTRIBUTE_DIRECTORY) {
						// Если это папка
					}
					else {
						kaka->Append(Path + "\\" + Search.Name);
					}
				}
				while (FindNext(Search) == 0);
				FindClose(Search);
			};
			pic->LoadFromFile(kaka->operator[](rand() % kaka->Count));
			jpegi->Assign(pic);
			bmp3->Assign(jpegi);
			kaka->Clear();
		}
		ReleaseMutex(hMutex[td->IndexCompany][4]);
		metka = 3;
		// TEXT
		for (int s = 0; s < ImageM.countText; s++) {
			// Graphics::TBitmap *bmp3 = new Graphics::TBitmap;
			// bmp3->Assign(pic->Graphic);
			// bmp3->LoadFromStream(Memory)
			int rr, gg, bb;
			String text = ImageM.text[s];
			int fromR, fromG, fromB, toR, toG, toB;
			int styl;
			int size, fromSize, toSize;
			int align;
			int X, Y;
			String texts[200];
			int countTexts = 0;
			int findText = text.Pos("              ");
			if (findText > 0) {
				text.Delete(1, 29);
				findText = text.Pos("_");
				if (findText > 0)
					fromR = StrToInt(text.SubString(1, findText - 1));
				text.Delete(1, findText);
				findText = text.Pos("_");
				if (findText > 0)
					fromG = StrToInt(text.SubString(1, findText - 1));
				text.Delete(1, findText);
				findText = text.Pos("_");
				if (findText > 0)
					fromB = StrToInt(text.SubString(1, findText - 1));
				text.Delete(1, findText);
				findText = text.Pos("_");
				if (findText > 0)
					toR = StrToInt(text.SubString(1, findText - 1));
				text.Delete(1, findText);
				findText = text.Pos("_");
				if (findText > 0)
					toG = StrToInt(text.SubString(1, findText - 1));
				text.Delete(1, findText);
				findText = text.Pos("_");
				if (findText > 0)
					toB = StrToInt(text.SubString(1, findText - 1));
				text.Delete(1, findText);
				findText = text.Pos("_");
				if (findText > 0)
					align = StrToInt(text.SubString(1, findText - 1));
				text.Delete(1, findText);
				findText = text.Pos("_");
				if (findText > 0)
					styl = StrToInt(text.SubString(1, findText - 1));
				text.Delete(1, findText);
				findText = text.Pos("_");
				if (findText > 0)
					fromSize = StrToInt(text.SubString(1, findText - 1));
				text.Delete(1, findText);
				findText = text.Pos("_");
				if (findText > 0)
					toSize = StrToInt(text.SubString(1, findText - 1));
				text.Delete(1, findText);
				findText = text.Pos("_");
				if (findText > 0)
					X = StrToInt(text.SubString(1, findText - 1));
				text.Delete(1, findText);
				findText = text.Pos("_");
				if (findText > 0)
					Y = StrToInt(text.SubString(1, findText - 1));
				text.Delete(1, findText);
				findText = text.Pos("_;");
				while (findText > 0) {
					texts[countTexts] = text.SubString(1, findText - 1);
					countTexts++;
					text.Delete(1, findText + 1);
					findText = text.Pos("_;");
				};
				if (fromR > toR)
					fromR = toR;
				if (fromG > toG)
					fromR = toG;
				if (fromB > toB)
					fromR = toB;
				rr = fromR + rand() % (toR - fromR + 1);
				gg = fromG + rand() % (toG - fromG + 1);
				bb = fromB + rand() % (toB - fromB + 1);
				bmp3->Canvas->Font->Color = (TColor)RGB(rr, gg, bb);
				// SetBkMode(pic->Bitmap->Canvas->Handle,OPAQUE);
				bmp3->Canvas->Brush->Style = bsClear;
				// SetTextAlign(bmp3->Canvas->Handle, TA_CENTER);  //рандомить
				if (styl == 0)
					styl = 2 + rand() % 3;
				if (styl == 2)
					bmp3->Canvas->Font->Style =
						bmp3->Canvas->Font->Style << fsBold;
				if (styl == 3)
					bmp3->Canvas->Font->Style =
						bmp3->Canvas->Font->Style << fsItalic;
				if (styl == 4)
					bmp3->Canvas->Font->Style =
						bmp3->Canvas->Font->Style << fsUnderline;
				int countFonts = ImageM.countFonts;
				if (countFonts > 0)
					bmp3->Canvas->Font->Name =
						ImageM.fonts[rand() % countFonts];
				if (fromSize > toSize)
					fromSize = toSize;
				bmp3->Canvas->Font->Size =
					fromSize + rand() % (toSize - fromSize + 1);
				int xx = X;
				for (int littleText = 0; littleText < countTexts; littleText++)
				{
					X = xx;
					String decMac[9];
					for (int rr = 0; rr < 9; rr++) {
						decMac[rr] = "DecodingBoundary";
					}
					texts[littleText] =
						DecodingMacros(texts[littleText], "DecodingMessage",
						"DecodingFromName", "DecodingFromAddress",
						"DecodingSubject", "DecodingEncoding", decMac,
						"ProxyHost", "test@company.com;" +
						td->tHeaderSettings.tRecipientName, td);
					if (align == 0)
						align = 1 + rand() % 3;
					if (align == 1)
						X += (bmp3->Width - X) / 2 - bmp3->Canvas->TextWidth
							(texts[littleText]) / 2;
					if (align == 2)
						X = bmp3->Width - bmp3->Canvas->TextWidth
							(texts[littleText]) - X;
					bmp3->Canvas->TextOutA(X, Y, texts[littleText]);
					Y += bmp3->Canvas->TextHeight(texts[littleText]) + 10;
				};
				// pic->Assign(bmp3);
			};
			// delete bmp3;
			// text end
		};

		W = bmp3->Width;
		H = bmp3->Height;
		widthImage = ImageM.ImageWidthOt +
			rand() % (ImageM.ImageWidthDo - ImageM.ImageWidthOt + 1);
		rect.Bottom = H / W * widthImage + moveY;
		rect.Right = widthImage + moveX;
		bmp1 = new Graphics::TBitmap;
		bmp1->PixelFormat = pf24bit;
		bmp1->HandleType = bmDDB;
		bmp1->Width = widthCanvas;
		bmp1->Height = heightCanvas;
		compress = ImageM.CompressOt +
			rand() % (ImageM.CompressDo - ImageM.CompressOt + 1);
		// bmp3->Assign(pic);
		bmp1->Canvas->Lock();
		bmp3->Canvas->Lock();
		metka = 4;
		bmp1->Canvas->StretchDraw(rect, bmp3);
		metka = 5;
		bmp3->Canvas->Unlock();
		bmp1->Canvas->Unlock();
		rezatNa = ImageM.CutOt + rand() % (ImageM.CutDo - ImageM.CutOt + 1);
		if (mode == 2) {
			cutCount2 = rezatNa;
		}
		else {
			if (mode == 0) {
				cutCount2 = 1;
			}
			else {
				cutCount2 = rezatNa;
				rezatNa = 1;
			}
		}

		int heightNaRazrez[200];
		heightNaRazrez[0] = -1;
		int widthNaRazrez[200];
		widthNaRazrez[0] = -1;
		int ww[100][100], hh[100][100];
		String id[100][100];
		for (int i = 0; i < rezatNa; i++) {
			for (int j = 0; j < cutCount2; j++) {
				TRect SrcRect;
				TRect DstRect;
				stream->Clear();
				buffer->Clear();

				// jpegi = new TJPEGImage();
				// stream = new TMemoryStream;
				// buffer = new TMemoryStream;
				// bmp = new Graphics::TBitmap;
				switch (ImageM.pixelFormat) {
				case 0: {
						bmp->PixelFormat = pfDevice;
						break;
					};
				case 1: {
						bmp->PixelFormat = pf1bit;
						break;
					};
				case 2: {
						bmp->PixelFormat = pf4bit;
						break;
					};
				case 3: {
						bmp->PixelFormat = pf8bit;
						break;
					};
				case 4: {
						bmp->PixelFormat = pf15bit;
						break;
					};
				case 5: {
						bmp->PixelFormat = pf16bit;
						break;
					};
				case 6: {
						bmp->PixelFormat = pf24bit;
						break;
					};
				case 7: {
						bmp->PixelFormat = pf32bit;
						break;
					};
				default: {
						bmp->PixelFormat = pf24bit;
						break;
					};
				}
				bmp->HandleType = bmDDB;
				kaka->Clear();
				double hC = heightCanvas;
				double wC = widthCanvas;
				double rNH = rezatNa;
				double rNW = cutCount2;
				if (j == 0)
					heightNaRazrez[i + 1] =
						hC / rNH * (i + 1) - rand() % (int)(0.5 * hC / rNH);
				widthNaRazrez[j + 1] =
					wC / rNW * (j + 1) - rand() % (int)(0.5 * wC / rNW);
				if (i == rNH - 1) {
					heightNaRazrez[i + 1] = heightCanvas;
				}
				if (j == rNW - 1) {
					widthNaRazrez[j + 1] = widthCanvas;
				}

				SrcRect = Rect(widthNaRazrez[j] + 1, heightNaRazrez[i] + 1,
					widthNaRazrez[j + 1], heightNaRazrez[i + 1]);
				DstRect =
					Rect(0, 0, widthNaRazrez[j + 1] - widthNaRazrez[j] - 1,
					heightNaRazrez[i + 1] - heightNaRazrez[i] - 1);
				String mas[9];
				id[i][j] = DecodingMacros(td->idImageGen1, "", "", "", "", "",
					mas, "", "", td);

				// IntToStr(myRand(1000000000)) + "@" + IntToStr
				// (myRand(100000000)) + "-" + IntToStr(myRand(10000));
				bmp->Width = DstRect.Width();
				ww[i][j] = bmp->Width;
				bmp->Height = DstRect.Height();
				hh[i][j] = bmp->Height;
				bmp->Canvas->Lock();
				bmp1->Canvas->Lock();
				metka = 6;
				bmp->Canvas->CopyRect(DstRect, bmp1->Canvas, SrcRect);
				metka = 7;
				bmp1->Canvas->Unlock();
				bmp->Canvas->Unlock();
				jpegi->CompressionQuality = compress;
				switch (ImageM.pixelFormat) {
				case 0: {
						bmp->PixelFormat = pfDevice;
						break;
					};
				case 1: {
						bmp->PixelFormat = pf1bit;
						break;
					};
				case 2: {
						bmp->PixelFormat = pf4bit;
						break;
					};
				case 3: {
						bmp->PixelFormat = pf8bit;
						break;
					};
				case 4: {
						bmp->PixelFormat = pf15bit;
						break;
					};
				case 5: {
						bmp->PixelFormat = pf16bit;
						break;
					};
				case 6: {
						bmp->PixelFormat = pf24bit;
						break;
					};
				case 7: {
						bmp->PixelFormat = pf32bit;
						break;
					};
				default: {
						bmp->PixelFormat = pf24bit;
						break;
					};
				}
				bmp->HandleType = bmDDB;
				jpegi->Assign(bmp);
				jpegi->Compress();
				jpegi->SaveToStream(buffer);
				buffer->Position = 0;
				stream->Position = 0;
				metka = 8;
				WaitForSingleObject(hMutex[200][4], INFINITE);
				Form1->IdEncoderMIME1->Encode(buffer, stream, buffer->Size + 1);
				ReleaseMutex(hMutex[200][4]);
				metka = 9;
				buffer->Position = 0;
				stream->Position = 0;
				kaka->LoadFromStream(stream);
				cm2[i][j] = kaka->Text;
				int pos = 35;
				while (pos < cm2[i][j].Length()) {
					cm2[i][j].Insert("\r\n", pos);
					pos += 35;
				};
				// delete jpegi;
				// delete stream;
				// delete buffer;
				// delete bmp;
			}
		};
		String words = "qwertyuioplkjhgfdsazxcvbnm";
		bmp1->Dormant();
		bmp1->FreeImage();
		metka = 10;
		cm = "";
		// cm = "--%BOUNDARY\n";
		for (int t = rezatNa - 1; t >= 0; t--) {
			for (int tt = cutCount2 - 1; tt >= 0; tt--) {
				int dlinaWords = 2 + rand() % 10, dlinaDigits = 2 + rand() % 10;
				String name = "";
				name.Insert(".jpg", 1);
				String mas[9];
				name.Insert(DecodingMacros(td->nameImageGen, "", "", "", "", "",
					mas, "", "", td), 1);
				// for (int r = 0; r < dlinaDigits; r++) {
				// name.Insert(IntToStr(rand() % 10), 1);
				// };
				// for (int r = 0; r < dlinaWords; r++) {
				// name.Insert(words[1 + rand() % 26], 1);
				// };
				cm.Insert(cm2[t][tt] + "\n", 1);
				cm.Insert("\n", 1);
				cm.Insert("Content-Id: <" + id[t][tt] + ">\n", 1);
				cm.Insert("       name=\"" + name + "\"\n", 1);
				cm.Insert("Content-Type: image/jpeg;\n", 1);
				cm.Insert("       filename=" + name + "\n", 1);
				cm.Insert("Content-Disposition: inline;\n", 1);
				cm.Insert("Content-Transfer-Encoding: base64\n", 1);
				cm.Insert("--{%BOUNDARY%}\n", 1);
			}
		};
		metka = 11;
		cm.Insert("\n", 1);
		// cm.Insert("</table>", 1);
		if (ImageM.Link.Length() > 0)
			cm.Insert("</a>", 1);
		String align;
		align = "left";
		for (int t = rezatNa - 1; t >= 0; t--) {
			// cm.Insert("</tr>", 1);
			for (int tt = cutCount2 - 1; tt >= 0; tt--) {
				// cm.Insert("</td>", 1);
				if (tt == cutCount2 - 1)
					align = "baseline";
				else
					align = "left";
				cm.Insert("<img border=\"0\" hspace=\"0\" alt=\"\" align=\"" +
					align + "\" apple-inline=\"yes\" id=\"" + td->idImageGen2 +
					"\" height=\"" + IntToStr(hh[t][tt]) + "\" width=\"" +
					IntToStr(ww[t][tt]) +
					"\" apple-width=\"yes\" apple-height=\"yes\" style=\"display:block\" src=\"cid:" +
					id[t][tt] + "\">\n", 1);
				// cm.Insert("<td>", 1);
			}
			// cm.Insert("<tr>", 1);
		};
		metka = 12;
		if (ImageM.Link.Length() > 0)
			cm.Insert("<a href=\"" + ImageM.Link + "\">", 1);
		// cm.Insert("<table>", 1);
		cm.Insert("\n", 1);
		cm.Insert(" charset=utf-8\n", 1);
		cm.Insert("Content-Type: text/html;\n", 1);
		cm.Insert("Content-Transfer-Encoding: 8bit\n", 1);
		// cm.Insert("--%BOUNDARY\n", 1);
		// cm.Insert("\n", 1);

	}
	catch (System::Sysutils::Exception * ex) {
		WaitForSingleObject(hMutex[td->IndexCompany][17], INFINITE);
		Form1->Logs[td->IndexCompany]->Append("Ошибка в функции CreateImage: " +
			ex->Message);
		if (Form1->Logs[td->IndexCompany]->Count > 100)
			Form1->Logs[td->IndexCompany]->Delete(0);
		ReleaseMutex(hMutex[td->IndexCompany][17]);
	}
	catch (...) {
		WaitForSingleObject(hMutex[td->IndexCompany][17], INFINITE);
		Form1->Logs[td->IndexCompany]->Append("Ошибка в функции CreateImage");
		if (Form1->Logs[td->IndexCompany]->Count > 100)
			Form1->Logs[td->IndexCompany]->Delete(0);
		ReleaseMutex(hMutex[td->IndexCompany][17]);
	};
	try {
		delete jpegi;
	}
	catch (...) {
		//
	}
	try {
		delete stream;
	}
	catch (...) {
		//
	}
	try {
		delete buffer;
	}
	catch (...) {
		//
	}
	try {
		delete bmp;
	}
	catch (...) {
		//
	}
	try {
		delete kaka;
	}
	catch (...) {
		//
	}
	try {
		delete bmp1;
	}
	catch (...) {
		//
	}
	try {
		delete pic;
	}
	catch (...) {
		//
	}
	try {
		delete bmp3;
	}
	catch (...) {
		//
	}
	return cm;
}

String CreateGIF(String inText, int Encoding, String inFromName,
	String inFromAddress, String inSubject, String inBoundary, String inProxy,
	String inLogin, ImageMacros ImageM, HeaderSettings hSettings,
	ThreadData *td) {
	String cm = "";
	TStringList *text = new TStringList;
	TMemoryStream *buffer = new TMemoryStream;
	TMemoryStream *stream = new TMemoryStream;
	TGIFImage *gif = new TGIFImage;
	TJPEGImage *jpeg1 = new TJPEGImage();
	TJPEGImage *jpeg2 = new TJPEGImage();
	TJPEGImage *jpeg3 = new TJPEGImage();
	Graphics::TBitmap *bmp = new Graphics::TBitmap;
	Graphics::TBitmap *bmp1 = new Graphics::TBitmap;
	TMemoryStream *memory = new TMemoryStream();
	TPicture *pic = new TPicture();
	try {
		String img;
		TRect rect;
		int ww, hh;
		int w, h;
		WaitForSingleObject(hMutex[td->IndexCompany][51], INFINITE);
		if (td->gifFileOrFolder == true) {
			// pic->LoadFromFile(ImageM.GIFPath);
			jpeg1->Assign(MemoryPic[td->IndexCompany]);
			bmp1->Assign(jpeg1);
		}
		else {
			text->Clear();
			TSearchRec Search;
			AnsiString Path = ImageM.GIFPath;
			if (FindFirst(Path + "\\*", faDirectory, Search) == 0) {
				do {
					if (Search.Name == "." || Search.Name == "..")
						continue;
					if (Search.FindData.dwFileAttributes &
						FILE_ATTRIBUTE_DIRECTORY) {
						// Если это папка
					}
					else {
						text->Append(Path + "\\" + Search.Name);
					}
				}
				while (FindNext(Search) == 0);
				FindClose(Search);
			};
			pic->LoadFromFile(text->operator[](rand() % text->Count));
			jpeg1->Assign(pic);
			bmp1->Assign(jpeg1);
			text->Clear();
		}
		ReleaseMutex(hMutex[td->IndexCompany][51]);

		ww = bmp1->Width;
		hh = bmp1->Height;
		w = (float)(ImageM.GIFFrom + rand() % (ImageM.GIFDo - ImageM.GIFFrom +
			1)) / 100 * ww;
		h = (float)w / (float)ww * (float)hh;
		rect.Left = 0;
		rect.Top = 0;
		rect.Right = w;
		rect.Bottom = h;
		bmp->Width = w;
		bmp->Height = h;
		bmp->Canvas->Lock();
		bmp1->Canvas->Lock();
		bmp->Canvas->StretchDraw(rect, bmp1);
		bmp1->Canvas->Unlock();
		bmp->Canvas->Unlock();

		jpeg1->CompressionQuality = ImageM.GIFCompressFrom +
			rand() % (ImageM.GIFCompressDo - ImageM.GIFCompressFrom + 1);
		jpeg1->Assign(bmp);
		jpeg1->Compress();
		jpeg1->SaveToStream(memory);
		memory->Position = 0;
		jpeg3->LoadFromStream(memory);

		rect.Left = 0;
		rect.Top = 0;
		rect.Right = jpeg1->Width - 1;
		rect.Bottom = jpeg1->Height - 1;
		bmp->SetSize(jpeg1->Width, jpeg1->Height);
		bmp->Canvas->Brush->Color =
			TColor(RGB(rand() % 256, rand() % 256, rand() % 256));
		bmp->Canvas->Lock();
		bmp->Canvas->FillRect(rect);
		bmp->Canvas->Unlock();
		for (int i = 0; i < 20; i++) {
			rect.Left = rand() % jpeg1->Width;
			rect.Top = rand() % jpeg1->Height;
			rect.Right = rect.Left + rand() % (jpeg1->Width - rect.Left);
			rect.Bottom = rect.Top + rand() % (jpeg1->Height - rect.Top);
			bmp->Canvas->Brush->Color =
				TColor(RGB(rand() % 256, rand() % 256, rand() % 256));
			bmp->Canvas->Lock();
			bmp->Canvas->FillRect(rect);
			bmp->Canvas->Unlock();
		}
		jpeg2->Assign(bmp);
		gif->Add(jpeg2);
		gif->Add(jpeg2);
		gif->Add(jpeg2);
		gif->Add(jpeg2);
		gif->Add(jpeg2);
		gif->Add(jpeg3);
		gif->SaveToStream(buffer);
		buffer->Position = 0;
		stream->Position = 0;
		WaitForSingleObject(hMutex[200][51], INFINITE);
		Form1->IdEncoderMIME2->Encode(buffer, stream, buffer->Size + 1);
		ReleaseMutex(hMutex[200][51]);
		// text->Text = TIdEncoder3to4::EncodeStream(buffer, buffer->Size + 1);
		stream->Position = 0;
		buffer->Position = 0;
		// stream->Position = 0;
		text->LoadFromStream(stream);
		// cm = "--%BOUNDARY\n";
		String words = "qwertyuioplkjhgfdsazxcvbnm";
		int dlinaDigits = 5 + rand() % 10;
		int dlinaWords = 5 + rand() % 10;
		String id = IntToStr(myRand(1000000000)) + "@" +
			IntToStr(myRand(100000000)) + "-" + IntToStr(myRand(10000));

		String name = "";
		name.Insert(".gif", 1);
		for (int r = 0; r < dlinaDigits; r++) {
			name.Insert(IntToStr(rand() % 10), 1);
		};
		for (int r = 0; r < dlinaWords; r++) {
			name.Insert(words[1 + rand() % 26], 1);
		};
		cm.Insert(text->Text + "\n", 1);
		cm.Insert("\n", 1);
		cm.Insert("Content-Id: <" + id + ">\n", 1);
		cm.Insert("       name=\"" + name + "\"\n", 1);
		cm.Insert("Content-Type: image/gif;\n", 1);
		cm.Insert("       filename=" + name + "\n", 1);
		cm.Insert("Content-Disposition: inline;\n", 1);
		cm.Insert("Content-Transfer-Encoding: base64\n", 1);
		cm.Insert("--{%BOUNDARY%}\n", 1);
		cm.Insert("\n", 1);
		if (ImageM.Link.Length() > 0)
			cm.Insert("</a>", 1);

		cm.Insert
			("<img border=\"0\" hspace=\"0\" alt=\"\" align=\"baseline\" apple-inline=\"yes\" id=\"BA{%RND_ALL(1;0;0;0;0;4-4)%}AC-FE{%RND_ALL(1;0;0;0;0;2-2)%}-{%RND_ALL(1;0;0;0;0;2-2)%}AC-{%RND_ALL(1;0;0;0;0;4-4)%}-{%RND_ALL(1;0;0;0;0;6-6)%}A{%RND_ALL(1;0;0;0;0;2-2)%}A{%RND_ALL(1;0;0;0;0;2-2)%}\" height=\"" +
			IntToStr(hh) + "\" width=\"" + IntToStr(ww) +
			"\" apple-width=\"yes\" apple-height=\"yes\" style=\"display:block\" src=\"cid:" +
			id + "\">\n", 1);

		if (ImageM.Link.Length() > 0)
			cm.Insert("<a href=\"" + ImageM.GIFLink + "\">", 1);
		cm.Insert("\n", 1);
		cm.Insert(" charset=utf-8\n", 1);
		cm.Insert("Content-Type: text/html;\n", 1);
		cm.Insert("Content-Transfer-Encoding: 8bit\n", 1);

	}
	catch (System::Sysutils::Exception * ex) {
		WaitForSingleObject(hMutex[td->IndexCompany][17], INFINITE);
		Form1->Logs[td->IndexCompany]->Append("Ошибка в функции CreateGIF: " +
			ex->Message);
		if (Form1->Logs[td->IndexCompany]->Count > 100)
			Form1->Logs[td->IndexCompany]->Delete(0);
		ReleaseMutex(hMutex[td->IndexCompany][17]);
	}
	catch (...) {
		WaitForSingleObject(hMutex[td->IndexCompany][17], INFINITE);
		Form1->Logs[td->IndexCompany]->Append("Ошибка в функции CreateGIF");
		if (Form1->Logs[td->IndexCompany]->Count > 100)
			Form1->Logs[td->IndexCompany]->Delete(0);
		ReleaseMutex(hMutex[td->IndexCompany][17]);
	};
	try {
		delete text;
	}
	catch (...) {
		//
	}
	try {
		delete buffer;
	}
	catch (...) {
		//
	}
	try {
		delete stream;
	}
	catch (...) {
		//
	}
	try {
		delete gif;
	}
	catch (...) {
		//
	}
	try {
		delete jpeg1;
	}
	catch (...) {
		//
	}
	try {
		delete jpeg2;
	}
	catch (...) {
		//
	}
	try {
		delete jpeg3;
	}
	catch (...) {
		//
	}
	try {
		delete bmp;
	}
	catch (...) {
		//
	}
	try {
		delete bmp1;
	}
	catch (...) {
		//
	}
	try {
		delete memory;
	}
	catch (...) {
		//
	}
	try {
		delete pic;
	}
	catch (...) {
		//
	}
	return cm;
}

String DecodingMacros(UnicodeString Text, UnicodeString DecodingMessage,
	UnicodeString DecodingFromName, UnicodeString DecodingFromAddress,
	UnicodeString DecodingSubject, UnicodeString DecodingEncoding,
	UnicodeString DecodingBoundary[9], UnicodeString ProxyHost,
	UnicodeString recipient, ThreadData *td) {
	ImageMacros tempImg = td->Img;
	String outText = Text;
	String imageText;
	bool findMacros;
	int posMacros;
	int find, find1, find2, tempFind;
	String outText1, outText2;
	int findImage;
	String temp, macros, temp1;
	TStringList *list = new TStringList;
	int indexInOutMacros;
	int n1, n2;
	String alfRus = "еЕТуиоОрРаАНкКхХсСьВМ";
	String alfEng = "eETyuoOpPaAHkKxXcCbBM";
	find = outText.Pos("{%");
	while (find > 0) {
		outText.Delete(find, 2);
		indexInOutMacros = 1;
		find2 = outText.SubString(find, outText.Length() - find + 1).Pos("%}") +
			find - 1;
		find1 = outText.SubString(find, outText.Length() - find + 1).Pos("{%");
		if (find1 > 0)
			find1 += find - 1;
		while (find2 > 0) {
			if (find1 > 0) {
				if (find1 < find2) {
					find2 = find1;
					indexInOutMacros++;
				}
				else {
					indexInOutMacros--;
				}
			}
			else {
				indexInOutMacros--;
			}
			if (indexInOutMacros == 0) {
				break;
			}
			else {
				find1 = outText.SubString(find2 + 2,
					outText.Length() - find2 - 1).Pos("{%");
				if (find1 > 0)
					find1 += find2 + 1;
				find2 = outText.SubString(find2 + 2,
					outText.Length() - find2 - 1).Pos("%}") + find2 + 1;
			}
		}
		outText.Delete(find2, 2);
		macros = outText.SubString(find, find2 - find);
		try {
			if (macros.Compare("IMAGE") == 0) {
				outText.Delete(find, macros.Length());
				outText1 = outText.SubString(1, find - 1);
				outText2 = outText.SubString(find, outText.Length() - find + 1);
				imageText = CreateImage(Text, 0, DecodingFromName,
					DecodingFromAddress, DecodingSubject, DecodingBoundary[0],
					ProxyHost, "inLogin", tempImg, td->tHeaderSettings, td);
				tempFind = imageText.Pos("=?utf-8?B?");
				while (tempFind > 0) {
					imageText.Delete(tempFind, 10);
					tempFind = imageText.Pos("=?utf-8?B?");
				};
				tempFind = imageText.Pos("=?utf-8?Q?");
				while (tempFind > 0) {
					imageText.Delete(tempFind, 10);
					tempFind = imageText.Pos("=?utf-8?Q?");
				};
				tempFind = imageText.Pos("?= ");
				while (tempFind > 0) {
					imageText.Delete(tempFind, 3);
					tempFind = imageText.Pos("?= ");
				};
				tempFind = imageText.Pos("?=");
				while (tempFind > 0) {
					imageText.Delete(tempFind, 2);
					tempFind = imageText.Pos("?=");
				};
				outText.Insert(imageText, find);
			};

		}
		catch (...) {
			WriteLog(td->IndexCompany, td->nameCompany,
				"Ошибка в расшифровке макроса IMAGE");
		}
		try {
			if (macros.Compare("GIF") == 0) {
				outText.Delete(find, macros.Length());
				outText1 = outText.SubString(1, find - 1);
				outText2 = outText.SubString(find, outText.Length() - find + 1);
				// outText = "";
				imageText = CreateGIF(Text, 0, DecodingFromName,
					DecodingFromAddress, DecodingSubject, DecodingBoundary[0],
					ProxyHost, "inLogin", tempImg, td->tHeaderSettings, td);
				tempFind = imageText.Pos("=?utf-8?B?");
				while (tempFind > 0) {
					imageText.Delete(tempFind, 10);
					tempFind = imageText.Pos("=?utf-8?B?");
				};
				tempFind = imageText.Pos("=?utf-8?Q?");
				while (tempFind > 0) {
					imageText.Delete(tempFind, 10);
					tempFind = imageText.Pos("=?utf-8?Q?");
				};
				tempFind = imageText.Pos("?= ");
				while (tempFind > 0) {
					imageText.Delete(tempFind, 3);
					tempFind = imageText.Pos("?= ");
				};
				tempFind = imageText.Pos("?=");
				while (tempFind > 0) {
					imageText.Delete(tempFind, 2);
					tempFind = imageText.Pos("?=");
				};
				outText.Insert(imageText, find);
			};

		}
		catch (...) {
			WriteLog(td->IndexCompany, td->nameCompany,
				"Ошибка в расшифровке макроса GIF");
		}
		try {
			if (macros.Compare("STR_INVIS") == 0) {
				outText.Delete(find, macros.Length());
				tempFind = rand() % 100;
				if (tempFind > 49) {
					tempFind =
						outText.SubString(find, outText.Length() - find + 1).Pos
						("\r\n");
					if (tempFind > 0) {
						outText.Delete(find, tempFind + 1);
					}
				}
			}
		}
		catch (...) {
			WriteLog(td->IndexCompany, td->nameCompany,
				"Ошибка в расшифровке макроса INVIS");
		}
		try {
			if (macros.Compare("STR_OPEN") == 0) {
				list->Text = outText;
				n1 = -1;
				n2 = -1;
				for (int g = 0; g < list->Count; g++) {
					tempFind = list->operator[](g).Pos("STR_OPEN");
					if (tempFind > 0) {
						temp = list->Strings[g];
						temp.Delete(tempFind, 8);
						list->Strings[g] = temp;
						if (n1 == -1) {
							n1 = g;
						}
					}
					tempFind = list->operator[](g).Pos("{%STR_CLOSE%}");
					if (tempFind > 0) {
						temp = list->Strings[g];
						temp.Delete(tempFind, 13);
						list->Strings[g] = temp;
						n2 = g;
						break;
					}
				}
				if (n2 < n1)
					n2 = list->Count - 1;
				for (int g = 0; g < n2 - n1 + 1; g++) {
					tempFind = n1 + rand() % (n2 - n1 + 1);
					list->Exchange(n1 + g, tempFind);
				}
				outText = list->Text;
			}
		}
		catch (...) {
			WriteLog(td->IndexCompany, td->nameCompany,
				"Ошибка в расшифровке макроса STR_OPEN_CLOSE");
		}
		try {
			if (macros.SubString(1, 3).Compare("OR{") == 0) {
				outText.Delete(find, macros.Length());
				list->Clear();
				macros.Delete(1, 3);
				macros.Delete(macros.Length(), 1);
				tempFind = macros.Pos("|");
				while (tempFind > 0) {
					list->Append(macros.SubString(1, tempFind - 1));
					macros.Delete(1, tempFind);
					tempFind = macros.Pos("|");
				}
				list->Append(macros);
				outText.Insert(list->operator[](rand() % list->Count), find);
			}
		}
		catch (...) {
			WriteLog(td->IndexCompany, td->nameCompany,
				"Ошибка в расшифровке макроса OR");
		}
		try {
			if (macros.Compare("RECIPIENTS") == 0) {
				outText.Delete(find, macros.Length());
				outText.Insert(td->recipients, find);
			}
		}
		catch (...) {
			WriteLog(td->IndexCompany, td->nameCompany,
				"Ошибка в расшифровке макроса RECIPIENTS");
		}
		try {
			if (macros.SubString(1, 4).Compare("GET(") == 0) {
				outText.Delete(find, macros.Length());
				macros.Delete(1, 4);
				tempFind = macros.Pos(")");
				if (tempFind > 0) {
					macros = macros.SubString(1, tempFind - 1);
				}
				outText.Insert(MacrosGet(macros), find);
			}
		}
		catch (...) {
			WriteLog(td->IndexCompany, td->nameCompany,
				"Ошибка в расшифровке макроса GET");
		}
		try {
			if (macros.SubString(1, 6).Compare("MULTI{") == 0) {
				outText.Delete(find, macros.Length());
				macros.Delete(1, 6);
				macros.Delete(macros.Length(), 1);
				temp = macros;
				tempFind = temp.Pos(";");
				while (tempFind > 0) {
					temp.Delete(1, tempFind);
					tempFind = temp.Pos(";");
				}
				temp1 = macros.SubString(1,
					macros.Length() - temp.Length() - 1);
				tempFind = temp.Pos("-");
				if (tempFind > 0) {
					n1 = StrToInt(temp.SubString(1, tempFind - 1));
					temp.Delete(1, tempFind);
					n2 = StrToInt(temp);
					n1 = n1 + rand() % (n2 - n1 + 1);
					for (int g = 0; g < n1; g++) {
						outText.Insert(temp1, find);
					}
				}
			}
		}
		catch (...) {
			WriteLog(td->IndexCompany, td->nameCompany,
				"Ошибка в расшифровке макроса MULTI");
		}
		try {
			if (macros.Compare("FROM_NAME") == 0) {
				outText.Delete(find, macros.Length());
				outText.Insert(DecodingFromName, find);
			}
		}
		catch (...) {
			WriteLog(td->IndexCompany, td->nameCompany,
				"Ошибка в расшифровке макроса FROM_NAME");
		}
		try {
			if (macros.Compare("MESSAGE") == 0) {
				outText.Delete(find, macros.Length());
				outText.Insert(DecodingMessage, find);
			}
		}
		catch (...) {
			WriteLog(td->IndexCompany, td->nameCompany,
				"Ошибка в расшифровке макроса MESSAGE");
		}
		try {
			if (macros.Compare("RECIPIENT_NAME") == 0) {
				outText.Delete(find, macros.Length());
				temp = recipient;
				temp = DeleteRN(temp);
				tempFind = temp.Pos(";");
				if (tempFind > 0) {
					temp = temp.SubString(tempFind + 1,
					temp.Length() - tempFind);
					outText.Insert(temp, find);
				};
			}
		}
		catch (...) {
			WriteLog(td->IndexCompany, td->nameCompany,
				"Ошибка в расшифровке макроса MESSAGE");
		}
		try {
			if (macros.Compare("FROM_ADDRESS") == 0) {
				outText.Delete(find, macros.Length());
				outText.Insert(DecodingFromAddress, find);
			}
		}
		catch (...) {
			WriteLog(td->IndexCompany, td->nameCompany,
				"Ошибка в расшифровке макроса FROM_ADDRESS");
		}
		try {
			if (macros.Compare("SUBJECT") == 0) {
				outText.Delete(find, macros.Length());
				outText.Insert(DecodingSubject, find);
			}
		}
		catch (...) {
			WriteLog(td->IndexCompany, td->nameCompany,
				"Ошибка в расшифровке макроса SUBJECT");
		}
		try {
			if (macros.Compare("ENCODING") == 0) {
				outText.Delete(find, macros.Length());
				outText.Insert(DecodingEncoding, find);
			}
		}
		catch (...) {
			WriteLog(td->IndexCompany, td->nameCompany,
				"Ошибка в расшифровке макроса ENCODING");
		}
		try {
			if (macros.SubString(1, 8).Compare("BOUNDARY") == 0) {
				outText.Delete(find, 8);
				macros.Delete(1, 8);
				if (macros.Length() > 0) {
					n1 = StrToInt(macros);
				}
				else {
					n1 = 1;
				}
				outText.Insert(DecodingBoundary[n1 - 1], find);
			}
		}
		catch (...) {
			WriteLog(td->IndexCompany, td->nameCompany,
				"Ошибка в расшифровке макроса BOUNDARY");
		}
		try {
			if (macros.Compare("PROXY") == 0) {
				outText.Delete(find, macros.Length());
				outText.Insert(ProxyHost, find);
			}
		}
		catch (...) {
			WriteLog(td->IndexCompany, td->nameCompany,
				"Ошибка в расшифровке макроса PROXY");
		}
		try {
			if (macros.Compare("LOGIN") == 0) {
				outText.Delete(find, macros.Length());
				tempFind = recipient.Pos("@");
				if (tempFind > 0) {
					outText.Insert(recipient.SubString(1, tempFind - 1), find);
				}
			}
		}
		catch (...) {
			WriteLog(td->IndexCompany, td->nameCompany,
				"Ошибка в расшифровке макроса LOGIN");
		}
		try {
			if (macros.Compare("DOMAIN") == 0) {
				outText.Delete(find, macros.Length());
				tempFind = recipient.Pos("@");
				if (tempFind > 0) {
					temp = recipient.SubString(tempFind + 1,
						recipient.Length() - tempFind);
					tempFind = temp.Pos(";");
					if (tempFind > 0) {
						temp = temp.SubString(1, tempFind - 1);
					}
					outText.Insert(temp, find);
				}
			}
		}
		catch (...) {
			WriteLog(td->IndexCompany, td->nameCompany,
				"Ошибка в расшифровке макроса DOMAIN");
		}
		try {
			if (macros.SubString(1, 7).Compare("RND_ALL") == 0) {
				outText.Delete(find, macros.Length());
				tempFind = macros.Pos("(");
				if (tempFind > 0) {
					macros.Delete(1, tempFind);
				}
				tempFind = macros.Pos(")");
				if (tempFind > 0) {
					macros = macros.SubString(1, tempFind - 1);
				}
				outText.Insert(RND_ALL(macros), find);
			}
		}
		catch (...) {
			WriteLog(td->IndexCompany, td->nameCompany,
				"Ошибка в расшифровке макроса RND_ALL");
		}
		try {
			if (macros.SubString(1, 11).Compare("RND_SYMBOLS") == 0) {
				outText.Delete(find, macros.Length());
				tempFind = macros.Pos("(");
				if (tempFind > 0) {
					macros.Delete(1, tempFind);
				}
				tempFind = macros.Pos(")");
				if (tempFind > 0) {
					macros = macros.SubString(1, tempFind - 1);
				}
				outText.Insert(RND_SYMBOLS(macros), find);
			}
		}
		catch (...) {
			WriteLog(td->IndexCompany, td->nameCompany,
				"Ошибка в расшифровке макроса RND_SYMBOLS");
		}
		try {
			if (macros.SubString(1, 5).Compare("USER_") == 0) {
				outText.Delete(find, macros.Length());
				int rez;
				int skip;
				int no = 0;
				for (int k = 0; k < td->tHeaderSettings.tUserMacrosCount; k++) {
					temp = macros;
					if (temp.SubString(1,
						5 + td->tHeaderSettings.tUserMacrosName[k].Length())
						.Compare("USER_" + td->tHeaderSettings.tUserMacrosName
						[k]) == 0) {
						WaitForSingleObject(MacrosMutex[td->IndexCompany][k],
							INFINITE);
						try {
							temp.Delete(1,
								5 + td->tHeaderSettings.tUserMacrosName[k]
								.Length() + 1);
							rez = StrToInt(temp.SubString(1, 1)); // ключ 0,1,2
							temp.Delete(1, 2);
							tempFind = temp.Pos(")");
							if (tempFind > 0) {
								skip = StrToInt
									(temp.SubString(1, tempFind - 1));
							}
							else {
								skip = StrToInt
									(temp.SubString(1, tempFind - 1));
							}
							temp1 = USER(td->tHeaderSettings, k, rez, skip,
								td->DynLoadUserMacros, td->IndexCompany);
						}
						catch (...) {
							temp1 = "";
						}
						ReleaseMutex(MacrosMutex[td->IndexCompany][k]);
					}
					else {
						no++;
					};
				}
				outText.Insert(temp1, find);
			}
		}
		catch (...) {
			WriteLog(td->IndexCompany, td->nameCompany,
				"Ошибка в расшифровке макроса USER_");
		}
		try {
			if (macros.SubString(1, 6).Compare("RND_IP") == 0) {
				outText.Delete(find, macros.Length());
				tempFind = macros.Pos("(");
				if (tempFind > 0) {
					macros.Delete(1, tempFind);
				}
				tempFind = macros.Pos(")");
				if (tempFind > 0) {
					macros = macros.SubString(1, tempFind - 1);
				}
				outText.Insert(RND_IP(macros), find);
			}
		}
		catch (...) {
			WriteLog(td->IndexCompany, td->nameCompany,
				"Ошибка в расшифровке макроса RND_IP");
		}
		try {
			if (macros.SubString(1, 9).Compare("DATE_TIME") == 0) {
				outText.Delete(find, macros.Length());
				tempFind = macros.Pos("(");
				if (tempFind > 0) {
					macros.Delete(1, tempFind);
				}
				tempFind = macros.Pos(")");
				if (tempFind > 0) {
					macros = macros.SubString(1, tempFind - 1);
				}
				outText.Insert(DATE_TIME(macros), find);
			}
		}
		catch (...) {
			WriteLog(td->IndexCompany, td->nameCompany,
				"Ошибка в расшифровке макроса DATE_TIME");
		}
		try {
			if (macros.SubString(1, 5).Compare("RANGE") == 0) {
				outText.Delete(find, macros.Length());
				tempFind = macros.Pos("(");
				if (tempFind > 0) {
					macros.Delete(1, tempFind);
				}
				tempFind = macros.Pos(")");
				if (tempFind > 0) {
					macros = macros.SubString(1, tempFind - 1);
				}
				outText.Insert(RANGE(macros), find);
			}
		}
		catch (...) {
			WriteLog(td->IndexCompany, td->nameCompany,
				"Ошибка в расшифровке макроса RANGE");
		}
		try {
			if (macros.SubString(1, 3).Compare("HEX") == 0) {
				outText.Delete(find, macros.Length());
				tempFind = macros.Pos("(");
				if (tempFind > 0) {
					macros.Delete(1, tempFind);
				}
				tempFind = macros.Pos(")");
				if (tempFind > 0) {
					macros = macros.SubString(1, tempFind - 1);
				}
				outText.Insert(HEX(macros), find);
			}
		}
		catch (...) {
			WriteLog(td->IndexCompany, td->nameCompany,
				"Ошибка в расшифровке макроса HEX");
		}
		try {
			if (macros.Compare("RESYM_OPEN") == 0) {
				outText.Delete(find, macros.Length());
				tempFind = outText.SubString(find, outText.Length() - find + 1)
					.Pos("{%RESYM_CLOSE%}");
				if (tempFind > 0) {
					temp = outText.SubString(find, tempFind - 1);
					outText.Delete(find, tempFind + 14);
				}
				else {
					temp = outText.SubString(find, outText.Length() - find + 1);
					outText.Delete(find, outText.Length() - find + 1);
				}
				if (temp.Pos("{%") > 0)
					temp = DecodingMacros(temp, DecodingMessage,
					DecodingFromName, DecodingFromAddress, DecodingSubject,
					DecodingEncoding, DecodingBoundary, ProxyHost,
					recipient, td);
				for (int g = 0; g < temp.Length(); g++) {
					tempFind = alfRus.Pos(temp.SubString(g + 1, 1));
					if (tempFind > 0) {
						temp.Delete(g + 1, 1);
						temp.Insert(alfEng.SubString(tempFind, 1), g + 1);
					}
				}
				outText.Insert(temp, find);
			}
		}
		catch (...) {
			WriteLog(td->IndexCompany, td->nameCompany,
				"Ошибка в расшифровке макроса RESYM_OPEN_CLOSE");
		}
		try {
			if (macros.Compare("TAG_OPEN") == 0) {
				outText.Delete(find, macros.Length());
				tempFind = outText.SubString(find, outText.Length() - find + 1)
					.Pos("{%TAG_CLOSE%}");
				if (tempFind > 0) {
					tempFind += find - 1;
					outText.Delete(tempFind, 13);
				}
				else {
					tempFind = outText.Length();
				}
				temp = outText.SubString(find, tempFind - find + 1);
				outText.Delete(find, tempFind - find + 1);
				if (temp.Pos("{%") > 0)
					temp = DecodingMacros(temp, DecodingMessage,
					DecodingFromName, DecodingFromAddress, DecodingSubject,
					DecodingEncoding, DecodingBoundary, ProxyHost,
					recipient, td);
				String tags[3] = {"b", "i", "u"};
				int dlina = temp.Length();
				n2 = -1;
				for (int g = dlina; g > 0; g--) {
					n1 = rand() % 100;
					if (n1 > 60) {
						if (n2 < 0) {
							n2 = rand() % 3;
							temp.Insert("</" + tags[n2] + ">", g);
							tempFind = n2;
						}
						else {
							temp.Insert("<" + tags[n2] + ">", g);
							tempFind = n2;
							n2 = -1;
						}
					}
				}
				n2 = temp.Pos("</");
				n1 = temp.Pos("<");
				if (n2 > 0) {
					if (n1 > 0) {
						if (n1 > n2) {
							temp.Insert("<" + temp.SubString(n2 + 2, 1) +
								">", 1);
						}
					}
					else {
						temp.Insert("<" + temp.SubString(n2 + 2, 1) + ">", 1);
					}
				}
				outText.Insert(temp, find);
			}
		}
		catch (...) {
			WriteLog(td->IndexCompany, td->nameCompany,
				"Ошибка в расшифровке макроса TAG_OPEN_CLOSE");
		}
		try {
			if (macros.Compare("URL_OPEN") == 0) {
				outText.Delete(find, macros.Length());
				tempFind = outText.SubString(find, outText.Length() - find + 1)
					.Pos("{%URL_CLOSE%}");
				if (tempFind > 0) {
					temp = outText.SubString(find, tempFind - 1);
					outText.Delete(find, tempFind + 12);
				}
				else {
					temp = outText.SubString(find, outText.Length() - find + 1);
					outText.Delete(find, outText.Length() - find + 1);
				}
				if (temp.Pos("{%") > 0)
					temp = DecodingMacros(temp, DecodingMessage,
					DecodingFromName, DecodingFromAddress, DecodingSubject,
					DecodingEncoding, DecodingBoundary, ProxyHost,
					recipient, td);
				outText.Insert(EncodeURL(temp), find);
			}
		}
		catch (...) {
			WriteLog(td->IndexCompany, td->nameCompany,
				"Ошибка в расшифровке макроса URL_OPEN_CLOSE");
		}
		try {
			if (macros.Compare("BASE64_OPEN") == 0) {
				outText.Delete(find, macros.Length());
				tempFind = outText.SubString(find, outText.Length() - find + 1)
					.Pos("{%BASE64_CLOSE%}");
				if (tempFind > 0) {
					temp = outText.SubString(find, tempFind - 1);
					outText.Delete(find, tempFind + 15);
				}
				else {
					temp = outText.SubString(find, outText.Length() - find + 1);
					outText.Delete(find, outText.Length() - find + 1);
				}
				if (temp.Pos("{%") > 0)
					temp = DecodingMacros(temp, DecodingMessage,
					DecodingFromName, DecodingFromAddress, DecodingSubject,
					DecodingEncoding, DecodingBoundary, ProxyHost,
					recipient, td);
				outText.Insert(EncodeBase64(temp), find);
			}
		}
		catch (...) {
			WriteLog(td->IndexCompany, td->nameCompany,
				"Ошибка в расшифровке макроса BASE64_OPEN_CLOSE");
		}
		find = outText.Pos("{%");
	}
	delete list;
	return outText;
}

String AutoDetected(UnicodeString domain) {
	String ret;
	try {
		PDNS_RECORD qw; // (const char*)domain.t_str()
		if (DnsQuery_A(AnsiString(domain).c_str(), DNS_TYPE_MX,
			DNS_QUERY_STANDARD, NULL, &qw, NULL) != ERROR_SUCCESS) {
			// получаем mx запись для отправки мыла
			DnsRecordListFree(qw, DnsFreeRecordList);
		};
		ret = qw->Data.MX.pNameExchange;
	}
	catch (...) {
		ret = "";
	}
	return ret;
}

int SendError(String errorMessage, String filtersText[50][100],
	int countFilters, int countInFilter[50], String filtersName[50],
	String filtersOptions[50], String header, String host, String socksHost,
	String socksPort, String recipient, String dir, String tCheckLang[108],
	int indexCompany, int recipientCount, String l, String p, String e) {
	try {
		String path;
		bool deleteAcc = false;
		bool finded = false;
		for (int a = 0; a < countFilters; a++) {
			for (int b = 0; b < countInFilter[a]; b++) {
				if (errorMessage.Pos(filtersText[a][b]) > 0) {
					finded = true;
					path = filtersName[a];
					break;
				};
			};
			if (finded == true) {
				if (filtersOptions[a].SubString(1, 1).Compare("1") == 0)
					deleteAcc = true;
				break;
			};
		};
		if (finded == true) {
			// Form1->ErrorFilterList[indexCompany]->Append(path + " - " + recipient[i]);
			Form1->ErrorFilterListArray[indexCompany]
				[Form1->ErrorFilterListArrayCount[indexCompany]] =
				path + " - " + recipient;
			if (deleteAcc == true) {
				DeleteAuthAccount(indexCompany, l, p, e);
			}
			Form1->ErrorFilterListArrayCount[indexCompany]++;
		}
		else {
			Form1->ErrorFilterListArray[indexCompany]
				[Form1->ErrorFilterListArrayCount[indexCompany]] =
				"Others - " + recipient;
			Form1->ErrorFilterListArrayCount[indexCompany]++;
		};
	}
	catch (...) {
		WaitForSingleObject(hMutex[200][0], INFINITE);
		try {
			Form1->Memo1->Lines->Append("Ошибка в функции SendError");
		}
		catch (...) {
			//
		}
		ReleaseMutex(hMutex[200][0]);
	}
	return 0;
}

String GetAuthAccount(bool randAuth, int i) {
	String acc = "";
	WaitForSingleObject(hMutex[i][21], INFINITE);
	if (authList[i]->Count > 0) {
		if (randAuth == true) {
			globalIndexAuthAccount[i] = rand() % authList[i]->Count;
			acc = authList[i]->operator[](globalIndexAuthAccount[i]);
		}
		else {
			if (globalIndexAuthAccount[i] >= authList[i]->Count)
				globalIndexAuthAccount[i] = 0;
			acc = authList[i]->operator[](globalIndexAuthAccount[i]++);
			if (globalIndexAuthAccount[i] >= authList[i]->Count) {
				globalIndexAuthAccount[i] = 0;
			};
		}
	}
	ReleaseMutex(hMutex[i][21]);
	return acc;
}

String GetProxy(bool randProxy, int i) {
	String proxy = "";
	WaitForSingleObject(hMutex[i][22], INFINITE);
	if (proxyList[i]->Count > 0) {
		if (randProxy == true) {
			globalIndexProxy[i] = rand() % proxyList[i]->Count;
			proxy = proxyList[i]->operator[](globalIndexProxy[i]);
		}
		else {
			if (globalIndexProxy[i] >= proxyList[i]->Count)
				globalIndexProxy[i] = 0;
			proxy = proxyList[i]->operator[](globalIndexProxy[i]++);
			if (globalIndexProxy[i] >= proxyList[i]->Count) {
				globalIndexProxy[i] = 0;
			};

		};
	}
	ReleaseMutex(hMutex[i][22]);
	return proxy;
}

String GetRecipient(int i) {
	String recipient = "";
	if (Form1->FullBase[i]->Count > 0) {
		try {
			recipient = Form1->FullBase[i]->operator[]
				(globalIndexFullBase[i]++);
		}
		catch (...) {
			recipient = "";
		}
	}
	return recipient;
}

int DecodeAuthAccount(String auth, String &login, String &pass, String &email) {
	String temp = auth;
	login = "";
	pass = "";
	email = "";
	int find;
	find = temp.Pos(":");
	if (find > 0) {
		login = temp.SubString(1, find - 1);
		temp.Delete(1, find);
		find = temp.Pos(":");
		if (find > 0) {
			pass = temp.SubString(1, find - 1);
			temp.Delete(1, find);
			email = temp;
		}
		else {
			pass = temp;
		}
	}
	return 0;
}

int DeleteAuthAccount(int i, String login, String pass, String email) {
	String textFind = login + ":" + pass;
	if (email.Length() > 0 && email.Compare(login) != 0)
		textFind += ":" + email;
	WaitForSingleObject(hMutex[i][21], INFINITE);
	for (int a = 0; a < authList[i]->Count; a++) {
		if (textFind.Compare(authList[i]->operator[](a)) == 0) {
			WaitForSingleObject(hMutex[200][48], INFINITE);
			invalidAccounts->Append(textFind);
			ReleaseMutex(hMutex[200][48]);
			authList[i]->Delete(a);
			break;
		}
	}
	ReleaseMutex(hMutex[i][21]);
	return 0;
}

int DecodeProxy(String proxy, String &host, String &port, String &login,
	String &pass) {
	String temp = proxy;
	host = "";
	port = "";
	login = "";
	pass = "";
	int find;
	find = temp.Pos(":");
	if (find > 0) {
		host = temp.SubString(1, find - 1);
		temp.Delete(1, find);
		find = temp.Pos(":");
		if (find > 0) {
			port = temp.SubString(1, find - 1);
			temp.Delete(1, find);
			find = temp.Pos(":");
			if (find > 0) {
				login = temp.SubString(1, find - 1);
				temp.Delete(1, find);
				pass = temp;
			};
		}
		else {
			port = temp;
		}
	}
	return 0;
}

int DecodeBind(String bind, String &host, String &port) {
	String temp = bind;
	host = "";
	port = "";
	int find;
	find = temp.Pos(":");
	if (find > 0) {
		host = temp.SubString(1, find - 1);
		temp.Delete(1, find);
		port = temp;
	}
	return 0;
}

int DecodeRecipient(String recipient, String &login, String &domain,
	String &name) {
	String temp = recipient;
	login = "";
	domain = "";
	name = "";
	int find;
	find = temp.Pos("@");
	if (find > 0) {
		login = temp.SubString(1, find - 1);
		temp.Delete(1, find);
		find = temp.Pos(";");
		if (find > 0) {
			domain = temp.SubString(1, find - 1);
			temp.Delete(1, find);
			name = temp;
		}
		else {
			domain = temp;
		}
	}
	return 0;
}

String GetDomain(String login) {
	String domain = login;
	int find = domain.Pos("@");
	if (find > 0)
		domain.Delete(1, find);
	return domain;
}

String DKIM(String DecodingFromAddress, String DecodingHeader) {
	TStringList *fields = new TStringList;
	fields->Append("Content-Type");
	fields->Append("MIME-Version");
	fields->Append("From");
	fields->Append("Reply-To");
	fields->Append("To");
	fields->Append("Subject");
	fields->Append("Date");
	fields->Append("Message-ID");
	int i = 0;
	int find;
	String temp;
	String text;
	String domainName = DecodingFromAddress;
	domainName.Delete(1, domainName.Pos("@"));
	int findedKey = -1;
	for (int k = 0; k < 100; k++) {
		WaitForSingleObject(hMutex[200][44], INFINITE);
		if (Form1->privateKeys[k]->Count > 0) {
			if (Form1->privateKeysDomain[k].Compare(domainName) == 0) {
				findedKey = k;
				ReleaseMutex(hMutex[200][44]);
				break;
			};
		}
		else {
			ReleaseMutex(hMutex[200][44]);
			break;
		};
		ReleaseMutex(hMutex[200][44]);
	};
	if (findedKey >= 0) {
		TStringList *privateKey = new TStringList;
		String privateKeyString;
		String selectorString;
		privateKey->Text = Form1->privateKeys[findedKey]->Text;
		privateKeyString = privateKey->Text;
		selectorString = privateKey->Text;
		selectorString.Delete(1, selectorString.Pos("selector=") + 8);
		privateKeyString.Delete(privateKeyString.Pos("selector="),
			privateKeyString.Length() - privateKeyString.Pos("selector=") + 1);

		find = selectorString.Pos("\r");
		while (find > 0) {
			selectorString.Delete(find, 1);
			find = selectorString.Pos("\r");
		};
		find = selectorString.Pos("\n");
		while (find > 0) {
			selectorString.Delete(find, 1);
			find = selectorString.Pos("\n");
		};

		String headerString = DecodingHeader;
		String tempHeaderString;
		String headerKey, headerValue;
		int headerc = 0;
		find = headerString.Pos("\r\n");
		while (find > 0) {
			headerc++;
			headerString.Delete(1, find + 1);
			find = headerString.Pos("\r\n");
			if (find < 2)
				break;
		};
		stringpair **headers =
			(stringpair * *)malloc(sizeof(stringpair*)*headerc);

		headerc = 0;
		char cstr[100][2000];
		headerString = DecodingHeader;
		find = headerString.Pos("\r\n");
		int find2;
		for (int i = 0; i < fields->Count; i++) {
			find2 = headerString.Pos(fields->operator[](i) + ":");
			if (find2 > 0) {
				tempHeaderString =
					headerString.SubString(find2,
					headerString.Length() - find2 + 1);
				find = tempHeaderString.Pos("\r\n");
				if (find > 0) {
					tempHeaderString = tempHeaderString.SubString(1, find - 1);
				}

				headerKey = tempHeaderString.SubString(1,
					fields->operator[](i).Length());
				tempHeaderString.Delete(1, fields->operator[](i).Length() + 1);
				headerValue = tempHeaderString;
				headers[headerc] = (stringpair*)malloc(sizeof(stringpair));
				for (int o = 0; o < headerKey.Length(); o++) {
					cstr[headerc * 2][o] = headerKey[o + 1];
				};
				cstr[headerc * 2][headerKey.Length()] = '\0';
				headers[headerc]->key = cstr[headerc * 2];
				for (int o = 0; o < headerValue.Length(); o++) {
					cstr[headerc * 2 + 1][o] = headerValue[o + 1];
				};
				cstr[headerc * 2 + 1][headerValue.Length()] = '\0';
				headers[headerc]->value = cstr[headerc * 2 + 1];
				headerc++;
			};
		};
		find = headerString.Pos("\r\n\r\n");
		if (find > 0) {
			headerString.Delete(1, find + 3);
		}
		temp = headerString;
		const char *bodyChar = AnsiString(headerString).c_str();
		char *body = (char*)bodyChar;

		const char *domainChar = AnsiString(domainName).c_str();
		char *domain = (char*)domainChar;

		const char *selectorChar = AnsiString(selectorString).c_str();
		char *selector = (char*)selectorChar;

		const char *privateKeyChar = AnsiString(privateKeyString).c_str();
		char *private_Key = (char*)privateKeyChar;

		char *dkim = dkim_create(headers, headerc, body, private_Key, domain,
			selector, 0);

		text = "DKIM-Signature: ";
		text += dkim;

		free(dkim);

		for (i = 0; i < headerc; ++i) {
			free(headers[i]);
		}
		free(headers);
		delete privateKey;
	};
	delete fields;
	return text;
}

int WriteStatus(String text, bool showHint, String hint) {
	WaitForSingleObject(hMutex[200][14], INFINITE);
	try {
		Form1->StatusBar1->Panels->operator[](0)->Text = text;
		Form1->StatusBar1->ShowHint = showHint;
		Form1->StatusBar1->Hint = hint;
	}
	catch (...) {
		//
	}
	ReleaseMutex(hMutex[200][14]);
	return 0;
}

int SMTPResultDecode(String text) {
	String temp = text;
	int code = 0;
	try {
		code = StrToInt(temp.SubString(1, 3));
	}
	catch (...) {
		code = 0;
	}
	return code;
}

DWORD WINAPI MainThreadTest(LPVOID lpParameter) {
	// Переменные
	// Synchronize(AddMemo);
	String DecodingMessage;
	String DecodingFromName;
	String DecodingFromAddress;
	String DecodingSubject;
	String DecodingEncoding;
	String DecodingBoundary[9];
	String DecodingHeader;
	String recipient;
	String recipientLogin;
	String recipientName;
	String recipientDomain;
	String AuthLogin;
	String AuthPass;
	String AuthEmail, AuthAccount;
	String HeloName;
	String MailAgent;
	String Proxy, ProxyHost, ProxyPort, ProxyLogin, ProxyPass;
	String smtpHost, smtpPort;
	String temp;
	String cmd;
	TFormatSettings FormatSettings;
	FormatSettings.DateSeparator = '.';
	FormatSettings.TimeSeparator = ':';
	FormatSettings.LongDateFormat = "DD.MM.YYYY";
	FormatSettings.ShortDateFormat = "DD.MM.YYYY";
	FormatSettings.ShortTimeFormat = "HH:MM:SS";
	FormatSettings.LongTimeFormat = "HH:MM:SS";
	bool useEhlo = true;
	bool ssl;
	String smtpServer, smtpServerParams[6];
	TStringList *tempList = new TStringList;
	int find;
	unsigned short hh1, mm1, ss1, ms1;
	DecodeTime(Now(), hh1, mm1, ss1, ms1);
	srand(hh1 + mm1 + ss1 + ms1);
	ThreadData * td = (ThreadData*)lpParameter;
	TTCPBlockSocket *tcp;
	try {
		tcp = new TTCPBlockSocket;
		tcp->SetTimeout(td->timeout);
		tcp->SocksResolver = td->socksResolver;
		td->indexHeloEhlo = 0;
		smtpPort = 25;

		AuthAccount = GetAuthAccount(td->AuthRandom, td->IndexCompany);
		// Выбираем аккаунт
		AuthAccount = DecodingMacros(AuthAccount, "", "", "", "", "",
			DecodingBoundary, "", "", td); // Юзаем макросы если есть
		DecodeAuthAccount(AuthAccount, AuthLogin, AuthPass, AuthEmail);
		// расчлененка аккаунта
		if (AuthEmail.Length() == 0)
			AuthEmail = AuthLogin;
		Proxy = GetProxy(td->ProxyRandom, td->IndexCompany); // выбираем прокси
		DecodeProxy(Proxy, ProxyHost, ProxyPort, ProxyLogin, ProxyPass);
		// расчлененка прокси
		recipient = td->testRecipient; // тестовый получатель
		td->recipients = td->testRecipient;
		DecodeRecipient(recipient, recipientLogin, recipientDomain,
			recipientName); // расчлененка получателя
		td->tHeaderSettings.tRecipientName = recipientName;
		// Дальше пригодится имя в макросах
		if (td->UseProxy == true) {
			tcp->SocksIP = ProxyHost;
			tcp->SocksPort = ProxyPort;
			tcp->SocksUsername = ProxyLogin;
			tcp->SocksPassword = ProxyPass;
			tcp->SocksTimeout = td->timeout;
		}
		if (td->UseAuth == true) {
			smtpHost = "smtp." + GetDomain(AuthLogin);
			for (int y = 0; y < td->smtpServersCount; y++) {
				smtpServer = td->smtpServers[y];
				for (int t = 0; t < 6; t++) {
					find = smtpServer.Pos(";");
					smtpServerParams[t] = smtpServer.SubString(1, find - 1);
					smtpServer.Delete(1, find);
				};
				if (GetDomain(AuthLogin).Compare(smtpServerParams[0]) == 0) {
					smtpHost = smtpServerParams[1];
					smtpPort = smtpServerParams[2];
					if (smtpServerParams[3].Compare("Да") == 0) {
						ssl = true;
					}
					else {
						ssl = false;
					}
					if (smtpServerParams[4].Compare("Да") == 0) {
						find = AuthLogin.Pos("@");
						AuthLogin = AuthLogin.SubString(1, find - 1);
					};
					if (smtpServerParams[5].Compare("HELO") == 0) {
						td->indexHeloEhlo = 1;
					};
					if (smtpServerParams[5].Compare("EHLO") == 0) {
						td->indexHeloEhlo = 2;
					};
					break;
				};
			}
		}
		else {
			if (td->Autodetected == true) {
				smtpHost = AutoDetected(recipientDomain);
				// автоопределение mx сервера по домену
			}
			if (smtpHost.Length() == 0) {
				smtpHost = td->SelectMx;
			}
		}
		// Расшифровываем макросы
		HeloName = DecodingMacros(td->HeloNameStatic, DecodingMessage,
			DecodingFromName, DecodingFromAddress, DecodingSubject,
			DecodingEncoding, DecodingBoundary, ProxyHost, recipient, td);
		DecodingFromName =
			DecodingMacros(td->tHeaderSettings.tFromName
			[rand() % td->tHeaderSettings.tCountFromName], DecodingMessage,
			DecodingFromName, DecodingFromAddress, DecodingSubject,
			DecodingEncoding, DecodingBoundary, ProxyHost, recipient, td);
		DecodingSubject =
			DecodingMacros(td->tHeaderSettings.tSubject
			[rand() % td->tHeaderSettings.tCountSubject], DecodingMessage,
			DecodingFromName, DecodingFromAddress, DecodingSubject,
			DecodingEncoding, DecodingBoundary, ProxyHost, recipient, td);
		DecodingEncoding =
			DecodingMacros(td->tHeaderSettings.tEncodingList->operator[]
			(rand() % td->tHeaderSettings.tEncodingList->Count),
			DecodingMessage, DecodingFromName, DecodingFromAddress,
			DecodingSubject, DecodingEncoding, DecodingBoundary, ProxyHost,
			recipient, td);
		if (td->UseAuth == false) {
			DecodingFromAddress =
				DecodingMacros(td->tHeaderSettings.tFromAddress
				[rand() % td->tHeaderSettings.tCountFromAddress],
				DecodingMessage, DecodingFromName, DecodingFromAddress,
				DecodingSubject, DecodingEncoding, DecodingBoundary, ProxyHost,
				recipient, td);
		}
		else {
			DecodingFromAddress = DecodingMacros(AuthEmail, DecodingMessage,
				DecodingFromName, DecodingFromAddress, DecodingSubject,
				DecodingEncoding, DecodingBoundary, ProxyHost, recipient, td);
		};
		for (int i = 0; i < 9; i++) {
			DecodingBoundary[0] = DecodingMacros(td->tHeaderSettings.tBoundary,
				DecodingMessage, DecodingFromName, DecodingFromAddress,
				DecodingSubject, DecodingEncoding, DecodingBoundary, ProxyHost,
				recipient, td);
		}
		if (td->CountMessages == 0) {
			DecodingMessage = "";
		}
		else {
			DecodingMessage =
				DecodingMacros(td->Messages[rand() % td->CountMessages],
				DecodingMessage, DecodingFromName, DecodingFromAddress,
				DecodingSubject, DecodingEncoding, DecodingBoundary, ProxyHost,
				recipient, td);
		}
		DecodingHeader = DecodingMacros(td->Headers[rand() % td->CountHeaders],
			DecodingMessage, DecodingFromName, DecodingFromAddress,
			DecodingSubject, DecodingEncoding, DecodingBoundary, ProxyHost,
			recipient, td);
		if (td->UseDKIM == true) {
			DecodingHeader = DKIM(DecodingFromAddress, DecodingHeader) +
				"\r\n" + DecodingHeader;
		};

		while (1) {
			cmd = "";
			tcp->CloseSocket(); // Закрывыем сокс
			tcp->SSLDoShutdown(); // закрываем ssl
			WriteLog(td->IndexCompany, td->nameCompany,
				"Соединяемся с сервером");
			tcp->Connect(smtpHost, smtpPort); // подключаемся к серваку
			if (tcp->LastError > 0)
				break;
			if (ssl == true) {
				WriteLog(td->IndexCompany, td->nameCompany,
					"Поднимаем ssl соединение");
				tcp->SSLDoConnect(); // поднимаем ssl соединение
			}
			if (tcp->LastError > 0)
				break;
			WriteLog(td->IndexCompany, td->nameCompany, "Подключено");
			cmd = tcp->RecvString(td->timeout);
			if (tcp->LastError > 0)
				break;
			WriteLog(td->IndexCompany, td->nameCompany, "Сервер: " + cmd);

			if (td->UseAuth == false) {
				td->indexHeloEhlo = td->heloEhloIndex;
			}

			if (td->indexHeloEhlo > 0) {
				if (td->indexHeloEhlo == 2) {
					cmd = "EHLO " + HeloName;
					WriteLog(td->IndexCompany, td->nameCompany,
						"Клиент: " + cmd);
					tcp->SendString(cmd + CRLF);
					cmd = tcp->RecvPacket(td->timeout);
					if (tcp->LastError > 0)
						break;
					if (SMTPResultDecode(cmd) != 250)
						break;
					WriteLog(td->IndexCompany, td->nameCompany,
						"Сервер: " + cmd);
				}
				if (td->indexHeloEhlo == 1) {
					cmd = "HELO " + HeloName;
					WriteLog(td->IndexCompany, td->nameCompany,
						"Клиент: " + cmd);
					tcp->SendString(cmd + CRLF);
					cmd = tcp->RecvString(td->timeout);
					if (tcp->LastError > 0)
						break;
					if (SMTPResultDecode(cmd) != 250)
						break;
					WriteLog(td->IndexCompany, td->nameCompany,
						"Сервер: " + cmd);
				}
			}
			if (td->UseAuth == true) {
				// AUTH LOGIN
				cmd = "AUTH LOGIN";
				WriteLog(td->IndexCompany, td->nameCompany, "Клиент: " + cmd);
				tcp->SendString(cmd + CRLF);
				cmd = tcp->RecvString(td->timeout);
				if (tcp->LastError > 0)
					break;
				if (SMTPResultDecode(cmd) != 334)
					break;
				WriteLog(td->IndexCompany, td->nameCompany, "Сервер: " + cmd);
				// LOGIN
				cmd = EncodeBase64(AuthLogin);
				WriteLog(td->IndexCompany, td->nameCompany, "Клиент: " + cmd);
				tcp->SendString(cmd + CRLF);
				cmd = tcp->RecvString(td->timeout);
				if (tcp->LastError > 0)
					break;
				if (SMTPResultDecode(cmd) != 334)
					break;
				WriteLog(td->IndexCompany, td->nameCompany, "Сервер: " + cmd);
				// PASS
				cmd = EncodeBase64(AuthPass);
				WriteLog(td->IndexCompany, td->nameCompany, "Клиент: " + cmd);
				tcp->SendString(cmd + CRLF);
				cmd = tcp->RecvString(td->timeout);
				if (tcp->LastError > 0)
					break;
				if (SMTPResultDecode(cmd) != 235)
					break;
				WriteLog(td->IndexCompany, td->nameCompany, "Сервер: " + cmd);
				// MAIL FROM
				cmd = "MAIL FROM: <" + AuthEmail + "> SIZE=" +
					DecodingHeader.Length();
				WriteLog(td->IndexCompany, td->nameCompany, "Клиент: " + cmd);
				tcp->SendString(cmd + CRLF);
				cmd = tcp->RecvString(td->timeout);
				if (tcp->LastError > 0)
					break;
				if (SMTPResultDecode(cmd) != 250)
					break;
				WriteLog(td->IndexCompany, td->nameCompany, "Сервер: " + cmd);
			}
			else {
				// MAIL FROM
				cmd = "MAIL FROM: <" + DecodingFromAddress + "> SIZE=" +
					DecodingHeader.Length();
				WriteLog(td->IndexCompany, td->nameCompany, "Клиент: " + cmd);
				tcp->SendString(cmd + CRLF);
				cmd = tcp->RecvString(td->timeout);
				if (tcp->LastError > 0)
					break;
				if (SMTPResultDecode(cmd) != 250)
					break;
				WriteLog(td->IndexCompany, td->nameCompany, "Сервер: " + cmd);
			}
			// RCPT TO
			cmd = "RCPT TO: <" + recipientLogin + "@" + recipientDomain + ">";
			WriteLog(td->IndexCompany, td->nameCompany, "Клиент: " + cmd);
			tcp->SendString(cmd + CRLF);
			cmd = tcp->RecvString(td->timeout);
			if (tcp->LastError > 0)
				break;
			if (SMTPResultDecode(cmd) != 250)
				break;
			WriteLog(td->IndexCompany, td->nameCompany, "Сервер: " + cmd);
			// DATA
			cmd = "DATA";
			WriteLog(td->IndexCompany, td->nameCompany, "Клиент: " + cmd);
			tcp->SendString(cmd + CRLF);
			cmd = tcp->RecvString(td->timeout);
			if (tcp->LastError > 0)
				break;
			if (SMTPResultDecode(cmd) != 354)
				break;
			WriteLog(td->IndexCompany, td->nameCompany, "Сервер: " + cmd);
			// заголовок
			cmd = DecodingHeader;
			if (cmd.Length() > 5000) {
				WriteLog(td->IndexCompany, td->nameCompany,
					"Клиент: (длинный заголовок)");
			}
			else {
				WriteLog(td->IndexCompany, td->nameCompany, "Клиент: " + cmd);
			}
			tcp->SendString((cmd) + "\r\n.\r\n");
			cmd = tcp->RecvString(td->timeout);
			if (tcp->LastError > 0)
				break;
			if (SMTPResultDecode(cmd) != 250)
				break;
			WriteLog(td->IndexCompany, td->nameCompany, "Сервер: " + cmd);
			// QUIT
			cmd = "RSET";
			WriteLog(td->IndexCompany, td->nameCompany, "Клиент: " + cmd);
			tcp->SendString(cmd + CRLF);
			cmd = tcp->RecvString(td->timeout);
			if (tcp->LastError > 0)
				break;
			if (SMTPResultDecode(cmd) != 250)
				break;
			WriteLog(td->IndexCompany, td->nameCompany, "Сервер: " + cmd);
			// QUIT
			cmd = "QUIT";
			WriteLog(td->IndexCompany, td->nameCompany, "Клиент: " + cmd);
			tcp->SendString(cmd + CRLF);
			cmd = tcp->RecvString(td->timeout);
			if (tcp->LastError > 0)
				break;
			if (SMTPResultDecode(cmd) != 221)
				break;
			WriteLog(td->IndexCompany, td->nameCompany, "Сервер: " + cmd);
			cmd = "";
			WriteStatus("Отправлено " + MyTimeString(Now().CurrentTime()),
				false, "");

			break;
		}
		if (tcp->LastError > 0) {
			WriteLog(td->IndexCompany, td->nameCompany,
				IntToStr(tcp->LastError) + " " + tcp->LastErrorDesc);
			WriteStatus("Ошибка " + MyTimeString(Now().CurrentTime()), true,
				IntToStr(tcp->LastError) + " " + tcp->LastErrorDesc);
		}
		else {
			if (cmd.Length() > 0) {
				WriteLog(td->IndexCompany, td->nameCompany, "Сервер: " + cmd);
				WriteStatus("Ошибка " + MyTimeString(Now().CurrentTime()), true,
					"Сервер: " + cmd);
			}
			else {
				WriteLog(td->IndexCompany, td->nameCompany,
				"Успешно отправлено");
			}
		}
	}
	catch (System::Sysutils::Exception * ex) {
		WriteLog(td->IndexCompany, td->nameCompany, "Ошибка: " + ex->Message);
		WriteStatus("Ошибка " + MyTimeString(Now().CurrentTime()), true,
			ex->Message);
	}
	catch (...) {
		WriteLog(td->IndexCompany, td->nameCompany, "Ошибка");
		WriteStatus("Ошибка " + MyTimeString(Now().CurrentTime()), false, "");
	}
	try {
		delete tempList;
		delete td;
		delete tcp;
	}
	catch (...) {
		WriteLog(td->IndexCompany, td->nameCompany,
			"Ошибка удаления компонентов");
		WriteStatus("Ошибка " + MyTimeString(Now().CurrentTime()), true,
			"Ошибка удаления компонентов");
	};
	ExitThread(0u);
	return 0;
}

bool CheckStart(int i) {
	// Проверка стоп и паузы
	bool tStart;
	WaitForSingleObject(hMutex[i][1], INFINITE);
	tStart = Form1->StatCompany[i].StartCompany;
	ReleaseMutex(hMutex[i][1]);
	return tStart;
}

int SaveLogs(int i, int c, String name, String t, int index) {
	WaitForSingleObject(hMutex[index][45], INFINITE);
	try{
	AnsiString path = ExtractFileDir(ParamStr(0)) + "\\Categories\\" + name +
		"\\Logs\\" + GeneratedNameLogs[index];
	if (DirectoryExists(ExtractFileDir(ParamStr(0)) + "\\Categories\\" + name +
		"\\Logs", false) == false) {
		CreateDir(ExtractFileDir(ParamStr(0)) + "\\Categories\\" + name +
			"\\Logs");
	}
	int len;
	AnsiString text = IntToStr(i) + "/" + IntToStr(c) + ";" + t + "\n";
	std::ofstream f(path.c_str(), ios::app);
	if (!f) {
		//
	}
	else {
		len = text.Length();
		f.write(text.c_str(), len);
		f.close();
	};
	} catch(...) {
        //
    }
	ReleaseMutex(hMutex[index][45]);
	return 0;
}

DWORD WINAPI MainThread(LPVOID lpParameter) {
	// Переменные
	// SleepEx(20000,false);
	String DecodingMessage;
	String DecodingFromName;
	String DecodingFromAddress;
	String DecodingSubject;
	String DecodingEncoding;
	String DecodingBoundary[9];
	String DecodingHeader;
	String recipient[1000];
	String recipientLogin[1000];
	String recipientName[1000];
	String recipientDomain[1000];
	String AuthLogin;
	String AuthPass;
	String AuthEmail, AuthAccount;
	String HeloName;
	String MailAgent;
	String Proxy, ProxyHost, ProxyPort, ProxyLogin, ProxyPass;
	String smtpHost, smtpPort;
	String temp;
	String cmd;
	bool useEhlo = true;
	bool ssl;
	bool errorConnect = false;
	bool errorSend = false;
	String smtpServer, smtpServerParams[6];
	TStringList *tempList = new TStringList;
	int find;
	int iterationSleep = 1;
	bool sleep;
	int timeSleep;
	int countRecipient;
	int tSucc, tErr;
	int succErr;
	bool findTestUser;
	String LogFrom;
	String LogProxy;
	unsigned short hh1, mm1, ss1, ms1;
	String errorIndex;
	DecodeTime(Now(), hh1, mm1, ss1, ms1);
	srand(hh1 + mm1 + ss1 + ms1);
	ThreadData * td = (ThreadData*)lpParameter;
	TTCPBlockSocket *tcp;
	tcp = new TTCPBlockSocket;
	tcp->SocksTimeout = td->timeout;
	tcp->SetSendTimeout(td->timeout);
	tcp->SetRecvTimeout(td->timeout);
	tcp->SetTimeout(td->timeout);
	tcp->NonBlockMode = false; ;

	TDateTime timeOut;
	// Статистика
	WaitForSingleObject(hMutex[td->IndexCompany][1], INFINITE);
	Form1->StatCompany[td->IndexCompany].statBeginTime = Now();
	// Время начала работы потока
	Form1->StatCompany[td->IndexCompany].statThreadsCount++;
	ReleaseMutex(hMutex[td->IndexCompany][1]);
	while (1) {
		try {
			// "обнуление" переменных
			DecodingMessage = "";
			LogFrom = "";
			LogProxy = "";
			DecodingFromName = "";
			DecodingFromAddress = "";
			DecodingSubject = "";
			DecodingHeader = "";
			AuthLogin = "";
			AuthPass = "";
			AuthEmail = "";
			AuthAccount = "";
			HeloName = "";
			MailAgent = "";
			Proxy = "";
			ProxyHost = "";
			ProxyPort = "";
			ProxyLogin = "";
			ProxyPass = "";
			smtpHost = "";
			smtpPort = "25";
			temp = "";
			cmd = "";
			ssl = false;
			find = 0;
			// countRecipient = 0;
			tSucc = 0;
			tErr = 0;
			// пауза по фильтру
			sleep = false;
			timeSleep = 0;
			errorIndex = "0x001";
			WaitForSingleObject(hMutex[td->IndexCompany][25], INFINITE);
			if (Form1->sleepInThread[td->IndexCompany] == true) {
				sleep = true;
				WriteLog(td->IndexCompany, td->nameCompany,
					"Поток номер " + IntToStr(td->NumberOfThread) +
					" заснул на " + IntToStr
					(Form1->sleepInThreadTime[td->IndexCompany]) + " минут...");
				timeSleep = Form1->sleepInThreadTime[td->IndexCompany];
			};
			ReleaseMutex(hMutex[td->IndexCompany][25]);
			errorIndex = "0x002";
			if (sleep == true) {
				for (int g = 0; g < timeSleep * 60; g++) {
					SleepEx(1000, false);
					if (CheckStart(td->IndexCompany) == false)
						break; // проверка на стоп
				};
				WaitForSingleObject(hMutex[td->IndexCompany][25], INFINITE);
				Form1->sleepInThread[td->IndexCompany] = false;
				ReleaseMutex(hMutex[td->IndexCompany][25]);
			};
			errorIndex = "0x003";
			// Проверка на сон
			if (td->sleep == true) {
				if (td->sleeped == true) {
					for (int t = 0; t < td->sleepTime * 60; t++) {
						SleepEx(1000, false);
						if (CheckStart(td->IndexCompany) == false)
							break; // проверка на стоп
					}
					td->sleeped == false;
				}
			}
			errorIndex = "0x004";
			if (CheckStart(td->IndexCompany) == false)
				break; // проверка на стоп
			// Получатели
			if (errorConnect == false) {
				countRecipient =
					td->TOBCCOt + rand() % (td->TOBCCDo - td->TOBCCOt + 1);
				td->recipients = "";
				WaitForSingleObject(hMutex[td->IndexCompany][9], INFINITE);
				for (int i = 0; i < countRecipient; i++) {
					recipient[i] = GetRecipient(td->IndexCompany);
					td->recipients += recipient[i] + ", ";
				}
				ReleaseMutex(hMutex[td->IndexCompany][9]);
				errorIndex = "0x005";
				td->recipients.Delete(td->recipients.Length() - 1, 2);
				if (recipient[countRecipient - 1].Length() == 0) {
					break;
				}
				// Стастистика
				WaitForSingleObject(hMutex[td->IndexCompany][1], INFINITE);
				Form1->StatCompany[td->IndexCompany].statSelect +=
					countRecipient;
				ReleaseMutex(hMutex[td->IndexCompany][1]);
				errorIndex = "0x006";
				// Сохранение отправленных
				WaitForSingleObject(hMutex[td->IndexCompany][11], INFINITE);
				for (int i = 0; i < countRecipient; i++) {
					temp = recipient[i];
					if (td->sendTestUser == true) {
						findTestUser = false;
						for (int g = 0; g < td->countTestUser; g++) {
							if (temp.Compare(td->testUsers[g]) == 0) {
								findTestUser = true;
								break;
							};
						};
						if (findTestUser == false) {
							Form1->SaveSendedList[td->IndexCompany]->Append
								(recipient[i]);
						};
					}
					else {
						Form1->SaveSendedList[td->IndexCompany]->Append
							(recipient[i]);
					};
				};
				ReleaseMutex(hMutex[td->IndexCompany][11]);
				errorIndex = "0x007";
				//
			}
			errorConnect = true;
			tcp->SocksResolver = td->socksResolver;

			errorIndex = "0x008";
			// расчлененка прокси
			for (int i = 0; i < countRecipient; i++) {
				DecodeRecipient(recipient[i], recipientLogin[i],
					recipientDomain[i], recipientName[i]);
				// расчлененка получателя
			}
			errorIndex = "0x009";
			td->tHeaderSettings.tRecipientName = recipientName[0];
			// Дальше пригодится имя в макросах
			if (td->UseProxy == true) {
				Proxy = GetProxy(td->ProxyRandom, td->IndexCompany);
				errorIndex = "0x010";
				// выбираем прокси
				DecodeProxy(Proxy, ProxyHost, ProxyPort, ProxyLogin, ProxyPass);
				errorIndex = "0x011";
				tcp->SocksIP = ProxyHost;
				tcp->SocksPort = ProxyPort;
				tcp->SocksUsername = ProxyLogin;
				tcp->SocksPassword = ProxyPass;
				tcp->SocksTimeout = td->timeout;
				LogProxy = ProxyHost + ":" + ProxyPort;
				if (ProxyLogin.Length() > 0)
					LogProxy += ":" + ProxyLogin;
				if (ProxyPass.Length() > 0)
					LogProxy += ":" + ProxyPass;
			}
			else {
				LogProxy = "не используется";
			}
			errorIndex = "0x012";
			if (td->UseAuth == true) {
				AuthAccount = GetAuthAccount(td->AuthRandom, td->IndexCompany);
				if (AuthAccount.Length() == 0) {
					WriteLog(td->IndexCompany, td->nameCompany,
						"Кончились аккаунты");
					break;
				}
				errorIndex = "0x013";
				// Выбираем аккаунт
				AuthAccount = DecodingMacros(AuthAccount, "", "", "", "", "",
					DecodingBoundary, "", "", td); // Юзаем макросы если есть
				errorIndex = "0x014";
				DecodeAuthAccount(AuthAccount, AuthLogin, AuthPass, AuthEmail);
				// расчлененка аккаунта
				if (AuthEmail.Length() == 0)
					AuthEmail = AuthLogin;
				smtpHost = "smtp." + GetDomain(AuthLogin);
				errorIndex = "0x015";
				for (int y = 0; y < td->smtpServersCount; y++) {
					smtpServer = td->smtpServers[y];
					for (int t = 0; t < 6; t++) {
						find = smtpServer.Pos(";");
						smtpServerParams[t] = smtpServer.SubString(1, find - 1);
						smtpServer.Delete(1, find);
					};
					if (GetDomain(AuthLogin).Compare(smtpServerParams[0]) == 0)
					{
						smtpHost = smtpServerParams[1];
						smtpPort = smtpServerParams[2];
						if (smtpServerParams[3].Compare("Да") == 0) {
							ssl = true;
						}
						else {
							ssl = false;
						}
						if (smtpServerParams[4].Compare("Да") == 0) {
							find = AuthLogin.Pos("@");
							AuthLogin = AuthLogin.SubString(1, find - 1);
						};
						if (smtpServerParams[5].Compare("HELO") == 0) {
							td->indexHeloEhlo = 1;
						};
						if (smtpServerParams[5].Compare("EHLO") == 0) {
							td->indexHeloEhlo = 2;
						};
						break;
					};
				}
				errorIndex = "0x016";
			}
			else {
				if (td->Autodetected == true) {
					smtpHost = AutoDetected(recipientDomain[0]);
					// автоопределение mx сервера по домену
				}
				if (smtpHost.Length() == 0) {
					smtpHost = td->SelectMx;
				}
			}
			errorIndex = "0x017";
			// Расшифровываем макросы
			HeloName = DecodingMacros(td->HeloNameStatic, DecodingMessage,
				DecodingFromName, DecodingFromAddress, DecodingSubject,
				DecodingEncoding, DecodingBoundary, ProxyHost,
				recipient[0], td);
			errorIndex = "0x018";
			DecodingFromName =
				DecodingMacros(td->tHeaderSettings.tFromName
				[rand() % td->tHeaderSettings.tCountFromName], DecodingMessage,
				DecodingFromName, DecodingFromAddress, DecodingSubject,
				DecodingEncoding, DecodingBoundary, ProxyHost,
				recipient[0], td);
			errorIndex = "0x019";
			DecodingSubject =
				DecodingMacros(td->tHeaderSettings.tSubject
				[rand() % td->tHeaderSettings.tCountSubject], DecodingMessage,
				DecodingFromName, DecodingFromAddress, DecodingSubject,
				DecodingEncoding, DecodingBoundary, ProxyHost,
				recipient[0], td);
			DecodingEncoding =
				DecodingMacros(td->tHeaderSettings.tEncodingList->operator[]
				(rand() % td->tHeaderSettings.tEncodingList->Count),
				DecodingMessage, DecodingFromName, DecodingFromAddress,
				DecodingSubject, DecodingEncoding, DecodingBoundary, ProxyHost,
				recipient[0], td);
			errorIndex = "0x020";
			if (td->UseAuth == false) {
				DecodingFromAddress =
					DecodingMacros(td->tHeaderSettings.tFromAddress
					[rand() % td->tHeaderSettings.tCountFromAddress],
					DecodingMessage, DecodingFromName, DecodingFromAddress,
					DecodingSubject, DecodingEncoding, DecodingBoundary,
					ProxyHost, recipient[0], td);
			}
			else {
				DecodingFromAddress = DecodingMacros(AuthEmail, DecodingMessage,
					DecodingFromName, DecodingFromAddress, DecodingSubject,
					DecodingEncoding, DecodingBoundary, ProxyHost,
					recipient[0], td);
			};
			errorIndex = "0x021";
			for (int k = 0; k < 9; k++) {
				DecodingBoundary[k] =
					DecodingMacros(td->tHeaderSettings.tBoundary,
					DecodingMessage, DecodingFromName, DecodingFromAddress,
					DecodingSubject, DecodingEncoding, DecodingBoundary,
					ProxyHost, recipient[0], td);
			}
			errorIndex = "0x022";
			if (td->CountMessages == 0) {
				DecodingMessage = "";
			}
			else {
				DecodingMessage =
					DecodingMacros(td->Messages[rand() % td->CountMessages],
					DecodingMessage, DecodingFromName, DecodingFromAddress,
					DecodingSubject, DecodingEncoding, DecodingBoundary,
					ProxyHost, recipient[0], td);
			}
			errorIndex = "0x023";
			DecodingHeader =
				DecodingMacros(td->Headers[rand() % td->CountHeaders],
				DecodingMessage, DecodingFromName, DecodingFromAddress,
				DecodingSubject, DecodingEncoding, DecodingBoundary, ProxyHost,
				recipient[0], td);
			if (td->UseDKIM == true) {
				DecodingHeader = DKIM(DecodingFromAddress, DecodingHeader) +
					"\r\n" + DecodingHeader;
			};
			errorIndex = "0x024";
			errorConnect = false;
			errorSend = false;
			// SleepEx(1000, false);
			errorIndex = "0x025";
			while (1) {
				if (CheckStart(td->IndexCompany) == false)
					break; // проверка на стоп
				errorConnect = true;
				errorSend = true;

				// errorConnect = false;
				// errorSend = false;
				// SleepEx(1000,false);

				tcp->CloseSocket(); // Закрывыем сокс
				tcp->SSLDoShutdown(); // закрываем ssl

				tcp->Connect(smtpHost, smtpPort); // подключаемся к серваку
				if (tcp->LastError > 0)
					break;
				if (ssl == true) {
					tcp->SSLDoConnect(); // поднимаем ssl соединение
					if (tcp->LastError > 0)
						break;
				}
				else {
					//
				}
				errorIndex = "0x026";

				errorConnect = false;
				cmd = tcp->RecvString(td->timeout);
				if (tcp->LastError > 0)
					break;
				if (td->UseAuth == false) {
					td->indexHeloEhlo = td->heloEhloIndex;
				}
				errorIndex = "0x027";
				timeOut = Now().CurrentTime();
				if (td->indexHeloEhlo > 0) {
					if (td->indexHeloEhlo == 2) {
						cmd = "EHLO " + HeloName;
						tcp->SendString(cmd + CRLF);
						cmd = tcp->RecvPacket(td->timeout);
						if (tcp->LastError > 0)
							break;
						if (SMTPResultDecode(cmd) != 250)
							break;

					}
					if (td->indexHeloEhlo == 1) {
						cmd = "HELO " + HeloName;
						tcp->SendString(cmd + CRLF);
						cmd = tcp->RecvString(td->timeout);
						if (tcp->LastError > 0)
							break;
						if (SMTPResultDecode(cmd) != 250)
							break;

					}
				}
				errorIndex = "0x028";
				if (td->UseAuth == true) {
					// AUTH LOGIN
					cmd = "AUTH LOGIN";
					tcp->SendString(cmd + CRLF);
					cmd = tcp->RecvString(td->timeout);
					if (tcp->LastError > 0)
						break;
					if (SMTPResultDecode(cmd) != 334)
						break;
					// LOGIN
					cmd = EncodeBase64(AuthLogin);
					tcp->SendString(cmd + CRLF);
					cmd = tcp->RecvString(td->timeout);
					if (tcp->LastError > 0)
						break;
					if (SMTPResultDecode(cmd) != 334)
						break;
					// PASS
					cmd = EncodeBase64(AuthPass);
					tcp->SendString(cmd + CRLF);
					cmd = tcp->RecvString(td->timeout);
					if (tcp->LastError > 0)
						break;
					if (SMTPResultDecode(cmd) != 235)
						break;
					// MAIL FROM
					cmd = "MAIL FROM: <" + DecodingFromAddress + "> SIZE=" +
						DecodingHeader.Length();
					tcp->SendString(cmd + CRLF);
					cmd = tcp->RecvString(td->timeout);
					if (tcp->LastError > 0)
						break;
					if (SMTPResultDecode(cmd) != 250)
						break;
				}
				else {
					// MAIL FROM
					cmd = "MAIL FROM: <" + DecodingFromAddress + "> SIZE=" +
						DecodingHeader.Length();
					tcp->SendString(cmd + CRLF);
					cmd = tcp->RecvString(td->timeout);
					if (tcp->LastError > 0)
						break;
					if (SMTPResultDecode(cmd) != 250)
						break;
				}
				errorIndex = "0x029";
				// RCPT TO
				for (int i = 0; i < countRecipient; i++) {
					cmd = "RCPT TO: <" + recipientLogin[i] + "@" +
						recipientDomain[i] + ">";
					tcp->SendString(cmd + CRLF);
					cmd = tcp->RecvString(td->timeout);
					if (tcp->LastError > 0)
						break;
					if (SMTPResultDecode(cmd) != 250) {
						WriteLog(td->IndexCompany, td->nameCompany,
							"Сервер: " + cmd);
						tErr++;
						bool findTestUser = false;
						if (td->sendTestUser == true) {
							temp = recipient[i];
							find = temp.Pos(";");
							for (int g = 0; g < td->countTestUser; g++) {
								if (temp.Compare(td->testUsers[g]) == 0) {
									findTestUser = true;
									break;
								};
							};
						};
						if (findTestUser == false) {
							WaitForSingleObject(hMutex[td->IndexCompany][12],
								INFINITE);
							SendError(cmd, td->FilterText, td->CountFiltes,
								td->CountInFilter, td->FiltersName,
								td->FilterOptions, DecodingHeader, smtpHost,
								ProxyHost, ProxyPort, recipient[i], td->Path,
								td->tCheckLang, td->IndexCompany,
								countRecipient, AuthLogin, AuthPass, AuthEmail);
							ReleaseMutex(hMutex[td->IndexCompany][12]);
							SaveLogs(td->NumberOfThread, td->ThreadsCount,
								td->nameCompany,
								MyTimeString(Now().CurrentTime()) + ";" +
								DecodingFromAddress + ";" + recipientLogin[i] +
								"@" + recipientDomain[i] + ";" + LogProxy +
								";" + cmd, td->IndexCompany);
							recipient[i] = "";
						};

					}
				}
				errorIndex = "0x030";
				// DATA
				cmd = "DATA";
				tcp->SendString(cmd + CRLF);
				cmd = tcp->RecvString(td->timeout);
				if (tcp->LastError > 0)
					break;
				if (SMTPResultDecode(cmd) != 354)
					break;
				// заголовок
				errorIndex = "0x031";
				cmd = DecodingHeader;
				tcp->SendString(cmd + CRLF + "." + CRLF);
				cmd = tcp->RecvString(td->timeout);
				if (tcp->LastError > 0)
					break;
				if (SMTPResultDecode(cmd) != 250)
					break;
				errorSend = false;
				// QUIT
				errorIndex = "0x032";
				cmd = "QUIT";
				tcp->SendString(cmd + CRLF);
				cmd = tcp->RecvString(td->timeout);
				if (tcp->LastError > 0)
					break;
				if (SMTPResultDecode(cmd) != 221)
					break;
				cmd = "";
				break;
			}
			if (tcp->LastError > 0) {
				WriteLog(td->IndexCompany, td->nameCompany,
					IntToStr(tcp->LastError) + " " + tcp->LastErrorDesc);
			}
			else {
				if (cmd.Length() > 0) {
					WriteLog(td->IndexCompany, td->nameCompany,
					"Сервер: " + cmd);
				}
				else {
				}
			}
			errorIndex = "0x033";
			if (errorConnect == false) {
				if (errorSend == true) {
					tSucc = 0;
					tErr = countRecipient;
					// Фильтр
					for (int a = 0; a < countRecipient; a++) {
						if (recipient[a].Length() > 0) {
							bool findTestUser = false;
							if (td->sendTestUser == true) {
								temp = recipient[a];
								find = temp.Pos(";");
								for (int g = 0; g < td->countTestUser; g++) {
									if (temp.Compare(td->testUsers[g]) == 0) {
										findTestUser = true;
										break;
									};
								};
							};
							if (findTestUser == false) {
								WaitForSingleObject(hMutex[td->IndexCompany]
									[12], INFINITE);
								SendError(cmd, td->FilterText, td->CountFiltes,
									td->CountInFilter, td->FiltersName,
									td->FilterOptions, DecodingHeader, smtpHost,
									ProxyHost, ProxyPort, recipient[a],
									td->Path, td->tCheckLang, td->IndexCompany,
									countRecipient, AuthLogin, AuthPass,
									AuthEmail);
								ReleaseMutex(hMutex[td->IndexCompany][12]);
							};
						}
					}
					SaveLogs(td->NumberOfThread, td->ThreadsCount,
						td->nameCompany, MyTimeString(Now().CurrentTime()) +
						";" + DecodingFromAddress + ";" + recipientLogin[0] +
						"@" + recipientDomain[0] + ";" + LogProxy + ";" + cmd,
						td->IndexCompany);
				}
				else {
					tSucc = countRecipient - tErr;
					SaveLogs(td->NumberOfThread, td->ThreadsCount,
						td->nameCompany, MyTimeString(Now().CurrentTime()) +
						";" + DecodingFromAddress + ";" + recipientLogin[0] +
						"@" + recipientDomain[0] + ";" + LogProxy +
						";успешно отправлено", td->IndexCompany);
				}
			}
			else {
				continue;
			}
			errorIndex = "0x034";
		}
		catch (System::Sysutils::Exception * ex) {
			if (CheckStart(td->IndexCompany) == false)
				break; // проверка на стоп
			WriteLog(td->IndexCompany, td->nameCompany, ex->Message);
			SaveLogs(td->NumberOfThread, td->ThreadsCount, td->nameCompany,
				MyTimeString(Now().CurrentTime()) + ";" + DecodingFromAddress +
				";" + recipientLogin[0] + "@" + recipientDomain[0] + ";" +
				LogProxy + ";" + ex->Message, td->IndexCompany);
			continue;
		}
		catch (...) {
			if (CheckStart(td->IndexCompany) == false)
				break; // проверка на стоп
			WriteLog(td->IndexCompany, td->nameCompany,
				"Необрабатываемое исключение " + errorIndex);
			SaveLogs(td->NumberOfThread, td->ThreadsCount, td->nameCompany,
				MyTimeString(Now().CurrentTime()) + ";" + DecodingFromAddress +
				";" + recipientLogin[0] + "@" + recipientDomain[0] + ";" +
				LogProxy + ";необрабатываемое исключение " + errorIndex,
				td->IndexCompany);
			continue;
		}
		try {
			timeOut = Now().CurrentTime() - timeOut;
			unsigned short hh, mm, ss, ms;
			ms = 0;
			DecodeTime(timeOut, hh, mm, ss, ms);
			ms += ss * 1000 + mm * 60000 + hh * 3600000;
			WaitForSingleObject(hMutex[td->IndexCompany][1], INFINITE);
			try {
				Form1->StatCompany[td->IndexCompany].statSendSuccess += tSucc;
				Form1->StatCompany[td->IndexCompany].statSendError += tErr;

				if (td->sleep == true) {
					if (td->sleepMessage * iterationSleep <=
						Form1->StatCompany[td->IndexCompany].statSendSuccess +
						Form1->StatCompany[td->IndexCompany].statSendError) {
						iterationSleep++;
						td->sleeped = true;
					}
					else {
						td->sleeped = false;
					}
				}
				Form1->StatCompany[td->IndexCompany].TimeOut += ms;
				Form1->StatCompany[td->IndexCompany].statSelect -=
					countRecipient;
			}
			catch (System::Sysutils::Exception * ex) {
				WriteLog(td->IndexCompany, td->nameCompany,
					"Поток номер " + IntToStr(td->NumberOfThread) +
					" ошибка статистики " + ex->Message);
			}
			catch (...) {
				WriteLog(td->IndexCompany, td->nameCompany,
					"Поток номер " + IntToStr(td->NumberOfThread) +
					" ошибка статистики");
			}
			ReleaseMutex(hMutex[td->IndexCompany][1]);
			WaitForSingleObject(hMutex[td->IndexCompany][13], INFINITE);
			try {
				Form1->IncrementAllTime[td->IndexCompany] += tSucc;
			}
			catch (System::Sysutils::Exception * ex) {
				WriteLog(td->IndexCompany, td->nameCompany,
					"Поток номер " + IntToStr(td->NumberOfThread) +
					" ошибка статистики " + ex->Message);
			}
			catch (...) {
				WriteLog(td->IndexCompany, td->nameCompany,
					"Поток номер " + IntToStr(td->NumberOfThread) +
					" ошибка статистики");
			}
			ReleaseMutex(hMutex[td->IndexCompany][13]);
			// Статистика даты
			WaitForSingleObject(hMutex[td->IndexCompany][8], INFINITE);
			try {
				Form1->MyLittleDateStat[td->IndexCompany].DateSucc =
					Form1->MyLittleDateStat[td->IndexCompany].DateSucc + tSucc;
				Form1->MyLittleDateStat[td->IndexCompany].DateErr =
					Form1->MyLittleDateStat[td->IndexCompany].DateErr + tErr;
			}
			catch (System::Sysutils::Exception * ex) {
				WriteLog(td->IndexCompany, td->nameCompany,
					"Поток номер " + IntToStr(td->NumberOfThread) +
					" ошибка статистики " + ex->Message);
			}
			catch (...) {
				WriteLog(td->IndexCompany, td->nameCompany,
					"Поток номер " + IntToStr(td->NumberOfThread) +
					" ошибка статистики");
			}
			ReleaseMutex(hMutex[td->IndexCompany][8]);
		}
		catch (System::Sysutils::Exception * ex) {
			WriteLog(td->IndexCompany, td->nameCompany,
				"Поток номер " + IntToStr(td->NumberOfThread) +
				" ошибка статистики " + ex->Message);
		}
		catch (...) {
			WriteLog(td->IndexCompany, td->nameCompany,
				"Поток номер " + IntToStr(td->NumberOfThread) +
				" ошибка статистики");
		}
	};
	try {
		WaitForSingleObject(hMutex[td->IndexCompany][1], INFINITE);
		Form1->StatCompany[td->IndexCompany].statThreadsCount--;
		Form1->StatCompany[td->IndexCompany].statEndTime = Now();
		if (Form1->StatCompany[td->IndexCompany].statThreadsCount == 0) {
			Form1->StatCompany[td->IndexCompany].StartCompany = false;
			// удалить

			if (td->sound == true) {
				try {
					PlaySound(AnsiString(ExtractFileDir(ParamStr(0)) +
						"\\Categories\\sound.wav").c_str(), NULL,
						SND_FILENAME | SND_ASYNC);
				}
				catch (...) {
					//
				}
			}
		}
		ReleaseMutex(hMutex[td->IndexCompany][1]);
		delete td;
	}
	catch (...) {
		WriteLog(td->IndexCompany, td->nameCompany,
			"Поток номер " + IntToStr(td->NumberOfThread) +
			" ошибка конечной статистики");
	}
	try {
		delete tempList;
	}
	catch (...) {
		//
	}
	try {
		delete tcp;
	}
	catch (...) {
		//
	}
	ExitThread(0u);
	return 0;
	// И я устал...
	// Окончен бой...
	// Беру портвейн...
	// Иду домой...
}

int CountReconectThread(int full, int select, int number, int count) {
	int i = 0;
	try {
		while (full > select * (number - 1) + i * count * select) {
			i++;
		};
		int p = select - (select * (number - 1) +
			(i + 1) * count * select - full);
		if (p < select) {
			if (p > 0)
				i++;
		};
	}
	catch (...) {
		WaitForSingleObject(hMutex[200][0], INFINITE);
		try {
			Form1->Memo1->Lines->Append("Ошибка в функции CountReconectThread");
		}
		catch (...) {
			//
		}
		ReleaseMutex(hMutex[200][0]);
	}
	return i;
}

String GetProxy(String url) {
	String ret;
	TStringList *temp = new TStringList;
	THTTPSend *http = new THTTPSend;
	if (http->HTTPMethod("GET", url) == true) {
		http->Document->Position = 0;
		temp->LoadFromStream(http->Document);
		ret = temp->Text;
	}
	else {
		ret = "";
	}
	delete temp;
	delete http;
	return ret;
}

int StartBigThread(int company, int index, int count, ThreadData * td) {
	if (index + 1 < count) {
		globalTd[company][index] = td;
	}
	else {
		globalTd[company][index] = td;
		for (int i = 0; i < count; i++) {
			DWORD id;
			HANDLE thread = CreateThread(NULL, 0U, MainThread,
				(LPVOID)globalTd[company][i], THREAD_PRIORITY_NORMAL, &id);
			CloseHandle(thread); // Пока не знаею зачем
		}
	}
	return 0;
}

int StartThread(int i, int h, int countBase, String filters[50][100],
	int countFilters, int countInFilter[50], String filtersName[50],
	String filtersOptions[50], ImageMacros ImgMacros, String proxy,
	DataFromServer Data) {
	try {
		TStringList *temp = new TStringList;
		// Переменные
		ThreadData * td;
		globalTd[i][h] = new ThreadData;
		td = globalTd[i][h];
		if (h == 0) {
			WaitForSingleObject(hMutex[200][44], INFINITE);
			for (int a = 0; a < 1000; a++) {
				Form1->privateKeys[a]->Clear();
			};
			int index = 0;
			TSearchRec Search;
			AnsiString Path = ExtractFileDir(ParamStr(0)) + "\\PrivateKey";
			if (FindFirst(Path + "\\*", faDirectory, Search) == 0) {
				do {
					if (Search.Name == "." || Search.Name == "..")
						continue;
					Form1->privateKeys[index]->LoadFromFile
						(Path + "\\" + Search.Name);
					Form1->privateKeysDomain[index] =
						Search.Name.SubString(1, Search.Name.Length() - 4);
					index++;
				}
				while (FindNext(Search) == 0);
				FindClose(Search);
			};
			ReleaseMutex(hMutex[200][44]);
		};
		if (Form1->ComboBox22->ItemIndex == 0) {
			td->UseAuth = true;
			td->UseProxy = Form1->CheckBox14->Checked;
		}
		else {
			td->UseAuth = false;
			td->UseProxy = true;
		}
		td->sound = Form1->CheckBox4->Checked;
		td->idImageGen1 = Form1->Edit13->Text;
		td->idImageGen2 = Form1->Edit14->Text;
		td->nameImageGen = Form1->Edit40->Text;
		td->indexCutMode = Form1->ComboBox6->ItemIndex;
		td->socksResolver = Form1->CheckBox10->Checked;
		td->sleep = Form1->CheckBox9->Checked;
		if (td->sleep == true) {
			td->sleeped = false;
			td->sleepTime = StrToInt(Form1->Edit7->Text);
			td->sleepMessage = StrToInt(Form1->Edit6->Text);
		}
		td->Img = ImgMacros;
		td->UseDKIM = Form1->CheckBox21->Checked;
		td->heloEhloIndex = Form1->ComboBox5->ItemIndex;
		for (int v = 0; v < 100; v++) {
			td->tHeaderSettings.tSkipUserMacros[v] = 1;
			td->tHeaderSettings.tRandomUserMacros[v] = -1;
		};
		int tempInt;
		td->DynLoadUserMacros = Form1->Ini->ReadBool("Form10",
			"CheckBox1", false);
		// Список smtp серверов
		TStringList *SMTPServers = new TStringList;
		try {
			SMTPServers->LoadFromFile(ExtractFileDir(ParamStr(0)) +
				"\\SMTPServers.txt");
			for (int g = 0; g < SMTPServers->Count; g++) {
				td->smtpServers[g] = SMTPServers->operator[](g);
			};
			td->smtpServersCount = SMTPServers->Count;
		}
		catch (...) {
			SMTPServers->Clear();
			SMTPServers->SaveToFile(ExtractFileDir(ParamStr(0)) +
				"\\SMTPServers.txt");
			td->smtpServersCount = 0;
		}
		delete SMTPServers;

		if (Form1->Ini->ReadBool("Form22", "CheckBox1", false) == true) {
			td->sendTestUser = true;
			td->countTestUser = 0;
			for (int o = 0; o < Form1->ComboBox4->Items->Count; o++) {
				td->testUsers[o] = Form1->ComboBox4->Items->operator[](o);
				td->countTestUser++;
			};
		}
		else {
			td->sendTestUser = false;
		};
		// image
		temp->Clear();
		int countFonts = 0;
		try {
			temp->LoadFromFile(Data.Path + "\\Options\\UsedFonts.txt");
		}
		catch (...) {
			//
		}
		for (int o = 0; o < temp->Count; o++) {
			td->Img.fonts[countFonts] = temp->operator[](o);
			countFonts++;
		};
		td->Img.countFonts = countFonts;

		td->Img.countText = 0;
		try {
			temp->LoadFromFile(Data.Path + "\\Options\\TextParams.txt");
		}
		catch (...) {
			temp->Clear();
		}
		for (int k = 0; k < Form1->CheckListBox8->Items->Count; k++) {
			if (Form1->CheckListBox8->Checked[k] == true) {
				try {
					td->Img.text[td->Img.countText] = temp->operator[](k);
				}
				catch (...) {
					td->Img.text[td->Img.countText] = "";
				}
				td->Img.countText++;
			};
		};

		// Проверка чека писем и хидеров
		temp->Clear();
		tempInt = 0;
		for (int z = 0; z < Form1->CheckListBox1->Items->Count; z++) {
			if (Form1->CheckListBox1->Checked[z] == true) {
				temp->LoadFromFile(Data.Path + "\\Messages\\" +
					Form1->CheckListBox1->Items->operator[](z));
				td->Messages[tempInt] = temp->Text;
				tempInt++;
			};
		};
		td->CountMessages = tempInt;
		for (int g = 0; g < 108; g++) {
			td->tCheckLang[g] = CheckLang[g];
		};
		TIniFile *ini =
			new TIniFile(ExtractFileDir(ParamStr(0)) + "\\Options.ini");
		td->SMSParams.SMSLogin = ini->ReadString("Edit", "41", "");
		td->SMSParams.SMSPass = ini->ReadString("Edit", "42", "");
		td->SMSParams.SMSPhoneNumber = ini->ReadString("Edit", "43", "");
		td->SMSParams.SMSNameSender = ini->ReadString("Edit", "44", "");
		td->SMSParams.SMSParams = ini->ReadString("CompaniesParam",
			Form1->companies[i], "0_0_0_30");
		delete ini;

		td->gifFileOrFolder = Form1->RadioButton5->Checked;
		td->picFileOrFolder = Form1->RadioButton7->Checked;
		td->TOBCCOt = StrToInt(Form1->Edit1->Text); // поменять
		td->TOBCCDo = StrToInt(Form1->Edit2->Text); // Поменять
		if (td->TOBCCDo < td->TOBCCOt)
			td->TOBCCDo = td->TOBCCOt;

		td->nameCompany = Form1->companies[Form1->nowIndexCompany];
		td->MessageOfAllTime = Form1->Ini->ReadInteger("Message", "AllTime", 0);
		temp->Clear();
		tempInt = 0;
		for (int z = 0; z < Form1->CheckListBox2->Items->Count; z++) {
			if (Form1->CheckListBox2->Checked[z] == true) {
				temp->LoadFromFile(Data.Path + "\\Headers\\" +
					Form1->CheckListBox2->Items->operator[](z));
				td->Headers[tempInt] = temp->Text;
				tempInt++;
			};
		};
		td->CountHeaders = tempInt;
		temp->Clear();
		td->CountFullBase = countBase;
		td->Img.pixelFormat = Form1->ComboBox15->ItemIndex;
		// Загружаем пользовательские макросы
		TSearchRec Search;
		td->tHeaderSettings.tUserMacrosCount = 0;
		temp->Clear();
		AnsiString Path = Data.Path + "\\Macros";
		if (FindFirst(Path + "\\*", faDirectory, Search) == 0) {
			do {
				if (Search.Name == "." || Search.Name == "..")
					continue;
				td->tHeaderSettings.tUserMacrosIndex
					[td->tHeaderSettings.tUserMacrosCount] = 0;
				td->tHeaderSettings.tUserMacrosName
					[td->tHeaderSettings.tUserMacrosCount] = Search.Name;
				td->tHeaderSettings.tUserMacrosPath
					[td->tHeaderSettings.tUserMacrosCount] =
					Data.Path + "\\Macros\\" + Search.Name;
				td->tHeaderSettings.tUserMacrosCount++;
			}
			while (FindNext(Search) == 0);
			FindClose(Search);
		};
		delete temp;
		// Загружаем фильтры
		td->CountFiltes = countFilters;

		for (int a = 0; a < countFilters; a++) {
			td->FiltersName[a] = filtersName[a];
			td->CountInFilter[a] = countInFilter[a];
			td->FilterOptions[a] = filtersOptions[a];
			for (int b = 0; b < countInFilter[a]; b++) {
				td->FilterText[a][b] = filters[a][b];
			};
		};
		td->timeout = StrToInt(Form1->Edit39->Text);

		td->HeloNameStatic = Form1->Edit5->Text;
		td->ProxyRandom = Form1->RadioButton1->Checked;
		td->AuthRandom = Form1->RadioButton3->Checked;

		td->Autodetected = Form1->CheckBox12->Checked;

		if (Form1->Test == true) {
			td->CountFullBase = 1;
			td->ThreadsCount = 1;
		}
		else {
			td->ThreadsCount = StrToInt(Form1->Edit8->Text);
		};
		td->SelectMx = Form1->ComboBox13->Items->operator[]
			(Form1->ComboBox13->ItemIndex); // поменять
		// Имя получателя
		if (Form1->CheckBox1->Checked == true) {
			td->tHeaderSettings.tRandomFromName = true;
			td->tHeaderSettings.tCountFromName = Form1->ComboBox1->Items->Count;
			for (int z = 0; z < Form1->ComboBox1->Items->Count; z++) {
				td->tHeaderSettings.tFromName[z] =
					Form1->ComboBox1->Items->operator[](z);
			};
		}
		else {
			td->tHeaderSettings.tRandomFromName = false;
			td->tHeaderSettings.tCountFromName = 1;
			td->tHeaderSettings.tFromName[0] =
				Form1->ComboBox1->Items->operator[]
				(Form1->ComboBox1->ItemIndex);
		};
		// Адрес получателя
		if (Form1->CheckBox2->Checked == true) {
			td->tHeaderSettings.tRandomFromAddress = true;
			td->tHeaderSettings.tCountFromAddress =
				Form1->ComboBox2->Items->Count;
			for (int z = 0; z < Form1->ComboBox2->Items->Count; z++) {
				td->tHeaderSettings.tFromAddress[z] =
					Form1->ComboBox2->Items->operator[](z);
			};
		}
		else {
			td->tHeaderSettings.tRandomFromAddress = false;
			td->tHeaderSettings.tCountFromAddress = 1;
			td->tHeaderSettings.tFromAddress[0] =
				Form1->ComboBox2->Items->operator[]
				(Form1->ComboBox2->ItemIndex);
		};
		// Тема
		if (Form1->CheckBox3->Checked == true) {
			td->tHeaderSettings.tRandomSubject = true;
			td->tHeaderSettings.tCountSubject = Form1->ComboBox3->Items->Count;
			for (int z = 0; z < Form1->ComboBox3->Items->Count; z++) {
				td->tHeaderSettings.tSubject[z] =
					Form1->ComboBox3->Items->operator[](z);
			};
		}
		else {
			td->tHeaderSettings.tRandomSubject = false;
			td->tHeaderSettings.tCountSubject = 1;
			td->tHeaderSettings.tSubject[0] =
				Form1->ComboBox3->Items->operator[]
				(Form1->ComboBox3->ItemIndex);
		};
		// encoding
		try {
			delete td->tHeaderSettings.tEncodingList;
		}
		catch (...) {
			//
		}
		td->tHeaderSettings.tEncodingList = new TStringList;
		if (Form1->CheckBox5->Checked == true) {
			td->tHeaderSettings.tEncodingList->Text =
				Form1->ComboBox7->Items->Text;
		}
		else {
			td->tHeaderSettings.tEncodingList->Text =
				Form1->ComboBox7->Items->operator[]
				(Form1->ComboBox7->ItemIndex);
		}
		// Boundary
		td->tHeaderSettings.tBoundary = Form1->Edit11->Text;
		td->NumberOfThread = h + 1;

		td->Path = Data.Path + "\\";
		td->IndexCompany = i;
		if (Form1->Preview == true) { // Превьюха
			int Encoding;
			if (td->tHeaderSettings.tUseEncodingMessage == true)
				Encoding = td->tHeaderSettings.tEncodingMessage + 1;
			else
				Encoding = 0;
			String DecodingMessage;
			String DecodingFromName;
			String DecodingFromAddress;
			String DecodingSubject;
			String DecodingEncoding;
			String DecodingBoundary[9];
			String DecodingHeader;
			if (td->tHeaderSettings.tCountFromName == 0) {
				DecodingFromName = "";
			}
			else {
				DecodingFromName =
					DecodingMacros(td->tHeaderSettings.tFromName
					[rand() % td->tHeaderSettings.tCountFromName],
					"DecodingMessage", "DecodingFromName",
					"DecodingFromAddress", "DecodingSubject",
					"DecodingEncoding", DecodingBoundary, "127.0.0.1",
					"test@test.ru;Иван Иванов", td);
			}
			if (td->tHeaderSettings.tCountSubject == 0) {
				DecodingSubject = "";
			}
			else {
				DecodingSubject =
					DecodingMacros(td->tHeaderSettings.tSubject
					[rand() % td->tHeaderSettings.tCountSubject],
					"DecodingMessage", DecodingFromName, "DecodingFromAddress",
					"DecodingSubject", "DecodingEncoding", DecodingBoundary,
					"127.0.0.1", "test@test.ru;Иван Иванов", td);
			}
			if (td->tHeaderSettings.tEncodingList->Count == 0) {
				DecodingEncoding = "";
			}
			else {
				DecodingEncoding =
					DecodingMacros(td->tHeaderSettings.tEncodingList->operator[]
					(rand() % td->tHeaderSettings.tEncodingList->Count),
					"DecodingMessage", DecodingFromName, "DecodingFromAddress",
					"DecodingSubject", "DecodingEncoding", DecodingBoundary,
					"127.0.0.1", "test@test.ru;Иван Иванов", td);
			}
			if (td->tHeaderSettings.tCountFromAddress == 0) {
				DecodingFromAddress = "";
			}
			else {
				DecodingFromAddress =
					DecodingMacros(td->tHeaderSettings.tFromAddress
					[rand() % td->tHeaderSettings.tCountFromAddress],
					"DecodingMessage", DecodingFromName, "DecodingFromAddress",
					DecodingSubject, "DecodingEncoding", DecodingBoundary,
					"127.0.0.1", "test@test.ru;Иван Иванов", td);
			}
			for (int tt = 0; tt < 9; tt++) {
				DecodingBoundary[tt] =
					DecodingMacros(td->tHeaderSettings.tBoundary,
					"DecodingMessage", DecodingFromName, DecodingFromAddress,
					DecodingSubject, "DecodingEncoding", DecodingBoundary,
					"127.0.0.1", "test@test.ru;Иван Иванов", td);
			}
			if (td->CountMessages == 0) {
				DecodingMessage = "";
			}
			else {
				DecodingMessage =
					DecodingMacros(td->Messages[rand() % td->CountMessages],
					"DecodingMessage", DecodingFromName, DecodingFromAddress,
					DecodingSubject, "DecodingEncoding", DecodingBoundary,
					"127.0.0.1", "test@test.ru;Иван Иванов", td);
			}
			DecodingHeader =
				DecodingMacros(td->Headers[rand() % td->CountHeaders],
				DecodingMessage, DecodingFromName, DecodingFromAddress,
				DecodingSubject, "DecodingEncoding", DecodingBoundary,
				"127.0.0.1", "test@test.ru;Иван Иванов", td);

			Form9->LoadMessHeader(DecodingMessage, DecodingHeader);
		}
		else {
			DWORD id;
			WaitForSingleObject(hMutex[td->IndexCompany][15], INFINITE);
			try {

				if (Form1->Test == true) {

					Form1->RecipientTest[td->IndexCompany] =
						Form1->ComboBox4->Items->operator[]
						(Form1->ComboBox4->ItemIndex);

					td->testRecipient =
						Form1->ComboBox4->Items->operator[]
						(Form1->ComboBox4->ItemIndex);
					HANDLE thread = CreateThread(NULL, 0U, MainThreadTest,
						(LPVOID)td, THREAD_PRIORITY_NORMAL, &id);
					CloseHandle(thread);
				}
				else {
					StartBigThread(i, h, td->ThreadsCount, td);
				};
			}
			catch (...) {
				WaitForSingleObject(hMutex[200][0], INFINITE);
				try {
					Form1->Memo1->Lines->Append("Ошибка в создании потока");
				}
				catch (...) {
					//
				}
				ReleaseMutex(hMutex[200][0]);
			}
			ReleaseMutex(hMutex[td->IndexCompany][15]);
		};

	}
	catch (...) {
		WaitForSingleObject(hMutex[200][0], INFINITE);
		try {
			Form1->Memo1->Lines->Append("Ошибка в функции StartThread");
		}
		catch (...) {
			//
		}
		ReleaseMutex(hMutex[200][0]);
	}
	return 0;
}

// ---------------------------------------------------------------------------
__fastcall TForm1::TForm1(TComponent* Owner) : TForm(Owner) {
	TDateTime time1 = Now().CurrentTime();
	tableAllBases = new TStringList;
	if (DirectoryExists(ExtractFileDir(ParamStr(0)) + "\\Categories") == false)
	{
		CreateDir(ExtractFileDir(ParamStr(0)) + "\\Categories");
	};
	try {
		tableAllBases->LoadFromFile(ExtractFileDir(ParamStr(0)) +
			"\\Categories\\TableAllBases.txt");
	}
	catch (...) {
		tableAllBases->SaveToFile(ExtractFileDir(ParamStr(0)) +
			"\\Categories\\TableAllBases.txt");
	}
	DateBaseTable->DefaultColWidth = DateBaseTable->Width / 6 - 2;
	DateBaseTable->Cells[0][0] = "Дата";
	DateBaseTable->Cells[1][0] = "Отправлено";
	DateBaseTable->Cells[2][0] = "Ошибки";
	DateBaseTable->Cells[3][0] = "Время";
	DateBaseTable->Cells[4][0] = "Открыто писем";
	DateBaseTable->Cells[5][0] = "Переходов";
	TStringList *SMTPServers = new TStringList;
	try {
		SMTPServers->LoadFromFile(ExtractFileDir(ParamStr(0)) +
			"\\SMTPServers.txt");
		for (int i = 0; i < SMTPServers->Count; i++) {
			SMTPServersArray[i] = SMTPServers->operator[](i);
		};
		SMTPServersArrayCount = SMTPServers->Count;
	}
	catch (...) {
		SMTPServers->SaveToFile(ExtractFileDir(ParamStr(0)) +
			"\\SMTPServers.txt");
		SMTPServersArrayCount = 0;
	}
	delete SMTPServers;
	for (int i = 0; i < 1000; i++) {
		privateKeys[i] = new TStringList;
	};
	invalidAccounts = new TStringList;
	for (int i = 0; i < 200; i++) {
		Logs[i] = new TStringList;
		SaveSendedList[i] = new TStringList;
		FullBase[i] = new TStringList;
		ErrorFilterList[i] = new TStringList;
		proxyList[i] = new TStringList;
		authList[i] = new TStringList;
		StatCompany[i].statThreadsCount = 0;
	};
	srand(time(NULL));

	// Default Russian language strings for UI
	CheckLang[64] = "Имя";
	CheckLang[65] = "Отправлено";
	CheckLang[66] = "Ошибки";
	CheckLang[67] = "Таймаут";
	CheckLang[68] = "В очереди";
	CheckLang[69] = "Потоки";
	CheckLang[70] = "Скорость";
	CheckLang[71] = "Время";
	CheckLang[72] = "Статус";
	CheckLang[73] = "Всего";
	CheckLang[74] = "Прокси";
	CheckLang[75] = "Компания";
	CheckLang[83] = "Готово";
	CheckLang[92] = "Загрузка...";
	CheckLang[98] = "Сохранение";
	CheckLang[101] = "Подготовка";
	CheckLang[107] = "Загрузка баз";

	ini = new TIniFile(ExtractFileDir(ParamStr(0)) + "\\Options.ini");
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton1Click(TObject *Sender) {
	if (PageControl2->Visible == true || Panel30->Visible == true) {
		PageControl2->Visible = false;
		Panel30->Visible = false;
		StringGrid3->Visible = true;
		StringGrid3->RowCount = Form1->countCategories + 1;
		for (int i = 0; i < Form1->countCategories; i++) {
			if (Form1->categories[i].SubString(1, 3).Compare("-+-") != 0) {
				StringGrid3->Cells[0][i + 1] = Form1->categories[i];
			}
			else {
				StringGrid3->Cells[0][i + 1] =
					"Категория: \"" + Form1->categories[i].SubString(4,
					Form1->categories[i].Length() - 3) + "\"";
			};
		};
	}
	else {
		PageControl2->Visible = true;
		StringGrid3->Visible = false;
		Panel30->Visible = false;
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton46Click(TObject *Sender) {
	if (PageControl2->Visible == true || StringGrid3->Visible == true) {
		PageControl2->Visible = false;
		StringGrid3->Visible = false;
		Panel30->Visible = true;
	}
	else {
		PageControl2->Visible = true;
		StringGrid3->Visible = false;
		Panel30->Visible = false;
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton60Click(TObject *Sender) {
	// SMS panel removed
	PageControl2->Visible = true;
	StringGrid3->Visible = false;
	Panel30->Visible = false;
}
// ---------------------------------------------------------------------------

int TForm1::MyDeleteDir(String dir) {
	try {
		SHFILEOPSTRUCT sh;
		sh.hwnd = Form1->Handle;
		sh.wFunc = FO_DELETE;
		sh.pFrom = AnsiString(dir).c_str();
		sh.pTo = NULL;
		sh.fFlags = FOF_NOCONFIRMATION | FOF_SILENT;
		sh.hNameMappings = 0;
		sh.lpszProgressTitle = NULL;

		SHFileOperation(&sh);
	}
	catch (...) {
		WaitForSingleObject(hMutex[200][0], INFINITE);
		try {
			Form1->Memo1->Lines->Append("Ошибка в функции MyDeleteDir");
		}
		catch (...) {
			//
		}
		ReleaseMutex(hMutex[200][0]);
	}
	return 0;
}

int TForm1::MyCopyFiles(String dir1, String dir2) {
	try {
		CreateDir(dir2);
		TSearchRec Search;
		TSearchRec Search1;
		TSearchRec Search2;
		AnsiString Path = dir1;
		if (FindFirst(Path + "\\*", faDirectory, Search) == 0) {
			do {
				if (Search.Name == "." || Search.Name == ".." ||
					Search.Name == "Bases")
					continue;
				if (Search.FindData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
				{
					// Если это папка
					CreateDir(dir2 + "\\" + Search.Name);
					if (FindFirst(Path + "\\" + Search.Name + "\\*",
						faDirectory, Search1) == 0) {
						do {
							if (Search1.Name == "." || Search1.Name == "..")
								continue;
							if (Search1.FindData.dwFileAttributes &
								FILE_ATTRIBUTE_DIRECTORY) {
								// если вторая папка
								CreateDir(dir2 + "\\" + Search.Name + "\\" +
									Search1.Name);
							}
							else {
								CopyFile(AnsiString(dir1 + "\\" + Search.Name +
									"\\" + Search1.Name).c_str(),
									AnsiString(dir2 + "\\" + Search.Name +
									"\\" + Search1.Name).c_str(), 0);
							};
						}
						while (FindNext(Search1) == 0);
					};
				};
			}
			while (FindNext(Search) == 0);
		};
		FindClose(Search2);
		FindClose(Search1);
		FindClose(Search);
		try {
			DeleteFile(dir2 + "\\Options\\DataSend.txt");
		}
		catch (...) {
			//
		}
		TStringList *temp = new TStringList;
		temp->Text = "0";
		temp->SaveToFile(dir2 + "\\Options\\MessagesAllTime.txt");
		delete temp;
	}
	catch (...) {
		WaitForSingleObject(hMutex[200][0], INFINITE);
		try {
			Form1->Memo1->Lines->Append("Ошибка в функции MyCopyFiles");
		}
		catch (...) {
			//
		}
		ReleaseMutex(hMutex[200][0]);
	}
	return 0;
}

int TForm1::DeleteCategories(int i) {
	try {
		String old1;
		for (int a = i; a < countCategories; a++) {
			old1 = categories[a + 1];
			categories[a] = old1;
		};
		countCategories--;
	}
	catch (...) {
		WaitForSingleObject(hMutex[200][0], INFINITE);
		try {
			Form1->Memo1->Lines->Append("Ошибка в функции DeleteCategories");
		}
		catch (...) {
			//
		}
		ReleaseMutex(hMutex[200][0]);
	}
	return 0;
}

int TForm1::InsertCategories(int i, String text) {
	try {
		String old1, old2;
		old1 = categories[i];
		old2 = categories[i + 1];
		categories[i] = text;
		for (int a = i + 1; a < countCategories + 1; a++) {
			categories[a] = old1;
			old1 = old2;
			old2 = categories[a + 1];
		};
		countCategories++;
	}
	catch (...) {
		WaitForSingleObject(hMutex[200][0], INFINITE);
		try {
			Form1->Memo1->Lines->Append("Ошибка в функции InsertCategories");
		}
		catch (...) {
			//
		}
		ReleaseMutex(hMutex[200][0]);
	}
	return 0;
}

int TForm1::SaveCategories() {
	TStringList *temp = new TStringList;
	try {
		for (int i = 0; i < countCategories; i++) {
			temp->Append(categories[i]);
		};
		temp->SaveToFile(ExtractFileDir(ParamStr(0)) +
			"\\Categories\\Categories.txt");
		return 0;
	}
	catch (...) {
		return 1;
	};
	delete temp;
	return 0;
}

int TForm1::LoadCategories() {
	TStringList *temp = new TStringList;
	try {
		temp->LoadFromFile(ExtractFileDir(ParamStr(0)) +
			"\\Categories\\Categories.txt");
		for (int i = 0; i < temp->Count; i++) {
			categories[i] = temp->operator[](i);
		};
		countCategories = temp->Count;
		return 0;
	}
	catch (...) {
		return 1;
	};
	delete temp;
	return 0;
}

int TForm1::LoadFilters(int i) {
	try {
		StringGrid2->RowCount = 1;
		StringGrid2->Cells[0][0] = "";
		StringGrid2->Cells[1][0] = "";
		TSearchRec Search;
		TSearchRec Search1;
		int count;
		AnsiString Path = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
			companies[i] + "\\Filters";
		if (FindFirst(Path + "\\*", faDirectory, Search) == 0) {
			do {
				if (Search.Name == "." || Search.Name == "..")
					continue;
				if (Search.FindData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
				{
					// Если это папка
					//
				}
				else {
					StringGrid2->Cells[0][StringGrid2->RowCount - 1] =
						Search.Name.SubString(1, Search.Name.Length() - 4);
					int countStrings = 0;
					char * path =
						AnsiString(ExtractFileDir(ParamStr(0)) +
						"\\Categories\\" + companies[i] + "\\Filters\\" +
						StringGrid2->Cells[0][StringGrid2->RowCount - 1] +
						"\\Users.txt").c_str();
					std::ifstream f(path, std::ios::in | std::ios::binary);
					std::string s;
					String S;
					if (!f) {
						StringGrid2->Cells[1][StringGrid2->RowCount - 1] = "0";
					}
					else {
						while (getline(f, s)) {
							countStrings++;
						};
						StringGrid2->Cells[1][StringGrid2->RowCount - 1] =
							IntToStr(countStrings);
					};
					StringGrid2->RowCount++;
				};
			}
			while (FindNext(Search) == 0);
			FindClose(Search);
		};

		if (StringGrid2->RowCount > 1)
			StringGrid2->RowCount--;
		StringGrid2->RowCount++;
		StringGrid2->Cells[0][StringGrid2->RowCount - 1] = "Others";
		TStringList *temp = new TStringList;
		try {
			temp->LoadFromFile(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
				Form1->companies[i] + "\\Filters\\Others\\Users.txt");
		}
		catch (...) {
			try {
				temp->SaveToFile(ExtractFileDir(ParamStr(0)) +
					"\\Categories\\" + Form1->companies[i] +
					"\\Filters\\Others\\Users.txt");
			}
			catch (...) {
				CreateDir(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
					Form1->companies[i] + "\\Filters\\Others");
				temp->SaveToFile(ExtractFileDir(ParamStr(0)) +
					"\\Categories\\" + Form1->companies[i] +
					"\\Filters\\Others\\Users.txt");
			}
		}
		StringGrid2->Cells[1][StringGrid2->RowCount - 1] =
			IntToStr(temp->Count);
		delete temp;
	}
	catch (...) {
		WaitForSingleObject(hMutex[200][0], INFINITE);
		try {
			Form1->Memo1->Lines->Append("Ошибка в функции LoadFilters");
		}
		catch (...) {
			//
		}
		ReleaseMutex(hMutex[200][0]);
	}
	return 0;
}

int TForm1::LoadHeaders(int i) {
	String Path = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
		Form1->companies[i] + "\\Headers";
	if (!DirectoryExists(Path)) {
		SynEdit2->OnChange = NULL;
		Form1->CheckListBox2->Clear();
		SynEdit2->OnChange = SynEdit2Change;
		return 0;
	}
	SynEdit2->OnChange = NULL;
	Form1->CheckListBox2->Clear();
	TSearchRec Search;
	if (DirectoryExists(Path)) {
		if (FindFirst(Path + "\\*", faDirectory, Search) == 0) {
			do {
				if (Search.Name == "." || Search.Name == "..")
					continue;
				if (Search.FindData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
					// Если это папка
				}
				else {
					Form1->CheckListBox2->Items->Append(Search.Name);
				}
			}
			while (FindNext(Search) == 0);
			FindClose(Search);
		};
	}
	if (CheckListBox2->Items->Count > 0) {
		if (CheckListBox2->ItemIndex < 0)
			CheckListBox2->ItemIndex = 0;
		SynEdit2->Lines->LoadFromFile(ExtractFileDir(ParamStr(0)) +
			"\\Categories\\" + companies[nowIndexCompany] + "\\Headers\\" +
			CheckListBox2->Items->operator[](CheckListBox2->ItemIndex));
	}
	SynEdit2->OnChange = SynEdit2Change;
	for (int a = 0; a < CheckListBox2->Items->Count; a++) {
		CheckListBox2->Checked[a] =
			Ini->ReadBool("CheckListBox2",
			CheckListBox2->Items->operator[](a), false);
	};
	return 0;
}

int TForm1::LoadMessages(int i) {
	String Path = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
		Form1->companies[i] + "\\Messages";
	if (!DirectoryExists(Path)) {
		SynEdit1->OnChange = NULL;
		Form1->CheckListBox1->Clear();
		SynEdit1->OnChange = SynEdit1Change;
		return 0;
	}
	SynEdit1->OnChange = NULL;
	Form1->CheckListBox1->Clear();
	TSearchRec Search;
	if (DirectoryExists(Path)) {
		if (FindFirst(Path + "\\*", faDirectory, Search) == 0) {
			do {
				if (Search.Name == "." || Search.Name == "..")
					continue;
				if (Search.FindData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
					// Если это папка
				}
				else {
					Form1->CheckListBox1->Items->Append(Search.Name);
				}
			}
			while (FindNext(Search) == 0);
			FindClose(Search);
		};
	}
	if (CheckListBox1->Items->Count > 0) {
		if (CheckListBox1->ItemIndex < 0)
			CheckListBox1->ItemIndex = 0;
		SynEdit1->Lines->LoadFromFile(ExtractFileDir(ParamStr(0)) +
			"\\Categories\\" + companies[nowIndexCompany] + "\\Messages\\" +
			CheckListBox1->Items->operator[](CheckListBox1->ItemIndex));
	}
	SynEdit1->OnChange = SynEdit1Change;
	for (int a = 0; a < CheckListBox1->Items->Count; a++) {
		CheckListBox1->Checked[a] =
			Ini->ReadBool("CheckListBox1",
			CheckListBox1->Items->operator[](a), false);
	};
	return 0;
}

int TForm1::LoadBases(int i) {
	try {
		Form1->StringGrid4->RowCount = 2;
		Form1->StringGrid4->Cells[0][1] = "";
		Form1->StringGrid4->Cells[1][1] = "";
		Form1->StringGrid4->Cells[2][1] = "";
		String Path = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
			Form1->companies[i] + "\\Bases";
		if (DirectoryExists(Path) == false) {
			CreateDir(Path);
		}
		else {
			TSearchRec Search;
			AnsiString Path = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
				Form1->companies[i] + "\\Bases";
			if (FindFirst(Path + "\\*", faDirectory, Search) == 0) {
				do {
					if (Search.Name == "." || Search.Name == ".." ||
						Search.Name == "TempBase.txt")
						continue;
					if (Search.FindData.dwFileAttributes &
						FILE_ATTRIBUTE_DIRECTORY) {
						// Если это папка
						//
					}
					else {
						int countStrings = 0;
						char * path =
							AnsiString(ExtractFileDir(ParamStr(0)) +
							"\\Categories\\" + Form1->companies[i] +
							"\\Bases\\" + Search.Name).c_str();

						Form1->StringGrid4->Cells[0]
							[Form1->StringGrid4->RowCount - 1] =
							Search.Name.SubString(1, Search.Name.Length() - 4);
						try {
							Form1->StringGrid4->Cells[1]
								[Form1->StringGrid4->RowCount - 1] =
								tableInsideCompany[i]->operator[]
								(Form1->StringGrid4->RowCount - 2);
						}
						catch (...) {
							Form1->StringGrid4->Cells[1]
								[Form1->StringGrid4->RowCount - 1] = "";
						}
						FILETIME ftWrite;
						SYSTEMTIME stUTC, stLocal;
						ftWrite = Search.FindData.ftLastWriteTime;
						FileTimeToSystemTime(&ftWrite, &stUTC);
						SystemTimeToTzSpecificLocalTime(NULL, &stUTC, &stLocal);
						String temp;
						if (stLocal.wDay < 10)
							temp += "0";
						temp = stLocal.wDay;
						temp += ".";
						if (stLocal.wMonth < 10)
							temp += "0";
						temp += stLocal.wMonth;
						temp += ".";
						temp += stLocal.wYear;
						temp += " ";
						if (stLocal.wHour < 10)
							temp += "0";
						temp += stLocal.wHour;
						temp += ":";
						if (stLocal.wMinute < 10)
							temp += "0";
						temp += stLocal.wMinute;
						Form1->StringGrid4->Cells[2]
							[Form1->StringGrid4->RowCount - 1] = temp;
						Form1->StringGrid4->RowCount++;
					};
				}
				while (FindNext(Search) == 0);
				FindClose(Search);
				if (Form1->StringGrid4->RowCount > 2)
					Form1->StringGrid4->RowCount--;
			};
		};
	}
	catch (...) {
		WaitForSingleObject(hMutex[200][0], INFINITE);
		try {
			Form1->Memo1->Lines->Append("Ошибка в функции LoadBases");
		}
		catch (...) {
			//
		}
		ReleaseMutex(hMutex[200][0]);
	}
	return 0;
}

int LoadDateBase(int i) {
	WaitForSingleObject(hMutex[i][8], INFINITE);
	try {
		TStringList *cds = new TStringList;
		Form1->DateBaseTable->RowCount = 2;
		Form1->DateBaseTable->Cells[0][1] = "";
		Form1->DateBaseTable->Cells[1][1] = "";
		Form1->DateBaseTable->Cells[2][1] = "";
		Form1->DateBaseTable->Cells[3][1] = "";
		Form1->DateBaseTable->Cells[4][1] = "";
		Form1->DateBaseTable->Cells[5][1] = "";
		if (FileExists(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
			Form1->companies[i] + "\\Options\\DataSend.txt") == true) {
			try {
				cds->LoadFromFile(ExtractFileDir(ParamStr(0)) +
					"\\Categories\\" + Form1->companies[i] +
					"\\Options\\DataSend.txt");
			}
			catch (...) {
				cds->SaveToFile(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
					Form1->companies[i] + "\\Options\\DataSend.txt");
			}
		}
		else {
			cds->SaveToFile(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
				Form1->companies[i] + "\\Options\\DataSend.txt");
		};
		// Form1->ClientDataSet1->IndexFieldNames = "Дата";
		// Form1->ClientDataSet1->FileName = ExtractFileDir(ParamStr(0))
		// + "\\Categories\\" + Form1->companies[i] +
		// "\\Options\\DataSend.cds";
		int count = 0;
		String items[6];
		String data;
		if (cds->Count > 0) {
			for (int ii = 0; ii < cds->Count; ii++) {

				data = cds->operator[](ii);
				for (int h = 0; h < 6; h++) {
					try {
						items[h] = data.SubString(1, data.Pos(";") - 1);
						data.Delete(1, data.Pos(";"));
					}
					catch (...) {
						items[h] = "";
					}
				};
				Form1->DateBaseTable->RowCount++;
				Form1->DateBaseTable->Cells[0][ii + 1] = items[0];
				Form1->DateBaseTable->Cells[1][ii + 1] = items[1];
				Form1->DateBaseTable->Cells[2][ii + 1] = items[2];
				Form1->DateBaseTable->Cells[3][ii + 1] = items[3];
				Form1->DateBaseTable->Cells[4][ii + 1] = items[4];
				Form1->DateBaseTable->Cells[5][ii + 1] = items[5];
			};
			Form1->DateBaseTable->RowCount = cds->Count + 1; // last
		};
		delete cds;

	}
	catch (...) {
		WaitForSingleObject(hMutex[200][0], INFINITE);
		try {
			Form1->Memo1->Lines->Append("Ошибка в функции LoadDateBases");
		}
		catch (...) {
			//
		}
		ReleaseMutex(hMutex[200][0]);
	}
	ReleaseMutex(hMutex[i][8]);
	return 0;
}

int TForm1::LoadVCL(int i) {
	try {
		ComboBox1->Items->LoadFromFile(ExtractFileDir(ParamStr(0)) +
			"\\Categories\\" + companies[i] + "\\Options\\NameSender.txt");
	}
	catch (...) {
		ComboBox1->Items->Clear();
	}
	try {
		ComboBox2->Items->LoadFromFile(ExtractFileDir(ParamStr(0)) +
			"\\Categories\\" + companies[i] + "\\Options\\AddressSender.txt");
	}
	catch (...) {
		ComboBox2->Items->Clear();
	}
	try {
		ComboBox3->Items->LoadFromFile(ExtractFileDir(ParamStr(0)) +
			"\\Categories\\" + companies[i] + "\\Options\\Subject.txt");
	}
	catch (...) {
		ComboBox3->Items->Clear();
	}
	try {
		ComboBox4->Items->LoadFromFile(ExtractFileDir(ParamStr(0)) +
			"\\Categories\\" + companies[i] + "\\Options\\Recipients.txt");
	}
	catch (...) {
		ComboBox4->Items->Clear();
	}
	try {
		ComboBox7->Items->LoadFromFile(ExtractFileDir(ParamStr(0)) +
			"\\Categories\\" + companies[i] + "\\Options\\coding.txt");
	}
	catch (...) {
		ComboBox7->Items->Clear();
	}
	try {
		ComboBox13->Items->LoadFromFile(ExtractFileDir(ParamStr(0)) +
			"\\Categories\\" + companies[i] + "\\Options\\Mxs.txt");
	}
	catch (...) {
		ComboBox13->Items->Clear();
	}
	try {
		if (ComboBox1->Items->Count < 1)
			Ini->WriteInteger("ComboBox", "1", -1);
		else
			ComboBox1->ItemIndex = Ini->ReadInteger("ComboBox", "1", 0);
		if (ComboBox2->Items->Count < 1)
			Ini->WriteInteger("ComboBox", "2", -1);
		else
			ComboBox2->ItemIndex = Ini->ReadInteger("ComboBox", "2", 0);
		if (ComboBox3->Items->Count < 1)
			Ini->WriteInteger("ComboBox", "3", -1);
		else
			ComboBox3->ItemIndex = Ini->ReadInteger("ComboBox", "3", 0);
		if (ComboBox4->Items->Count < 1)
			Ini->WriteInteger("ComboBox", "4", -1);
		else
			ComboBox4->ItemIndex = Ini->ReadInteger("ComboBox", "4", 0);
		if (ComboBox7->Items->Count < 1)
			Ini->WriteInteger("ComboBox", "7", -1);
		else
			ComboBox7->ItemIndex = Ini->ReadInteger("ComboBox", "7", 0);
		if (ComboBox13->Items->Count < 1)
			Ini->WriteInteger("ComboBox", "13", -1);
		else
			ComboBox13->ItemIndex = Ini->ReadInteger("ComboBox", "13", 0);
		CheckBox1->Checked = Ini->ReadBool("CheckBox", "1", false);
		CheckBox2->Checked = Ini->ReadBool("CheckBox", "2", false);
		CheckBox3->Checked = Ini->ReadBool("CheckBox", "3", false);
		CheckBox5->Checked = Ini->ReadBool("CheckBox", "5", false);
		CheckBox9->Checked = Ini->ReadBool("CheckBox", "9", false);
		CheckBox10->Checked = Ini->ReadBool("CheckBox", "10", false);
		CheckBox12->Checked = Ini->ReadBool("CheckBox", "12", false);
		CheckBox14->Checked = Ini->ReadBool("CheckBox", "14", false);
		CheckBox15->Checked = Ini->ReadBool("CheckBox", "15", false);
		CheckBox21->Checked = Ini->ReadBool("CheckBox", "21", false);
		CheckBox24->Checked = Ini->ReadBool("CheckBox", "24", true);
		CheckBox25->Checked = Ini->ReadBool("CheckBox", "25", false);
		WaitForSingleObject(hMutex[i][25], INFINITE);
		Form1->sleepInThreadTime[i] = Ini->ReadInteger("sleep", "InThread", 0);
		Edit64->Text = IntToStr(Form1->sleepInThreadTime[i]);
		ReleaseMutex(hMutex[i][25]);
		LoadMessages(i);
		LoadHeaders(i);
		ComboBox15->ItemIndex = Ini->ReadInteger("ComboBox", "15", 6);
		ComboBox5->ItemIndex = Ini->ReadInteger("ComboBox", "5", 2);
		ComboBox6->ItemIndex = Ini->ReadInteger("ComboBox", "6", 0);
		ComboBox19->ItemIndex = Ini->ReadInteger("ComboBox", "19", 0);
		ComboBox20->ItemIndex = Ini->ReadInteger("ComboBox", "20", 0);
		ComboBox22->ItemIndex = Ini->ReadInteger("ComboBox", "22", 0);
		CheckListBox8->Clear();
		try {
			CheckListBox8->Items->LoadFromFile(ExtractFileDir(ParamStr(0)) +
				"\\Categories\\" + Form1->companies[i] +
				"\\Options\\TextParams.txt");
		}
		catch (...) {
			//
		}
		Edit1->Text = Ini->ReadString("Edit", "1", "1");
		Edit2->Text = Ini->ReadString("Edit", "2", "1");
		Edit5->Text = Ini->ReadString("Edit", "5", "");
		Edit6->Text = Ini->ReadString("Edit", "6", "");
		Edit7->Text = Ini->ReadString("Edit", "7", "");
		Edit8->Text = Ini->ReadString("Edit", "8", "1");
		Edit9->Text = Ini->ReadString("Edit", "9", "");
		Edit10->Text = Ini->ReadString("Edit", "10", "");
		Edit11->Text = Ini->ReadString("Edit", "11",
			"{%RND_ALL(1;1;1;0;0;25-60)%}");
		Edit12->Text = Ini->ReadString("Edit", "12", "");
		Edit13->Text = Ini->ReadString("Edit", "13", "");
		Edit14->Text = Ini->ReadString("Edit", "14", "");
		// Edit17->Text = Ini->ReadString("Edit", "17", "0");
		Edit15->Text = Ini->ReadString("Edit", "15", "");
		Edit18->Text = Ini->ReadString("Edit", "18", "");
		Edit19->Text = Ini->ReadString("Edit", "19", "");
		Edit20->Text = Ini->ReadString("Edit", "20", "");
		Edit21->Text = Ini->ReadString("Edit", "21", "");
		Edit22->Text = Ini->ReadString("Edit", "22", "");
		Edit23->Text = Ini->ReadString("Edit", "23", "");
		Edit24->Text = Ini->ReadString("Edit", "24", "");
		Edit25->Text = Ini->ReadString("Edit", "25", "");
		Edit26->Text = Ini->ReadString("Edit", "26", "");
		Edit27->Text = Ini->ReadString("Edit", "27", "");
		Edit28->Text = Ini->ReadString("Edit", "28", "");
		Edit29->Text = Ini->ReadString("Edit", "29", "");
		Edit30->Text = Ini->ReadString("Edit", "30", "");
		Edit31->Text = Ini->ReadString("Edit", "31", "");
		Edit32->Text = Ini->ReadString("Edit", "32", "");
		Edit33->Text = Ini->ReadString("Edit", "33", "");
		// Edit34->Text = Ini->ReadString("Edit", "34", "");
		// Edit35->Text = Ini->ReadString("Edit", "35", "");
		Edit36->Text = Ini->ReadString("Edit", "36", "");
		Edit37->Text = Ini->ReadString("Edit", "37", "");
		Edit38->Text = Ini->ReadString("Edit", "38", "");
		Edit39->Text = Ini->ReadString("Edit", "39", "40000");
		Edit40->Text = Ini->ReadString("Edit", "40", "");
		Edit46->Text = Ini->ReadString("Edit", "46", "");
		Edit47->Text = Ini->ReadString("Edit", "47", "");
		Edit48->Text = Ini->ReadString("Edit", "48", "");
		Edit49->Text = Ini->ReadString("Edit", "49", "");
		Edit50->Text = Ini->ReadString("Edit", "50", "");
		Edit51->Text = Ini->ReadString("Edit", "51", "");
		Edit52->Text = Ini->ReadString("Edit", "52", "");
		Edit53->Text = Ini->ReadString("Edit", "53", "");
		Edit54->Text = Ini->ReadString("Edit", "54", "");
		Edit55->Text = Ini->ReadString("Edit", "55", "");
		Edit60->Text = Ini->ReadString("Edit", "60", "http://");
		Edit65->Text = Ini->ReadString("Edit", "65", "");
		Edit67->Text = Ini->ReadString("Edit", "67", "");
		Edit68->Text = Ini->ReadString("Edit", "68", "100");
		Edit69->Text = Ini->ReadString("Edit", "69", "100");
		Edit70->Text = Ini->ReadString("Edit", "70", "100");
		Edit71->Text = Ini->ReadString("Edit", "71", "100");

		RichEdit6->Lines->Text = Ini->ReadString("RichEdit", "6", "");

		RadioButton5->Checked = Ini->ReadBool("RadioButton", "5", true);
		if (RadioButton5->Checked == true)
			RadioButton6->Checked = false;
		else
			RadioButton6->Checked = true;

		RadioButton7->Checked = Ini->ReadBool("RadioButton", "7", true);
		if (RadioButton7->Checked == true)
			RadioButton8->Checked = false;
		else
			RadioButton8->Checked = true;

		RadioButton1->Checked = Ini->ReadBool("RadioButton", "1", true);
		if (RadioButton1->Checked == true)
			RadioButton2->Checked = Ini->ReadBool("RadioButton", "2", false);
		else
			RadioButton2->Checked = Ini->ReadBool("RadioButton", "2", true);
		RadioButton3->Checked = Ini->ReadBool("RadioButton", "3", true);
		if (RadioButton3->Checked == true)
			RadioButton4->Checked = Ini->ReadBool("RadioButton", "4", false);
		else
			RadioButton4->Checked = Ini->ReadBool("RadioButton", "4", true);
		RichEdit4->OnChange = NULL;
		RichEdit5->OnChange = NULL;
		try {
			RichEdit4->Lines->LoadFromFile(ExtractFileDir(ParamStr(0)) +
				"\\Categories\\" + companies[i] + "\\Options\\Proxy.txt");
		} catch (...) {
			RichEdit4->Lines->Clear();
		}
		try {
			RichEdit5->Lines->LoadFromFile(ExtractFileDir(ParamStr(0)) +
				"\\Categories\\" + companies[i] + "\\Options\\LoginPass.txt");
		} catch (...) {
			RichEdit5->Lines->Clear();
		}
		RichEdit4->OnChange = RichEdit4Change;
		RichEdit5->OnChange = RichEdit5Change;
		Label12->Caption = "Количество строк: " +
			IntToStr(RichEdit5->Lines->Count);
		Label13->Caption = "Количество строк: " +
			IntToStr(RichEdit4->Lines->Count);
		StringGrid2->ColWidths[0] = Ini->ReadInteger("StringGrid2", "0", 113);
		StringGrid2->ColWidths[1] = Ini->ReadInteger("StringGrid2", "1", 113);

		String clb8 = Ini->ReadString("CheckListBox", "8", "");
		if (clb8.Length() > 0) {
			int index;
			int find = clb8.Pos("_");
			while (find > 0) {
				try {
					index = StrToInt(clb8.SubString(1, find - 1));
				}
				catch (...) {
					index = -1;
				}
				if (index >= 0) {
					if (CheckListBox8->Items->Count > index) {
						CheckListBox8->Checked[index] = true;
					}
				};
				clb8.Delete(1, find);
				find = clb8.Pos("_");
			}
		};
		LoadFilters(i);
		SynEdit1->Clear();
		SynEdit2->Clear();
		if (CheckListBox1->Items->Count > 0) {
			CheckListBox1->ItemIndex = 0;
			CheckListBox1Click(Form1);
		}
		if (CheckListBox2->Items->Count > 0) {
			CheckListBox2->ItemIndex = 0;
			CheckListBox2Click(Form1);
		}

		bool pauseInCompany;
		// WaitForSingleObject(hMutex[3], INFINITE);
		// pauseInCompany = PauseCompany[i];
		// ReleaseMutex(hMutex[3]);
		TStringList *temp = new TStringList;
		try {
			temp->LoadFromFile(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
				Form1->companies[i] + "\\Options\\FilterOptions.txt");
		}
		catch (...) {
			temp->Text = "50";
		}
		try {
			Form1->MaxCountFilters[i] = StrToInt(temp->operator[](0));
		}
		catch (...) {
			Form1->MaxCountFilters[i] = 500;
		}
		delete temp;
		if (nowIndexCompany >= 0) {
			WaitForSingleObject(hMutex[i][1], INFINITE);
			ShowButtons(Form1->StatCompany[i].StartCompany,
				pauseInCompany, i, 0);
			ReleaseMutex(hMutex[i][1]);
		};
		if (ComboBox22->ItemIndex == 0) {
			SpeedButton74->Visible = true;
			Panel12->Height = 65;
			GroupBox5->Visible = true;
			CheckBox14->Visible = true;
		}
		else {
			SpeedButton74->Visible = false;
			Panel12->Height = 33;
			GroupBox5->Visible = false;
			CheckBox14->Visible = false;
		};
		LoadBases(i);
		LoadDateBase(i);
	}
	catch (...) {
		WaitForSingleObject(hMutex[200][0], INFINITE);
		try {
			Form1->Memo1->Lines->Append("Ошибка в функции LoadVCL");
		}
		catch (...) {
			//
		}
		ReleaseMutex(hMutex[200][0]);
	}
	return 0;
}

int TForm1::ClearCategories() {
	try {
		TStringList *temp = new TStringList;
		String dir;
		bool have;
		TSearchRec Search;
		AnsiString Path = ExtractFileDir(ParamStr(0)) + "\\Categories\\";
		if (FindFirst(Path + "*", faDirectory, Search) == 0) {
			do {
				have = false;
				if (Search.Name == "." || Search.Name == "..")
					continue;
				if (Search.FindData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
				{
					// Если это папка
					for (int i = 0; i < countCategories; i++) {
						if (Search.Name.Compare(categories[i]) == 0) {
							have = true;
							break;
						};
					};
					if (have == false) {
						temp->Append(Path + Search.Name);
					};
				};
			}
			while (FindNext(Search) == 0);
		};
		FindClose(Search);
		for (int i = 0; i < temp->Count; i++) {
			// Удаляем каталог
			Form1->MyDeleteDir(temp->operator[](i));
		};
		delete temp;
	}
	catch (...) {
		WaitForSingleObject(hMutex[200][0], INFINITE);
		try {
			Form1->Memo1->Lines->Append("Ошибка в функции ClearCategories");
		}
		catch (...) {
			//
		}
		ReleaseMutex(hMutex[200][0]);
	}
	return 0;
}

int TForm1::LoadListView() {
	try {
		String name;
		TTreeNode* rootNode;
		String temp = "-+-";
		TreeView1->Items->Clear();
		int indexComp = 0;
		for (int i = 0; i < countCategories; i++) {
			if (categories[i].SubString(1, 3).Compare(temp) == 0) {
				indexComp = 0;
				name = categories[i].SubString(4, categories[i].Length() - 3);
				try {
					TreeView1->Items->Add(TreeView1->Items->Item[0], name);
					rootNode = rootNode->getNextSibling();
					// rootNode->ImageIndex=-1;
				}
				catch (...) {
					TreeView1->Items->Add(NULL, name);
					rootNode = TreeView1->Items->GetFirstNode();
					// rootNode->ImageIndex=-1;
				}
			}
			else {
				name = categories[i];
				TreeView1->Items->AddChild(rootNode, name);
				// rootNode->Item[indexComp]->ImageIndex=-1;
				indexComp++;
			};
		};
	}
	catch (...) {
		WaitForSingleObject(hMutex[200][0], INFINITE);
		try {
			Form1->Memo1->Lines->Append("Ошибка в функции LoadListView");
		}
		catch (...) {
			//
		}
		ReleaseMutex(hMutex[200][0]);
	}
	return 0;
}

int TForm1::CreateNewEmptyCompany(String path) // Создаем пустой проект
{
	TStringList *temp = new TStringList;
	CreateDir(path + "Messages\\");
	CreateDir(path + "Options\\");
	CreateDir(path + "Headers\\");
	CreateDir(path + "Macros\\");
	CreateDir(path + "Filters\\");
	CreateDir(path + "Filters\\Invalid user\\");
	CreateDir(path + "Filters\\IP Blocked\\");
	CreateDir(path + "Filters\\Sender rejected\\");
	CreateDir(path + "Filters\\Spam\\");
	CreateDir(path + "Filters\\Timeout\\");
	CreateDir(path + "Filters\\Try again later\\");
	temp->SaveToFile(path + "Messages\\Message1", TEncoding::Unicode);
	temp->SaveToFile(path + "Headers\\Header1", TEncoding::Unicode);
	temp->SaveToFile(path + "Options\\NameSender.txt", TEncoding::Unicode);
	temp->SaveToFile(path + "Options\\AddressSender.txt", TEncoding::Unicode);
	temp->SaveToFile(path + "Options\\Subject.txt", TEncoding::Unicode);
	temp->SaveToFile(path + "Options\\Recipients.txt", TEncoding::Unicode);
	temp->SaveToFile(path + "Options\\Proxy.txt", TEncoding::Unicode);
	temp->SaveToFile(path + "Options\\LoginPass.txt", TEncoding::Unicode);
	temp->SaveToFile(path + "Options\\Charset.txt", TEncoding::Unicode);
	temp->SaveToFile(path + "Options\\Encoding.txt", TEncoding::Unicode);
	temp->SaveToFile(path + "Options\\Type.txt", TEncoding::Unicode);
	for (int i = 0; i < 20; i++) {
		temp->Append(RichEdit3->Lines->operator[](i));
	};
	temp->SaveToFile(path + "Filters\\Invalid user.txt");
	temp->Clear();
	temp->Append("mxs.mail.ru");
	temp->Append("imx1.rambler.ru");
	temp->Append("imx2.rambler.ru");
	temp->Append("mx.yandex.ru");
	temp->SaveToFile(path + "Options\\Mxs.txt");
	temp->Clear();
	for (int i = 28; i < 33; i++) {
		temp->Append(RichEdit3->Lines->operator[](i));
	};
	temp->SaveToFile(path + "Options\\Charset.txt");
	temp->Clear();
	for (int i = 33; i < 37; i++) {
		temp->Append(RichEdit3->Lines->operator[](i));
	};
	temp->SaveToFile(path + "Options\\Encoding.txt");
	temp->Clear();
	for (int i = 37; i < 40; i++) {
		temp->Append(RichEdit3->Lines->operator[](i));
	};
	temp->SaveToFile(path + "Options\\Type.txt");
	temp->Clear();
	temp->SaveToFile(path + "Options\\ImageContent.txt");
	temp->Append(RichEdit3->Lines->operator[](20));
	temp->SaveToFile(path + "Filters\\IP Blocked.txt");
	temp->Clear();
	for (int i = 21; i < 23; i++) {
		temp->Append(RichEdit3->Lines->operator[](i));
	};
	temp->SaveToFile(path + "Filters\\Sender rejected.txt");
	temp->Clear();
	temp->Append(RichEdit3->Lines->operator[](23));
	temp->SaveToFile(path + "Filters\\Spam.txt");
	temp->Clear();
	temp->Append(RichEdit3->Lines->operator[](24));
	temp->SaveToFile(path + "Filters\\Timeout.txt");
	temp->Clear();
	for (int i = 25; i < 28; i++) {
		temp->Append(RichEdit3->Lines->operator[](i));
	};
	temp->SaveToFile(path + "Filters\\Try again later.txt");
	temp->Clear();
	delete temp;
	return 0;
}

int TForm1::ClearCompanies() {
	for (int i = 0; i < 200; i++) {
		companies[i] = NULL;
	};
	countCompanies = 0;
	return 0;
}

int TForm1::CategoriesToCompanies() // Вылавливаем кампании из категорий
{
	String temp1;
	String temp = "-+-";
	String temp2;
	if (nowIndexCompany < 1) {
		temp2 = "";
	}
	else {
		temp2 = companies[nowIndexCompany];
	};
	bool findCompany = false;
	ClearCompanies(); // Очищаем список компаний
	for (int i = 0; i < countCategories; i++) {
		if (categories[i].SubString(1, 3).Compare(temp) != 0) {
			temp1 = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
				categories[i] + "\\";
			if (DirectoryExists(temp1) == false) {
				CreateDir(temp1);
				CreateNewEmptyCompany(temp1);
			};
			companies[countCompanies] = categories[i];
			if (companies[countCompanies].Compare(temp2) == 0)
				findCompany = true;
			countCompanies++;
		};
	};
	if (findCompany == false) {
		nowIndexCompany = -1;
		WaitForSingleObject(hMutex[200][47], INFINITE);
		IndexCompanyLogs = nowIndexCompany;
		ReleaseMutex(hMutex[200][47]);
	}
	return 0;
}

void __fastcall TForm1::RichEdit5Change(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		RichEdit5->Lines->SaveToFile(ExtractFileDir(ParamStr(0)) +
			"\\Categories\\" + companies[nowIndexCompany] +
			"\\Options\\LoginPass.txt");

	}
	Label12->Caption = "Количество строк: " + IntToStr(RichEdit5->Lines->Count);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::RichEdit4Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		RichEdit4->Lines->SaveToFile(ExtractFileDir(ParamStr(0)) +
		"\\Categories\\" + companies[nowIndexCompany] + "\\Options\\Proxy.txt");
	Label13->Caption = "Количество строк: " + IntToStr(RichEdit4->Lines->Count);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::CheckListBox1Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		if (CheckListBox1->ItemIndex >= 0) {
			SynEdit1->OnChange = NULL;
			SynEdit1->Lines->LoadFromFile(ExtractFileDir(ParamStr(0)) +
				"\\Categories\\" + companies[nowIndexCompany] + "\\Messages\\" +
				CheckListBox1->Items->operator[](CheckListBox1->ItemIndex));
			SynEdit1->OnChange = SynEdit1Change;
			Edit3->Text = CheckListBox1->Items->operator[]
				(CheckListBox1->ItemIndex);
		};
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::CheckListBox1ClickCheck(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		for (int i = 0; i < CheckListBox1->Items->Count; i++) {
			Ini->WriteBool("CheckListBox1", CheckListBox1->Items->operator[](i),
				CheckListBox1->Checked[i]);
		};
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::CheckListBox2Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		if (CheckListBox2->ItemIndex >= 0) {
			SynEdit2->OnChange = NULL;
			SynEdit2->Lines->LoadFromFile(ExtractFileDir(ParamStr(0)) +
				"\\Categories\\" + companies[nowIndexCompany] + "\\Headers\\" +
				CheckListBox2->Items->operator[](CheckListBox2->ItemIndex));
			SynEdit2->OnChange = SynEdit2Change;
			Edit4->Text = CheckListBox2->Items->operator[]
				(CheckListBox2->ItemIndex);
		};
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::CheckListBox2ClickCheck(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		for (int i = 0; i < CheckListBox2->Items->Count; i++) {
			Ini->WriteBool("CheckListBox2", CheckListBox2->Items->operator[](i),
				CheckListBox2->Checked[i]);
		};
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::FormCreate(TObject *Sender) {
	Ini = NULL;
	if (!ini)
		ini = new TIniFile(ExtractFileDir(ParamStr(0)) + "\\Options.ini");
	TStringList *change = new TStringList;
	try {
		change->LoadFromFile(ExtractFileDir(ParamStr(0)) + "\\ChangeLog.txt");
	}
	catch (...) {
		change->SaveToFile(ExtractFileDir(ParamStr(0)) + "\\ChangeLog.txt");
	}
	RichEdit1->Lines->Text = "";
	RichEdit1->Lines->Append(change->Text);
	delete change;
	/* globalStats = new TStatistics;
	 for (int i = 0; i < 200; i++) {
	 globalStats->liveThread[i] = 0;
	 globalStats->countThread[i] = 0;
	 globalStats->countBase[i] = 0;
	 globalStats->err[i] = 0;
	 globalStats->succ[i] = 0;
	 globalStats->select[i] = 0;
	 globalStats->timeOut[i] = 0;
	 } */
	N11->Checked = ini->ReadBool("Form1", "N11", true);
	if (N11->Checked == false) {
		N12->Checked = true;
	}
	Form1->Left = ini->ReadInteger("Form1", "X", -1);
	Form1->Top = ini->ReadInteger("Form1", "Y", -1);
	if (Form1->Left < 0)
		Form1->WindowState = wsMaximized;
	else {
		if (Form1->Top < 0)
			Form1->WindowState = wsMaximized;
	};
	Form1->Width = ini->ReadInteger("Form1", "Width", 1024);
	Form1->Height = ini->ReadInteger("Form1", "Height", 768);
	// delete ini;
	TreeView1->HideSelection = false;
	Panel30->Align = alClient;
	PageControl2->Align = alClient;
	StringGrid3->Align = alClient;
	PageControl2->Visible = true;
	StringGrid3->Visible = false;
	for (int a = 0; a < 201; a++) {
		for (int i = 0; i < 60; i++) {
			hMutex[a][i] = CreateMutex(NULL, false, NULL);
		}
	}
	for (int a = 0; a < 200; a++) {
		for (int i = 0; i < 100; i++) {
			MacrosMutex[a][i] = CreateMutex(NULL, false, NULL);
			MacrosMemory[a][i] = new TStringList;
		}
		MemoryPic[a] = new TPicture;
	}
	StringGrid1->Cells[0][0] = "Выбрано";
	StringGrid1->Cells[0][1] = "Успешно";
	StringGrid1->Cells[0][2] = "Ошибка";
	StringGrid1->Cells[0][3] = "% доставки";
	StringGrid1->Cells[0][4] = "Скорость";
	StringGrid1->Cells[0][5] = "Потоки";
	StringGrid1->Cells[0][6] = "Длительность";
	StringGrid1->Cells[0][7] = "Всего";
	StringGrid1->Cells[0][8] = "Timeout";
	StringGrid1->Cells[0][9] = "За все время";
	StringGrid1->Cells[0][10] = "Осталось";
	StringGrid1->Cells[0][11] = "До конца";
	StringGrid3->Cells[0][0] = "Кампании";
	StringGrid3->Cells[1][0] = "Успешно";
	StringGrid3->Cells[2][0] = "Ошибка";
	StringGrid3->Cells[3][0] = "% доставки";
	StringGrid3->Cells[4][0] = "Скорость";
	StringGrid3->Cells[5][0] = "Длительность";
	StringGrid3->Cells[6][0] = "За все время";
	StringGrid3->Cells[7][0] = "Осталось";
	StringGrid3->Cells[8][0] = "Последняя";
	for (int i = 0; i < StringGrid3->ColCount; i++) {
		StringGrid3->ColWidths[i] = ini->ReadInteger("SG3", IntToStr(i), 80);
	}
	String temp1;
	nowIndexCompany = -1;
	WaitForSingleObject(hMutex[200][47], INFINITE);
	IndexCompanyLogs = nowIndexCompany;
	ReleaseMutex(hMutex[200][47]);
	// Грузим категории и компании
	countCategories = 0;
	countCompanies = 0;
	// проверяем наличие папки "Categories"
	temp1 = ExtractFileDir(ParamStr(0)) + "\\Categories\\";
	if (DirectoryExists(temp1) == false)
		CreateDir(temp1);
	if (LoadCategories() == 1) {
		categories[0] = "-+-Категория 1";
		countCategories = 1;
		SaveCategories();
	};
	CategoriesToCompanies();
	// Выводим категории и кмпании на ListView
	LoadListView();
	StringGrid4->DefaultColWidth = (StringGrid4->Width) / 3 - 2;
	StringGrid4->Cells[0][0] = "Базы";
	StringGrid4->Cells[1][0] = "Количество строк";
	StringGrid4->Cells[2][0] = "Дата изменения";
	for (int i = 0; i < 200; i++) {
		FilterOptions[i] = new TStringList;
		tableInsideCompany[i] = new TStringList;
		if (i < Form1->countCompanies) {
			try {
				FilterOptions[i]->LoadFromFile(ExtractFileDir(ParamStr(0)) +
					"\\Categories\\" + companies[i] +
					"\\Options\\FilterOptions.txt");
			}
			catch (...) {
				FilterOptions[i]->SaveToFile(ExtractFileDir(ParamStr(0)) +
					"\\Categories\\" + companies[i] +
					"\\Options\\FilterOptions.txt");
			}
			try {
				tableInsideCompany[i]->LoadFromFile
					(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
					Form1->companies[i] + "\\Options\\TableInsideCompany.txt");
			}
			catch (...) {
				tableInsideCompany[i]->SaveToFile(ExtractFileDir(ParamStr(0)) +
					"\\Categories\\" + Form1->companies[i] +
					"\\Options\\TableInsideCompany.txt");
			}
		};
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::N3Click(TObject *Sender) {
	Form2->Show();
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::N4Click(TObject *Sender) {
	Form3->Show();
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::N5Click(TObject *Sender) {
	Form4->Show();
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::N6Click(TObject *Sender) {
	Form5->Show();
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::TreeView1Edited(TObject *Sender, TTreeNode *Node,
	UnicodeString &S)

{
	bool good = true;
	String name;
	for (int i = 0; i < Form1->countCategories; i++) {
		name = Form1->categories[i];
		if (name.Pos("-+-") > 0)
			name.Delete(1, 3);
		if (name.Compare(S) == 0) {
			good = false;
			break;
		};
	};
	if (good == false) {
		ShowMessage(
			"Наименование кампании не должно совпадать с наименованием других кампаний или категории");
		S = Node->Text;
	}
	else {
		bool comp = false;
		for (int i = 0; i < countCompanies; i++) {
			if (companies[i].Compare(Node->Text) == 0) {
				comp = true;
			};
		};
		if (comp == true) {
			for (int i = 0; i < countCompanies; i++) {
				if (categories[i].Compare(Node->Text) == 0) {
					categories[i] = S;
					break;
				};
			};
			String oldDir = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
				Node->Text;
			String newDir = ExtractFileDir(ParamStr(0)) + "\\Categories\\" + S;
			MoveFile(AnsiString(oldDir).c_str(), AnsiString(newDir).c_str());
			SaveCategories();
			CategoriesToCompanies();
		}
		else {
			for (int i = 0; i < countCategories; i++) {
				if (categories[i].SubString(4, categories[i].Length() - 3)
					.Compare(Node->Text) == 0) {
					categories[i] = "-+-" + S;
					break;
				};
			};
			SaveCategories();
		};
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::TreeView1Click(TObject *Sender) {
	if (!TreeView1->Selected) return;
	for (int i = 0; i < countCompanies; i++) {
		if (companies[i].Compare(TreeView1->Selected->Text) == 0) {
			nowIndexCompany = i;
			WaitForSingleObject(hMutex[200][47], INFINITE);
			IndexCompanyLogs = nowIndexCompany;
			ReleaseMutex(hMutex[200][47]);
			Form1->Caption = "RUSdot Mailer " + companies[i];
			// Ensure company subdirectories exist
			String compDir = ExtractFileDir(ParamStr(0)) + "\\Categories\\" + companies[i];
			if (!DirectoryExists(compDir + "\\Messages")) CreateDir(compDir + "\\Messages");
			if (!DirectoryExists(compDir + "\\Headers")) CreateDir(compDir + "\\Headers");
			if (!DirectoryExists(compDir + "\\Options")) CreateDir(compDir + "\\Options");
			if (!DirectoryExists(compDir + "\\Bases")) CreateDir(compDir + "\\Bases");
			if (!DirectoryExists(compDir + "\\Filters")) CreateDir(compDir + "\\Filters");
			delete Ini;
			Ini = new TIniFile(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
				companies[i] + "\\Options\\Options.ini");
			LoadVCL(i);
			// Memo1->Clear();
			// ReleaseMutex(hMutex[0]);
			break;
		};
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton4Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		Form6->Path = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
			companies[nowIndexCompany] + "\\Options\\NameSender.txt";
		Form6->indexCompany = nowIndexCompany;
		Form6->Caption = "Редактирование имени отправителя";
		Form6->Show();
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton5Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		Form6->Path = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
			companies[nowIndexCompany] + "\\Options\\AddressSender.txt";
		Form6->indexCompany = nowIndexCompany;
		Form6->Caption = "Редактирование адреса отправителя";
		Form6->Show();
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton6Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		Form6->Path = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
			companies[nowIndexCompany] + "\\Options\\Subject.txt";
		Form6->indexCompany = nowIndexCompany;
		Form6->Caption = "Редактирование темы";
		Form6->Show();
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton18Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		Form22->Path = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
			companies[nowIndexCompany] + "\\Options\\Recipients.txt";
		Form22->indexCompany = nowIndexCompany;
		Form22->Show();
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::ComboBox1Select(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteInteger("ComboBox", "1", ComboBox1->ItemIndex);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::ComboBox2Select(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteInteger("ComboBox", "2", ComboBox2->ItemIndex);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::ComboBox3Select(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteInteger("ComboBox", "3", ComboBox3->ItemIndex);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::ComboBox4Select(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteInteger("ComboBox", "4", ComboBox4->ItemIndex);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::CheckBox1Click(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteBool("CheckBox", "1", CheckBox1->Checked);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::CheckBox2Click(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteBool("CheckBox", "2", CheckBox2->Checked);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::CheckBox3Click(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteBool("CheckBox", "3", CheckBox3->Checked);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit1Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "1", Edit1->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit2Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "2", Edit2->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit5Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "5", Edit5->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::RadioButton1Click(TObject *Sender) {
	RadioButton1->Checked = true;
	RadioButton2->Checked = false;
	if (nowIndexCompany >= 0) {
		Ini->WriteBool("RadioButton", "1", true);
		Ini->WriteBool("RadioButton", "2", false);
	}
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::RadioButton2Click(TObject *Sender) {
	RadioButton1->Checked = false;
	RadioButton2->Checked = true;
	if (nowIndexCompany >= 0) {
		Ini->WriteBool("RadioButton", "1", false);
		Ini->WriteBool("RadioButton", "2", true);
	}
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::RadioButton3Click(TObject *Sender) {
	RadioButton3->Checked = true;
	RadioButton4->Checked = false;
	if (nowIndexCompany >= 0) {
		Ini->WriteBool("RadioButton", "3", true);
		Ini->WriteBool("RadioButton", "4", false);
	}
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::RadioButton4Click(TObject *Sender) {
	RadioButton3->Checked = false;
	RadioButton4->Checked = true;
	if (nowIndexCompany >= 0) {
		Ini->WriteBool("RadioButton", "3", false);
		Ini->WriteBool("RadioButton", "4", true);
	}
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton19Click(TObject *Sender) {
	WaitForSingleObject(hMutex[200][48], INFINITE);
	for (int a = 0; a < RichEdit5->Lines->Count; a++) {
		if (invalidAccounts->Text.Pos(RichEdit5->Lines->operator[](a)) > 0) {
			RichEdit5->Lines->Delete(a);
		}
	}
	ReleaseMutex(hMutex[200][48]);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton21Click(TObject *Sender) {
	String initfolder = "Desktop", selected_folder;
	SelectDirectory("Выберите папку", "Desktop", selected_folder,
		TSelectDirExtOpts() << sdNewUI << sdValidateDir << sdShowEdit <<
		sdNewFolder, 0);
	Edit10->Text = selected_folder;
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton20Click(TObject *Sender) {
	String initfolder = "Desktop", selected_folder;
	SelectDirectory("Выберите папку", "Desktop", selected_folder,
		TSelectDirExtOpts() << sdNewUI << sdValidateDir << sdShowEdit <<
		sdNewFolder, 0);
	Edit9->Text = selected_folder;
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit8Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "8", Edit8->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit11Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "11", Edit11->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::StringGrid2MouseUp(TObject *Sender, TMouseButton Button,
	TShiftState Shift, int X, int Y) {
	if (nowIndexCompany >= 0) {
		Ini->WriteInteger("StringGrid2", "0", StringGrid2->ColWidths[0]);
		Ini->WriteInteger("StringGrid2", "1", StringGrid2->ColWidths[1]);
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton27Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		if (StringGrid2->Cells[0][StringGrid2->Row].Compare("Others") != 0) {
			String temp = StringGrid2->Cells[0][StringGrid2->Row];
			Form6->Path = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
				companies[nowIndexCompany] + "\\Filters\\" + temp + ".txt";
			Form6->indexCompany = nowIndexCompany;
			Form6->Caption = "Редактирование фильтра " + temp;
			Form6->nameFilter = temp;
			Form6->Show();
		};
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton26Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		Form7->indexCompany = nowIndexCompany;
		Form7->Show();
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton28Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		if (StringGrid2->Cells[0][StringGrid2->Row].Compare("Others") != 0) {
			if (MessageDlg("Вы уверены, что хотите удалить фильтр " +
				StringGrid2->Cells[0][StringGrid2->Row] + "?", mtConfirmation,
				TMsgDlgButtons() << mbYes << mbNo, 0) == mrYes) {
				// Удаляем каталог
				String dir = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
					companies[nowIndexCompany] + "\\Filters\\" +
					StringGrid2->Cells[0][StringGrid2->Row];
				MyDeleteDir(dir);
				DeleteFile(dir + ".txt");
			};
			LoadFilters(nowIndexCompany);
		};
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton29Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		Form8->Path = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
			companies[nowIndexCompany] + "\\Filters\\" +
			StringGrid2->Cells[0][StringGrid2->Row];
		Form8->indexCompany = nowIndexCompany;
		Form8->Show();
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton30Click(TObject *Sender) {
	SaveDialog1->FileName = ExtractFileDir(ParamStr(0)) + "\\Logs.txt";
	SaveDialog1->Execute();
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SaveDialog1CanClose(TObject *Sender, bool &CanClose) {
	WaitForSingleObject(hMutex[200][0], INFINITE);
	Memo1->Lines->SaveToFile(SaveDialog1->FileName);
	ReleaseMutex(hMutex[200][0]);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton31Click(TObject *Sender) {
	WaitForSingleObject(hMutex[200][0], INFINITE);
	Memo1->Clear();
	ReleaseMutex(hMutex[200][0]);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::FormClose(TObject *Sender, TCloseAction &Action) {
	SynEdit1Exit(Form1);
	SynEdit2Exit(Form1);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton12Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		bool good = false;
		for (int t = 0; t < CheckListBox2->Items->Count; t++) {
			if (CheckListBox2->Checked[t] == true) {
				good = true;
				break;
			}
		}
		if (good == false) {
			ShowMessage("Не выделен ни один заголовок");
		}
		else {
			TreeView1->Enabled = false;
			int indexCompany = nowIndexCompany;
			DataFromServer Data;
			Data.Path = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
				Form1->companies[indexCompany];
			ImageMacros tempImg;
			Preview = false;
			Test = true;
			int countThread;
			String error = "";
			error = Check();
			int countBase = 0;
			int countFilters = 0;
			int countInFilter[50];
			String filtersName[50];
			String filtersOptions[50];
			// загрузка пользовательских макросов
			if (Ini->ReadBool("Form10", "CheckBox1", false) == true) {
				// MacrosMemory
				// Загружаем пользовательские макросы
				TSearchRec Search;
				AnsiString Path = Data.Path + "\\Macros";
				int indexMacros = 0;
				if (FindFirst(Path + "\\*", faDirectory, Search) == 0) {
					do {
						if (Search.Name == "." || Search.Name == "..")
							continue;
						try {
							MacrosMemory[indexCompany][indexMacros++]
								->LoadFromFile
								(Data.Path + "\\Macros\\" + Search.Name);
						}
						catch (...) {
							//
						}
					}
					while (FindNext(Search) == 0);
					FindClose(Search);
				};
			}
			if (indexCompany >= 0) {
				try { // грузим картинку
					TStringList *temp = new TStringList;
					int findImg = 0;
					for (int i = 0; i < CheckListBox2->Count; i++) {
						if (CheckListBox2->Checked[i] == true) {
							temp->LoadFromFile(ExtractFileDir(ParamStr(0)) +
								"\\Categories\\" + companies[indexCompany] +
								"\\Headers\\" +
								CheckListBox2->Items->operator[](i));
							findImg = temp->Text.Pos("{%IMAGE%}");
							if (findImg > 0)
								break;
							findImg = temp->Text.Pos("{%GIF%}");
							if (findImg > 0)
								break;
						};
					};
					delete temp;
					if (findImg > 0) {
						// проверка:
						if (Edit15->Text.Length() < 0) {
							error += "Не выбрана картинка\n";
						}
						else {
							try {
								tempImg.PatternWidthOt = StrToInt(Edit19->Text);
								tempImg.PatternWidthDo = StrToInt(Edit20->Text);
								tempImg.PatternHeightOt =
									StrToInt(Edit21->Text);
								tempImg.PatternHeightDo =
									StrToInt(Edit22->Text);
								tempImg.ImageWidthOt = StrToInt(Edit23->Text);
								tempImg.ImageWidthDo = StrToInt(Edit24->Text);
								tempImg.MoveXOt = StrToInt(Edit25->Text);
								tempImg.MoveXDo = StrToInt(Edit26->Text);
								tempImg.MoveYOt = StrToInt(Edit27->Text);
								tempImg.MoveYDo = StrToInt(Edit28->Text);
								tempImg.CompressOt = StrToInt(Edit29->Text);
								tempImg.CompressDo = StrToInt(Edit30->Text);
								tempImg.CutOt = StrToInt(Edit31->Text);
								tempImg.CutDo = StrToInt(Edit32->Text);
							}
							catch (...) {
								error += "Неверно указаны параметры нарезки\n";
							}
							tempImg.GIFFrom = StrToInt(Edit68->Text);
							tempImg.GIFDo = StrToInt(Edit69->Text);
							tempImg.GIFLink = Edit67->Text;
							if (RadioButton5->Checked == true) {
								tempImg.GIFPath = Edit65->Text;
								WaitForSingleObject(hMutex[indexCompany][51],
									INFINITE);
								MemoryPic[indexCompany]->LoadFromFile
									(tempImg.GIFPath);
								ReleaseMutex(hMutex[indexCompany][51]);
							}
							else {
								tempImg.GIFPath = Edit9->Text;
							}
							tempImg.GIFCompressFrom = StrToInt(Edit70->Text);
							tempImg.GIFCompressDo = StrToInt(Edit71->Text);
							if (RadioButton7->Checked == true) {
								tempImg.Pic = Edit15->Text;
								WaitForSingleObject(hMutex[indexCompany][4],
									INFINITE);
								MemoryPic[indexCompany]->LoadFromFile
									(tempImg.Pic);
								ReleaseMutex(hMutex[indexCompany][4]);
							}
							else {
								tempImg.Pic = Edit10->Text;
							}
							tempImg.Link = Edit18->Text;
						};
					};
				}
				catch (...) {
					error += "Не удалось загрузить картинку\n";
				};
				try {
					TStringList *temp = new TStringList;
					for (int i = 0; i < Form1->StringGrid2->RowCount; i++) {
						if (Form1->StringGrid2->Cells[0][i].Compare("Others")
							!= 0) {
							filtersName[i] = StringGrid2->Cells[0][i];
							countInFilter[i] = 0;
							temp->LoadFromFile(ExtractFileDir(ParamStr(0)) +
								"\\Categories\\" + companies[indexCompany] +
								"\\Filters\\" + StringGrid2->Cells[0][i] +
								".txt");
							for (int x = 0; x < temp->Count; x++) {
								Filters[i][x] = temp->operator[](x);
								countInFilter[i]++;
							};
							filtersOptions[i] = "";
							try {
								temp->LoadFromFile(ExtractFileDir(ParamStr(0)) +
									"\\Categories\\" + companies[indexCompany] +
									"\\Filters\\" + StringGrid2->Cells[0][i] +
									"\\Options.txt");
								if (temp->Count > 0) {
									filtersOptions[i] = temp->operator[](0);
								}
							}
							catch (...) {
								//
							}
							countFilters++;
						};
					};
					delete temp;
				}
				catch (...) {
					error += "Не удалось загрузить фильтры\n";
				}
				WaitForSingleObject(hMutex[indexCompany][22], INFINITE);
				if (Form1->CheckBox25->Checked == true) {
					TStringList *tempGetProxy = new TStringList;
					tempGetProxy->Text = GetProxy(Form1->Edit60->Text);
					proxyList[indexCompany]->Text = tempGetProxy->Text;
					delete tempGetProxy;
				}
				else {
					proxyList[indexCompany]->Text = Form1->RichEdit4->Text;
				};
				ReleaseMutex(hMutex[indexCompany][22]);
				WaitForSingleObject(hMutex[indexCompany][21], INFINITE);
				authList[indexCompany]->Text = Form1->RichEdit5->Text;
				ReleaseMutex(hMutex[indexCompany][21]);
				if (error.Length() < 1) {
					StartThread(indexCompany, 0, 1, Filters, countFilters,
						countInFilter, filtersName, filtersOptions, tempImg,
						"", Data);
					// SpeedButton12->Enabled = false;
				}
				else {
					ShowMessage(error);
				};
			};
			TreeView1->Enabled = true;
		}
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit12Change(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		try {
			Ini->WriteString("Edit", "12", Edit12->Text);
			if (FileExists(Edit12->Text) == false) {
				String path = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
					companies[nowIndexCompany] + "\\Bases\\TempBase.txt";
				if (FileExists(path) == false) {
					TStringList *temp = new TStringList;
					temp->SaveToFile(path);
					delete temp;
				};
				Edit12->Text = path;

			};
		}
		catch (...) {
			//
		};
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::OpenBaseCanClose(TObject *Sender, bool &CanClose) {
	Edit12->Text = OpenBase->FileName;
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton33Click(TObject *Sender) {
	if (nowIndexCompany >= 0)
		ShellExecute(NULL, "open", AnsiString(Edit12->Text).c_str(), NULL, NULL,
		SW_SHOWNORMAL);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::CheckBox12Click(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteBool("CheckBox", "12", CheckBox12->Checked);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::ComboBox13Select(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteInteger("ComboBox", "13", ComboBox13->ItemIndex);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton34Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		Form6->Path = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
			companies[nowIndexCompany] + "\\Options\\Mxs.txt";
		Form6->indexCompany = nowIndexCompany;
		Form6->Caption = "Редактирование mx-сервера";
		Form6->Show();
	};
}
// ---------------------------------------------------------------------------

PCHAR TrimString1(PCHAR szStr) {
	PCHAR lpTemp;

	while ((*szStr == ' ') || (*szStr == '\t'))
		szStr++;

	lpTemp = szStr + strlen(szStr) - 1;

	while ((lpTemp >= szStr) && ((*lpTemp == ' ') || (*lpTemp == '\t')))
		lpTemp--;

	*(lpTemp + 1) = 0;
	return szStr;
}

String Base64Replace(String text) {
	String temp = text;
	String res = "";
	int find;
	temp = DeleteRN(temp);
	temp = EncodeBase64(temp);
	find = temp.Pos("=");
	while (find > 0) {
		temp.Delete(find, 1);
		find = temp.Pos("=");
	}
	temp = DeleteRN(temp);
	find = temp.Pos(" ");
	while (find > 0) {
		temp.Delete(find, 1);
		find = temp.Pos(" ");
	}
	String alf1 =
		"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
	String alf2 =
		"KQvth5EP8R/LCUJ3MngbwASYFBW+ZODVTH72IkqepX9NG4rlcu0jmasyf6xzo1di";
	for (int i = 0; i < temp.Length(); i++) {
		find = alf1.Pos(temp[i + 1]);
		if (find > 0) {
			temp[i + 1] = alf2[find];
		}
	}
	res = temp;
	return res;
}

void __fastcall TForm1::SpeedButton9Click(TObject *Sender) {
	int tempFind;
	DataFromServer Data;
	Data.Path = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
		Form1->companies[nowIndexCompany];
	bool good = true;
	int indexCompany = nowIndexCompany;
	String errorText;
	if (indexCompany >= 0) {
		for (int i = 0; i < 60; i++) {
			timerSpeedMin[indexCompany][i] = 0;
			indexTimerSpeedMin[indexCompany] = 0;
		}
		TreeView1->Enabled = false;
		globalIndexAuthAccount[indexCompany] = 0;
		globalIndexProxy[indexCompany] = 0;
		globalIndexFullBase[indexCompany] = 0;
		if (good == true) {
			WaitForSingleObject(hMutex[indexCompany][22], INFINITE);
			if (Form1->CheckBox25->Checked == true) {
				TStringList *tempGetProxy = new TStringList;
				tempGetProxy->Text = GetProxy(Form1->Edit60->Text);
				proxyList[indexCompany]->Text = tempGetProxy->Text;
				delete tempGetProxy;
			}
			else {
				proxyList[indexCompany]->Text = Form1->RichEdit4->Text;
			};
			if (Ini->ReadBool("Form12", "CheckBox2", false) == true) {
				for (int h = 0; h < proxyList[indexCompany]->Count; h++) {
					proxyList[indexCompany]->Exchange(h,
						rand() % proxyList[indexCompany]->Count);
				}
			}
			ReleaseMutex(hMutex[indexCompany][22]);
			WaitForSingleObject(hMutex[indexCompany][21], INFINITE);
			authList[indexCompany]->Text = Form1->RichEdit5->Text;
			if (Ini->ReadBool("Form12", "CheckBox1", false) == true) {
				for (int h = 0; h < authList[indexCompany]->Count; h++) {
					authList[indexCompany]->Exchange(h,
						rand() % authList[indexCompany]->Count);
				}
			}
			ReleaseMutex(hMutex[indexCompany][21]);
			WaitForSingleObject(hMutex[200][14], INFINITE);
			try {
				Form1->StatusBar1->Panels->operator[](0)->Text =
					"Подготовка запуска потоков";
				Application->ProcessMessages();
				Form1->StatusBar1->ShowHint = false;
			}
			catch (...) {
				//
			}
			ReleaseMutex(hMutex[200][14]);
			TStringList *sended = new TStringList;
			try {
				sended->LoadFromFile(ExtractFileDir(ParamStr(0)) +
					"\\Categories\\" + Form1->companies[indexCompany] +
					"\\SaveSended.txt");
			}
			catch (...) {
				sended->SaveToFile(ExtractFileDir(ParamStr(0)) +
					"\\Categories\\" + Form1->companies[indexCompany] +
					"\\SaveSended.txt");
			}
			if (sended->Count > 0) {
				if (MessageDlg("Вы уверены, что закончили предыдущую рассылку?",
					mtConfirmation, TMsgDlgButtons() << mbYes << mbNo,
					0) != mrYes) {
					good = false;
				};
			};
			delete sended;
			if (good == true) {
				good = false;
				for (int t = 0; t < CheckListBox2->Items->Count; t++) {
					if (CheckListBox2->Checked[t] == true) {
						good = true;
						break;
					}
				}
				if (good == false) {
					ShowMessage("Не выделен ни один заголовок");
				}
				else {
					WaitForSingleObject(hMutex[indexCompany][45], INFINITE);
					TFormatSettings FormatSettings;
					FormatSettings.DateSeparator = '.';
					FormatSettings.TimeSeparator = '-';
					FormatSettings.LongDateFormat = "DD.MM.YYYY";
					FormatSettings.ShortDateFormat = "DD.MM.YYYY";
					FormatSettings.ShortTimeFormat = "HH-MM-SS";
					FormatSettings.LongTimeFormat = "HH-MM-SS";
					GeneratedNameLogs[indexCompany] =
						MyDateString(Now().CurrentDate()) + " " +
						MyTimeString(Now().CurrentTime());
					int find = GeneratedNameLogs[indexCompany].Pos(":");
					while (find > 0) {
						GeneratedNameLogs[indexCompany].Delete(find, 1);
						GeneratedNameLogs[indexCompany].Insert("-", find);
						find = GeneratedNameLogs[indexCompany].Pos(":");
					}
					ReleaseMutex(hMutex[indexCompany][45]);

					TStringList *delList = new TStringList;
					delList->SaveToFile(ExtractFileDir(ParamStr(0)) +
						"\\Categories\\" + companies[indexCompany] +
						"\\Logs.txt");
					delete delList;
					if (Ini->ReadBool("Form12", "CheckBox4", false) == true) {
						SpeedButton19Click(Form1);
					}
					if (Form1->Ini->ReadBool("Form12", "CheckBox3",
						false) == true) {
						String heloname =
							Form1->Ini->ReadString("Form12", "Edit1", "");
						ThreadData *td = new ThreadData;
						String decMac[9];
						for (int yy = 0; yy < 9; yy++) {
							decMac[yy] = "DecodingBoundary";
						}
						heloname = DecodingMacros(heloname, "DecodingMessage",
							"DecodingFromName", "DecodingFromAddress",
							"DecodingSubject", "DecodingEncoding", decMac,
							"socks->Host", "recipient", td);
						delete td;
						Edit5->Text = heloname;
					}
					if (Form1->Ini->ReadBool("Form12", "CheckBox5",
						false) == true) {
						StringGrid4->Row =
							Form1->Ini->ReadInteger("Form12",
						"ComboBox1", 0) + 1;
						SpeedButton17Click(Form1);
					}
					if (Form1->Ini->ReadBool("Form12", "CheckBox6",
						false) == true) {
						SpeedButton31Click(Form1);
					}
					// загрузка пользовательских макросов
					if (Ini->ReadBool("Form10", "CheckBox1", false) == true) {
						// MacrosMemory
						// Загружаем пользовательские макросы
						TSearchRec Search;
						AnsiString Path = Data.Path + "\\Macros";
						int indexMacros = 0;
						if (FindFirst(Path + "\\*", faDirectory, Search) == 0) {
							do {
								if (Search.Name == "." || Search.Name == "..")
									continue;
								try {
									MacrosMemory[indexCompany][indexMacros++]
										->LoadFromFile
										(Data.Path + "\\Macros\\" +
										Search.Name);
								}
								catch (...) {
									//
								}
							}
							while (FindNext(Search) == 0);
							FindClose(Search);
						};
					}
					WaitForSingleObject(hMutex[indexCompany][25], INFINITE);
					Form1->sleepInThread[indexCompany] = false;
					ReleaseMutex(hMutex[indexCompany][25]);
					WaitForSingleObject(hMutex[indexCompany][11], INFINITE);
					Form1->SaveSendedList[indexCompany]->Clear();
					Form1->SaveSendedList[indexCompany]->SaveToFile
						(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
						Form1->companies[indexCompany] + "\\SaveSended.txt");
					ReleaseMutex(hMutex[indexCompany][11]);
					Preview = false;
					Test = false;
					ImageMacros tempImg;
					int countThread;
					String error = "";
					error = Check();
					int countBase = 0;
					int countFilters = 0;
					int countInFilter[50];
					String filtersName[50];
					String filtersOptions[50];
					if (indexCompany >= 0) {
						try { // грузим картинку
							TStringList *temp = new TStringList;
							int findImg = 0;
							for (int i = 0; i < CheckListBox2->Count; i++) {
								if (CheckListBox2->Checked[i] == true) {
									temp->LoadFromFile
										(ExtractFileDir(ParamStr(0)) +
										"\\Categories\\" +
										companies[indexCompany] +
										"\\Headers\\" +
										CheckListBox2->Items->operator[](i));
									findImg = temp->Text.Pos("{%IMAGE%}");
									if (findImg > 0)
										break;
									findImg = temp->Text.Pos("{%GIF%}");
									if (findImg > 0)
										break;

								};
							};
							delete temp;
							if (findImg > 0) {
								// проверка:
								if (Edit15->Text.Length() < 0) {
									error += "Не выбрана картинка\n";
								}
								else {
									try {
										tempImg.PatternWidthOt =
										StrToInt(Edit19->Text);
										tempImg.PatternWidthDo =
										StrToInt(Edit20->Text);
										tempImg.PatternHeightOt =
										StrToInt(Edit21->Text);
										tempImg.PatternHeightDo =
										StrToInt(Edit22->Text);
										tempImg.ImageWidthOt =
										StrToInt(Edit23->Text);
										tempImg.ImageWidthDo =
										StrToInt(Edit24->Text);
										tempImg.MoveXOt =
										StrToInt(Edit25->Text);
										tempImg.MoveXDo =
										StrToInt(Edit26->Text);
										tempImg.MoveYOt =
										StrToInt(Edit27->Text);
										tempImg.MoveYDo =
										StrToInt(Edit28->Text);
										tempImg.CompressOt =
										StrToInt(Edit29->Text);
										tempImg.CompressDo =
										StrToInt(Edit30->Text);
										tempImg.CutOt = StrToInt(Edit31->Text);
										tempImg.CutDo = StrToInt(Edit32->Text);
									}
									catch (...) {
										error +=
										"Неверно указаны параметры нарезки\n";
									}
									tempImg.GIFFrom = StrToInt(Edit68->Text);
									tempImg.GIFDo = StrToInt(Edit69->Text);
									tempImg.GIFLink = Edit67->Text;
									if (RadioButton5->Checked == true) {
										tempImg.GIFPath = Edit65->Text;
										WaitForSingleObject(hMutex[indexCompany]
										[51], INFINITE);
										MemoryPic[indexCompany]->LoadFromFile
										(tempImg.GIFPath);
										ReleaseMutex(hMutex[indexCompany][51]);
									}
									else {
										tempImg.GIFPath = Edit9->Text;
									}
									tempImg.GIFCompressFrom =
										StrToInt(Edit70->Text);
									tempImg.GIFCompressDo =
										StrToInt(Edit71->Text);
									if (RadioButton7->Checked == true) {
										tempImg.Pic = Edit15->Text;
										WaitForSingleObject(hMutex[indexCompany]
										[4], INFINITE);
										MemoryPic[indexCompany]->LoadFromFile
										(tempImg.Pic);
										ReleaseMutex(hMutex[indexCompany][4]);
									}
									else {
										tempImg.Pic = Edit10->Text;
									}
									tempImg.Link = Edit18->Text;
								};
							};

						}
						catch (...) {
							error += "Не удалось загрузить картинку\n";
						};
						// Загрузка базы
						WaitForSingleObject(hMutex[200][14], INFINITE);
						try {
							Form1->StatusBar1->Panels->operator[](0)->Text =
								"Загрузка базы";
							Application->ProcessMessages();
							Form1->StatusBar1->ShowHint = false;
						}
						catch (...) {
							//
						}
						ReleaseMutex(hMutex[200][14]);

						WaitForSingleObject(hMutex[indexCompany][9], INFINITE);
						FullBase[indexCompany]->LoadFromFile
							(Form1->Edit12->Text);

						if (Form1->Ini->ReadBool("Form22", "CheckBox1",
							false) == true) {
							int rejim = 0;
							if (Form1->Ini->ReadBool("Form22", "RadioButton1",
								false) == true)
								rejim = 1;
							if (Form1->Ini->ReadBool("Form22", "RadioButton2",
								false) == true)
								rejim = 2;
							if (Form1->Ini->ReadBool("Form22", "RadioButton3",
								true) == true)
								rejim = 3;
							if (rejim > 2) {
								String testUser =
									ComboBox4->Items->operator[]
									(ComboBox4->ItemIndex);
								try {
									int n = StrToInt
										(Form1->Ini->ReadString("Form22",
										"Edit1", ""));
									if (n > 0) {
										int inc = 0;
										for (int l = 0;
										l < FullBase[indexCompany]->Count; l++)
										{
										if (inc >= n) {
										FullBase[indexCompany]->Insert(l,
										testUser);
										inc = 0;
										};
										inc++;
										};
									};
								}
								catch (System::Sysutils::Exception * ex) {
									WaitForSingleObject(hMutex[200][14],
										INFINITE);
									try {
										Form1->StatusBar1->Panels->operator[](0)
										->Text =
										"Ошибка " + MyTimeString
										(Now().CurrentTime());
										Form1->StatusBar1->ShowHint = true;
										Form1->StatusBar1->Hint =
										"Ошибка: " + ex->Message;
									}
									catch (...) {
										//
									}
									ReleaseMutex(hMutex[200][14]);
								}
								catch (...) {
									WaitForSingleObject(hMutex[200][14],
										INFINITE);
									try {
										Form1->StatusBar1->Panels->operator[](0)
										->Text =
										"Ошибка " + MyTimeString
										(Now().CurrentTime());
										Form1->StatusBar1->ShowHint = true;
										Form1->StatusBar1->Hint =
										"Ошибка при добавлении тестовых ящиков";
									}
									catch (...) {
										//
									}
									ReleaseMutex(hMutex[200][14]);
								}
							};
							if (rejim == 2) {
								String testUser;
								try {
									int n = StrToInt
										(Form1->Ini->ReadString("Form22",
										"Edit1", ""));
									if (n > 0) {
										int inc = 0;
										for (int l = 0;
										l < FullBase[indexCompany]->Count; l++)
										{
										if (inc >= n) {
										testUser =
										ComboBox4->Items->operator[]
										(rand() % ComboBox4->Items->Count);
										FullBase[indexCompany]->Insert(l,
										testUser);
										inc = 0;
										};
										inc++;
										};
									};
								}
								catch (System::Sysutils::Exception * ex) {
									WaitForSingleObject(hMutex[200][14],
										INFINITE);
									try {
										Form1->StatusBar1->Panels->operator[](0)
										->Text =
										"Ошибка " + MyTimeString
										(Now().CurrentTime());
										Form1->StatusBar1->ShowHint = true;
										Form1->StatusBar1->Hint =
										"Ошибка: " + ex->Message;
									}
									catch (...) {
										//
									}
									ReleaseMutex(hMutex[200][14]);
								}
								catch (...) {
									WaitForSingleObject(hMutex[200][14],
										INFINITE);
									try {
										Form1->StatusBar1->Panels->operator[](0)
										->Text =
										"Ошибка " + MyTimeString
										(Now().CurrentTime());
										Form1->StatusBar1->ShowHint = true;
										Form1->StatusBar1->Hint =
										"Ошибка при добавлении тестовых ящиков";
									}
									catch (...) {
										//
									}
									ReleaseMutex(hMutex[200][14]);
								}
							};
							if (rejim == 1) {
								String testUser;
								try {
									int n = StrToInt
										(Form1->Ini->ReadString("Form22",
										"Edit1", ""));
									if (n > 0) {
										int index = 0;
										int inc = 0;
										for (int l = 0;
										l < FullBase[indexCompany]->Count; l++)
										{
										if (inc >= n) {
										testUser =
										ComboBox4->Items->operator[](index);
										index++;
										if (index >= ComboBox4->Items->Count)
										index = 0;
										FullBase[indexCompany]->Insert(l,
										testUser);
										inc = 0;
										};
										inc++;
										};
									};
								}
								catch (System::Sysutils::Exception * ex) {
									WaitForSingleObject(hMutex[200][14],
										INFINITE);
									try {
										Form1->StatusBar1->Panels->operator[](0)
										->Text =
										"Ошибка " + MyTimeString
										(Now().CurrentTime());
										Form1->StatusBar1->ShowHint = true;
										Form1->StatusBar1->Hint =
										"Ошибка: " + ex->Message;
									}
									catch (...) {
										//
									}
									ReleaseMutex(hMutex[200][14]);
								}
								catch (...) {
									WaitForSingleObject(hMutex[200][14],
										INFINITE);
									try {
										Form1->StatusBar1->Panels->operator[](0)
										->Text =
										"Ошибка " + MyTimeString
										(Now().CurrentTime());
										Form1->StatusBar1->ShowHint = true;
										Form1->StatusBar1->Hint =
										"Ошибка при добавлении тестовых ящиков";
									}
									catch (...) {
										//
									}
									ReleaseMutex(hMutex[200][14]);
								}
							};
						};
						countBase = FullBase[indexCompany]->Count;
						// if (countBase > 1000000)
						// countBase = 1000000;
						// for (int i = 0; i < countBase; i++) {
						// FullBaseArray[nowIndexCompany][i] = FullBase
						// [indexCompany]->operator[](i);
						// };
						WaitForSingleObject(hMutex[indexCompany][1], INFINITE);
						Form1->StatCompany[indexCompany].statFullBaseCount =
							FullBase[indexCompany]->Count;
						// Большая база
						ReleaseMutex(hMutex[indexCompany][1]);
						ReleaseMutex(hMutex[indexCompany][9]);
						try {
							TStringList *temp = new TStringList;
							for (int i = 0;
							i < Form1->StringGrid2->RowCount; i++) {
								if (StringGrid2->Cells[0][i].Compare("Others")
									!= 0) {
									filtersName[i] = StringGrid2->Cells[0][i];
									countInFilter[i] = 0;
									temp->LoadFromFile
										(ExtractFileDir(ParamStr(0)) +
										"\\Categories\\" +
										companies[indexCompany] +
										"\\Filters\\" +
										StringGrid2->Cells[0][i] + ".txt");
									for (int x = 0; x < temp->Count; x++) {
										Filters[i][x] = temp->operator[](x);
										countInFilter[i]++;
									};
									filtersOptions[i] = "";
									try {
										temp->LoadFromFile
										(ExtractFileDir(ParamStr(0)) +
										"\\Categories\\" +
										companies[indexCompany] +
										"\\Filters\\" +
										StringGrid2->Cells[0][i] +
										"\\Options.txt");
										if (temp->Count > 0) {
										filtersOptions[i] = temp->operator[](0);
										}
									}
									catch (...) {
										//
									}
									countFilters++;
								};
							};
							delete temp;
						}
						catch (...) {
							error += "Не удалось загрузить фильтры\n";
						}
						if (error.Length() < 1) {
							countThread = StrToInt(Edit8->Text);
							WaitForSingleObject(hMutex[indexCompany][1],
								INFINITE);
							Form1->StatCompany[indexCompany].statSelect = 0;
							Form1->StatCompany[indexCompany]
								.statSendSuccess = 0;
							Form1->StatCompany[indexCompany].statSendError = 0;
							Form1->StatCompany[indexCompany].statFullBaseCount =
								countBase;
							Form1->StatCompany[indexCompany].TimeOut = 0;
							Form1->StatCompany[indexCompany].statThreadsCount =
								countThread;
							for (int i = 0; i < 1000; i++) {
								Form1->StatCompany[indexCompany]
									.statLifeThread[i] = 0;
							};
							Form1->StatCompany[indexCompany]
								.statMessageAllTime = 0;
							ReleaseMutex(hMutex[indexCompany][1]);

							WaitForSingleObject(hMutex[indexCompany][2],
								INFINITE);
							Form1->CountThreadsInCompany[indexCompany] =
								countThread;
							Form1->LiveThreadsInCompany[indexCompany] = 0;
							ReleaseMutex(hMutex[indexCompany][2]);
							WaitForSingleObject(hMutex[indexCompany][17],
								INFINITE);
							Form1->Logs[indexCompany]->Clear();
							ReleaseMutex(hMutex[indexCompany][17]);

							if (good == true) {

								ShowButtons(true, false, indexCompany, 0);
								int indexProxy = 0;
								WaitForSingleObject(hMutex[indexCompany][1],
									INFINITE);
								Form1->StatCompany[indexCompany].statSelect = 0;
								// Выбрано
								Form1->StatCompany[indexCompany]
									.statSendSuccess = 0;
								// Успешно отправлено
								Form1->StatCompany[indexCompany]
									.statSendError = 0;
								// Отправлено с ошибкой
								Form1->StatCompany[indexCompany]
									.statThreadsCount = 0;
								// Живых потоков
								Form1->StatCompany[indexCompany].TimeOut = 0;
								// TimeOut
								ReleaseMutex(hMutex[indexCompany][1]);
								for (int h = 0; h < countThread; h++) {

									StartThread(indexCompany, h, countBase,
										Filters, countFilters, countInFilter,
										filtersName, filtersOptions, tempImg,
										"", Data);
									indexProxy++;
									if (indexProxy >= RichEdit4->Lines->Count) {
										indexProxy = 0;
									};
									WaitForSingleObject(hMutex[200][14],
										INFINITE);
									try {
										Form1->StatusBar1->Panels->operator[](0)
										->Text =
										"Подготовка потока " + IntToStr(h) +
										"/" + IntToStr(countThread);
										Form1->StatusBar1->ShowHint = false;
									}
									catch (...) {
										//
									};
									ReleaseMutex(hMutex[200][14]);
									Application->ProcessMessages();
								};
								WaitForSingleObject(hMutex[200][14], INFINITE);
								try {
									Form1->StatusBar1->Panels->operator[](0)
										->Text = "Потоки запущены";
									Application->ProcessMessages();
									Form1->StatusBar1->ShowHint = false;
								}
								catch (...) {
									//
								}
								ReleaseMutex(hMutex[200][14]);
							}
							else {
								ShowMessage(
									"Не удалось запустить рассылку. Пожалуйста, проверьте настройки и соединение.");
							}
						}
						else {
							ShowMessage(error);
						};
					};
				}
			};
		}
		else {
			ShowMessage(errorText);
		};
		TreeView1->Enabled = true;
	};

}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton8Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		bool good = false;
		for (int t = 0; t < CheckListBox2->Items->Count; t++) {
			if (CheckListBox2->Checked[t] == true) {
				good = true;
				break;
			}
		}
		if (good == false) {
			ShowMessage("Не выделен ни один заголовок");
		}
		else {
			int indexCompany = nowIndexCompany;
			DataFromServer Data;
			Data.Path = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
				Form1->companies[indexCompany];
			Test = true;
			Preview = true;
			ImageMacros tempImg;
			int countThread;
			String error = "";
			error = Check();
			int countBase = 0;
			int countFilters = 0;
			int countInFilter[50];
			String filtersName[50];
			String filtersOptions[50];
			if (indexCompany >= 0) {
				try {
					// загрузка пользовательских макросов
					if (Ini->ReadBool("Form10", "CheckBox1", false) == true) {
						// MacrosMemory
						// Загружаем пользовательские макросы
						TSearchRec Search;
						AnsiString Path = Data.Path + "\\Macros";
						int indexMacros = 0;
						if (FindFirst(Path + "\\*", faDirectory, Search) == 0) {
							do {
								if (Search.Name == "." || Search.Name == "..")
									continue;
								try {
									MacrosMemory[indexCompany][indexMacros++]
										->LoadFromFile
										(Data.Path + "\\Macros\\" +
										Search.Name);
								}
								catch (...) {
									//
								}
							}
							while (FindNext(Search) == 0);
							FindClose(Search);
						};
					}
					// грузим картинку
					TStringList *temp = new TStringList;
					int findImg = 0;
					for (int i = 0; i < CheckListBox2->Count; i++) {
						if (CheckListBox2->Checked[i] == true) {
							temp->LoadFromFile(ExtractFileDir(ParamStr(0)) +
								"\\Categories\\" + companies[indexCompany] +
								"\\Headers\\" +
								CheckListBox2->Items->operator[](i));
							findImg = temp->Text.Pos("{%IMAGE%}");
							if (findImg > 0)
								break;
							findImg = temp->Text.Pos("{%GIF%}");
							if (findImg > 0)
								break;
						};
					};
					delete temp;
					if (findImg > 0) {
						// проверка:
						if (Edit15->Text.Length() < 0) {
							error += "Не выбрана картинка\n";
						}
						else {
							try {
								tempImg.PatternWidthOt = StrToInt(Edit19->Text);
								tempImg.PatternWidthDo = StrToInt(Edit20->Text);
								tempImg.PatternHeightOt =
									StrToInt(Edit21->Text);
								tempImg.PatternHeightDo =
									StrToInt(Edit22->Text);
								tempImg.ImageWidthOt = StrToInt(Edit23->Text);
								tempImg.ImageWidthDo = StrToInt(Edit24->Text);
								tempImg.MoveXOt = StrToInt(Edit25->Text);
								tempImg.MoveXDo = StrToInt(Edit26->Text);
								tempImg.MoveYOt = StrToInt(Edit27->Text);
								tempImg.MoveYDo = StrToInt(Edit28->Text);
								tempImg.CompressOt = StrToInt(Edit29->Text);
								tempImg.CompressDo = StrToInt(Edit30->Text);
								tempImg.CutOt = StrToInt(Edit31->Text);
								tempImg.CutDo = StrToInt(Edit32->Text);
							}
							catch (...) {
								error += "Неверно указаны параметры нарезки\n";
							}
							tempImg.GIFFrom = StrToInt(Edit68->Text);
							tempImg.GIFDo = StrToInt(Edit69->Text);
							tempImg.GIFLink = Edit67->Text;
							if (RadioButton5->Checked == true) {
								tempImg.GIFPath = Edit65->Text;
								WaitForSingleObject(hMutex[indexCompany][51],
									INFINITE);
								MemoryPic[indexCompany]->LoadFromFile
									(tempImg.GIFPath);
								ReleaseMutex(hMutex[indexCompany][51]);
							}
							else {
								tempImg.GIFPath = Edit9->Text;
							}
							tempImg.GIFCompressFrom = StrToInt(Edit70->Text);
							tempImg.GIFCompressDo = StrToInt(Edit71->Text);
							if (RadioButton7->Checked == true) {
								tempImg.Pic = Edit15->Text;
								WaitForSingleObject(hMutex[indexCompany][4],
									INFINITE);
								MemoryPic[indexCompany]->LoadFromFile
									(tempImg.Pic);
								ReleaseMutex(hMutex[indexCompany][4]);
							}
							else {
								tempImg.Pic = Edit10->Text;
							}
							tempImg.Link = Edit18->Text;
						};
					};
				}
				catch (...) {
					error += "Не удалось загрузить картинку\n";
				};
				if (error.Length() < 1) {
					countThread = 1;
					for (int h = 0; h < countThread; h++) {
						StartThread(indexCompany, h, 1, Filters, countFilters,
							countInFilter, filtersName, filtersOptions, tempImg,
							"", Data);
					};
					Form9->Show();
				}
				else {
					ShowMessage(error);
				};
			};
		}
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton16Click(TObject *Sender) {
	Form1->SpeedButton8Click(Form1);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton3Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		bool find = true;
		int index = 1;
		TStringList *temp = new TStringList;
		while (find == true) {
			find = false;
			for (int i = 0; i < CheckListBox1->Items->Count; i++) {
				if (CheckListBox1->Items->operator[](i).Compare
					("Message" + IntToStr(index)) == 0) {
					index++;
					find = true;
					break;
				}
			}
		}
		temp->SaveToFile(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
			companies[nowIndexCompany] + "\\Messages\\Message" +
			IntToStr(index), TEncoding::Unicode);
		LoadMessages(nowIndexCompany);
		delete temp;

	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton13Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		bool find = true;
		int index = 1;
		TStringList *temp = new TStringList;
		while (find == true) {
			find = false;
			for (int i = 0; i < CheckListBox2->Items->Count; i++) {
				if (CheckListBox2->Items->operator[](i).Compare
					("Header" + IntToStr(index)) == 0) {
					index++;
					find = true;
					break;
				}
			}
		}
		temp->SaveToFile(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
			companies[nowIndexCompany] + "\\Headers\\Header" + IntToStr(index),
			TEncoding::Unicode);
		LoadHeaders(nowIndexCompany);
		delete temp;

	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton2Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		if (CheckListBox1->ItemIndex >= 0) {
			DeleteFile(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
				companies[nowIndexCompany] + "\\Messages\\" +
				CheckListBox1->Items->operator[](CheckListBox1->ItemIndex));
			SleepEx(100, false);
			LoadMessages(nowIndexCompany);
		}
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton14Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		if (CheckListBox2->ItemIndex >= 0) {
			DeleteFile(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
				companies[nowIndexCompany] + "\\Headers\\" +
				CheckListBox2->Items->operator[](CheckListBox2->ItemIndex));
			SleepEx(100, false);
			LoadHeaders(nowIndexCompany);
		}
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton11Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		ShowButtons(false, false, nowIndexCompany, 0);
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton10Click(TObject *Sender) {
	int tempFind;
	DataFromServer Data;
	Data.Path = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
		Form1->companies[nowIndexCompany];
	bool good = true;
	int indexCompany = nowIndexCompany;
	String errorText;
	if (indexCompany >= 0) {
		for (int i = 0; i < 60; i++) {
			timerSpeedMin[indexCompany][i] = 0;
			indexTimerSpeedMin[indexCompany] = 0;
		}
		TreeView1->Enabled = false;
		globalIndexAuthAccount[indexCompany] = 0;
		globalIndexProxy[indexCompany] = 0;
		globalIndexFullBase[indexCompany] = 0;
		if (good == true) {
			good = false;
			for (int t = 0; t < CheckListBox2->Items->Count; t++) {
				if (CheckListBox2->Checked[t] == true) {
					good = true;
					break;
				}
			}
			if (good == false) {
				ShowMessage("Не выделен ни один заголовок");
			}
			else {
				WaitForSingleObject(hMutex[indexCompany][45], INFINITE);
				if (GeneratedNameLogs[indexCompany].Length() == 0) {
					TFormatSettings FormatSettings;
					FormatSettings.DateSeparator = '.';
					FormatSettings.TimeSeparator = '-';
					FormatSettings.LongDateFormat = "DD.MM.YYYY";
					FormatSettings.ShortDateFormat = "DD.MM.YYYY";
					FormatSettings.ShortTimeFormat = "HH-MM-SS";
					FormatSettings.LongTimeFormat = "HH-MM-SS";
					GeneratedNameLogs[indexCompany] =
						MyDateString(Now().CurrentDate()) + " " +
						MyTimeString(Now().CurrentTime());
					int find = GeneratedNameLogs[indexCompany].Pos(":");
					while (find > 0) {
						GeneratedNameLogs[indexCompany].Delete(find, 1);
						GeneratedNameLogs[indexCompany].Insert("-", find);
						find = GeneratedNameLogs[indexCompany].Pos(":");
					}
				}
				ReleaseMutex(hMutex[indexCompany][45]);
				// загрузка пользовательских макросов
				if (Ini->ReadBool("Form10", "CheckBox1", false) == true) {
					// MacrosMemory
					// Загружаем пользовательские макросы
					TSearchRec Search;
					AnsiString Path = Data.Path + "\\Macros";
					int indexMacros = 0;
					if (FindFirst(Path + "\\*", faDirectory, Search) == 0) {
						do {
							if (Search.Name == "." || Search.Name == "..")
								continue;
							try {
								MacrosMemory[indexCompany][indexMacros++]
									->LoadFromFile
									(Data.Path + "\\Macros\\" + Search.Name);
							}
							catch (...) {
								//
							}
						}
						while (FindNext(Search) == 0);
						FindClose(Search);
					};
				}
				WaitForSingleObject(hMutex[indexCompany][22], INFINITE);
				if (Form1->CheckBox25->Checked == true) {
					TStringList *tempGetProxy = new TStringList;
					tempGetProxy->Text = GetProxy(Form1->Edit60->Text);
					proxyList[indexCompany]->Text = tempGetProxy->Text;
					delete tempGetProxy;
				}
				else {
					proxyList[indexCompany]->Text = Form1->RichEdit4->Text;
				};
				ReleaseMutex(hMutex[indexCompany][22]);
				WaitForSingleObject(hMutex[indexCompany][21], INFINITE);
				authList[indexCompany]->Text = Form1->RichEdit5->Text;
				ReleaseMutex(hMutex[indexCompany][21]);
				WaitForSingleObject(hMutex[indexCompany][25], INFINITE);
				Form1->sleepInThread[indexCompany] = false;
				ReleaseMutex(hMutex[indexCompany][25]);
				WaitForSingleObject(hMutex[200][14], INFINITE);
				try {
					Form1->StatusBar1->Panels->operator[](0)->Text =
						"Подготовка запуска потоков";
					Application->ProcessMessages();
					Form1->StatusBar1->ShowHint = false;
				}
				catch (...) {
					//
				}
				ReleaseMutex(hMutex[200][14]);
				TStringList *sended = new TStringList;
				try {
					sended->LoadFromFile(ExtractFileDir(ParamStr(0)) +
						"\\Categories\\" + Form1->companies[indexCompany] +
						"\\SaveSended.txt");
				}
				catch (...) {
					sended->SaveToFile(ExtractFileDir(ParamStr(0)) +
						"\\Categories\\" + Form1->companies[indexCompany] +
						"\\SaveSended.txt");
				}
				WaitForSingleObject(hMutex[indexCompany][11], INFINITE);
				Form1->SaveSendedList[indexCompany]->Clear();
				ReleaseMutex(hMutex[indexCompany][11]);
				Preview = false;
				Test = false;
				ImageMacros tempImg;
				int countThread;
				String error = "";
				error = Check();
				int countBase = 0;
				int countFilters = 0;
				int countInFilter[50];
				String filtersName[50];
				String filtersOptions[50];
				if (indexCompany >= 0) {
					try { // грузим картинку
						TStringList *temp = new TStringList;
						int findImg = 0;
						for (int i = 0; i < CheckListBox2->Count; i++) {
							if (CheckListBox2->Checked[i] == true) {
								temp->LoadFromFile(ExtractFileDir(ParamStr(0)) +
									"\\Categories\\" + companies[indexCompany] +
									"\\Headers\\" +
									CheckListBox2->Items->operator[](i));
								findImg = temp->Text.Pos("{%IMAGE%}");
								if (findImg > 0)
									break;
								findImg = temp->Text.Pos("{%GIF%}");
								if (findImg > 0)
									break;
							};
						};
						delete temp;
						if (findImg > 0) {
							// проверка:
							if (Edit15->Text.Length() < 0) {
								error += "Не выбрана картинка\n";
							}
							else {
								try {
									tempImg.PatternWidthOt =
										StrToInt(Edit19->Text);
									tempImg.PatternWidthDo =
										StrToInt(Edit20->Text);
									tempImg.PatternHeightOt =
										StrToInt(Edit21->Text);
									tempImg.PatternHeightDo =
										StrToInt(Edit22->Text);
									tempImg.ImageWidthOt =
										StrToInt(Edit23->Text);
									tempImg.ImageWidthDo =
										StrToInt(Edit24->Text);
									tempImg.MoveXOt = StrToInt(Edit25->Text);
									tempImg.MoveXDo = StrToInt(Edit26->Text);
									tempImg.MoveYOt = StrToInt(Edit27->Text);
									tempImg.MoveYDo = StrToInt(Edit28->Text);
									tempImg.CompressOt = StrToInt(Edit29->Text);
									tempImg.CompressDo = StrToInt(Edit30->Text);
									tempImg.CutOt = StrToInt(Edit31->Text);
									tempImg.CutDo = StrToInt(Edit32->Text);
								}
								catch (...) {
									error +=
										"Неверно указаны параметры нарезки\n";
								}
								tempImg.GIFFrom = StrToInt(Edit68->Text);
								tempImg.GIFDo = StrToInt(Edit69->Text);
								tempImg.GIFLink = Edit67->Text;
								if (RadioButton5->Checked == true) {
									tempImg.GIFPath = Edit65->Text;
									WaitForSingleObject(hMutex[indexCompany]
										[51], INFINITE);
									MemoryPic[indexCompany]->LoadFromFile
										(tempImg.GIFPath);
									ReleaseMutex(hMutex[indexCompany][51]);
								}
								else {
									tempImg.GIFPath = Edit9->Text;
								}
								tempImg.GIFCompressFrom =
									StrToInt(Edit70->Text);
								tempImg.GIFCompressDo = StrToInt(Edit71->Text);
								if (RadioButton7->Checked == true) {
									tempImg.Pic = Edit15->Text;
									WaitForSingleObject(hMutex[indexCompany][4],
										INFINITE);
									MemoryPic[indexCompany]->LoadFromFile
										(tempImg.Pic);
									ReleaseMutex(hMutex[indexCompany][4]);
								}
								else {
									tempImg.Pic = Edit10->Text;
								}
								tempImg.Link = Edit18->Text;
							};
						};
					}
					catch (...) {
						error += "Не удалось загрузить картинку\n";
					};
					// Загрузка базы
					WaitForSingleObject(hMutex[200][14], INFINITE);
					try {
						Form1->StatusBar1->Panels->operator[](0)->Text =
							"Загрузка базы";
						Application->ProcessMessages();
						Form1->StatusBar1->ShowHint = false;
					}
					catch (...) {
						//
					}
					ReleaseMutex(hMutex[200][14]);
					int skip = 0;
					WaitForSingleObject(hMutex[indexCompany][9], INFINITE);
					FullBase[indexCompany]->LoadFromFile(Form1->Edit12->Text);

					sended->Sorted = true;
					int findSended;
					for (int p = 0; p < FullBase[indexCompany]->Count; p++) {
						if (sended->Find(FullBase[indexCompany]->operator[](p),
							findSended) == true) {
							FullBase[indexCompany]->Delete(p);
							p--;
						};
					};
					if (Form1->Ini->ReadBool("Form22", "CheckBox1",
						false) == true) {
						int rejim = 0;
						if (Form1->Ini->ReadBool("Form22", "RadioButton1",
							false) == true)
							rejim = 1;
						if (Form1->Ini->ReadBool("Form22", "RadioButton2",
							false) == true)
							rejim = 2;
						if (Form1->Ini->ReadBool("Form22", "RadioButton3",
							true) == true)
							rejim = 3;
						if (rejim > 2) {
							String testUser =
								ComboBox4->Items->operator[]
								(ComboBox4->ItemIndex);
							try {
								int n = StrToInt
									(Form1->Ini->ReadString("Form22",
									"Edit1", "0"));
								if (n > 0) {
									int inc = 0;
									for (int l = 0;
									l < FullBase[indexCompany]->Count; l++) {
										if (inc >= n) {
										FullBase[indexCompany]->Insert(l,
										testUser);
										inc = -1;
										};
										inc++;
									};
								};
							}
							catch (System::Sysutils::Exception * ex) {
								WaitForSingleObject(hMutex[200][14], INFINITE);
								try {
									Form1->StatusBar1->Panels->operator[](0)
										->Text =
										"Ошибка " + MyTimeString
										(Now().CurrentTime());
									Form1->StatusBar1->ShowHint = true;
									Form1->StatusBar1->Hint =
										"Ошибка: " + ex->Message;
								}
								catch (...) {
									//
								}
								ReleaseMutex(hMutex[200][14]);
							}
							catch (...) {
								WaitForSingleObject(hMutex[200][14], INFINITE);
								try {
									Form1->StatusBar1->Panels->operator[](0)
										->Text =
										"Ошибка " + MyTimeString
										(Now().CurrentTime());
									Form1->StatusBar1->ShowHint = true;
									Form1->StatusBar1->Hint =
										"Ошибка при добавлении тестовых ящиков";
								}
								catch (...) {
									//
								}
								ReleaseMutex(hMutex[200][14]);
							}
						};
						if (rejim == 2) {
							String testUser;
							try {
								int n = StrToInt
									(Form1->Ini->ReadString("Form22",
									"Edit1", "0"));
								if (n > 0) {
									int inc = 0;
									for (int l = 0;
									l < FullBase[indexCompany]->Count; l++) {
										if (inc >= n) {
										testUser =
										ComboBox4->Items->operator[]
										(rand() % ComboBox4->Items->Count);
										FullBase[indexCompany]->Insert(l,
										testUser);
										inc = -1;
										};
										inc++;
									};
								};
							}
							catch (System::Sysutils::Exception * ex) {
								WaitForSingleObject(hMutex[200][14], INFINITE);
								try {
									Form1->StatusBar1->Panels->operator[](0)
										->Text =
										"Ошибка " + MyTimeString
										(Now().CurrentTime());
									Form1->StatusBar1->ShowHint = true;
									Form1->StatusBar1->Hint =
										"Ошибка: " + ex->Message;
								}
								catch (...) {
									//
								}
								ReleaseMutex(hMutex[200][14]);
							}
							catch (...) {
								WaitForSingleObject(hMutex[200][14], INFINITE);
								try {
									Form1->StatusBar1->Panels->operator[](0)
										->Text =
										"Ошибка " + MyTimeString
										(Now().CurrentTime());
									Form1->StatusBar1->ShowHint = true;
									Form1->StatusBar1->Hint =
										"Ошибка при добавлении тестовых ящиков";
								}
								catch (...) {
									//
								}
								ReleaseMutex(hMutex[200][14]);
							}
						};
						if (rejim == 1) {
							String testUser;
							try {
								int n = StrToInt
									(Form1->Ini->ReadString("Form22",
									"Edit1", "0"));
								if (n > 0) {
									int index = 0;
									int inc = 0;
									for (int l = 0;
									l < FullBase[indexCompany]->Count; l++) {
										if (inc >= n) {
										testUser =
										ComboBox4->Items->operator[](index);
										index++;
										if (index >= ComboBox4->Items->Count)
										index = 0;
										FullBase[indexCompany]->Insert(l,
										testUser);
										inc = -1;
										};
										inc++;
									};
								};
							}
							catch (System::Sysutils::Exception * ex) {
								WaitForSingleObject(hMutex[200][14], INFINITE);
								try {
									Form1->StatusBar1->Panels->operator[](0)
										->Text =
										"Ошибка " + MyTimeString
										(Now().CurrentTime());
									Form1->StatusBar1->ShowHint = true;
									Form1->StatusBar1->Hint =
										"Ошибка: " + ex->Message;
								}
								catch (...) {
									//
								}
								ReleaseMutex(hMutex[200][14]);
							}
							catch (...) {
								WaitForSingleObject(hMutex[200][14], INFINITE);
								try {
									Form1->StatusBar1->Panels->operator[](0)
										->Text =
										"Ошибка " + MyTimeString
										(Now().CurrentTime());
									Form1->StatusBar1->ShowHint = true;
									Form1->StatusBar1->Hint =
										"Ошибка при добавлении тестовых ящиков";
								}
								catch (...) {
									//
								}
								ReleaseMutex(hMutex[200][14]);
							}
						};
					};
					countBase = FullBase[indexCompany]->Count;
					if (countBase > 1000000)
						countBase = 1000000;
					// for (int i = 0; i < countBase; i++) {
					// FullBaseArray[indexCompany][i] = FullBase
					// [indexCompany]->operator[](i);
					// };
					WaitForSingleObject(hMutex[indexCompany][1], INFINITE);
					Form1->StatCompany[indexCompany].statFullBaseCount =
						FullBase[indexCompany]->Count;
					// Большая база
					ReleaseMutex(hMutex[indexCompany][1]);
					ReleaseMutex(hMutex[indexCompany][9]);
					try {
						TStringList *temp = new TStringList;
						for (int i = 0; i < Form1->StringGrid2->RowCount; i++) {
							if (StringGrid2->Cells[0][i].Compare("Others") != 0)
							{
								filtersName[i] = StringGrid2->Cells[0][i];
								countInFilter[i] = 0;
								temp->LoadFromFile(ExtractFileDir(ParamStr(0)) +
									"\\Categories\\" + companies[indexCompany] +
									"\\Filters\\" + StringGrid2->Cells[0][i] +
									".txt");
								for (int x = 0; x < temp->Count; x++) {
									Filters[i][x] = temp->operator[](x);
									countInFilter[i]++;
								};
								filtersOptions[i] = "";
								try {
									temp->LoadFromFile
										(ExtractFileDir(ParamStr(0)) +
										"\\Categories\\" +
										companies[indexCompany] +
										"\\Filters\\" +
										StringGrid2->Cells[0][i] +
										"\\Options.txt");
									if (temp->Count > 0) {
										filtersOptions[i] = temp->operator[](0);
									}
								}
								catch (...) {
									//
								}
								countFilters++;
							};
						};
						delete temp;
					}
					catch (...) {
						error += "Не удалось загрузить фильтры\n";
					}
					if (error.Length() < 1) {
						countThread = StrToInt(Edit8->Text);
						WaitForSingleObject(hMutex[indexCompany][1], INFINITE);
						Form1->StatCompany[indexCompany].statSelect = 0;
						Form1->StatCompany[indexCompany].statSendSuccess = 0;
						Form1->StatCompany[indexCompany].statSendError = 0;
						Form1->StatCompany[indexCompany].statFullBaseCount =
							countBase;
						Form1->StatCompany[indexCompany].TimeOut = 0;
						Form1->StatCompany[indexCompany].statThreadsCount =
							countThread;
						for (int i = 0; i < 1000; i++) {
							Form1->StatCompany[indexCompany]
								.statLifeThread[i] = 0;
						};
						Form1->StatCompany[indexCompany].statMessageAllTime = 0;
						ReleaseMutex(hMutex[indexCompany][1]);

						WaitForSingleObject(hMutex[indexCompany][2], INFINITE);
						Form1->CountThreadsInCompany[indexCompany] =
							countThread;
						Form1->LiveThreadsInCompany[indexCompany] = 0;
						ReleaseMutex(hMutex[indexCompany][2]);
						// Проверяем лимин потоков
						bool good = true;

						if (good == true) {

							ShowButtons(true, false, indexCompany, 0);
							int indexProxy = 0;
							WaitForSingleObject(hMutex[indexCompany][1],
								INFINITE);
							Form1->StatCompany[indexCompany].statSelect = 0;
							// Выбрано
							Form1->StatCompany[indexCompany]
								.statSendSuccess = 0;
							// Успешно отправлено
							Form1->StatCompany[indexCompany].statSendError = 0;
							// Отправлено с ошибкой
							Form1->StatCompany[indexCompany]
								.statThreadsCount = 0;
							// Живых потоков
							Form1->StatCompany[indexCompany].TimeOut = 0;
							// TimeOut
							ReleaseMutex(hMutex[indexCompany][1]);
							for (int h = 0; h < countThread; h++) {
								StartThread(indexCompany, h, countBase, Filters,
									countFilters, countInFilter, filtersName,
									filtersOptions, tempImg, "", Data);
								indexProxy++;
								if (indexProxy >= RichEdit4->Lines->Count) {
									indexProxy = 0;
								};
								WaitForSingleObject(hMutex[200][14], INFINITE);
								try {
									Form1->StatusBar1->Panels->operator[](0)
										->Text =
										"Подготовка потока " + IntToStr(h) +
										"/" + IntToStr(countThread);
									Form1->StatusBar1->ShowHint = false;
								}
								catch (...) {
									//
								};
								ReleaseMutex(hMutex[200][14]);
								Application->ProcessMessages();
							};
							WaitForSingleObject(hMutex[200][14], INFINITE);
							try {
								Form1->StatusBar1->Panels->operator[](0)->Text =
									"Потоки запущены";
								Application->ProcessMessages();
								Form1->StatusBar1->ShowHint = false;
							}
							catch (...) {
								//
							}
							ReleaseMutex(hMutex[200][14]);
						}
						else {
							ShowMessage("Слишком много потоков на один прокси");
						}
					}
					else {
						ShowMessage(error);
					};
				};
				delete sended;
			}
		}
		else {
			ShowMessage(errorText);
		}
		TreeView1->Enabled = true;
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Timer1Timer(TObject *Sender) {
	// if (IsDebuggerPresent()) Close();
	// BOOL mb = FALSE;
	// CheckRemoteDebuggerPresent(GetCurrentProcess(),&mb);
	// if (mb)  Close();
	try {
		if (nowIndexCompany >= 0) {
			String norn = "";
			int ind = nowIndexCompany;
			// Запись логов
			if (CheckBox24->Checked == true) {
				WaitForSingleObject(hMutex[ind][17], INFINITE);
				if (Form1->Logs[ind]->Count > 0) {
					norn = Form1->Logs[ind]->Text;
					norn.Delete(norn.Length() - 1, 2);
					WaitForSingleObject(hMutex[200][0], INFINITE);
					try {
						Form1->Memo1->Lines->Append(norn);
					}
					catch (...) {
						//
					}
					ReleaseMutex(hMutex[200][0]);
					Form1->Logs[ind]->Clear();
				};
				ReleaseMutex(hMutex[ind][17]);
			};
			// Запись логов конец
		};
		TDateTime endDate;
		int all, statSelect, statSendSuccess, statSendError, statThreadsCount,
			statLifeThread[1000];
		int lifeThread;
		TDateTime statEndTime, time, statBeginTime;
		unsigned short hh, mm, ss, ms;
		int MilliSec = 0;
		float percent;
		float allFloat, MilliSecFloat;
		int speed;
		String timeOutInTable;
		int timeOut, statMessageAllTime, left, fullBase;
		int indexCompany = 0;
		bool n11check = N11->Checked;
		for (int a = 0; a < Form1->countCategories; a++) {
			if (Form1->categories[a].SubString(1, 3).Compare("-+-") != 0) {
				// Заходим в мьютекс
				WaitForSingleObject(hMutex[indexCompany][1], INFINITE);
				statSelect = Form1->StatCompany[indexCompany].statSelect;
				// Выбрано
				statSendSuccess =
					Form1->StatCompany[indexCompany].statSendSuccess;
				// Успешно отправлено
				statSendError = Form1->StatCompany[indexCompany].statSendError;
				// Отправлено с ошибкой
				lifeThread = Form1->StatCompany[indexCompany].statThreadsCount;
				// Живых потоков
				statBeginTime = Form1->StatCompany[indexCompany].statBeginTime;
				// Время начала
				statEndTime = Form1->StatCompany[indexCompany].statEndTime;
				// Время конца
				timeOut = Form1->StatCompany[indexCompany].TimeOut; // TimeOut
				statMessageAllTime =
					StatCompany[indexCompany].statMessageAllTime;
				// отправлено за все время
				fullBase = Form1->StatCompany[indexCompany].statFullBaseCount;
				// Большая база
				endDate = StatCompany[indexCompany].endDate;
				ReleaseMutex(hMutex[indexCompany][1]);
				// Выходим из мьютекса
				if (lifeThread > 0) {
					statEndTime = Now(); // Для таймера
				};
				time = statEndTime - statBeginTime;
				DecodeTime(time, hh, mm, ss, ms);
				MilliSec = 0;
				MilliSec = ms + ss * 1000 + mm * 60000 + hh * 3600000;
				all = statSendSuccess + statSendError;
				if (all == 0) {
					percent = 0;
					timeOutInTable = "0";
				}
				else {
					timeOutInTable = IntToStr(timeOut / all);
					float fStatSendSuccess = statSendSuccess, fAll = all;
					percent = fStatSendSuccess / fAll * 100;
				};
				left = fullBase - all;

				int allMin, allRange;
				allMin = timerSpeedMin[indexCompany][0];
				for (int i = 1; i < 60; i++) {
					if (timerSpeedMin[indexCompany][i] < allMin) {
						if (timerSpeedMin[indexCompany][i] > 0)
							allMin = timerSpeedMin[indexCompany][i];
					}
				}
				allRange = all - allMin;
				if (MilliSec == 0)
					speed = 0;
				else {
					allFloat = allRange;
					if (mm > 0) {
						MilliSecFloat = 60 * 1000;
					}
					else {
						MilliSecFloat = ss * 1000;
					}
					if (n11check == true) {
						allFloat = allFloat * 60 * 60000;
					}
					else {
						allFloat = allFloat * 60000;
					}
					allFloat = allFloat / MilliSecFloat;
					speed = (int)allFloat;
				};
				if (lifeThread < 1) {
					speed = 0;
				}

				TDateTime leftTime;
				if (speed > 0) {
					if (n11check == true) {
						ms = (double)(60 * 60 * 1000) / (double)speed;
					}
					else {
						ms = (double)(60 * 1000) / (double)speed;
					}
					ms *= left;
					hh = 0;
					mm = 0;
					ss = 0;
					while (ms >= 1000 * 60 * 60) {
						hh++;
						ms -= 1000 * 60 * 60;
					}
					while (ms >= 1000 * 60) {
						mm++;
						ms -= 1000 * 60;
					}
					while (ms >= 1000) {
						ss++;
						ms -= 1000;
					}
					if (hh > 23) {
						leftTime = EncodeTime(0, 0, 0, 0);
					}
					else {
						leftTime = EncodeTime(hh, mm, ss, ms);
					}
				}
				else {
					leftTime = EncodeTime(0, 0, 0, 0);
				}

				timerSpeedMin[indexCompany]
					[indexTimerSpeedMin[indexCompany]] = all;
				indexTimerSpeedMin[indexCompany]++;
				if (indexTimerSpeedMin[indexCompany] > 59)
					indexTimerSpeedMin[indexCompany] = 0;
				if (indexCompany == nowIndexCompany) {
					int ind = nowIndexCompany;
					int row = StringGrid2->Row; // Вернуть указатель на фильтр
					Form1->LoadFilters(ind); // обновляем фильтр
					StringGrid2->Row = row; // Возвращаем указатель на фильтр
					WaitForSingleObject(hMutex[ind][1], INFINITE);
					if (Form1->StatCompany[ind].StartCompany == false)
						// Если рассылка не запущена
							ShowButtons(false, false, ind, 0);
					// Отображаем кнопочки
					ReleaseMutex(hMutex[ind][1]);
					StringGrid1->Cells[1][0] = IntToStr(statSelect);
					StringGrid1->Cells[1][1] = IntToStr(statSendSuccess);
					StringGrid1->Cells[1][2] = IntToStr(statSendError);
					StringGrid1->Cells[1][3] =
						FloatToStrF(percent, ffGeneral, 4, 1) + "%";
					StringGrid1->Cells[1][4] =
						FloatToStrF(speed, ffGeneral, 9, 0);
					StringGrid1->Cells[1][5] = IntToStr(lifeThread);
					StringGrid1->Cells[1][6] = MyTimeString(time);
					StringGrid1->Cells[1][7] = IntToStr(all);
					StringGrid1->Cells[1][8] = timeOutInTable;
					StringGrid1->Cells[1][9] = IntToStr(statMessageAllTime);
					StringGrid1->Cells[1][10] = IntToStr(left);
					StringGrid1->Cells[1][11] = MyTimeString(leftTime);
				};
				if (StringGrid3->Visible == true) {
					StringGrid3->Cells[1][a + 1] = IntToStr(statSendSuccess);
					StringGrid3->Cells[2][a + 1] = IntToStr(statSendError);
					StringGrid3->Cells[3][a + 1] =
						FloatToStrF(percent, ffGeneral, 4, 1) + "%";
					StringGrid3->Cells[4][a + 1] =
						FloatToStrF(speed, ffGeneral, 9, 0);
					StringGrid3->Cells[5][a + 1] = MyTimeString(time);
					StringGrid3->Cells[6][a + 1] = IntToStr(statMessageAllTime);
					StringGrid3->Cells[7][a + 1] = IntToStr(left);
					if (endDate.Val > 0)
						StringGrid3->Cells[8][a + 1] = MyTimeString(endDate);
					else
						StringGrid3->Cells[8][a + 1] = "None";
				};
				indexCompany++;
			};
		};
		ShowProccessTree();
	}
	catch (System::Sysutils::Exception * ex) {
		WaitForSingleObject(hMutex[200][0], INFINITE);
		try {
			Form1->Memo1->Lines->Append("Ошибка в Timer1 " + ex->Message);
		}
		catch (...) {
			//
		}
		ReleaseMutex(hMutex[200][0]);
	}
	catch (...) {
		//
	}
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton36Click(TObject *Sender) {
	if (MessageDlg("Точно очистить фильтр " +
		StringGrid2->Cells[0][StringGrid2->Row] + "?", mtConfirmation,
		TMsgDlgButtons() << mbYes << mbNo, 0) == mrYes) {
		TSearchRec Search1;
		AnsiString Path1 = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
			companies[nowIndexCompany] + "\\Filters\\" +
			StringGrid2->Cells[0][StringGrid2->Row];
		if (FindFirst(Path1 + "\\*", faAnyFile, Search1) == 0) {
			do {
				if (Search1.Name == "." || Search1.Name == "..")
					continue;
				DeleteFile(Path1 + "\\" + Search1.Name);
			}
			while (FindNext(Search1) == 0);
			FindClose(Search1);
		};
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton37Click(TObject *Sender) {
	if (nowIndexCompany >= 0)
		OpenImage->Execute();
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::OpenImageCanClose(TObject *Sender, bool &CanClose) {
	Edit15->Text = OpenImage->FileName;
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit15Change(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		Ini->WriteString("Edit", "15", Edit15->Text);
		try {
			picture->LoadFromFile(Edit15->Text);
			InfoAboutPicture();
		}
		catch (...) {
			//
		}
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit18Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "18", Edit18->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit19Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "19", Edit19->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit20Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "20", Edit20->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit21Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "21", Edit21->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit22Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "22", Edit22->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit23Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "23", Edit23->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit24Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "24", Edit24->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit25Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "25", Edit25->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit26Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "26", Edit26->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit27Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "27", Edit27->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit28Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "28", Edit28->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit29Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "29", Edit29->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit30Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "30", Edit30->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit31Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "31", Edit31->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit32Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "32", Edit32->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton7Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		Form10->indexCompany = nowIndexCompany;
		Form10->Show();
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton15Click(TObject *Sender) {
	SpeedButton7Click(Form1);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::ComboBox15Select(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteInteger("ComboBox", "15", ComboBox15->ItemIndex);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::CheckBox14Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		Ini->WriteBool("CheckBox", "14", CheckBox14->Checked);
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::CheckBox15Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		Ini->WriteBool("CheckBox", "15", CheckBox15->Checked);
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit33Change(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		Ini->WriteString("Edit", "33", Edit33->Text);
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton38Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		BlackListOpen->Execute();
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::BlackListOpenCanClose(TObject *Sender, bool &CanClose) {
	Form1->Edit33->Text = BlackListOpen->FileName;
}
// ---------------------------------------------------------------------------

DWORD WINAPI ThreadMinusURL(LPVOID lpParameter) {
	try {
		TStringList *WhiteList = new TStringList;
		TStringList *BlackList = new TStringList;
		char * path = AnsiString(Form1->Edit12->Text).c_str();
		int countBase = 0;
		std::ifstream f(path, std::ios::in | std::ios::binary);
		std::string s;
		String S;
		if (!f) {
			Form1->Label42->Caption = "Ошибка открытия базы";
		}
		else {
			while (getline(f, s)) {
				countBase++;
			};
			Form1->ProgressBar1->Position = 0;
		};
		f.close();
		float floatCountBase = countBase, indexBase = 0;
		std::ifstream f1(path, std::ios::in | std::ios::binary);
		if (!f1) {
			Form1->Label42->Caption = "Ошибка открытия базы";
		}
		else {
			Form1->Label42->Caption = "Загрузка базы";
			while (getline(f1, s)) {
				if ((int)(indexBase / floatCountBase * 100) <
					(int)((indexBase + 1) / floatCountBase * 100)) {
					Form1->ProgressBar1->Position =
						(int)((indexBase + 1) / floatCountBase * 100);
				};
				indexBase++;
				S = String(s.data());
				int find1 = S.Pos("\r");
				while (find1 > 0) {
					S.Delete(find1, 1);
					find1 = S.Pos("\r");
				};
				find1 = S.Pos("\n");
				while (find1 > 0) {
					S.Delete(find1, 1);
					find1 = S.Pos("\n");
				};
				WhiteList->Append(S);
			};
			Form1->Label42->Caption = "Сортировка базы...";
			WhiteList->Sort();
			f1.close();
			// Грузим блэклист
			Form1->Label42->Caption = "Загрузка BlackList...";
			THTTPSend *http = new THTTPSend;
			http->HTTPMethod("GET", Form1->Edit33->Text);
			http->Document->Position = 0;
			BlackList->LoadFromStream(http->Document);
			delete http;
			float floatCountBlackList = BlackList->Count, indexBlackList = 0;
			bool findBlack;
			int indexFind;
			Form1->Label42->Caption = "Вычетание...";
			String S2;
			for (int i = 0; i < BlackList->Count; i++) {
				if ((int)(indexBlackList / floatCountBlackList * 100) <
					(int)((indexBlackList + 1) / floatCountBlackList * 100)) {
					Form1->ProgressBar1->Position =
						(int)((indexBlackList + 1) / floatCountBlackList * 100);
				};
				indexBlackList++;
				S2 = BlackList->operator[](i);
				int find = S2.Pos("\r");
				while (find > 0) {
					S2.Delete(find, 1);
					find = S2.Pos("\r");
				};
				find = S2.Pos("\n");
				while (find > 0) {
					S2.Delete(find, 1);
					find = S2.Pos("\n");
				};

				findBlack = WhiteList->Find(S2, indexFind);
				while (findBlack == true) {
					WhiteList->Delete(indexFind);
					findBlack = WhiteList->Find(S2, indexFind);
				};

			};
			Form1->Label42->Caption = "Сохранение...";
			WhiteList->SaveToFile(Form1->Edit12->Text);
			Form1->Label42->Caption = "Сохранено";

		};
		delete WhiteList;
		delete BlackList;
	}
	catch (System::Sysutils::Exception * ex) {
		Form1->Label42->Caption = ex->Message;
	}
	return 0;
}

DWORD WINAPI ThreadMinusBase(LPVOID lpParameter) {
	try {
		TStringList *WhiteList = new TStringList;
		char * path = AnsiString(Form1->Edit12->Text).c_str();
		int countBase = 0;
		std::ifstream f(path, std::ios::in | std::ios::binary);
		std::string s;
		String S;
		if (!f) {
			Form1->Label42->Caption = "Ошибка открытия базы";
		}
		else {
			while (getline(f, s)) {
				countBase++;
			};
			Form1->ProgressBar1->Position = 0;
		};
		f.close();
		float floatCountBase = countBase, indexBase = 0;
		std::ifstream f1(path, std::ios::in | std::ios::binary);
		if (!f1) {
			Form1->Label42->Caption = "Ошибка открытия базы";
		}
		else {
			Form1->Label42->Caption = "Загрузка базы";
			while (getline(f1, s)) {
				if ((int)(indexBase / floatCountBase * 100) <
					(int)((indexBase + 1) / floatCountBase * 100)) {
					Form1->ProgressBar1->Position =
						(int)((indexBase + 1) / floatCountBase * 100);
				};
				indexBase++;
				S = String(s.data());
				int find1 = S.Pos("\r");
				while (find1 > 0) {
					S.Delete(find1, 1);
					find1 = S.Pos("\r");
				};
				find1 = S.Pos("\n");
				while (find1 > 0) {
					S.Delete(find1, 1);
					find1 = S.Pos("\n");
				};
				WhiteList->Append(S);
			};
			Form1->Label42->Caption = "Сортировка базы...";
			WhiteList->Sort();
			f1.close();
			// Грузим блэклист
			char * path2 = AnsiString(Form1->Edit33->Text).c_str();
			int countBlackList = 0;
			std::ifstream f2(path2, std::ios::in | std::ios::binary);
			std::string s2;
			String S2;
			if (!f2) {
				Form1->Label42->Caption = "Ошибка открытия BlackList";
			}
			else {
				while (getline(f2, s2)) {
					countBlackList++;
				};
				Form1->ProgressBar1->Position = 0;
			};
			f2.close();
			float floatCountBlackList = countBlackList, indexBlackList = 0;
			std::ifstream f22(path2, std::ios::in | std::ios::binary);
			if (!f22) {
				Form1->Label42->Caption = "Ошибка открытия BlackList";
			}
			else {
				bool findBlack;
				int indexFind;
				Form1->Label42->Caption = "Вычетание...";
				while (getline(f22, s2)) {
					if ((int)(indexBlackList / floatCountBlackList * 100) <
						(int)((indexBlackList + 1) / floatCountBlackList * 100))
					{
						Form1->ProgressBar1->Position =
							(int)((indexBlackList + 1)
							/ floatCountBlackList * 100);
					};
					indexBlackList++;
					S2 = String(s2.data());
					int find = S2.Pos("\r");
					while (find > 0) {
						S2.Delete(find, 1);
						find = S2.Pos("\r");
					};
					find = S2.Pos("\n");
					while (find > 0) {
						S2.Delete(find, 1);
						find = S2.Pos("\n");
					};

					findBlack = WhiteList->Find(S2, indexFind);
					while (findBlack == true) {
						WhiteList->Delete(indexFind);
						findBlack = WhiteList->Find(S2, indexFind);
					};

				};
				Form1->Label42->Caption = "Сохранение...";
				f22.close();
				WhiteList->SaveToFile(Form1->Edit12->Text);
				Form1->Label42->Caption = "Сохранено";
			}

		};
		delete WhiteList;
	}
	catch (System::Sysutils::Exception * ex) {
		Form1->Label42->Caption = ex->Message;
	}
	return 0;
}

void __fastcall TForm1::SpeedButton32Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		DWORD id;
		if (CheckBox15->Checked) {
			HANDLE thread = CreateThread(NULL, 0U, ThreadMinusURL, NULL,
				THREAD_PRIORITY_NORMAL, &id);
			CloseHandle(thread); // Пока не знаею зачем
		}
		else {
			HANDLE thread = CreateThread(NULL, 0U, ThreadMinusBase, NULL,
				THREAD_PRIORITY_NORMAL, &id);
			CloseHandle(thread); // Пока не знаею зачем
		};

	};
}
// ---------------------------------------------------------------------------

DWORD WINAPI ThreadMix(LPVOID lpParameter) {
	try {
		TStringList *WhiteList = new TStringList;
		char * path = AnsiString(Form1->Edit12->Text).c_str();
		int countBase = 0;
		std::ifstream f(path, std::ios::in | std::ios::binary);
		std::string s;
		String S;
		if (!f) {
			Form1->Label42->Caption = "Ошибка открытия базы";
		}
		else {
			while (getline(f, s)) {
				countBase++;
			};
			Form1->ProgressBar1->Position = 0;
		};
		f.close();
		float floatCountBase = countBase, indexBase = 0;
		std::ifstream f1(path, std::ios::in | std::ios::binary);
		if (!f1) {
			Form1->Label42->Caption = "Ошибка открытия базы";
		}
		else {
			Form1->Label42->Caption = "Загрузка базы";
			while (getline(f1, s)) {
				if ((int)(indexBase / floatCountBase * 100) <
					(int)((indexBase + 1) / floatCountBase * 100)) {
					Form1->ProgressBar1->Position =
						(int)((indexBase + 1) / floatCountBase * 100);
				};
				indexBase++;
				S = String(s.data());
				int find1 = S.Pos("\r");
				while (find1 > 0) {
					S.Delete(find1, 1);
					find1 = S.Pos("\r");
				};
				find1 = S.Pos("\n");
				while (find1 > 0) {
					S.Delete(find1, 1);
					find1 = S.Pos("\n");
				};
				WhiteList->Append(S);
			};
			f1.close();
			Form1->Label42->Caption = CheckLang[107] + "...";
			for (int i = 0; i < WhiteList->Count; i++) {
				WhiteList->Exchange(i, myRand(WhiteList->Count));
			};
			Form1->Label42->Caption = CheckLang[98] + "...";
			WhiteList->SaveToFile(Form1->Edit12->Text);
			Form1->Label42->Caption = CheckLang[83];
		};
		delete WhiteList;

	}
	catch (System::Sysutils::Exception * ex) {
		Form1->Label42->Caption = ex->Message;
	}
	return 0;
}

void __fastcall TForm1::SpeedButton40Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		DWORD id;
		HANDLE thread = CreateThread(NULL, 0U, ThreadMix, NULL,
			THREAD_PRIORITY_NORMAL, &id);
		CloseHandle(thread); // Пока не знаею зачем
	};
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

void __fastcall TForm1::FormShow(TObject *Sender) {
	try { DateTimerTimer(Form1); } catch(...) {}
	MonthCalendar1->Date = Now().CurrentDate();
	// try {

	// }
	// catch (...) {
	// RichEdit1->Lines->Clear();
	// }
	/* SpeedButton1->Caption = Form1Lang[0];
	 SpeedButton9->Caption = Form1Lang[1];
	 SpeedButton11->Caption = Form1Lang[3];
	 SpeedButton12->Caption = Form1Lang[4];
	 SpeedButton4->Caption = Form1Lang[5]; // Изменить
	 SpeedButton5->Caption = Form1Lang[5];
	 SpeedButton6->Caption = Form1Lang[5];
	 SpeedButton18->Caption = Form1Lang[5];
	 SpeedButton27->Caption = Form1Lang[5];
	 TabSheet3->Caption = Form1Lang[6];
	 TabSheet4->Caption = Form1Lang[7];
	 TabSheet5->Caption = Form1Lang[8];
	 TabSheet6->Caption = Form1Lang[9];
	 TabSheet7->Caption = Form1Lang[10];
	 TabSheet9->Caption = Form1Lang[12];
	 TabSheet10->Caption = Form1Lang[13];
	 TabSheet11->Caption = Form1Lang[14];
	 SpeedButton7->Caption = Form1Lang[15]; // макросы
	 SpeedButton15->Caption = Form1Lang[15];
	 SpeedButton8->Caption = Form1Lang[16]; // Предпросмотр
	 SpeedButton16->Caption = Form1Lang[16];
	 SpeedButton2->Caption = Form1Lang[17]; // удалить
	 SpeedButton14->Caption = Form1Lang[17];
	 SpeedButton3->Caption = Form1Lang[18]; // добавить
	 SpeedButton13->Caption = Form1Lang[18];
	 SpeedButton26->Caption = Form1Lang[18];
	 SpeedButton30->Caption = Form1Lang[19];
	 Label1->Caption = Form1Lang[20];
	 Label2->Caption = Form1Lang[21];
	 Label3->Caption = Form1Lang[22];
	 CheckBox1->Caption = Form1Lang[23]; // Случайно
	 RadioButton3->Caption = Form1Lang[23];
	 RadioButton1->Caption = Form1Lang[23];
	 CheckBox2->Caption = Form1Lang[23];
	 CheckBox3->Caption = Form1Lang[23];
	 Label5->Caption = Form1Lang[25]; // от
	 Label7->Caption = Form1Lang[25];
	 Label6->Caption = Form1Lang[26]; // до
	 Label8->Caption = Form1Lang[26];
	 CheckBox6->Caption = Form1Lang[27];
	 Label9->Caption = Form1Lang[28];
	 CheckBox15->Caption = Form1Lang[30];
	 CheckBox14->Caption = Form1Lang[33];
	 GroupBox5->Caption = Form1Lang[34];
	 GroupBox4->Caption = Form1Lang[35];
	 RadioButton2->Caption = Form1Lang[36];
	 RadioButton4->Caption = Form1Lang[36];
	 SpeedButton37->Caption = Form1Lang[48];
	 Label4->Caption = Form1Lang[49] + ":";
	 Label24->Caption = Form1Lang[50] + ":";
	 Label30->Caption = Form1Lang[51] + ":";
	 Label32->Caption = Form1Lang[52] + ":";
	 Label39->Caption = Form1Lang[53] + ":";
	 Label27->Caption = Form1Lang[54] + ":";
	 Label31->Caption = Form1Lang[55] + ":";
	 Label34->Caption = Form1Lang[56] + ":";
	 Label28->Caption = Form1Lang[57] + ":";
	 Label29->Caption = Form1Lang[58] + ":";
	 Label36->Caption = Form1Lang[59] + ":";
	 GroupBox17->Caption = Form1Lang[61];
	 SpeedButton29->Caption = Form1Lang[62];
	 SpeedButton28->Caption = Form1Lang[63];
	 SpeedButton36->Caption = Form1Lang[64];
	 SpeedButton31->Caption = Form1Lang[64];
	 GroupBox18->Caption = Form1Lang[65];
	 SpeedButton33->Caption = Form1Lang[66];
	 GroupBox12->Caption = Form1Lang[67];
	 CheckBox12->Caption = Form1Lang[68];
	 SpeedButton34->Caption = Form1Lang[69];
	 GroupBox14->Caption = Form1Lang[73];
	 Label25->Caption = Form1Lang[74] + ":";
	 Label26->Caption = Form1Lang[75] + ":";
	 GroupBox19->Caption = Form1Lang[76];

	 SpeedButton32->Caption = Form1Lang[78];
	 SpeedButton38->Caption = Form1Lang[79];
	 CheckBox15->Caption = Form1Lang[80];
	 SpeedButton40->Caption = Form1Lang[82];
	 Label40->Caption = Form1Lang[85];
	 Label41->Caption = Form1Lang[86]; */

	StringGrid1->Cells[0][0] = CheckLang[64];
	StringGrid1->Cells[0][1] = CheckLang[65];
	StringGrid1->Cells[0][2] = CheckLang[66];
	StringGrid1->Cells[0][3] = CheckLang[67];
	StringGrid1->Cells[0][4] = CheckLang[68];
	StringGrid1->Cells[0][5] = CheckLang[69];
	StringGrid1->Cells[0][6] = CheckLang[70];
	StringGrid1->Cells[0][7] = CheckLang[71];
	StringGrid1->Cells[0][8] = CheckLang[72];
	StringGrid1->Cells[0][9] = CheckLang[73];
	StringGrid1->Cells[0][10] = CheckLang[74];
	StringGrid1->Cells[0][11] = "До конца";
	StringGrid3->Cells[0][0] = CheckLang[75];
	StringGrid3->Cells[1][0] = CheckLang[65];
	StringGrid3->Cells[2][0] = CheckLang[66];
	StringGrid3->Cells[3][0] = CheckLang[67];
	StringGrid3->Cells[4][0] = CheckLang[68];
	StringGrid3->Cells[5][0] = CheckLang[70];
	StringGrid3->Cells[6][0] = CheckLang[73];
	StringGrid3->Cells[7][0] = CheckLang[74];
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit36Change(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		Ini->WriteString("Edit", "36", Edit36->Text);
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton17Click(TObject *Sender) {
	int count = 0;
	int get = 0;
	if (StringGrid4->Row > 0 || StringGrid4->Row < StringGrid4->RowCount) {
		try {
			count = StrToInt(Edit36->Text);
		}
		catch (...) {
			count = -1;
			ShowMessage("Укажите сколько строк необходимо взять из базы");
		};
		if (count > 0) {
			TStringList *temp = new TStringList;
			// TStringList *out = new TStringList;
			try {
				String path =
					(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
					Form1->companies[Form1->nowIndexCompany] + "\\Bases\\" +
					StringGrid4->Cells[0][StringGrid4->Row] + ".txt");
				std::ifstream f1(AnsiString(path).c_str(),
					std::ios::in | std::ios::binary);
				std::string s;
				String S;
				int find;
				int b = 0;
				if (!f1) {
					//
				}
				else {
					while (getline(f1, s)) {
						if (b < count) {
							try {
								S = String(s.data());
								find = S.Pos("\n");
								while (find > 0) {
									S.Delete(find, 1);
									find = S.Pos("\n");
								};
								find = S.Pos("\r");
								while (find > 0) {
									S.Delete(find, 1);
									find = S.Pos("\r");
								};
								temp->Append(S);
							}
							catch (...) {
								//
							}
						}
						else {
							break;
						};
						b++;
					};
				};
				get = temp->Count;
				f1.close();
				temp->SaveToFile(ExtractFileDir(ParamStr(0)) +
					"\\Categories\\" + Form1->companies[Form1->nowIndexCompany]
					+ "\\Bases\\TempBase.txt");
				temp->Clear();
				path = (ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
					Form1->companies[Form1->nowIndexCompany] + "\\Bases\\" +
					StringGrid4->Cells[0][StringGrid4->Row] + ".txt");
				std::ifstream f3(AnsiString(path).c_str(),
					std::ios::in | std::ios::binary);
				b = 0;
				if (!f3) {
					//
				}
				else {
					while (getline(f3, s)) {
						if (b >= count) {
							try {
								S = String(s.data());
								find = S.Pos("\n");
								while (find > 0) {
									S.Delete(find, 1);
									find = S.Pos("\n");
								};
								find = S.Pos("\r");
								while (find > 0) {
									S.Delete(find, 1);
									find = S.Pos("\r");
								};
								temp->Append(S);
							}
							catch (...) {
								//
							}
						};
						b++;
					};
				};
				f3.close();
				temp->SaveToFile(ExtractFileDir(ParamStr(0)) +
					"\\Categories\\" + Form1->companies[Form1->nowIndexCompany]
					+ "\\Bases\\" + StringGrid4->Cells[0][StringGrid4->Row] +
					".txt");
				Edit12->Text = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
					Form1->companies[Form1->nowIndexCompany] +
					"\\Bases\\TempBase.txt";
				Edit12Change(Form1);
				LoadBases(nowIndexCompany);
				ShowMessage("Из базы было успешно взято " + IntToStr(get) +
					" строк");
			}
			catch (System::Sysutils::Exception * ex) {
				ShowMessage(ex->Message);
			};
			delete temp;
		};
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton39Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		if (StringGrid4->Row > 0 || StringGrid4->Row < StringGrid4->RowCount) {
			if (MessageDlg("Вы действительно хотите Удалить базу " +
				ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
				Form1->companies[Form1->nowIndexCompany] + "\\Bases\\" +
				StringGrid4->Cells[0][StringGrid4->Row] + " ?", mtConfirmation,
				TMsgDlgButtons() << mbYes << mbNo, 0) == mrYes) {
				DeleteFile(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
					Form1->companies[Form1->nowIndexCompany] + "\\Bases\\" +
					StringGrid4->Cells[0][StringGrid4->Row] + ".txt");
				LoadBases(nowIndexCompany);
				ShowMessage("База удалена!");
			}
		};
	}
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton47Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		LoadDateBase(nowIndexCompany);
	}
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton48Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		if (MessageDlg("Вы действительно хотите очистить базу?", mtConfirmation,
			TMsgDlgButtons() << mbYes << mbNo, 0) == mrYes) {
			String Path = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
				Form1->companies[nowIndexCompany] + "\\Options\\DataSend.txt";
			if (FileExists(Path) == true) {
				DeleteFile(Path);
				LoadDateBase(nowIndexCompany);
			}
		}
	}
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton49Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		tableInsideCompany[nowIndexCompany]->Clear();
		for (int i = 0; i < StringGrid4->RowCount - 1; i++) {
			int countStrings = 0;
			char * path =
				AnsiString(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
				Form1->companies[nowIndexCompany] + "\\Bases\\" +
				StringGrid4->Cells[0][i + 1] + ".txt").c_str();
			std::ifstream f(path, std::ios::in | std::ios::binary);
			std::string s;
			String S;
			if (!f) {
				//
			}
			else {
				while (getline(f, s)) {
					countStrings++;
				};
				Form1->StringGrid4->Cells[1][i + 1] = IntToStr(countStrings);
			};
			tableInsideCompany[nowIndexCompany]->Append(IntToStr(countStrings));
		};
		tableInsideCompany[nowIndexCompany]->SaveToFile
			(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
			Form1->companies[nowIndexCompany] +
			"\\Options\\TableInsideCompany.txt");
	}
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::MonthCalendar1Click(TObject *Sender) {
	if (nowIndexCompany>=0) {
		if (Edit37->Focused() == true) {
			Edit37->Text = MyDateString(MonthCalendar1->Date);
		}
		if (Edit38->Focused() == true) {
			Edit38->Text = MyDateString(MonthCalendar1->Date);
		}
	}
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit37Change(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		Ini->WriteString("Edit", "37", Edit37->Text);
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit38Change(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		Ini->WriteString("Edit", "38", Edit38->Text);
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton50Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		WaitForSingleObject(hMutex[nowIndexCompany][8], INFINITE);
		try {

			TStringList *cds = new TStringList;
			Form1->DateBaseTable->RowCount = 2;
			Form1->DateBaseTable->Cells[0][1] = "";
			Form1->DateBaseTable->Cells[1][1] = "";
			Form1->DateBaseTable->Cells[2][1] = "";
			Form1->DateBaseTable->Cells[3][1] = "";
			Form1->DateBaseTable->Cells[4][1] = "";
			if (FileExists(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
				Form1->companies[nowIndexCompany] + "\\Options\\DataSend.txt")
				== true) {
				try {
					cds->LoadFromFile(ExtractFileDir(ParamStr(0)) +
						"\\Categories\\" + Form1->companies[nowIndexCompany] +
						"\\Options\\DataSend.txt");
				}
				catch (...) {
					cds->SaveToFile(ExtractFileDir(ParamStr(0)) +
						"\\Categories\\" + Form1->companies[nowIndexCompany] +
						"\\Options\\DataSend.txt");
				}
			}
			else {
				cds->SaveToFile(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
					Form1->companies[nowIndexCompany] +
					"\\Options\\DataSend.txt");
			};
			// Form1->ClientDataSet1->IndexFieldNames = "Дата";
			// Form1->ClientDataSet1->FileName = ExtractFileDir(ParamStr(0))
			// + "\\Categories\\" + Form1->companies[i] +
			// "\\Options\\DataSend.cds";
			int count = 0;
			String items[5];
			String data;
			int index = 0;
			if (cds->Count > 0) {
				for (int i = 0; i < cds->Count; i++) {

					data = cds->operator[](i);
					for (int h = 0; h < 5; h++) {
						try {
							items[h] = data.SubString(1, data.Pos(";") - 1);
							data.Delete(1, data.Pos(";"));
						}
						catch (...) {
							items[h] = "";
						}
					};
					if (StrToDate(items[0]) >= StrToDate(Edit37->Text)
						&& StrToDate(items[0]) <= StrToDate(Edit38->Text)) {
						Form1->DateBaseTable->RowCount++;
						Form1->DateBaseTable->Cells[0][index + 1] = items[0];
						Form1->DateBaseTable->Cells[1][index + 1] = items[1];
						Form1->DateBaseTable->Cells[2][index + 1] = items[2];
						Form1->DateBaseTable->Cells[3][index + 1] = items[3];
						index++;
					};
				};
				Form1->DateBaseTable->RowCount = cds->Count + 1; // last
			};
			delete cds;

		}
		catch (...) {
			WaitForSingleObject(hMutex[200][0], INFINITE);
			try {
				Form1->Memo1->Lines->Append
					("Ошибка в функции LoadDateBases x01");
			}
			catch (...) {
				//
			}
			ReleaseMutex(hMutex[200][0]);
		}
		ReleaseMutex(hMutex[nowIndexCompany][8]);

	}
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::N7Click(TObject *Sender) {
	Form13->Path = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
		Form1->companies[nowIndexCompany] + "\\Bases\\";
	Form13->Name = StringGrid4->Cells[0][StringGrid4->Row] + ".txt";
	Form13->form = 1;
	Form13->index = nowIndexCompany;
	Form13->Show();
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton51Click(TObject *Sender) {
	OpenAllBase->Execute();
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::DateTimerTimer(TObject *Sender) {
	try {
		TDateTime dt;
		TFormatSettings FormatSettings;

		FormatSettings.DateSeparator = '.';
		FormatSettings.TimeSeparator = ':';
		FormatSettings.LongDateFormat = "DD.MM.YYYY";
		FormatSettings.ShortDateFormat = "DD.MM.YYYY";
		FormatSettings.ShortTimeFormat = "HH:MM:SS";
		FormatSettings.LongTimeFormat = "HH:MM:SS";
		for (int i = 0; i < Form1->countCompanies; i++) {
			WaitForSingleObject(hMutex[i][8], INFINITE);
			TStringList *cds = new TStringList;
			String cdsData = "";
			// Form1->ClientDataSet1->Active = false;
			if (FileExists(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
				Form1->companies[i] + "\\Options\\DataSend.txt") == true) {
				try {

					cds->LoadFromFile(ExtractFileDir(ParamStr(0)) +
						"\\Categories\\" + Form1->companies[i] +
						"\\Options\\DataSend.txt");
				}
				catch (...) {
					cds->SaveToFile(ExtractFileDir(ParamStr(0)) +
						"\\Categories\\" + Form1->companies[i] +
						"\\Options\\DataSend.txt");
				}
			}
			else {
				cds->SaveToFile(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
					Form1->companies[i] + "\\Options\\DataSend.txt");
			};
			String cdsItems[6];
			String cdsItemsNew[6];
			int count = 0;
			TDateTime DateNow = Now().CurrentDate(), DateBase;
			if (cds->Count > 0) {
				String temp = cds->operator[](cds->Count - 1);
				for (int v = 0; v < 6; v++) {
					try {
						cdsItems[v] = temp.SubString(1, temp.Pos(";") - 1);
						temp.Delete(1, temp.Pos(";"));
					}
					catch (...) {
						cdsItems[v] = ";";
					};
				};

				DateBase = StrToDate(cdsItems[0], FormatSettings);
				if (DateBase != DateNow) {
					cds->Append("");
					cdsItemsNew[0] = DateNow.FormatString("dd.MM.yyyy");
					cdsItemsNew[1] = "0";
					cdsItemsNew[2] = "0";
					cdsItemsNew[3] = "00:00:00";
					// Form1->ClientDataSet1->Append();
					// Form1->ClientDataSet1->FieldByName("Дата")
					// ->AsDateTime = DateNow;
					// Form1->ClientDataSet1->FieldByName("Отправлено")
					// ->AsInteger = 0;
					// Form1->ClientDataSet1->FieldByName("Ошибки")->AsInteger = 0;
				}
				else {
					cdsItemsNew[0] = cdsItems[0];
					cdsItemsNew[1] = cdsItems[1];
					cdsItemsNew[2] = cdsItems[2];
					cdsItemsNew[3] = cdsItems[3];
					cdsItemsNew[4] = cdsItems[4];
					cdsItemsNew[5] = cdsItems[5];
				};
			}
			else {
				cds->Append("");
				cdsItemsNew[0] = DateNow.FormatString("dd.MM.yyyy");
				cdsItemsNew[1] = "0";
				cdsItemsNew[2] = "0";
				cdsItemsNew[3] = "00:00:00";
				// Form1->ClientDataSet1->Append();
				// Form1->ClientDataSet1->FieldByName("Дата")
				// ->AsDateTime = DateNow;
				// Form1->ClientDataSet1->FieldByName("Отправлено")->AsInteger = 0;
				// Form1->ClientDataSet1->FieldByName("Ошибки")->AsInteger = 0;
			};
			cdsItemsNew[1] =
				IntToStr(StrToInt(cdsItemsNew[1]) +
				Form1->MyLittleDateStat[i].DateSucc);
			cdsItemsNew[2] =
				IntToStr(StrToInt(cdsItemsNew[2]) +
				Form1->MyLittleDateStat[i].DateErr);
			TDateTime time;
			try {
				time = StrToTime(cdsItemsNew[3]);
				// Form1->ClientDataSet1->FieldByName("Время")->AsDateTime;
			}
			catch (...) {
				time = EncodeTime(0, 0, 0, 0);
			}

			// Form1->ClientDataSet1->Edit();
			// Form1->ClientDataSet1->FieldByName("Отправлено")
			// ->AsInteger += Form1->MyLittleDateStat[i].DateSucc;
			Form1->MyLittleDateStat[i].DateSucc = 0;
			// Form1->ClientDataSet1->FieldByName("Ошибки")
			// ->AsInteger += Form1->MyLittleDateStat[i].DateErr;
			Form1->MyLittleDateStat[i].DateErr = 0;

			int statLifeThread[1000];
			int lifeThread = 0;
			int statThreadsCount;
			WaitForSingleObject(hMutex[i][1], INFINITE);
			statThreadsCount = StatCompany[i].statThreadsCount;
			ReleaseMutex(hMutex[i][1]);
			lifeThread = statThreadsCount;
			if (lifeThread > 0) {

				time += EncodeTime(0, 0, 10, 0);

				WaitForSingleObject(hMutex[i][16], INFINITE); // дата
				TStringList *tempDate = new TStringList;
				try {
					tempDate->LoadFromFile(ExtractFileDir(ParamStr(0)) +
						"\\Categories\\" + Form1->companies[i] +
						"\\Options\\EndDateTime.txt");
					WaitForSingleObject(hMutex[i][1], INFINITE);
					Form1->StatCompany[i].endDate.Val =
						StrToFloat(tempDate->operator[](0));
					ReleaseMutex(hMutex[i][1]);
				}
				catch (...) {
					WaitForSingleObject(hMutex[i][1], INFINITE);
					Form1->StatCompany[i].endDate.Val = 0;
					ReleaseMutex(hMutex[i][1]);
				}
				ReleaseMutex(hMutex[i][1]);
				delete tempDate;
				ReleaseMutex(hMutex[i][16]);
			};

			cdsItemsNew[3] = time.FormatString("HH:mm:SS"); ;
			cdsData = "";
			for (int v = 0; v < 6; v++) {
				cdsData += cdsItemsNew[v];
				cdsData += ";";
			};
			cds->Strings[cds->Count - 1] = cdsData;
			cds->SaveToFile(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
				Form1->companies[i] + "\\Options\\DataSend.txt");
			delete cds;

			/* cdsData = "";
			 for (int v = 0; v < 5; v++) {
			 cdsData += cdsItemsNew[v];
			 cdsData += ";";
			 };
			 cds->Strings[cds->Count - 1] = cdsData;
			 cds->SaveToFile(ExtractFileDir(ParamStr(0))
			 + "\\Categories\\" + Form1->companies[i] +
			 "\\Options\\DataSend.txt");
			 delete cds; */
			// Form1->ClientDataSet1->Post();
			// Form1->ClientDataSet1->Active = false;
			ReleaseMutex(hMutex[i][8]);

			WaitForSingleObject(hMutex[i][11], INFINITE); // отправленные
			if (Form1->SaveSendedList[i]->Count > 0) {
				String tempString;
				String path = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
					Form1->companies[i] + "\\SaveSended.txt";
				int len;
				std::ofstream f(AnsiString(path).c_str(), ios::app);
				if (!f) {
					//
				}
				else {
					for (int a = 0; a < Form1->SaveSendedList[i]->Count; a++) {
						tempString = Form1->SaveSendedList[i]->operator[]
							(a) + "\n";
						len = tempString.Length();
						f.write(AnsiString(tempString).c_str(), len);
					};
					f.close();
				};

				Form1->SaveSendedList[i]->Clear();
			};
			ReleaseMutex(hMutex[i][11]);
			WaitForSingleObject(hMutex[i][12], INFINITE); // Фильтры

			if (Form1->ErrorFilterListArrayCount[i] > 0) {
				TStringList *filtersCount = new TStringList;
				TStringList *filtersNames = new TStringList;
				filtersNames->Text = Form1->FilterOptions[i]->Text;
				for (int k = 1; k < filtersNames->Count; k++) {
					filtersCount->Append("0");
				};
				int findFilter;
				int count = Form1->ErrorFilterListArrayCount[i];
				String filter, user, stroka, path;
				if (DirectoryExists(ExtractFileDir(ParamStr(0)) +
					"\\Categories\\" + Form1->companies[i] +
					"\\Filters\\Others") == false) {
					CreateDir(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
						Form1->companies[i] + "\\Filters\\Others");
				};
				int len;
				for (int a = 0; a < count; a++) {
					stroka = Form1->ErrorFilterListArray[i][a];
					filter = stroka.SubString(1, stroka.Pos(" - ") - 1);
					findFilter = -1;
					for (int b = 1; b < filtersNames->Count; b++) {
						if (filtersNames->operator[](b).Compare(filter) == 0) {
							findFilter = b - 1;
							break;
						};
					};
					if (findFilter >= 0) {
						int ghdTemp =
							StrToInt(filtersCount->operator[](findFilter));
						filtersCount->Strings[findFilter] =
							IntToStr(StrToInt(filtersCount->operator[]
							(findFilter)) + 1);
						int hgTemp =
							StrToInt(filtersCount->operator[](findFilter));
						if (StrToInt(filtersCount->operator[](findFilter)) >=
							MaxCountFilters[i]) {
							int time = 0;
							WaitForSingleObject(hMutex[i][25], INFINITE);
							time = Form1->sleepInThreadTime[i];
							ReleaseMutex(hMutex[i][25]);
							ShowButtons(false, false, i, time);
						};
					};

					user = stroka.SubString(stroka.Pos(" - ") + 3,
						stroka.Length() - stroka.Pos(" - ") - 2);
					String path =
						(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
						Form1->companies[i] + "\\Filters\\" + filter +
						"\\Users.txt");
					std::ofstream f(AnsiString(path).c_str(), ios::app);
					if (!f) {
						//
					}
					else {
						user += "\n";
						len = user.Length();
						f.write(AnsiString(user).c_str(), len);
					};
					f.close();
				};
				Form1->ErrorFilterListArrayCount[i] = 0;
				delete filtersNames;
				delete filtersCount;
			};

			ReleaseMutex(hMutex[i][12]);
			WaitForSingleObject(hMutex[i][13], INFINITE); // Инкремент
			int inc = 0;
			TStringList *temp = new TStringList;
			try {
				temp->LoadFromFile(ExtractFileDir(ParamStr(0)) +
					"\\Categories\\" + Form1->companies[i] +
					"\\Options\\MessagesAllTime.txt");
				inc = StrToInt(temp->operator[](0));
			}
			catch (...) {
				WaitForSingleObject(hMutex[200][0], INFINITE);
				try {
					Form1->Memo1->Lines->Append
						("ошибка загрузки MessageAllTime.txt");
				}
				catch (...) {
					//
				}
				ReleaseMutex(hMutex[200][0]);
				inc = 0;
			}
			inc += Form1->IncrementAllTime[i];
			Form1->IncrementAllTime[i] = 0;
			temp->Text = IntToStr(inc);
			try {
				temp->SaveToFile(ExtractFileDir(ParamStr(0)) +
					"\\Categories\\" + Form1->companies[i] +
					"\\Options\\MessagesAllTime.txt");
			}
			catch (...) {
				try {
					Form1->Memo1->Lines->Append
						("ошибка сохранения MessageAllTime.txt");
				}
				catch (...) {
					//
				}
			}
			delete temp;
			WaitForSingleObject(hMutex[i][1], INFINITE);
			Form1->StatCompany[i].statMessageAllTime = inc;
			ReleaseMutex(hMutex[i][1]);
			ReleaseMutex(hMutex[i][13]);
		};
	}
	catch (System::Sysutils::Exception * ex) {
		WaitForSingleObject(hMutex[200][0], INFINITE);
		try {
			Form1->Memo1->Lines->Append("Ошибка в DateTimer: " + ex->Message);
		}
		catch (...) {
			//
		}
		ReleaseMutex(hMutex[200][0]);
	}
	catch (...) {
		WaitForSingleObject(hMutex[200][0], INFINITE);
		try {
			Form1->Memo1->Lines->Append("Ошибка в DateTimer");
		}
		catch (...) {
			//
		}
		ReleaseMutex(hMutex[200][0]);
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::StringGrid4DblClick(TObject *Sender) {
	String temp = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
		Form1->companies[nowIndexCompany] + "\\Bases\\" +
		StringGrid4->Cells[0][StringGrid4->Row] + ".txt";
	if (StringGrid4->Cells[0][StringGrid4->Row].Length() > 0)
		ShellExecute(NULL, "open", AnsiString(temp).c_str(), NULL, NULL,
		SW_SHOWNORMAL);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::N9Click(TObject *Sender) {
	if (StringGrid4->Cells[0][StringGrid4->Row].Length() > 0) {
		try {
			TStringList *WhiteList = new TStringList;
			char * path =
				AnsiString(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
				Form1->companies[nowIndexCompany] + "\\Bases\\" +
				StringGrid4->Cells[0][StringGrid4->Row] + ".txt").c_str();
			int countBase = 0;
			std::ifstream f(path, std::ios::in | std::ios::binary);
			std::string s;
			String S;
			if (!f) {
				Form1->Label42->Caption = CheckLang[92];
			}
			else {
				while (getline(f, s)) {
					countBase++;
				};
				Form1->ProgressBar1->Position = 0;
			};
			f.close();
			float floatCountBase = countBase, indexBase = 0;
			std::ifstream f1(path, std::ios::in | std::ios::binary);
			if (!f1) {
				Form1->Label42->Caption = CheckLang[92];
			}
			else {
				Form1->Label42->Caption = CheckLang[101];
				while (getline(f1, s)) {
					if ((int)(indexBase / floatCountBase * 100) <
						(int)((indexBase + 1) / floatCountBase * 100)) {
						Form1->ProgressBar1->Position =
							(int)((indexBase + 1) / floatCountBase * 100);
					};
					indexBase++;
					S = String(s.data());
					int find1 = S.Pos("\r");
					while (find1 > 0) {
						S.Delete(find1, 1);
						find1 = S.Pos("\r");
					};
					find1 = S.Pos("\n");
					while (find1 > 0) {
						S.Delete(find1, 1);
						find1 = S.Pos("\n");
					};
					WhiteList->Append(S);
				};
				f1.close();
				Form1->Label42->Caption = CheckLang[107] + "...";
				for (int i = 0; i < WhiteList->Count; i++) {
					WhiteList->Exchange(i, myRand(WhiteList->Count));
				};
				Form1->Label42->Caption = CheckLang[98] + "...";
				WhiteList->SaveToFile(ExtractFileDir(ParamStr(0)) +
					"\\Categories\\" + Form1->companies[nowIndexCompany] +
					"\\Bases\\" + StringGrid4->Cells[0][StringGrid4->Row] +
					".txt");
				Form1->Label42->Caption = CheckLang[83];
			};
			delete WhiteList;

		}
		catch (System::Sysutils::Exception * ex) {
			Form1->Label42->Caption = ex->Message;
		}
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit39Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "39", Edit39->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton56Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		Form14->PathBase = Edit12->Text;
		Form14->PathFilters = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
			Form1->companies[nowIndexCompany] + "\\Filters\\";
		Form14->FiltersList->Clear();
		for (int i = 0; i < StringGrid2->RowCount; i++) {
			Form14->FiltersList->Append(StringGrid2->Cells[0][i]);
		};
		Form14->Show();
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton57Click(TObject *Sender) {
	if (MessageDlg("Вы уверены, что хотите очистить все фильтры?",
		mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0) == mrYes) {
		for (int i = 0; i < StringGrid2->RowCount; i++) {
			try {
				DeleteFile(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
					Form1->companies[nowIndexCompany] + "\\Filters\\" +
					StringGrid2->Cells[0][i] + "\\Users.txt");

			}
			catch (...) {
				//
			}
		};
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton59Click(TObject *Sender) {
	Form16->filtersList->Clear();
	for (int i = 0; i < StringGrid2->RowCount; i++) {
		Form16->filtersList->Append(StringGrid2->Cells[0][i]);
	};
	Form16->Edit1->Text = IntToStr(Form1->MaxCountFilters[nowIndexCompany]);
	Form16->indexCompany = nowIndexCompany;
	Form16->Show();
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton65Click(TObject *Sender) {
	if (Edit12->Text.Length() > 0) {
		char * path = AnsiString(Edit12->Text).c_str();
		int countStrings = 0;
		std::ifstream f(path, std::ios::in | std::ios::binary);
		std::string s;
		String S;
		if (!f) {
			Label46->Caption = "";
		}
		else {
			while (getline(f, s)) {
				countStrings++;
			};
			Label46->Caption = IntToStr(countStrings) + " (" +
				Form1->companies[nowIndexCompany] + ")";
		};
	}
	else {
		Label46->Caption = "";
	}
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton66Click(TObject *Sender) {
	// Запись логов
	WaitForSingleObject(hMutex[nowIndexCompany][17], INFINITE);
	if (Form1->Logs[nowIndexCompany]->Count > 0) {
		String tempString;
		char * path =
			AnsiString(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
			Form1->companies[nowIndexCompany] + "\\Log.txt").c_str();
		std::ofstream f(path, ios::app);
		if (!f) {
			//
		}
		else {
			for (int a = 0; a < Form1->Logs[nowIndexCompany]->Count; a++) {
				tempString = Form1->Logs[nowIndexCompany]->operator[](a) + "\n";
				f.write(AnsiString(tempString).c_str(), tempString.Length());
			};
		};
		WaitForSingleObject(hMutex[200][0], INFINITE);
		try {
			Form1->Memo1->Lines->Append(Form1->Logs[nowIndexCompany]->Text);
		}
		catch (...) {
			//
		}
		ReleaseMutex(hMutex[200][0]);
		Form1->Logs[nowIndexCompany]->Clear();
	};
	ReleaseMutex(hMutex[nowIndexCompany][17]);
	// Запись логов конец
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::IdMessage1InitializeISO
	(System::WideChar &VHeaderEncoding, UnicodeString &VCharSet) {
	VHeaderEncoding = 'B';
	VCharSet = "UTF-8";
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit46Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "46", Edit46->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit47Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "47", Edit47->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit48Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "48", Edit48->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit49Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "49", Edit49->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit50Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "50", Edit50->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit51Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "51", Edit51->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit52Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "52", Edit52->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit53Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "53", Edit53->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit54Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "54", Edit54->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit55Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "55", Edit55->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::ComboBox19Select(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteInteger("ComboBox", "19", ComboBox19->ItemIndex);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::ComboBox20Select(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteInteger("ComboBox", "20", ComboBox20->ItemIndex);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton68Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		Form20->Caption = Form1->companies[nowIndexCompany];
		Form20->indexCompany = nowIndexCompany;
		Form20->Show();
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton69Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		TStringList *temp = new TStringList;
		HeaderSettings tHeaderSettings;
		ImageMacros img;
		// Загружаем пользовательские макросы
		TSearchRec Search;
		tHeaderSettings.tUserMacrosCount = 0;
		temp->Clear();
		AnsiString Path = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
			Form1->companies[nowIndexCompany] + "\\Macros";
		if (FindFirst(Path + "\\*", faDirectory, Search) == 0) {
			do {
				if (Search.Name == "." || Search.Name == "..")
					continue;
				tHeaderSettings.tUserMacrosIndex
					[tHeaderSettings.tUserMacrosCount] = 0;
				tHeaderSettings.tUserMacrosName
					[tHeaderSettings.tUserMacrosCount] = Search.Name;
				tHeaderSettings.tUserMacrosPath
					[tHeaderSettings.tUserMacrosCount] =
					ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
					Form1->companies[nowIndexCompany] + "\\Macros\\" +
					Search.Name;
				tHeaderSettings.tUserMacrosCount++;
			}
			while (FindNext(Search) == 0);
			FindClose(Search);
		};
		// Имя получателя
		if (Form1->CheckBox1->Checked == true) {
			tHeaderSettings.tRandomFromName = true;
			tHeaderSettings.tCountFromName = Form1->ComboBox1->Items->Count;
			for (int z = 0; z < Form1->ComboBox1->Items->Count; z++) {
				tHeaderSettings.tFromName[z] =
					Form1->ComboBox1->Items->operator[](z);
			};
		}
		else {
			tHeaderSettings.tRandomFromName = false;
			tHeaderSettings.tCountFromName = 1;
			tHeaderSettings.tFromName[0] =
				Form1->ComboBox1->Items->operator[]
				(Form1->ComboBox1->ItemIndex);
		};
		// Адрес получателя

		if (Form1->CheckBox2->Checked == true) {
			tHeaderSettings.tRandomFromAddress = true;
			tHeaderSettings.tCountFromAddress = Form1->ComboBox2->Items->Count;
			for (int z = 0; z < Form1->ComboBox2->Items->Count; z++) {
				tHeaderSettings.tFromAddress[z] =
					Form1->ComboBox2->Items->operator[](z);
			};
		}
		else {
			tHeaderSettings.tRandomFromAddress = false;
			tHeaderSettings.tCountFromAddress = 1;
			tHeaderSettings.tFromAddress[0] =
				Form1->ComboBox2->Items->operator[]
				(Form1->ComboBox2->ItemIndex);
		};
		// Тема
		if (Form1->CheckBox3->Checked == true) {
			tHeaderSettings.tRandomSubject = true;
			tHeaderSettings.tCountSubject = Form1->ComboBox3->Items->Count;
			for (int z = 0; z < Form1->ComboBox3->Items->Count; z++) {
				tHeaderSettings.tSubject[z] =
					Form1->ComboBox3->Items->operator[](z);
			};
		}
		else {
			tHeaderSettings.tRandomSubject = false;
			tHeaderSettings.tCountSubject = 1;
			tHeaderSettings.tSubject[0] =
				Form1->ComboBox3->Items->operator[]
				(Form1->ComboBox3->ItemIndex);
		};
		// Boundary
		tHeaderSettings.tBoundary = Form1->Edit11->Text;

		try {
			temp->LoadFromFile(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
				Form1->companies[nowIndexCompany] + "\\Options\\UsedFonts.txt");
		}
		catch (...) {
			temp->Clear();
		}
		Graphics::TBitmap *bmp;
		Graphics::TBitmap *bmp1;
		TPicture *pic;
		TJPEGImage *jpegi;
		TMemoryStream *stream;
		TMemoryStream *buffer;
		String link;
		TRect rect;
		int widthImage, compress, moveX, moveY, widthCanvas, heightCanvas,
			rezatNa;
		double W, H;
		try {
			// Левый верхний угол картинки
			moveX = StrToInt(Edit25->Text) +
				rand() % (StrToInt(Edit26->Text) - StrToInt(Edit25->Text) + 1);
			moveY = StrToInt(Edit27->Text) +
				rand() % (StrToInt(Edit28->Text) - StrToInt(Edit27->Text) + 1);
			rect.Left = moveX;
			rect.Top = moveY;
			// Правый нижний угол картинки
			widthCanvas = StrToInt(Edit19->Text) +
				rand() % (StrToInt(Edit20->Text) - StrToInt(Edit19->Text) + 1);
			heightCanvas = StrToInt(Edit21->Text) +
				rand() % (StrToInt(Edit22->Text) - StrToInt(Edit21->Text) + 1);
			pic = new TPicture();
			pic->LoadFromFile(Edit15->Text);
			// TEXT
			int countText = 0;
			String ImageText[200];
			for (int i = 0; i < CheckListBox8->Items->Count; i++) {
				if (CheckListBox8->Checked[i] == true) {
					ImageText[countText] = CheckListBox8->Items->operator[](i);
					countText++;
				};
			};
			for (int s = 0; s < countText; s++) {
				Graphics::TBitmap *bmp3 = new Graphics::TBitmap;
				bmp3->Assign(pic->Graphic);
				int rr, gg, bb;
				String text = ImageText[s];
				int fromR, fromG, fromB, toR, toG, toB;
				int styl;
				int size, fromSize, toSize;
				int align;
				int X, Y;
				String texts[200];
				int countTexts = 0;
				int findText = text.Pos("              ");
				if (findText > 0) {
					text.Delete(1, 29);
					findText = text.Pos("_");
					if (findText > 0)
						fromR = StrToInt(text.SubString(1, findText - 1));
					text.Delete(1, findText);
					findText = text.Pos("_");
					if (findText > 0)
						fromG = StrToInt(text.SubString(1, findText - 1));
					text.Delete(1, findText);
					findText = text.Pos("_");
					if (findText > 0)
						fromB = StrToInt(text.SubString(1, findText - 1));
					text.Delete(1, findText);
					findText = text.Pos("_");
					if (findText > 0)
						toR = StrToInt(text.SubString(1, findText - 1));
					text.Delete(1, findText);
					findText = text.Pos("_");
					if (findText > 0)
						toG = StrToInt(text.SubString(1, findText - 1));
					text.Delete(1, findText);
					findText = text.Pos("_");
					if (findText > 0)
						toB = StrToInt(text.SubString(1, findText - 1));
					text.Delete(1, findText);
					findText = text.Pos("_");
					if (findText > 0)
						align = StrToInt(text.SubString(1, findText - 1));
					text.Delete(1, findText);
					findText = text.Pos("_");
					if (findText > 0)
						styl = StrToInt(text.SubString(1, findText - 1));
					text.Delete(1, findText);
					findText = text.Pos("_");
					if (findText > 0)
						fromSize = StrToInt(text.SubString(1, findText - 1));
					text.Delete(1, findText);
					findText = text.Pos("_");
					if (findText > 0)
						toSize = StrToInt(text.SubString(1, findText - 1));
					text.Delete(1, findText);
					findText = text.Pos("_");
					if (findText > 0)
						X = StrToInt(text.SubString(1, findText - 1));
					text.Delete(1, findText);
					findText = text.Pos("_");
					if (findText > 0)
						Y = StrToInt(text.SubString(1, findText - 1));
					text.Delete(1, findText);
					findText = text.Pos("_;");
					while (findText > 0) {
						texts[countTexts] = text.SubString(1, findText - 1);
						countTexts++;
						text.Delete(1, findText + 1);
						findText = text.Pos("_;");
					};
					if (fromR > toR)
						fromR = toR;
					if (fromG > toG)
						fromR = toG;
					if (fromB > toB)
						fromR = toB;
					rr = fromR + rand() % (toR - fromR + 1);
					gg = fromG + rand() % (toG - fromG + 1);
					bb = fromB + rand() % (toB - fromB + 1);
					bmp3->Canvas->Font->Color = (TColor)RGB(rr, gg, bb);
					// SetBkMode(pic->Bitmap->Canvas->Handle,OPAQUE);
					bmp3->Canvas->Brush->Style = bsClear;
					// SetTextAlign(bmp3->Canvas->Handle, TA_CENTER);  //рандомить
					if (styl == 0)
						styl = 2 + rand() % 3;
					if (styl == 2)
						bmp3->Canvas->Font->Style =
							bmp3->Canvas->Font->Style << fsBold;
					if (styl == 3)
						bmp3->Canvas->Font->Style =
							bmp3->Canvas->Font->Style << fsItalic;
					if (styl == 4)
						bmp3->Canvas->Font->Style =
							bmp3->Canvas->Font->Style << fsUnderline;
					int countFonts = temp->Count;
					if (countFonts > 0)
						bmp3->Canvas->Font->Name =
							temp->operator[](rand() % countFonts);
					if (fromSize > toSize)
						fromSize = toSize;
					bmp3->Canvas->Font->Size =
						fromSize + rand() % (toSize - fromSize + 1);
					int xx = X;
					for (int littleText = 0; littleText < countTexts;
					littleText++) {
						X = xx;
						ThreadData *td = new ThreadData;
						String decMac[9];
						for (int yy = 0; yy < 9; yy++) {
							decMac[yy] = "DecodingBoundary";
						}
						texts[littleText] =
							DecodingMacros(texts[littleText], "DecodingMessage",
							"DecodingFromName", "DecodingFromAddress",
							"DecodingSubject", "DecodingEncoding", decMac,
							"socks->Host", "recipient", td);
						delete td;
						if (align == 0)
							align = 1 + rand() % 3;
						if (align == 1)
							X += (bmp3->Width - X) / 2 - bmp3->Canvas->TextWidth
								(texts[littleText]) / 2;
						if (align == 2)
							X = bmp3->Width - bmp3->Canvas->TextWidth
								(texts[littleText]) - X;
						bmp3->Canvas->TextOutA(X, Y, texts[littleText]);
						Y += bmp3->Canvas->TextHeight(texts[littleText]) + 10;
					};
					pic->Assign(bmp3);
					Form21->Image1->Picture->Assign(pic);
					Form21->Show();
				};
			};
		}
		catch (System::Sysutils::Exception * ex) {
			ShowMessage("Ошибка " + ex->Message);
		}
		catch (...) {
			ShowMessage("Ошибка");
		}
		delete temp;
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton70Click(TObject *Sender) {
	String param = "Текст " + IntToStr(CheckListBox8->Items->Count + 1) +
		"                              ";
	param += Edit46->Text + "_";
	param += Edit47->Text + "_";
	param += Edit48->Text + "_";
	param += Edit49->Text + "_";
	param += Edit50->Text + "_";
	param += Edit51->Text + "_";
	param += IntToStr(ComboBox19->ItemIndex) + "_";
	param += IntToStr(ComboBox20->ItemIndex) + "_";
	param += Edit52->Text + "_";
	param += Edit53->Text + "_";
	param += Edit54->Text + "_";
	param += Edit55->Text + "_";
	for (int i = 0; i < RichEdit6->Lines->Count; i++) {
		param += RichEdit6->Lines->operator[](i) + "_;";
	};
	CheckListBox8->Items->Append(param);
	CheckListBox8->Items->SaveToFile(ExtractFileDir(ParamStr(0)) +
		"\\Categories\\" + Form1->companies[nowIndexCompany] +
		"\\Options\\TextParams.txt");
	CheckListBox8->Selected[CheckListBox8->Items->Count - 1] = true;
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::CheckListBox8Click(TObject *Sender) {
	if (CheckListBox8->ItemIndex >= 0) {
		try {
			String params = CheckListBox8->Items->operator[]
				(CheckListBox8->ItemIndex);
			int find = params.Pos("          ");
			if (find > 0) {
				params.Delete(1, find + 29);
				find = params.Pos("_");
				if (find > 0) {
					Edit46->Text = params.SubString(1, find - 1);
					params.Delete(1, find);
				};
				find = params.Pos("_");
				if (find > 0) {
					Edit47->Text = params.SubString(1, find - 1);
					params.Delete(1, find);
				};
				find = params.Pos("_");
				if (find > 0) {
					Edit48->Text = params.SubString(1, find - 1);
					params.Delete(1, find);
				};
				find = params.Pos("_");
				if (find > 0) {
					Edit49->Text = params.SubString(1, find - 1);
					params.Delete(1, find);
				};
				find = params.Pos("_");
				if (find > 0) {
					Edit50->Text = params.SubString(1, find - 1);
					params.Delete(1, find);
				};
				find = params.Pos("_");
				if (find > 0) {
					Edit51->Text = params.SubString(1, find - 1);
					params.Delete(1, find);
				};
				find = params.Pos("_");
				if (find > 0) {
					ComboBox19->ItemIndex =
						StrToInt(params.SubString(1, find - 1));
					params.Delete(1, find);
				};
				find = params.Pos("_");
				if (find > 0) {
					ComboBox20->ItemIndex =
						StrToInt(params.SubString(1, find - 1));
					params.Delete(1, find);
				};
				find = params.Pos("_");
				if (find > 0) {
					Edit52->Text = params.SubString(1, find - 1);
					params.Delete(1, find);
				};
				find = params.Pos("_");
				if (find > 0) {
					Edit53->Text = params.SubString(1, find - 1);
					params.Delete(1, find);
				};
				find = params.Pos("_");
				if (find > 0) {
					Edit54->Text = params.SubString(1, find - 1);
					params.Delete(1, find);
				};
				find = params.Pos("_");
				if (find > 0) {
					Edit55->Text = params.SubString(1, find - 1);
					params.Delete(1, find);
				};
				RichEdit6->Clear();
				find = params.Pos("_;");
				while (find > 0) {
					RichEdit6->Lines->Append(params.SubString(1, find - 1));
					params.Delete(1, find + 1);
					find = params.Pos("_;");
				};
			};
		}
		catch (System::Sysutils::Exception * ex) {
			ShowMessage(ex->Message);
		}
		catch (...) {
			ShowMessage("Неизвестная ошибка");
		}
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton71Click(TObject *Sender) {
	if (CheckListBox8->ItemIndex >= 0) {
		if (MessageDlg("Вы действительно хотите удалить настройку ?",
			mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0) == mrYes) {
			TStringList *temp = new TStringList;
			try {
				temp->LoadFromFile(ExtractFileDir(ParamStr(0)) +
					"\\Categories\\" + Form1->companies[nowIndexCompany] +
					"\\Options\\TextParams.txt");
			}
			catch (...) {
				//
			}
			if (temp->Count == CheckListBox8->Items->Count) {
				temp->Delete(CheckListBox8->ItemIndex);
				String rec;
				int find1, find2, number = 0;
				for (int i = CheckListBox8->ItemIndex; i < temp->Count; i++) {
					rec = temp->operator[](i);
					find1 = rec.Pos(" ");
					if (find1 > 0) {
						find2 = rec.SubString(find1 + 1, rec.Length() - find1)
							.Pos(" ");
						if (find2 > 0) {
							number =
								StrToInt(rec.SubString(find1 + 1, find2 - 1));
							rec.Delete(find1 + 1, find2 - 1);
							rec.Insert(IntToStr(number - 1), find1 + 1);
							temp->Strings[i] = rec;
						};
					};
				};
				temp->SaveToFile(ExtractFileDir(ParamStr(0)) +
					"\\Categories\\" + Form1->companies[nowIndexCompany] +
					"\\Options\\TextParams.txt");
				CheckListBox8->Items->Assign(temp);
				for (int i = 0; i < CheckListBox8->Items->Count; i++) {
					CheckListBox8->Selected[i] = false;
				};
			}
			else {
				ShowMessage(
					"Количество записей не совпадает. Перезапустите программу.");
			}
			delete temp;
		};
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::CheckListBox8ClickCheck(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		String clb8 = "";
		for (int i = 0; i < CheckListBox8->Items->Count; i++) {
			if (CheckListBox8->Checked[i] == true) {
				clb8 += IntToStr(i) + "_";
			};
		};
		Ini->WriteString("CheckListBox", "8", clb8);
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton72Click(TObject *Sender) {
	if (CheckListBox8->ItemIndex >= 0) {
		String param = "Текст " + IntToStr(CheckListBox8->ItemIndex + 1) +
			"                              ";
		param += Edit46->Text + "_";
		param += Edit47->Text + "_";
		param += Edit48->Text + "_";
		param += Edit49->Text + "_";
		param += Edit50->Text + "_";
		param += Edit51->Text + "_";
		param += IntToStr(ComboBox19->ItemIndex) + "_";
		param += IntToStr(ComboBox20->ItemIndex) + "_";
		param += Edit52->Text + "_";
		param += Edit53->Text + "_";
		param += Edit54->Text + "_";
		param += Edit55->Text + "_";
		for (int i = 0; i < RichEdit6->Lines->Count; i++) {
			param += RichEdit6->Lines->operator[](i) + "_;";
		};
		CheckListBox8->Items->Strings[CheckListBox8->ItemIndex] = param;
		CheckListBox8->Items->SaveToFile(ExtractFileDir(ParamStr(0)) +
			"\\Categories\\" + Form1->companies[nowIndexCompany] +
			"\\Options\\TextParams.txt");
		// CheckListBox8->Selected[CheckListBox8->Items->Count - 1] = true;
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::CheckBox24Click(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteBool("CheckBox", "24", CheckBox24->Checked);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton74Click(TObject *Sender) {
	Form23->Show();
}
// ---------------------------------------------------------------------------

String GetDKIM(String domain) {
	String ret = "";
	String Text;
	TStringList * temp = new TStringList;
	Text = "http://dkimcore.org/c/keys";
	String postD = "";
	postD += "domain=";
	postD += EncodeURL(domain);
	THTTPSend *http = new THTTPSend;
	http->Clear();
	http->Document->Clear();
	http->MimeType = "application/x-www-form-urlencoded";
	temp->Text = postD;
	temp->SaveToStream(http->Document);
	http->Document->Size = postD.Length();
	http->Document->Position = 0;
	http->HTTPMethod("POST", Text);
	for (int i = 0; i < http->Headers->Count; i++) {
		if (http->Headers->operator[](i).SubString(1,
			8).Compare("Location") == 0) {
			Text = http->Headers->operator[](i);
			int find = Text.Pos("http");
			if (find > 0) {
				Text.Delete(1, find - 1);
				http->Clear();
				http->Document->Clear();
				http->MimeType = "application/x-www-form-urlencoded";
				temp->Text = postD;
				temp->SaveToStream(http->Document);
				http->Document->Size = postD.Length();
				http->Document->Position = 0;
				http->HTTPMethod("GET", Text);
			}
			else {
				ShowMessage("Не удалось получить dkim ключи");
			}
			break;
		}
		else {
			if (i + 1 == http->Headers->Count)
				ShowMessage("Не удалось получить dkim ключи");
		}
	}
	http->Document->Position = 0;
	temp->LoadFromStream(http->Document);
	ret = temp->Text;
	delete temp;
	return ret;
}

String EasyPublicKey(String t) {
	String text = t;
	int find = text.Pos(" ");
	while (find > 0) {
		text.Delete(find, 1);
		find = text.Pos(" ");
	}
	find = text.Pos("\"");
	while (find > 0) {
		text.Delete(find, 1);
		find = text.Pos("\"");
	}
	find = text.Pos("\r");
	while (find > 0) {
		text.Delete(find, 1);
		find = text.Pos("\r");
	}
	find = text.Pos("\n");
	while (find > 0) {
		text.Delete(find, 1);
		find = text.Pos("\n");
	}
	return text;
}

void __fastcall TForm1::SpeedButton75Click(TObject *Sender) {
	String getDKIM = GetDKIM(Edit59->Text);
	// String getDKIM = GetDKIM(ComboBox7->Text);
	TStringList *temp = new TStringList;
	// temp->SaveToFile("key.txt");
	String privateKey, publicKey;
	int find1, find2;
	find1 = getDKIM.Pos("-----BEGIN RSA PRIVATE KEY-----");
	find2 = getDKIM.Pos("-----END RSA PRIVATE KEY-----");
	privateKey = getDKIM.SubString(find1, find2 - find1 + 29);
	String str1, str2;
	str1 = "This is the public key in a format for use in a bind 9 zone file";
	str2 = "Download bind format key";
	find1 = getDKIM.Pos(str1);
	find2 = getDKIM.Pos(str2);
	publicKey = getDKIM.SubString(find1 + str1.Length() + 11,
		find2 - (find1 + str1.Length() + 11) - 31);
	RichEdit8->Text = privateKey;
	publicKey = EasyPublicKey(publicKey);
	find1 = publicKey.Pos("._domainkey.");
	String selector = publicKey.SubString(1, find1 - 1);
	find1 = publicKey.Pos("(");
	while (find1 > 0) {
		publicKey.Delete(1, find1);
		find1 = publicKey.Pos("(");
	}
	find1 = publicKey.Pos(")");
	String intxt = publicKey.SubString(1, find1 - 1);
	Edit34->Text = intxt;
	Edit35->Text = selector;
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton77Click(TObject *Sender) {
	if (nowIndexCompany >= 0)
		OpenAuthAccount->Execute();
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::OpenAuthAccountCanClose(TObject *Sender, bool &CanClose)
{
	RichEdit5->Lines->LoadFromFile(OpenAuthAccount->FileName);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::ComboBox22Select(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		Ini->WriteInteger("ComboBox", "22", ComboBox22->ItemIndex);
		if (ComboBox22->ItemIndex == 0) {
			SpeedButton74->Visible = true;
			Panel12->Height = 65;
			GroupBox5->Visible = true;
			CheckBox14->Visible = true;
		}
		else {
			SpeedButton74->Visible = false;
			Panel12->Height = 33;
			GroupBox5->Visible = false;
			CheckBox14->Visible = false;
		};
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::CheckBox25Click(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteBool("CheckBox", "25", CheckBox25->Checked);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit60Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "60", Edit60->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton78Click(TObject *Sender) {
	if (nowIndexCompany >= 0)
		OpenProxy->Execute();
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::OpenProxyCanClose(TObject *Sender, bool &CanClose) {
	RichEdit4->Lines->LoadFromFile(OpenProxy->FileName);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton79Click(TObject *Sender) {
	RichEdit4->Text = GetProxy(Edit60->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton80Click(TObject *Sender) {
	TStringList *temp = new TStringList;
	temp->Text = RichEdit5->Text;
	for (int i = 0; i < temp->Count; i++) {
		temp->Exchange(i, rand() % temp->Count);
	};
	RichEdit5->Text = temp->Text;
	delete temp;
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton81Click(TObject *Sender) {
	TStringList *temp = new TStringList;
	temp->Text = RichEdit4->Text;
	for (int i = 0; i < temp->Count; i++) {
		temp->Exchange(i, rand() % temp->Count);
	};
	RichEdit4->Text = temp->Text;
	delete temp;
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::ComboBox22Change(TObject *Sender) {
	if (ComboBox22->ItemIndex == 0) {
		SpeedButton74->Visible = true;
		Panel12->Height = 65;
		GroupBox5->Visible = true;
		CheckBox14->Visible = true;
	}
	else {
		SpeedButton74->Visible = false;
		Panel12->Height = 33;
		GroupBox5->Visible = false;
		CheckBox14->Visible = false;
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit64Change(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		Ini->WriteInteger("sleep", "InThread", StrToInt(Edit64->Text));
		WaitForSingleObject(hMutex[nowIndexCompany][25], INFINITE);
		Form1->sleepInThread[nowIndexCompany] = StrToInt(Edit64->Text);
		ReleaseMutex(hMutex[nowIndexCompany][25]);
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::FormResize(TObject *Sender) {
	if (!ini) // OnResize/OnCanResize fire while the DFM loads, before the constructor creates ini
		return;
	ini->WriteInteger("Form1", "X", Form1->Left);
	ini->WriteInteger("Form1", "Y", Form1->Top);
	ini->WriteInteger("Form1", "Width", Form1->Width);
	ini->WriteInteger("Form1", "Height", Form1->Height);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::FormCanResize(TObject *Sender, int &NewWidth,
	int &NewHeight, bool &Resize) {
	if (!ini) // OnResize/OnCanResize fire while the DFM loads, before the constructor creates ini
		return;
	ini->WriteInteger("Form1", "X", Form1->Left);
	ini->WriteInteger("Form1", "Y", Form1->Top);
	ini->WriteInteger("Form1", "Width", Form1->Width);
	ini->WriteInteger("Form1", "Height", Form1->Height);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::CheckBox21Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		Ini->WriteBool("CheckBox", "21", CheckBox21->Checked);
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton76Click(TObject *Sender) {
	String r8, r9;
	r8 = RichEdit8->Text;
	String tempString;
	String domainName, selectorName;
	if (DirectoryExists(ExtractFileDir(ParamStr(0)) + "\\PrivateKey") == false)
	{
		CreateDir(ExtractFileDir(ParamStr(0)) + "\\PrivateKey");
	};
	int find;
	selectorName = Edit35->Text;
	domainName = Edit59->Text;
	TStringList *temp = new TStringList;
	temp->Text = r8;
	temp->Append("selector=" + selectorName);
	temp->SaveToFile(ExtractFileDir(ParamStr(0)) + "\\PrivateKey\\" +
		Edit59->Text + ".txt");
	delete temp;
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::N10Click(TObject *Sender) {
	int row = StringGrid3->Row;
	if (StringGrid3->Cells[0][row].Pos("Категория:") < 1) {
		if (MessageDlg
			("Вы уверены, что хотите обнулить статистику кампании - " +
			StringGrid3->Cells[0][row] + "?", mtConfirmation,
			TMsgDlgButtons() << mbYes << mbNo, 0) == mrYes) {
			int index = -1;
			for (int i = 1; i <= row; i++) {
				if (StringGrid3->Cells[0][i].Pos("Категория:") < 1) {
					index++;
				};
			}
			WaitForSingleObject(hMutex[index][1], INFINITE);
			StatCompany[index].statSendSuccess = 0;
			StatCompany[index].statSendError = 0;
			StatCompany[index].statBeginTime = 0;
			StatCompany[index].statEndTime = 0;
			StatCompany[index].statFullBaseCount = 0;
			ReleaseMutex(hMutex[index][1]);
		};
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::StringGrid3DrawCell(TObject *Sender, int ACol, int ARow,
	TRect &Rect, TGridDrawState State) {
	if (StringGrid3->Cells[0][ARow].Pos("Категория:") > 0) {
		StringGrid3->Canvas->Brush->Color = cl3DLight;
		// Здесь устанавливаем цвет ячейки
		StringGrid3->Canvas->FillRect(Rect); // Заливаем ячейку
		StringGrid3->Canvas->TextOutA(Rect.left + 1, Rect.Top + 1,
			StringGrid3->Cells[ACol][ARow]);
		// Поверх залитой ячейки пишим текст в этой ячейке
	}
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton84Click(TObject *Sender) {
	TStringList *fullbase = new TStringList;
	TStringList *sended = new TStringList;
	bool good = true;
	int countBase = 0;
	try {
		try {
			sended->LoadFromFile(ExtractFileDir(ParamStr(0)) +
				"\\Categories\\" + Form1->companies[nowIndexCompany] +
				"\\SaveSended.txt");
		}
		catch (...) {
			good = false;
			ShowMessage("Не удалось базу отправленных ящиков");
		}
		if (good == true) {
			int skip = 0;
			try {
				fullbase->LoadFromFile(Form1->Edit12->Text);
			}
			catch (...) {
				good = false;
				ShowMessage("Не удалось базу адресатов");
			}
			if (good == true) {
				sended->Sorted = true;
				int findSended;
				for (int p = 0; p < fullbase->Count; p++) {
					if (sended->Find(fullbase->operator[](p),
						findSended) == true) {
						fullbase->Delete(p);
						p--;
					};
				};
				/* if (Form1->Ini->ReadBool("Form22", "CheckBox1", false) == true)
				 {
				 int rejim = 0;
				 if (Form1->Ini->ReadBool("Form22", "RadioButton1",
				 false) == true)
				 rejim = 1;
				 if (Form1->Ini->ReadBool("Form22", "RadioButton2",
				 false) == true)
				 rejim = 2;
				 if (Form1->Ini->ReadBool("Form22", "RadioButton3",
				 true) == true)
				 rejim = 3;
				 if (rejim > 2) {
				 String testUser = ComboBox4->Items->operator[]
				 (ComboBox4->ItemIndex);
				 try {
				 int n = StrToInt(Form1->Ini->ReadString("Form22",
				 "Edit1", "0"));
				 if (n > 0) {
				 int inc = 0;
				 for (int l = 0; l < fullbase->Count; l++) {
				 if (inc >= n) {
				 fullbase->Insert(l, testUser);
				 inc = -1;
				 };
				 inc++;
				 };
				 };
				 }
				 catch(System::Sysutils::Exception * ex) {
				 ShowMessage("Ошибка: " + ex->Message);
				 good = false;
				 }
				 catch(...) {
				 ShowMessage("Ошибка");
				 good = false;
				 }

				 };
				 if (rejim == 2) {
				 String testUser;
				 try {
				 int n = StrToInt(Form1->Ini->ReadString("Form22",
				 "Edit1", "0"));
				 if (n > 0) {
				 int inc = 0;
				 for (int l = 0; l < fullbase->Count; l++) {
				 if (inc >= n) {
				 testUser = ComboBox4->Items->operator[]
				 (rand() % ComboBox4->Items->Count);
				 fullbase->Insert(l, testUser);
				 inc = -1;
				 };
				 inc++;
				 };
				 };
				 }
				 catch(System::Sysutils::Exception * ex) {
				 ShowMessage("Ошибка: " + ex->Message);
				 good = false;
				 }
				 catch(...) {
				 ShowMessage("Ошибка");
				 good = false;
				 }
				 };
				 if (rejim == 1) {
				 String testUser;
				 try {
				 int n = StrToInt(Form1->Ini->ReadString("Form22",
				 "Edit1", "0"));
				 if (n > 0) {
				 int index = 0;
				 int inc = 0;
				 for (int l = 0; l < fullbase->Count; l++) {
				 if (inc >= n) {
				 testUser = ComboBox4->Items->operator[]
				 (index);
				 index++;
				 if (index >= ComboBox4->Items->Count)
				 index = 0;
				 fullbase->Insert(l, testUser);
				 inc = -1;
				 };
				 inc++;
				 };
				 };
				 }
				 catch(System::Sysutils::Exception * ex) {
				 ShowMessage("Ошибка: " + ex->Message);
				 good = false;
				 }
				 catch(...) {
				 ShowMessage("Ошибка");
				 good = false;
				 }
				 };
				 }; */
				countBase = fullbase->Count;
				if (countBase > 1000000)
					countBase = 1000000;
			};
		};
	}
	catch (...) {
		ShowMessage("Не удалось посчитать");
	}

	if (good == true) {
		Label80->Caption = IntToStr(countBase);
	}
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::OpenPreGifCanClose(TObject *Sender, bool &CanClose) {
	Edit65->Text = OpenPreGif->FileName;
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton82Click(TObject *Sender) {
	OpenPreGif->Execute();
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit65Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "65", Edit65->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton85Click(TObject *Sender) {
	TGIFImage *gif = new TGIFImage;
	TJPEGImage *jpeg1 = new TJPEGImage();
	TJPEGImage *jpeg2 = new TJPEGImage();
	TJPEGImage *jpeg3 = new TJPEGImage();
	Graphics::TBitmap *bmp = new Graphics::TBitmap;
	TMemoryStream *memory = new TMemoryStream();
	TRect rect;
	TPicture *pic = new TPicture();
	int ww, hh;
	int w, h;
	pic->LoadFromFile(Edit65->Text);
	ww = pic->Width;
	hh = pic->Height;
	w = (float)(StrToInt(Edit68->Text) + rand() % (StrToInt(Edit69->Text) -
		StrToInt(Edit68->Text) + 1)) / 100 * ww;
	h = (float)w / (float)ww * (float)hh;
	rect.Left = 0;
	rect.Top = 0;
	rect.Right = w;
	rect.Bottom = h;
	bmp->Width = w;
	bmp->Height = h;
	bmp->Canvas->Lock();
	bmp->Canvas->StretchDraw(rect, pic->Graphic);
	bmp->Canvas->Unlock();
	jpeg1->CompressionQuality = StrToInt(Edit70->Text) +
		rand() % (StrToInt(Edit71->Text) - StrToInt(Edit70->Text) + 1);
	jpeg1->Assign(bmp);
	jpeg1->Compress();
	jpeg1->SaveToStream(memory);
	memory->Position = 0;
	jpeg3->LoadFromStream(memory);
	rect.Left = 0;
	rect.Top = 0;
	rect.Right = jpeg1->Width - 1;
	rect.Bottom = jpeg1->Height - 1;
	bmp->SetSize(jpeg1->Width, jpeg1->Height);
	bmp->Canvas->Brush->Color =
		TColor(RGB(rand() % 256, rand() % 256, rand() % 256));
	bmp->Canvas->FillRect(rect);
	for (int i = 0; i < 20; i++) {
		rect.Left = rand() % jpeg1->Width;
		rect.Top = rand() % jpeg1->Height;
		rect.Right = rect.Left + rand() % (jpeg1->Width - rect.Left);
		rect.Bottom = rect.Top + rand() % (jpeg1->Height - rect.Top);
		bmp->Canvas->Brush->Color =
			TColor(RGB(rand() % 256, rand() % 256, rand() % 256));
		bmp->Canvas->FillRect(rect);
	}
	jpeg2->Assign(bmp);
	gif->Add(jpeg2);
	gif->Add(jpeg2);
	gif->Add(jpeg2);
	gif->Add(jpeg2);
	gif->Add(jpeg2);
	gif->Add(jpeg3);
	gif->SaveToFile("GIF.gif");
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit67Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "67", Edit67->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit68Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "68", Edit68->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit69Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "69", Edit69->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit70Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "70", Edit70->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit71Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "71", Edit71->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit6Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "6", Edit6->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit7Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "7", Edit7->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::CheckBox9Click(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteBool("CheckBox", "9", CheckBox9->Checked);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::CheckBox10Click(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteBool("CheckBox", "10", CheckBox10->Checked);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SynEdit1Exit(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		if (CheckListBox1->ItemIndex >= 0) {
			TStringList *temp = new TStringList;
			temp->Text = SynEdit1->Text;
			temp->SaveToFile(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
				companies[nowIndexCompany] + "\\Messages\\" +
				CheckListBox1->Items->operator[](CheckListBox1->ItemIndex),
				TEncoding::Unicode);
			delete temp;
		};
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SynEdit1Enter(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		if (CheckListBox1->ItemIndex < 0) {
			SynEdit1->ReadOnly = true;
		}
		else {
			SynEdit1->ReadOnly = false;
		};
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SynEdit1Change(TObject *Sender) {
	SynEdit1Exit(Form1);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SynEdit2Enter(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		if (CheckListBox2->ItemIndex < 0) {
			SynEdit2->ReadOnly = true;
		}
		else {
			SynEdit2->ReadOnly = false;
		};
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SynEdit2Exit(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		if (CheckListBox2->ItemIndex >= 0) {
			TStringList *temp = new TStringList;
			temp->Text = SynEdit2->Text;
			temp->SaveToFile(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
				companies[nowIndexCompany] + "\\Headers\\" +
				CheckListBox2->Items->operator[](CheckListBox2->ItemIndex),
				TEncoding::Unicode);
			delete temp;
		};
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SynEdit2Change(TObject *Sender) {
	SynEdit2Exit(Form1);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::ComboBox5Select(TObject *Sender) {
	Ini->WriteInteger("ComboBox", "5", ComboBox5->ItemIndex);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit9Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "9", Edit9->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::RadioButton5Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		if (RadioButton5->Checked == true) {
			Ini->WriteBool("RadioButton", "5", true);
			RadioButton6->Checked = false;
		}
		else {
			Ini->WriteBool("RadioButton", "5", false);
			RadioButton6->Checked = true;
		}
	}
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::RadioButton6Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		if (RadioButton6->Checked == true) {
			Ini->WriteBool("RadioButton", "5", false);
			RadioButton5->Checked = false;
		}
		else {
			Ini->WriteBool("RadioButton", "5", true);
			RadioButton5->Checked = true;
		}
	}
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit10Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "10", Edit10->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::RadioButton7Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		if (RadioButton7->Checked == true) {
			Ini->WriteBool("RadioButton", "7", true);
			RadioButton8->Checked = false;
		}
		else {
			Ini->WriteBool("RadioButton", "7", false);
			RadioButton8->Checked = true;
		}
	}
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::RadioButton8Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		if (RadioButton8->Checked == true) {
			Ini->WriteBool("RadioButton", "7", false);
			RadioButton7->Checked = false;
		}
		else {
			Ini->WriteBool("RadioButton", "7", true);
			RadioButton7->Checked = true;
		}
	}
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::ComboBox6Select(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteInteger("ComboBox", "6", ComboBox6->ItemIndex);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit13Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "13", Edit13->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit14Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "14", Edit14->Text);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit40Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteString("Edit", "40", Edit40->Text);
}

// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton22Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		OpenDialog1->Execute();
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::OpenDialog1CanClose(TObject *Sender, bool &CanClose) {
	try {
		String name = OpenDialog1->FileName;
		int find;
		String name1;
		String temp;
		find = name.Pos("\\");
		while (find > 0) {
			name.Delete(1, find);
			find = name.Pos("\\");
		};
		temp = name;
		int pos = 0;
		find = temp.Pos(".");
		while (find > 0) {
			pos += find;
			temp.Delete(1, find);
			find = temp.Pos(".");
		}
		name1 = name.SubString(1, pos - 1);
		if (FileExists(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
			Form1->companies[Form1->nowIndexCompany] + "\\Bases\\" + name1 +
			".txt") == true) {
			if (MessageDlg("Файл " + name1 +
				".txt уже существует в выбранной кампании. Перезаписать его?",
				mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0) == mrYes)
			{
				CopyFile(AnsiString(OpenDialog1->FileName).c_str(),
					AnsiString(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
					Form1->companies[Form1->nowIndexCompany] + "\\Bases\\" +
					name1 + ".txt").c_str(), false);
			}
		}
		else {
			CopyFile(AnsiString(OpenDialog1->FileName).c_str(),
				AnsiString(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
				Form1->companies[Form1->nowIndexCompany] + "\\Bases\\" + name1 +
				".txt").c_str(), true);
		}

		LoadBases(nowIndexCompany);
		ShowMessage("База добавлена!");
	}
	catch (System::Sysutils::Exception *ex) {
		ShowMessage(ex->Message);
	}
}

// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton35Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		Form12->Show();
	}
}

// ---------------------------------------------------------------------------
void __fastcall TForm1::CheckBox4Click(TObject *Sender) {
	ini->WriteBool("CheckBox", "4", CheckBox4->Checked);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::StringGrid3MouseUp(TObject *Sender, TMouseButton Button,
	TShiftState Shift, int X, int Y) {
	for (int i = 0; i < StringGrid3->ColCount; i++) {
		ini->WriteInteger("SG3", IntToStr(i), StringGrid3->ColWidths[i]);
	}
}

// ---------------------------------------------------------------------------
void __fastcall TForm1::N11Click(TObject *Sender) {
	N11->Checked = true;
	TIniFile *ini = new TIniFile(ExtractFileDir(ParamStr(0)) + "\\Options.ini");
	ini->WriteBool("Form1", "N11", N11->Checked);
	delete ini;
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::N12Click(TObject *Sender) {
	N12->Checked = true;
	TIniFile *ini = new TIniFile(ExtractFileDir(ParamStr(0)) + "\\Options.ini");
	ini->WriteBool("Form1", "N11", N11->Checked);
	delete ini;
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton42Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		Form26->nameCompany = companies[nowIndexCompany];
		Form26->Show();
	}
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton43Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		Form6->Path = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
			companies[nowIndexCompany] + "\\Options\\coding.txt";
		Form6->indexCompany = nowIndexCompany;
		Form6->Caption = "Редактирование кодировки";
		Form6->Show();
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::CheckBox5Click(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteBool("CheckBox", "5", CheckBox5->Checked);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::ComboBox7Select(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteInteger("ComboBox", "7", ComboBox7->ItemIndex);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit3KeyPress(TObject *Sender, System::WideChar &Key) {
	if (Key == VK_RETURN) {
		if (nowIndexCompany >= 0) {
			if (CheckListBox1->ItemIndex >= 0) {
				if (Edit3->Text.Length() > 0) {
					int i = nowIndexCompany;
					AnsiString old = ExtractFileDir(ParamStr(0)) +
						"\\Categories\\" + companies[i] + "\\Messages\\" +
						CheckListBox1->Items->operator[]
						(CheckListBox1->ItemIndex);
					AnsiString n = ExtractFileDir(ParamStr(0)) +
						"\\Categories\\" + companies[i] + "\\Messages\\" +
						Edit3->Text;
					RenameFile(old.c_str(), n.c_str());
					LoadMessages(i);
				}
			}
		}
	}
}
// ---------------------------------------------------------------------------
void __fastcall TForm1::Edit4KeyPress(TObject *Sender, System::WideChar &Key)
{
	if (Key == VK_RETURN) {
		if (nowIndexCompany >= 0) {
			if (CheckListBox2->ItemIndex >= 0) {
				if (Edit4->Text.Length() > 0) {
					int i = nowIndexCompany;
					AnsiString old = ExtractFileDir(ParamStr(0)) +
						"\\Categories\\" + companies[i] + "\\Headers\\" +
						CheckListBox2->Items->operator[]
						(CheckListBox2->ItemIndex);
					AnsiString n = ExtractFileDir(ParamStr(0)) +
						"\\Categories\\" + companies[i] + "\\Headers\\" +
						Edit4->Text;
					RenameFile(old.c_str(), n.c_str());
					LoadHeaders(i);
				}
			}
		}
	}
}
//---------------------------------------------------------------------------

