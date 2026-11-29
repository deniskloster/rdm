// ---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

USEFORM("Unit24.cpp", Form24);
#include "Unit1.h"
#include "Lang.h"
#include "Unit2.h"
#include "Unit3.h"
#include "Unit4.h"
#include "Unit5.h"
#include "Unit6.h"
#include "Unit7.h"
#include "Unit8.h"
#include "Unit9.h"
#include "Unit10.h"
#include "Unit12.h"
#include "Unit13.h"
#include "Unit14.h"
#include "Unit15.h"
#include "Unit16.h"
#include "Unit18.h"
#include "Unit19.h"
#include "Unit22.h"
#include "Unit23.h"
#include "Unit24.h"
#include "Unit26.h"
#include <IniFiles.hpp>
#include <string>
#include <Graphics.hpp>
#include <Windns.h>
#include <iostream>
#include <fstream>
#include "FileCtrl.hpp"

#include <iphlpapi.h>
#include "Dkim.h"
#include "BaseTools.h"
#include "Theme.h"
#include "Telegram.h"
#include "SettingsForm.h"
#include <vector>
#include <functional>
#include <unordered_set>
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

HANDLE hMutex[201][60]; // объявляем мьютекс 201й общий
HANDLE MacrosMutex[200][100]; // Мьютекс для пользовательских макросов
TStringList *MacrosMemory[200][100];
TStringList *tableInsideCompany[200];
TStringList *tableAllBases;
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
	int TOBCCOt;
	int TOBCCDo;
	String nameCompany;
	int timeout;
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
	bool Autodetected;
	String SelectMx;
	String FilterText[50][100];
	String FilterOptions[50];
	int CountFiltes;
	int CountInFilter[50];
	String FiltersName[50];
	String Path;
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
		ShowMessage(tr("Проблема в функции ShowProccessTree"));
	}
	return 0;
}

String Translate(String a) {
	String b;
	for (int i = 0; i < a.Length(); i++) {
		if (a.SubString(i + 1, 1).Compare(cp("А")) == 0 || a.SubString(i + 1,
			1).Compare(cp("а")) == 0)
			b += "A";
		if (a.SubString(i + 1, 1).Compare(cp("Б")) == 0 || a.SubString(i + 1,
			1).Compare(cp("б")) == 0)
			b += "B";
		if (a.SubString(i + 1, 1).Compare(cp("В")) == 0 || a.SubString(i + 1,
			1).Compare(cp("в")) == 0)
			b += "V";
		if (a.SubString(i + 1, 1).Compare(cp("Г")) == 0 || a.SubString(i + 1,
			1).Compare(cp("г")) == 0)
			b += "G";
		if (a.SubString(i + 1, 1).Compare(cp("Д")) == 0 || a.SubString(i + 1,
			1).Compare(cp("д")) == 0)
			b += "D";
		if (a.SubString(i + 1, 1).Compare(cp("Е")) == 0 || a.SubString(i + 1,
			1).Compare(cp("е")) == 0)
			b += "E";
		if (a.SubString(i + 1, 1).Compare(cp("Ё")) == 0 || a.SubString(i + 1,
			1).Compare(cp("ё")) == 0)
			b += "E";
		if (a.SubString(i + 1, 1).Compare(cp("Ж")) == 0 || a.SubString(i + 1,
			1).Compare(cp("ж")) == 0)
			b += "J";
		if (a.SubString(i + 1, 1).Compare(cp("З")) == 0 || a.SubString(i + 1,
			1).Compare(cp("з")) == 0)
			b += "Z";
		if (a.SubString(i + 1, 1).Compare(cp("И")) == 0 || a.SubString(i + 1,
			1).Compare(cp("и")) == 0)
			b += "I";
		if (a.SubString(i + 1, 1).Compare(cp("Й")) == 0 || a.SubString(i + 1,
			1).Compare(cp("й")) == 0)
			b += "Y";
		if (a.SubString(i + 1, 1).Compare(cp("К")) == 0 || a.SubString(i + 1,
			1).Compare(cp("к")) == 0)
			b += "K";
		if (a.SubString(i + 1, 1).Compare(cp("Л")) == 0 || a.SubString(i + 1,
			1).Compare(cp("л")) == 0)
			b += "L";
		if (a.SubString(i + 1, 1).Compare(cp("М")) == 0 || a.SubString(i + 1,
			1).Compare(cp("м")) == 0)
			b += "M";
		if (a.SubString(i + 1, 1).Compare(cp("Н")) == 0 || a.SubString(i + 1,
			1).Compare(cp("н")) == 0)
			b += "N";
		if (a.SubString(i + 1, 1).Compare(cp("О")) == 0 || a.SubString(i + 1,
			1).Compare(cp("о")) == 0)
			b += "O";
		if (a.SubString(i + 1, 1).Compare(cp("П")) == 0 || a.SubString(i + 1,
			1).Compare(cp("п")) == 0)
			b += "P";
		if (a.SubString(i + 1, 1).Compare(cp("Р")) == 0 || a.SubString(i + 1,
			1).Compare(cp("р")) == 0)
			b += "R";
		if (a.SubString(i + 1, 1).Compare(cp("С")) == 0 || a.SubString(i + 1,
			1).Compare(cp("с")) == 0)
			b += "S";
		if (a.SubString(i + 1, 1).Compare(cp("Т")) == 0 || a.SubString(i + 1,
			1).Compare(cp("т")) == 0)
			b += "T";
		if (a.SubString(i + 1, 1).Compare(cp("У")) == 0 || a.SubString(i + 1,
			1).Compare(cp("у")) == 0)
			b += "U";
		if (a.SubString(i + 1, 1).Compare(cp("Ф")) == 0 || a.SubString(i + 1,
			1).Compare(cp("ф")) == 0)
			b += "F";
		if (a.SubString(i + 1, 1).Compare(cp("Х")) == 0 || a.SubString(i + 1,
			1).Compare(cp("х")) == 0)
			b += "H";
		if (a.SubString(i + 1, 1).Compare(cp("Ц")) == 0 || a.SubString(i + 1,
			1).Compare(cp("ц")) == 0)
			b += "C";
		if (a.SubString(i + 1, 1).Compare(cp("Ч")) == 0 || a.SubString(i + 1,
			1).Compare(cp("ч")) == 0)
			b += "CH";
		if (a.SubString(i + 1, 1).Compare(cp("Ш")) == 0 || a.SubString(i + 1,
			1).Compare(cp("ш")) == 0)
			b += "SH";
		if (a.SubString(i + 1, 1).Compare(cp("Щ")) == 0 || a.SubString(i + 1,
			1).Compare(cp("щ")) == 0)
			b += "SH'";
		if (a.SubString(i + 1, 1).Compare(cp("Ъ")) == 0 || a.SubString(i + 1,
			1).Compare(cp("ъ")) == 0)
			b += "";
		if (a.SubString(i + 1, 1).Compare(cp("Ы")) == 0 || a.SubString(i + 1,
			1).Compare(cp("ы")) == 0)
			b += "I";
		if (a.SubString(i + 1, 1).Compare(cp("Ь")) == 0 || a.SubString(i + 1,
			1).Compare(cp("ь")) == 0)
			b += "'";
		if (a.SubString(i + 1, 1).Compare(cp("Э")) == 0 || a.SubString(i + 1,
			1).Compare(cp("э")) == 0)
			b += "E";
		if (a.SubString(i + 1, 1).Compare(cp("Ю")) == 0 || a.SubString(i + 1,
			1).Compare(cp("ю")) == 0)
			b += "Y";
		if (a.SubString(i + 1, 1).Compare(cp("Я")) == 0 || a.SubString(i + 1,
			1).Compare(cp("я")) == 0)
			b += "YA";
	};
	return b;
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
			Form1->Memo1->Lines->Append(tr("Ошибка в функции myRand"));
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
			Form1->Memo1->Lines->Append(tr("Ошибка в функции ShowButtons"));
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
			Form1->Memo1->Lines->Append(tr("Ошибка в функции USER"));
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
			Form1->Memo1->Lines->Append(tr("Ошибка в функции DateTime"));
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
			Form1->Memo1->Lines->Append(tr("Ошибка в функции RND_IP"));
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
	String LittleRus = cp("ёйцукенгшщзхъэждлорпавыфячсмитьбю");
	String BigRus = cp("ЁЙЦУКЕНГШЩЗХЪЭЖДЛОРПАВЫФЯЧСМИТЬБЮ");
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
			Form1->Memo1->Lines->Append(tr("Ошибка в функции RND_ALL"));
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

String DecodingMacros(UnicodeString Text, UnicodeString DecodingMessage,
	UnicodeString DecodingFromName, UnicodeString DecodingFromAddress,
	UnicodeString DecodingSubject, UnicodeString DecodingEncoding,
	UnicodeString DecodingBoundary[9], UnicodeString ProxyHost,
	UnicodeString recipient, ThreadData *td) {
	String outText = Text;
	bool findMacros;
	int posMacros;
	int find, find1, find2, tempFind;
	String outText1, outText2;
	String temp, macros, temp1;
	TStringList *list = new TStringList;
	int indexInOutMacros;
	int n1, n2;
	String alfRus = cp("еЕТуиоОрРаАНкКхХсСьВМ");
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
				tr("Ошибка в расшифровке макроса INVIS"));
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
				tr("Ошибка в расшифровке макроса STR_OPEN_CLOSE"));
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
				tr("Ошибка в расшифровке макроса OR"));
		}
		try {
			if (macros.Compare("RECIPIENTS") == 0) {
				outText.Delete(find, macros.Length());
				outText.Insert(td->recipients, find);
			}
		}
		catch (...) {
			WriteLog(td->IndexCompany, td->nameCompany,
				tr("Ошибка в расшифровке макроса RECIPIENTS"));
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
				tr("Ошибка в расшифровке макроса GET"));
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
				tr("Ошибка в расшифровке макроса MULTI"));
		}
		try {
			if (macros.Compare("FROM_NAME") == 0) {
				outText.Delete(find, macros.Length());
				outText.Insert(DecodingFromName, find);
			}
		}
		catch (...) {
			WriteLog(td->IndexCompany, td->nameCompany,
				tr("Ошибка в расшифровке макроса FROM_NAME"));
		}
		try {
			if (macros.Compare("MESSAGE") == 0) {
				outText.Delete(find, macros.Length());
				outText.Insert(DecodingMessage, find);
			}
		}
		catch (...) {
			WriteLog(td->IndexCompany, td->nameCompany,
				tr("Ошибка в расшифровке макроса MESSAGE"));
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
				tr("Ошибка в расшифровке макроса MESSAGE"));
		}
		try {
			if (macros.Compare("FROM_ADDRESS") == 0) {
				outText.Delete(find, macros.Length());
				outText.Insert(DecodingFromAddress, find);
			}
		}
		catch (...) {
			WriteLog(td->IndexCompany, td->nameCompany,
				tr("Ошибка в расшифровке макроса FROM_ADDRESS"));
		}
		try {
			if (macros.Compare("SUBJECT") == 0) {
				outText.Delete(find, macros.Length());
				outText.Insert(DecodingSubject, find);
			}
		}
		catch (...) {
			WriteLog(td->IndexCompany, td->nameCompany,
				tr("Ошибка в расшифровке макроса SUBJECT"));
		}
		try {
			if (macros.Compare("ENCODING") == 0) {
				outText.Delete(find, macros.Length());
				outText.Insert(DecodingEncoding, find);
			}
		}
		catch (...) {
			WriteLog(td->IndexCompany, td->nameCompany,
				tr("Ошибка в расшифровке макроса ENCODING"));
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
				tr("Ошибка в расшифровке макроса BOUNDARY"));
		}
		try {
			if (macros.Compare("PROXY") == 0) {
				outText.Delete(find, macros.Length());
				outText.Insert(ProxyHost, find);
			}
		}
		catch (...) {
			WriteLog(td->IndexCompany, td->nameCompany,
				tr("Ошибка в расшифровке макроса PROXY"));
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
				tr("Ошибка в расшифровке макроса LOGIN"));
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
				tr("Ошибка в расшифровке макроса DOMAIN"));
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
				tr("Ошибка в расшифровке макроса RND_ALL"));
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
				tr("Ошибка в расшифровке макроса RND_SYMBOLS"));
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
				tr("Ошибка в расшифровке макроса USER_"));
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
				tr("Ошибка в расшифровке макроса RND_IP"));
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
				tr("Ошибка в расшифровке макроса DATE_TIME"));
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
				tr("Ошибка в расшифровке макроса RANGE"));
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
				tr("Ошибка в расшифровке макроса HEX"));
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
				tr("Ошибка в расшифровке макроса RESYM_OPEN_CLOSE"));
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
				tr("Ошибка в расшифровке макроса TAG_OPEN_CLOSE"));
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
				tr("Ошибка в расшифровке макроса URL_OPEN_CLOSE"));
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
				tr("Ошибка в расшифровке макроса BASE64_OPEN_CLOSE"));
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
	String socksPort, String recipient, String dir,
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
			Form1->Memo1->Lines->Append(tr("Ошибка в функции SendError"));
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

// ---- DKIM ------------------------------------------------------------------
// Keys live in PrivateKey\<domain>.txt next to the exe: the PEM private key
// plus a line "selector=<name>". They are (re)loaded when a campaign starts.
// The message is signed for the domain of its From address, or for a parent
// domain (relaxed DMARC alignment) when only that key exists.

struct DkimKeyEntry {
	std::string domain;
	std::string selector;
	dkim::Key key;
};

std::vector<DkimKeyEntry*> dkimKeys; // guarded by hMutex[200][44]

String DkimFolder() {
	return ExtractFileDir(ParamStr(0)) + "\\PrivateKey";
}

// Reads one key file. false when the file holds no key text.
bool ReadDkimFile(const String &path, String &pem, String &selector) {
	TStringList *lines = new TStringList;
	bool ok = false;
	pem = "";
	selector = "";
	try {
		lines->LoadFromFile(path);
		for (int i = 0; i < lines->Count; i++) {
			String line = lines->Strings[i].Trim();
			if (line.Pos("selector=") == 1)
				selector = line.SubString(10, line.Length() - 9).Trim();
			else if (line.Length() > 0)
				pem += line + "\r\n";
		}
		ok = pem.Length() > 0;
	}
	catch (...) {
		ok = false;
	}
	delete lines;
	return ok;
}

void LoadDkimKeys(int company) {
	WaitForSingleObject(hMutex[200][44], INFINITE);
	for (size_t i = 0; i < dkimKeys.size(); i++)
		delete dkimKeys[i];
	dkimKeys.clear();
	String folder = DkimFolder();
	TSearchRec search;
	if (FindFirst(folder + "\\*.txt", faAnyFile, search) == 0) {
		do {
			String pem, selector;
			if (!ReadDkimFile(folder + "\\" + search.Name, pem, selector))
				continue;
			DkimKeyEntry *entry = new DkimKeyEntry;
			entry->domain =
				AnsiString(ChangeFileExt(search.Name, "").LowerCase()).c_str();
			entry->selector = AnsiString(selector).c_str();
			std::string error;
			if (entry->selector.empty())
				error = "selector is empty";
			if (!error.empty() || !entry->key.LoadPem(AnsiString(pem).c_str(),
				error)) {
				WriteLog(company, Form1->companies[company],
					tr("DKIM: ключ ") + search.Name + tr(" не загружен: ") +
					String(error.c_str()));
				delete entry;
				continue;
			}
			dkimKeys.push_back(entry);
		}
		while (FindNext(search) == 0);
		FindClose(search);
	}
	ReleaseMutex(hMutex[200][44]);
}

// Domain of an address such as "Name <user@Example.com>" -> "example.com".
std::string AddressDomain(const String &address) {
	AnsiString a = address;
	std::string s(a.c_str());
	size_t at = s.rfind('@');
	std::string domain;
	if (at == std::string::npos)
		return domain;
	for (size_t i = at + 1; i < s.size(); i++) {
		char c = s[i];
		if (c == '>' || c == ' ' || c == '\t' || c == '\r' || c == '\n' ||
			c == '"' || c == ';' || c == ',')
			break;
		domain += (char)tolower((unsigned char)c);
	}
	return domain;
}

// Key for the domain or its closest parent domain; never a bare TLD.
DkimKeyEntry *FindDkimKey(const std::string &domain) {
	std::string d = domain;
	while (d.find('.') != std::string::npos) {
		for (size_t i = 0; i < dkimKeys.size(); i++)
			if (dkimKeys[i]->domain == d)
				return dkimKeys[i];
		d = d.substr(d.find('.') + 1);
	}
	return NULL;
}

// Turns a composed message into the bytes for SMTP DATA: CRLF line endings
// and, when DKIM is on, a DKIM-Signature header for the domain of the From
// header (or of fromAddress when the message has no From header).
AnsiString PrepareWireMessage(const String &message, const String &fromAddress,
	ThreadData *td) {
	AnsiString ansi = message;
	std::string wire = dkim::NormalizeCrlf(std::string(ansi.c_str(),
		ansi.Length()));
	if (td->UseDKIM) {
		// DMARC aligns with the From header, so its domain wins.
		std::string domain = dkim::FromDomain(wire);
		if (domain.empty())
			domain = AddressDomain(fromAddress);
		std::string header, error;
		bool found = false, signedOk = false;
		WaitForSingleObject(hMutex[200][44], INFINITE);
		DkimKeyEntry *entry = FindDkimKey(domain);
		if (entry) {
			found = true;
			dkim::SignOptions options;
			options.domain = entry->domain;
			options.selector = entry->selector;
			signedOk = dkim::Sign(entry->key, options, wire, header, error);
		}
		ReleaseMutex(hMutex[200][44]);
		if (signedOk)
			wire = header + wire;
		else if (found)
			WriteLog(td->IndexCompany, td->nameCompany,
			tr("DKIM: ошибка подписи: ") + String(error.c_str()));
		else
			WriteLog(td->IndexCompany, td->nameCompany,
			tr("DKIM: нет ключа для домена ") + String(domain.c_str()));
	}
	return AnsiString(wire.data(), (int)wire.size());
}

// SMTP DATA payload: dot-stuffed message and the final "." line.
AnsiString SmtpDataPayload(const AnsiString &wire) {
	std::string data = dkim::DotStuff(std::string(wire.c_str(), wire.Length()));
	if (data.size() < 2 || data.compare(data.size() - 2, 2, "\r\n") != 0)
		data += "\r\n";
	data += ".\r\n";
	return AnsiString(data.data(), (int)data.size());
}

// ---- Mailing bases -----------------------------------------------------------
// Heavy base operations (BaseTools) run in a worker thread. The UI thread
// waits for it, keeps pumping messages and moves ProgressBar1. One job at a
// time; the bases panel is disabled meanwhile.

struct BaseJob {
	std::function<basetools::Result(basetools::Progress &)> work;
	basetools::Progress progress;
	basetools::Result result;
};

DWORD WINAPI BaseJobThread(LPVOID parameter) {
	BaseJob *job = (BaseJob*)parameter;
	try {
		job->result = job->work(job->progress);
	}
	catch (...) {
		job->result = basetools::Result();
		job->result.error = basetools::ErrMemory;
	}
	return 0;
}

bool baseJobRunning = false;

std::wstring ToWide(const String &s) {
	return std::wstring(s.c_str(), s.Length());
}

String BaseError(const basetools::Result &r) {
	String path = r.path.c_str();
	switch (r.error) {
	case basetools::ErrOpen:
		return tr("Не удалось открыть ") + path;
	case basetools::ErrRead:
		return tr("Ошибка чтения ") + path;
	case basetools::ErrWrite:
		return tr("Не удалось записать ") + path;
	case basetools::ErrTooBig:
		return tr("Файл больше 4 ГБ: ") + path;
	case basetools::ErrMemory:
		return tr("Не хватает памяти: ") + path;
	case basetools::ErrCancelled:
		return tr("Операция отменена");
	default:
		return tr("Ошибка операции с базой");
	}
}

basetools::Result RunBaseJob(const String &status,
	std::function<basetools::Result(basetools::Progress &)> work) {
	if (baseJobRunning) {
		basetools::Result busy;
		busy.error = basetools::ErrCancelled;
		return busy;
	}
	baseJobRunning = true;
	Form1->Panel19->Enabled = false;
	Form1->Label42->Caption = status;
	Form1->ProgressBar1->Position = 0;
	Screen->Cursor = crAppStart;
	BaseJob job;
	job.work = work;
	DWORD id;
	HANDLE thread = CreateThread(NULL, 0, BaseJobThread, &job, 0, &id);
	if (thread == NULL)
		BaseJobThread(&job);
	else {
		while (WaitForSingleObject(thread, 40) == WAIT_TIMEOUT) {
			Form1->ProgressBar1->Position = job.progress.percent;
			Application->ProcessMessages();
		}
		CloseHandle(thread);
	}
	Screen->Cursor = crDefault;
	Form1->ProgressBar1->Position = 100;
	Form1->Panel19->Enabled = true;
	Form1->Label42->Caption = job.result.ok ? String(tr("Готово")) :
		BaseError(job.result);
	baseJobRunning = false;
	return job.result;
}

String BasesDir(int company) {
	return ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
		Form1->companies[company] + "\\Bases\\";
}

String Thousands(long long n) {
	return FormatFloat("#,##0", (double)n);
}

// Normalised address for comparisons: trimmed, lower case.
std::wstring AddressKey(const String &line) {
	String key = line.Trim().LowerCase();
	return std::wstring(key.c_str(), key.Length());
}

// Removes from base every address listed in sent. A hash set makes it O(n);
// the old code deleted list items one by one (O(n^2) on big bases).
int RemoveSentAddresses(TStringList *base, TStringList *sent) {
	if (sent->Count == 0 || base->Count == 0)
		return 0;
	std::unordered_set<std::wstring> keys;
	keys.reserve(sent->Count * 2);
	for (int i = 0; i < sent->Count; i++)
		keys.insert(AddressKey(sent->Strings[i]));
	TStringList *kept = new TStringList;
	kept->Capacity = base->Count;
	int removed = 0;
	for (int i = 0; i < base->Count; i++) {
		if (keys.count(AddressKey(base->Strings[i])))
			removed++;
		else
			kept->Add(base->Strings[i]);
	}
	if (removed > 0)
		base->Assign(kept);
	delete kept;
	return removed;
}

// Test addresses ("Тестовые ящики", Form22): one test address after every N
// base addresses. Mode 1: in turn, 2: random, 3: the selected one.
// Builds a new list instead of inserting into the middle (O(n)).
void InsertTestAddresses(TStringList *base) {
	TStrings *tests = Form1->ComboBox4->Items;
	int every = StrToIntDef(Form1->Ini->ReadString("Form22", "Edit1",
		"0").Trim(), 0);
	if (every <= 0 || tests->Count == 0)
		return;
	int mode = 3;
	if (Form1->Ini->ReadBool("Form22", "RadioButton1", false))
		mode = 1;
	if (Form1->Ini->ReadBool("Form22", "RadioButton2", false))
		mode = 2;
	if (Form1->Ini->ReadBool("Form22", "RadioButton3", true))
		mode = 3;
	int selected = Form1->ComboBox4->ItemIndex;
	if (selected < 0 || selected >= tests->Count)
		selected = 0;
	TStringList *out = new TStringList;
	out->Capacity = base->Count + base->Count / every + 1;
	int next = 0;
	for (int i = 0; i < base->Count; i++) {
		out->Add(base->Strings[i]);
		if ((i + 1) % every == 0) {
			if (mode == 1)
				out->Add(tests->Strings[next++ % tests->Count]);
			else if (mode == 2)
				out->Add(tests->Strings[rand() % tests->Count]);
			else
				out->Add(tests->Strings[selected]);
		}
	}
	base->Assign(out);
	delete out;
}

// Black list from a URL, downloaded inside the worker thread.
basetools::Result SubtractUrl(const std::wstring &base, const std::wstring &url,
	basetools::Progress &progress) {
	THTTPSend *http = new THTTPSend;
	std::string data;
	bool ok = false;
	try {
		ok = http->HTTPMethod("GET", String(url.c_str())) &&
			http->ResultCode >= 200 && http->ResultCode < 300;
		if (ok && http->Document->Size > 0)
			data.assign((const char*)http->Document->Memory,
			(size_t)http->Document->Size);
	}
	catch (...) {
		ok = false;
	}
	delete http;
	if (!ok) {
		basetools::Result r;
		r.error = basetools::ErrOpen;
		r.path = url;
		return r;
	}
	return basetools::SubtractData(base, data, &progress);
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
	AnsiString wireMessage; // exact bytes for DATA (CRLF, DKIM)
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
					if (smtpServerParams[3].Compare(cp("Да")) == 0) {
						ssl = true;
					}
					else {
						ssl = false;
					}
					if (smtpServerParams[4].Compare(cp("Да")) == 0) {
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
		wireMessage = PrepareWireMessage(DecodingHeader, DecodingFromAddress,
			td);
		DecodingHeader = wireMessage;

		while (1) {
			cmd = "";
			tcp->CloseSocket(); // Закрывыем сокс
			tcp->SSLDoShutdown(); // закрываем ssl
			WriteLog(td->IndexCompany, td->nameCompany,
				tr("Соединяемся с сервером"));
			tcp->Connect(smtpHost, smtpPort); // подключаемся к серваку
			if (tcp->LastError > 0)
				break;
			if (ssl == true) {
				WriteLog(td->IndexCompany, td->nameCompany,
					tr("Поднимаем ssl соединение"));
				tcp->SSLDoConnect(); // поднимаем ssl соединение
			}
			if (tcp->LastError > 0)
				break;
			WriteLog(td->IndexCompany, td->nameCompany, tr("Подключено"));
			cmd = tcp->RecvString(td->timeout);
			if (tcp->LastError > 0)
				break;
			WriteLog(td->IndexCompany, td->nameCompany, tr("Сервер: ") + cmd);

			if (td->UseAuth == false) {
				td->indexHeloEhlo = td->heloEhloIndex;
			}

			if (td->indexHeloEhlo > 0) {
				if (td->indexHeloEhlo == 2) {
					cmd = "EHLO " + HeloName;
					WriteLog(td->IndexCompany, td->nameCompany,
						tr("Клиент: ") + cmd);
					tcp->SendString(cmd + CRLF);
					cmd = tcp->RecvPacket(td->timeout);
					if (tcp->LastError > 0)
						break;
					if (SMTPResultDecode(cmd) != 250)
						break;
					WriteLog(td->IndexCompany, td->nameCompany,
						tr("Сервер: ") + cmd);
				}
				if (td->indexHeloEhlo == 1) {
					cmd = "HELO " + HeloName;
					WriteLog(td->IndexCompany, td->nameCompany,
						tr("Клиент: ") + cmd);
					tcp->SendString(cmd + CRLF);
					cmd = tcp->RecvString(td->timeout);
					if (tcp->LastError > 0)
						break;
					if (SMTPResultDecode(cmd) != 250)
						break;
					WriteLog(td->IndexCompany, td->nameCompany,
						tr("Сервер: ") + cmd);
				}
			}
			if (td->UseAuth == true) {
				// AUTH LOGIN
				cmd = "AUTH LOGIN";
				WriteLog(td->IndexCompany, td->nameCompany, tr("Клиент: ") + cmd);
				tcp->SendString(cmd + CRLF);
				cmd = tcp->RecvString(td->timeout);
				if (tcp->LastError > 0)
					break;
				if (SMTPResultDecode(cmd) != 334)
					break;
				WriteLog(td->IndexCompany, td->nameCompany, tr("Сервер: ") + cmd);
				// LOGIN
				cmd = EncodeBase64(AuthLogin);
				WriteLog(td->IndexCompany, td->nameCompany, tr("Клиент: ") + cmd);
				tcp->SendString(cmd + CRLF);
				cmd = tcp->RecvString(td->timeout);
				if (tcp->LastError > 0)
					break;
				if (SMTPResultDecode(cmd) != 334)
					break;
				WriteLog(td->IndexCompany, td->nameCompany, tr("Сервер: ") + cmd);
				// PASS
				cmd = EncodeBase64(AuthPass);
				WriteLog(td->IndexCompany, td->nameCompany, tr("Клиент: ") + cmd);
				tcp->SendString(cmd + CRLF);
				cmd = tcp->RecvString(td->timeout);
				if (tcp->LastError > 0)
					break;
				if (SMTPResultDecode(cmd) != 235)
					break;
				WriteLog(td->IndexCompany, td->nameCompany, tr("Сервер: ") + cmd);
				// MAIL FROM
				cmd = "MAIL FROM: <" + AuthEmail + "> SIZE=" +
					DecodingHeader.Length();
				WriteLog(td->IndexCompany, td->nameCompany, tr("Клиент: ") + cmd);
				tcp->SendString(cmd + CRLF);
				cmd = tcp->RecvString(td->timeout);
				if (tcp->LastError > 0)
					break;
				if (SMTPResultDecode(cmd) != 250)
					break;
				WriteLog(td->IndexCompany, td->nameCompany, tr("Сервер: ") + cmd);
			}
			else {
				// MAIL FROM
				cmd = "MAIL FROM: <" + DecodingFromAddress + "> SIZE=" +
					DecodingHeader.Length();
				WriteLog(td->IndexCompany, td->nameCompany, tr("Клиент: ") + cmd);
				tcp->SendString(cmd + CRLF);
				cmd = tcp->RecvString(td->timeout);
				if (tcp->LastError > 0)
					break;
				if (SMTPResultDecode(cmd) != 250)
					break;
				WriteLog(td->IndexCompany, td->nameCompany, tr("Сервер: ") + cmd);
			}
			// RCPT TO
			cmd = "RCPT TO: <" + recipientLogin + "@" + recipientDomain + ">";
			WriteLog(td->IndexCompany, td->nameCompany, tr("Клиент: ") + cmd);
			tcp->SendString(cmd + CRLF);
			cmd = tcp->RecvString(td->timeout);
			if (tcp->LastError > 0)
				break;
			if (SMTPResultDecode(cmd) != 250)
				break;
			WriteLog(td->IndexCompany, td->nameCompany, tr("Сервер: ") + cmd);
			// DATA
			cmd = "DATA";
			WriteLog(td->IndexCompany, td->nameCompany, tr("Клиент: ") + cmd);
			tcp->SendString(cmd + CRLF);
			cmd = tcp->RecvString(td->timeout);
			if (tcp->LastError > 0)
				break;
			if (SMTPResultDecode(cmd) != 354)
				break;
			WriteLog(td->IndexCompany, td->nameCompany, tr("Сервер: ") + cmd);
			// заголовок
			cmd = DecodingHeader;
			if (cmd.Length() > 5000) {
				WriteLog(td->IndexCompany, td->nameCompany,
					tr("Клиент: (длинный заголовок)"));
			}
			else {
				WriteLog(td->IndexCompany, td->nameCompany, tr("Клиент: ") + cmd);
			}
			tcp->SendString(SmtpDataPayload(wireMessage));
			cmd = tcp->RecvString(td->timeout);
			if (tcp->LastError > 0)
				break;
			if (SMTPResultDecode(cmd) != 250)
				break;
			WriteLog(td->IndexCompany, td->nameCompany, tr("Сервер: ") + cmd);
			// QUIT
			cmd = "RSET";
			WriteLog(td->IndexCompany, td->nameCompany, tr("Клиент: ") + cmd);
			tcp->SendString(cmd + CRLF);
			cmd = tcp->RecvString(td->timeout);
			if (tcp->LastError > 0)
				break;
			if (SMTPResultDecode(cmd) != 250)
				break;
			WriteLog(td->IndexCompany, td->nameCompany, tr("Сервер: ") + cmd);
			// QUIT
			cmd = "QUIT";
			WriteLog(td->IndexCompany, td->nameCompany, tr("Клиент: ") + cmd);
			tcp->SendString(cmd + CRLF);
			cmd = tcp->RecvString(td->timeout);
			if (tcp->LastError > 0)
				break;
			if (SMTPResultDecode(cmd) != 221)
				break;
			WriteLog(td->IndexCompany, td->nameCompany, tr("Сервер: ") + cmd);
			cmd = "";
			WriteStatus(tr("Отправлено ") + MyTimeString(Now().CurrentTime()),
				false, "");

			break;
		}
		if (tcp->LastError > 0) {
			WriteLog(td->IndexCompany, td->nameCompany,
				IntToStr(tcp->LastError) + " " + tcp->LastErrorDesc);
			WriteStatus(tr("Ошибка ") + MyTimeString(Now().CurrentTime()), true,
				IntToStr(tcp->LastError) + " " + tcp->LastErrorDesc);
		}
		else {
			if (cmd.Length() > 0) {
				WriteLog(td->IndexCompany, td->nameCompany, tr("Сервер: ") + cmd);
				WriteStatus(tr("Ошибка ") + MyTimeString(Now().CurrentTime()), true,
					tr("Сервер: ") + cmd);
			}
			else {
				WriteLog(td->IndexCompany, td->nameCompany,
				tr("Успешно отправлено"));
			}
		}
	}
	catch (System::Sysutils::Exception * ex) {
		WriteLog(td->IndexCompany, td->nameCompany, tr("Ошибка: ") + ex->Message);
		WriteStatus(tr("Ошибка ") + MyTimeString(Now().CurrentTime()), true,
			ex->Message);
	}
	catch (...) {
		WriteLog(td->IndexCompany, td->nameCompany, tr("Ошибка"));
		WriteStatus(tr("Ошибка ") + MyTimeString(Now().CurrentTime()), false, "");
	}
	try {
		delete tempList;
		delete td;
		delete tcp;
	}
	catch (...) {
		WriteLog(td->IndexCompany, td->nameCompany,
			tr("Ошибка удаления компонентов"));
		WriteStatus(tr("Ошибка ") + MyTimeString(Now().CurrentTime()), true,
			tr("Ошибка удаления компонентов"));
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
	AnsiString wireMessage; // exact bytes for DATA (CRLF, DKIM)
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
					tr("Поток номер ") + IntToStr(td->NumberOfThread) +
					tr(" заснул на ") + IntToStr
					(Form1->sleepInThreadTime[td->IndexCompany]) + tr(" минут..."));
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
				LogProxy = tr("не используется");
			}
			errorIndex = "0x012";
			if (td->UseAuth == true) {
				AuthAccount = GetAuthAccount(td->AuthRandom, td->IndexCompany);
				if (AuthAccount.Length() == 0) {
					WriteLog(td->IndexCompany, td->nameCompany,
						tr("Кончились аккаунты"));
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
						if (smtpServerParams[3].Compare(cp("Да")) == 0) {
							ssl = true;
						}
						else {
							ssl = false;
						}
						if (smtpServerParams[4].Compare(cp("Да")) == 0) {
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
			wireMessage = PrepareWireMessage(DecodingHeader,
				DecodingFromAddress, td);
			DecodingHeader = wireMessage;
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
							tr("Сервер: ") + cmd);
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
								td->IndexCompany,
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
				tcp->SendString(SmtpDataPayload(wireMessage));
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
					tr("Сервер: ") + cmd);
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
									td->Path, td->IndexCompany,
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
						tr(";успешно отправлено"), td->IndexCompany);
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
				tr("Необрабатываемое исключение ") + errorIndex);
			SaveLogs(td->NumberOfThread, td->ThreadsCount, td->nameCompany,
				MyTimeString(Now().CurrentTime()) + ";" + DecodingFromAddress +
				";" + recipientLogin[0] + "@" + recipientDomain[0] + ";" +
				LogProxy + tr(";необрабатываемое исключение ") + errorIndex,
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
					tr("Поток номер ") + IntToStr(td->NumberOfThread) +
					tr(" ошибка статистики ") + ex->Message);
			}
			catch (...) {
				WriteLog(td->IndexCompany, td->nameCompany,
					tr("Поток номер ") + IntToStr(td->NumberOfThread) +
					tr(" ошибка статистики"));
			}
			ReleaseMutex(hMutex[td->IndexCompany][1]);
			WaitForSingleObject(hMutex[td->IndexCompany][13], INFINITE);
			try {
				Form1->IncrementAllTime[td->IndexCompany] += tSucc;
			}
			catch (System::Sysutils::Exception * ex) {
				WriteLog(td->IndexCompany, td->nameCompany,
					tr("Поток номер ") + IntToStr(td->NumberOfThread) +
					tr(" ошибка статистики ") + ex->Message);
			}
			catch (...) {
				WriteLog(td->IndexCompany, td->nameCompany,
					tr("Поток номер ") + IntToStr(td->NumberOfThread) +
					tr(" ошибка статистики"));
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
					tr("Поток номер ") + IntToStr(td->NumberOfThread) +
					tr(" ошибка статистики ") + ex->Message);
			}
			catch (...) {
				WriteLog(td->IndexCompany, td->nameCompany,
					tr("Поток номер ") + IntToStr(td->NumberOfThread) +
					tr(" ошибка статистики"));
			}
			ReleaseMutex(hMutex[td->IndexCompany][8]);
		}
		catch (System::Sysutils::Exception * ex) {
			WriteLog(td->IndexCompany, td->nameCompany,
				tr("Поток номер ") + IntToStr(td->NumberOfThread) +
				tr(" ошибка статистики ") + ex->Message);
		}
		catch (...) {
			WriteLog(td->IndexCompany, td->nameCompany,
				tr("Поток номер ") + IntToStr(td->NumberOfThread) +
				tr(" ошибка статистики"));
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
			tr("Поток номер ") + IntToStr(td->NumberOfThread) +
			tr(" ошибка конечной статистики"));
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
			Form1->Memo1->Lines->Append(tr("Ошибка в функции CountReconectThread"));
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
	String filtersOptions[50], String proxy,
	DataFromServer Data) {
	try {
		TStringList *temp = new TStringList;
		// Переменные
		ThreadData * td;
		// "()" zero-fills the plain fields: tEncodingList below is deleted before
		// it is first set, and a garbage pointer there crashed the preview.
		globalTd[i][h] = new ThreadData();
		td = globalTd[i][h];
		if (h == 0)
			LoadDkimKeys(i); // DKIM keys are re-read on every campaign start
		if (Form1->ComboBox22->ItemIndex == 0) {
			td->UseAuth = true;
			td->UseProxy = Form1->CheckBox14->Checked;
		}
		else {
			td->UseAuth = false;
			td->UseProxy = true;
		}
		// The "sound" check box is no longer on the form; keep the saved value.
		td->sound = Form1->ini->ReadBool("CheckBox", "4", false);
		td->socksResolver = Form1->CheckBox10->Checked;
		td->sleep = Form1->CheckBox9->Checked;
		if (td->sleep == true) {
			td->sleeped = false;
			td->sleepTime = StrToInt(Form1->Edit7->Text);
			td->sleepMessage = StrToInt(Form1->Edit6->Text);
		}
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
					tr("test@test.ru;Иван Иванов"), td);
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
					"127.0.0.1", tr("test@test.ru;Иван Иванов"), td);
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
					"127.0.0.1", tr("test@test.ru;Иван Иванов"), td);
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
					"127.0.0.1", tr("test@test.ru;Иван Иванов"), td);
			}
			for (int tt = 0; tt < 9; tt++) {
				DecodingBoundary[tt] =
					DecodingMacros(td->tHeaderSettings.tBoundary,
					"DecodingMessage", DecodingFromName, DecodingFromAddress,
					DecodingSubject, "DecodingEncoding", DecodingBoundary,
					"127.0.0.1", tr("test@test.ru;Иван Иванов"), td);
			}
			if (td->CountMessages == 0) {
				DecodingMessage = "";
			}
			else {
				DecodingMessage =
					DecodingMacros(td->Messages[rand() % td->CountMessages],
					"DecodingMessage", DecodingFromName, DecodingFromAddress,
					DecodingSubject, "DecodingEncoding", DecodingBoundary,
					"127.0.0.1", tr("test@test.ru;Иван Иванов"), td);
			}
			DecodingHeader =
				DecodingMacros(td->Headers[rand() % td->CountHeaders],
				DecodingMessage, DecodingFromName, DecodingFromAddress,
				DecodingSubject, "DecodingEncoding", DecodingBoundary,
				"127.0.0.1", tr("test@test.ru;Иван Иванов"), td);

			// Show the message exactly as it would be sent (CRLF, DKIM) and
			// save the bytes to Categories\Preview.eml for external checks.
			AnsiString wire = PrepareWireMessage(DecodingHeader,
				DecodingFromAddress, td);
			try {
				TFileStream *eml = new TFileStream(ExtractFileDir(ParamStr(0)) +
					"\\Categories\\Preview.eml", fmCreate);
				if (wire.Length() > 0)
					eml->WriteBuffer(wire.c_str(), wire.Length());
				delete eml;
			}
			catch (...) {
				//
			}
			Form9->LoadMessHeader(DecodingMessage, wire);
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
					Form1->Memo1->Lines->Append(tr("Ошибка в создании потока"));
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
			Form1->Memo1->Lines->Append(tr("Ошибка в функции StartThread"));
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
	DateBaseTable->Cells[0][0] = tr("Дата");
	DateBaseTable->Cells[1][0] = tr("Отправлено");
	DateBaseTable->Cells[2][0] = tr("Ошибки");
	DateBaseTable->Cells[3][0] = tr("Время");
	DateBaseTable->Cells[4][0] = tr("Открыто писем");
	DateBaseTable->Cells[5][0] = tr("Переходов");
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


	ini = new TIniFile(ExtractFileDir(ParamStr(0)) + "\\Options.ini");
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton1Click(TObject *Sender) {
	ShowView(CurrentView() == 1 ? 0 : 1);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton46Click(TObject *Sender) {
	ShowView(CurrentView() == 2 ? 0 : 2);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton60Click(TObject *Sender) {
	ShowView(0);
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
			Form1->Memo1->Lines->Append(tr("Ошибка в функции MyDeleteDir"));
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
			Form1->Memo1->Lines->Append(tr("Ошибка в функции MyCopyFiles"));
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
			Form1->Memo1->Lines->Append(tr("Ошибка в функции DeleteCategories"));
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
			Form1->Memo1->Lines->Append(tr("Ошибка в функции InsertCategories"));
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
			Form1->Memo1->Lines->Append(tr("Ошибка в функции LoadFilters"));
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
			Form1->Memo1->Lines->Append(tr("Ошибка в функции LoadBases"));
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
			Form1->Memo1->Lines->Append(tr("Ошибка в функции LoadDateBases"));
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
		ComboBox5->ItemIndex = Ini->ReadInteger("ComboBox", "5", 2);
		ComboBox22->ItemIndex = Ini->ReadInteger("ComboBox", "22", 0);
		Edit1->Text = Ini->ReadString("Edit", "1", "1");
		Edit2->Text = Ini->ReadString("Edit", "2", "1");
		Edit5->Text = Ini->ReadString("Edit", "5", "");
		Edit6->Text = Ini->ReadString("Edit", "6", "");
		Edit7->Text = Ini->ReadString("Edit", "7", "");
		Edit8->Text = Ini->ReadString("Edit", "8", "1");
		Edit11->Text = Ini->ReadString("Edit", "11",
			"{%RND_ALL(1;1;1;0;0;25-60)%}");
		Edit12->Text = Ini->ReadString("Edit", "12", "");
		// Edit17->Text = Ini->ReadString("Edit", "17", "0");
		Edit33->Text = Ini->ReadString("Edit", "33", "");
		// Edit34->Text = Ini->ReadString("Edit", "34", "");
		// Edit35->Text = Ini->ReadString("Edit", "35", "");
		Edit36->Text = Ini->ReadString("Edit", "36", "");
		Edit37->Text = Ini->ReadString("Edit", "37", "");
		Edit38->Text = Ini->ReadString("Edit", "38", "");
		Edit39->Text = Ini->ReadString("Edit", "39", "40000");
		Edit60->Text = Ini->ReadString("Edit", "60", "http://");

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
		Label12->Caption = tr("Количество строк: ") +
			IntToStr(RichEdit5->Lines->Count);
		Label13->Caption = tr("Количество строк: ") +
			IntToStr(RichEdit4->Lines->Count);
		StringGrid2->ColWidths[0] = Ini->ReadInteger("StringGrid2", "0", 113);
		StringGrid2->ColWidths[1] = Ini->ReadInteger("StringGrid2", "1", 113);

		LoadFilters(i);
		// SynEdit fires OnChange on Clear(), and the OnChange handlers save the
		// editor into the selected template file: without this guard choosing a
		// campaign wiped its first message and header.
		SynEdit1->OnChange = NULL;
		SynEdit2->OnChange = NULL;
		SynEdit1->Clear();
		SynEdit2->Clear();
		SynEdit1->OnChange = SynEdit1Change;
		SynEdit2->OnChange = SynEdit2Change;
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
			Form1->Memo1->Lines->Append(tr("Ошибка в функции LoadVCL"));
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
			Form1->Memo1->Lines->Append(tr("Ошибка в функции ClearCategories"));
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
			Form1->Memo1->Lines->Append(tr("Ошибка в функции LoadListView"));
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
	Label12->Caption = tr("Количество строк: ") + IntToStr(RichEdit5->Lines->Count);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::RichEdit4Change(TObject *Sender) {
	if (nowIndexCompany >= 0)
		RichEdit4->Lines->SaveToFile(ExtractFileDir(ParamStr(0)) +
		"\\Categories\\" + companies[nowIndexCompany] + "\\Options\\Proxy.txt");
	Label13->Caption = tr("Количество строк: ") + IntToStr(RichEdit4->Lines->Count);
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
	}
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
		categories[0] = "-+-" + tr("Категория 1");
		countCategories = 1;
		SaveCategories();
	};
	CategoriesToCompanies();
	// Выводим категории и кмпании на ListView
	LoadListView();
	StringGrid4->DefaultColWidth = (StringGrid4->Width) / 3 - 2;
	StringGrid4->Cells[0][0] = tr("Базы");
	StringGrid4->Cells[1][0] = tr("Количество строк");
	StringGrid4->Cells[2][0] = tr("Дата изменения");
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
	// DKIM / DMARC tab
	LoadDmarcOptions();
	RefreshDkimKeyList("");
	UpdateDkimRecords();
	// look: icon buttons, flat tables, editors in the current theme
	theme::SetIcon(SpeedButton60, 0xE80F, 14);
	theme::SetIcon(SpeedButton1, 0xE9D2, 14);
	theme::SetIcon(SpeedButton46, 0xE81C, 14);
	theme::SetIcon(SettingsBtn, 0xE713, 14);
	theme::SetIcon(SpeedButton18, 0xE715, 12);
	theme::SetIcon(SpeedButton35, 0xE9E9, 12);
	SpeedButton35->ShowHint = true;
	theme::SetIcon(SpeedButton43, 0xE70F, 10);
	TSpeedButton *editIcons[] = {SpeedButton4, SpeedButton5, SpeedButton6};
	for (int i = 0; i < 3; i++)
		theme::SetIcon(editIcons[i], 0xE70F, 11);
	SpeedButton43->ShowHint = true;
	SetStatsLabels();
	theme::PrepareGrid(StringGrid1, 22);
	StringGrid1->FixedCols = 0;
	FitStatsGrid();
	theme::PrepareGrid(StringGrid2);
	theme::PrepareGrid(StringGrid3);
	theme::PrepareGrid(StringGrid4);
	theme::PrepareGrid(DateBaseTable);
	ApplyTheme();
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
			tr("Наименование кампании не должно совпадать с наименованием других кампаний или категории"));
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
			Form1->Caption = "RDM " + companies[i];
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
		Form6->Tag = 0;
		Form6->Caption = tr("Редактирование имени отправителя");
		Form6->Show();
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton5Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		Form6->Path = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
			companies[nowIndexCompany] + "\\Options\\AddressSender.txt";
		Form6->indexCompany = nowIndexCompany;
		Form6->Tag = 0;
		Form6->Caption = tr("Редактирование адреса отправителя");
		Form6->Show();
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton6Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		Form6->Path = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
			companies[nowIndexCompany] + "\\Options\\Subject.txt";
		Form6->indexCompany = nowIndexCompany;
		Form6->Tag = 0;
		Form6->Caption = tr("Редактирование темы");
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
			Form6->Tag = 1;
			Form6->Caption = tr("Редактирование фильтра ") + temp;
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
			if (MessageDlg(tr("Вы уверены, что хотите удалить фильтр ") +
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
			ShowMessage(tr("Не выделен ни один заголовок"));
		}
		else {
			TreeView1->Enabled = false;
			int indexCompany = nowIndexCompany;
			DataFromServer Data;
			Data.Path = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
				Form1->companies[indexCompany];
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
					error += tr("Не удалось загрузить фильтры\n");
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
						countInFilter, filtersName, filtersOptions, "", Data);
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
		Form6->Tag = 0;
		Form6->Caption = tr("Редактирование mx-сервера");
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
					tr("Подготовка запуска потоков");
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
				if (MessageDlg(tr("Вы уверены, что закончили предыдущую рассылку?"),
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
					ShowMessage(tr("Не выделен ни один заголовок"));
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
						ThreadData *td = new ThreadData();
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
					int countThread;
					String error = "";
					error = Check();
					int countBase = 0;
					int countFilters = 0;
					int countInFilter[50];
					String filtersName[50];
					String filtersOptions[50];
					if (indexCompany >= 0) {
						// Загрузка базы
						WaitForSingleObject(hMutex[200][14], INFINITE);
						try {
							Form1->StatusBar1->Panels->operator[](0)->Text =
								tr("Загрузка базы");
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

						if (Form1->Ini->ReadBool("Form22", "CheckBox1", false))
							InsertTestAddresses(FullBase[indexCompany]);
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
							error += tr("Не удалось загрузить фильтры\n");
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
										filtersName, filtersOptions, "", Data);
									indexProxy++;
									if (indexProxy >= RichEdit4->Lines->Count) {
										indexProxy = 0;
									};
									WaitForSingleObject(hMutex[200][14],
										INFINITE);
									try {
										Form1->StatusBar1->Panels->operator[](0)
										->Text =
										tr("Подготовка потока ") + IntToStr(h) +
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
										->Text = tr("Потоки запущены");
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
									tr("Не удалось запустить рассылку. Пожалуйста, проверьте настройки и соединение."));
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
			ShowMessage(tr("Не выделен ни один заголовок"));
		}
		else {
			int indexCompany = nowIndexCompany;
			DataFromServer Data;
			Data.Path = ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
				Form1->companies[indexCompany];
			Test = true;
			Preview = true;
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
				}
				catch (...) {
					error += tr("Не удалось загрузить макросы\n");
				};
				if (error.Length() < 1) {
					countThread = 1;
					for (int h = 0; h < countThread; h++) {
						StartThread(indexCompany, h, 1, Filters, countFilters,
							countInFilter, filtersName, filtersOptions, "", Data);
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
				ShowMessage(tr("Не выделен ни один заголовок"));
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
						tr("Подготовка запуска потоков");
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
				int countThread;
				String error = "";
				error = Check();
				int countBase = 0;
				int countFilters = 0;
				int countInFilter[50];
				String filtersName[50];
				String filtersOptions[50];
				if (indexCompany >= 0) {
					// Загрузка базы
					WaitForSingleObject(hMutex[200][14], INFINITE);
					try {
						Form1->StatusBar1->Panels->operator[](0)->Text =
							tr("Загрузка базы");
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

					RemoveSentAddresses(FullBase[indexCompany], sended);
					if (Form1->Ini->ReadBool("Form22", "CheckBox1", false))
						InsertTestAddresses(FullBase[indexCompany]);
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
						error += tr("Не удалось загрузить фильтры\n");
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
									filtersOptions, "", Data);
								indexProxy++;
								if (indexProxy >= RichEdit4->Lines->Count) {
									indexProxy = 0;
								};
								WaitForSingleObject(hMutex[200][14], INFINITE);
								try {
									Form1->StatusBar1->Panels->operator[](0)
										->Text =
										tr("Подготовка потока ") + IntToStr(h) +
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
									tr("Потоки запущены");
								Application->ProcessMessages();
								Form1->StatusBar1->ShowHint = false;
							}
							catch (...) {
								//
							}
							ReleaseMutex(hMutex[200][14]);
						}
						else {
							ShowMessage(tr("Слишком много потоков на один прокси"));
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
			Form1->Memo1->Lines->Append(tr("Ошибка в Timer1 ") + ex->Message);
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
	if (MessageDlg(tr("Точно очистить фильтр ") +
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



void __fastcall TForm1::SpeedButton32Click(TObject *Sender) {
	if (nowIndexCompany < 0)
		return;
	std::wstring base = ToWide(Edit12->Text.Trim());
	std::wstring black = ToWide(Edit33->Text.Trim());
	if (base.empty() || black.empty()) {
		ShowMessage(tr("Укажите базу и файл (или URL) с адресами для вычитания"));
		return;
	}
	basetools::Result r;
	if (CheckBox15->Checked)
		r = RunBaseJob(tr("Загрузка списка и вычитание..."),
		[base, black](basetools::Progress & p) {
		return SubtractUrl(base, black, p);
	});
	else
		r = RunBaseJob(tr("Вычитание..."), [base, black](basetools::Progress & p) {
		return basetools::SubtractFile(base, black, &p);
	});
	if (r.ok) {
		Label42->Caption = tr("Удалено ") + Thousands(r.removed) + tr(", осталось ") +
			Thousands(r.lines);
		Label46->Caption = Thousands(r.lines) + " (" +
			companies[nowIndexCompany] + ")";
	}
}
// ---------------------------------------------------------------------------


void __fastcall TForm1::SpeedButton40Click(TObject *Sender) {
	if (nowIndexCompany < 0 || Edit12->Text.Trim().IsEmpty())
		return;
	std::wstring base = ToWide(Edit12->Text.Trim());
	basetools::Result r = RunBaseJob(tr("Перемешивание..."),
		[base](basetools::Progress & p) {
		return basetools::Shuffle(base, &p);
	});
	if (r.ok)
		Label42->Caption = tr("Перемешано строк: ") + Thousands(r.lines);
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

void __fastcall TForm1::FormShow(TObject *Sender) {
	// Form1 is the main form: start the timers once every dialog exists.
	Timer1->Enabled = true;
	DateTimer->Enabled = true;
	try { DateTimerTimer(Form1); } catch(...) {}
	MonthCalendar1->Date = Now().CurrentDate();

}
// ---------------------------------------------------------------------------

void __fastcall TForm1::Edit36Change(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		Ini->WriteString("Edit", "36", Edit36->Text);
	};
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton17Click(TObject *Sender) {
	if (nowIndexCompany < 0)
		return;
	int row = StringGrid4->Row;
	String name = StringGrid4->Cells[0][row];
	if (row < 1 || name.IsEmpty()) {
		ShowMessage(tr("Выберите базу в списке"));
		return;
	}
	long long count = StrToInt64Def(Edit36->Text.Trim(), 0);
	if (count <= 0) {
		ShowMessage(tr("Укажите, сколько строк взять из базы"));
		return;
	}
	String takenPath = BasesDir(nowIndexCompany) + "TempBase.txt";
	std::wstring base = ToWide(BasesDir(nowIndexCompany) + name + ".txt");
	std::wstring taken = ToWide(takenPath);
	basetools::Result r = RunBaseJob(tr("Выборка из базы..."),
		[base, count, taken](basetools::Progress & p) {
		return basetools::Take(base, count, taken, &p);
	});
	if (!r.ok) {
		ShowMessage(BaseError(r));
		return;
	}
	Edit12->Text = takenPath;
	Edit12Change(Form1);
	LoadBases(nowIndexCompany);
	if (row < StringGrid4->RowCount && StringGrid4->Cells[0][row] == name)
		StringGrid4->Cells[1][row] = IntToStr(r.lines);
	Label46->Caption = Thousands(r.taken) + " (" + companies[nowIndexCompany] +
		")";
	Label42->Caption = tr("Взято ") + Thousands(r.taken) + tr(" строк, в базе ") + name +
		tr(" осталось ") + Thousands(r.lines);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton39Click(TObject *Sender) {
	if (nowIndexCompany >= 0) {
		if (StringGrid4->Row > 0 || StringGrid4->Row < StringGrid4->RowCount) {
			if (MessageDlg(tr("Вы действительно хотите Удалить базу ") +
				ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
				Form1->companies[Form1->nowIndexCompany] + "\\Bases\\" +
				StringGrid4->Cells[0][StringGrid4->Row] + " ?", mtConfirmation,
				TMsgDlgButtons() << mbYes << mbNo, 0) == mrYes) {
				DeleteFile(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
					Form1->companies[Form1->nowIndexCompany] + "\\Bases\\" +
					StringGrid4->Cells[0][StringGrid4->Row] + ".txt");
				LoadBases(nowIndexCompany);
				ShowMessage(tr("База удалена!"));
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
		if (MessageDlg(tr("Вы действительно хотите очистить базу?"), mtConfirmation,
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
	if (nowIndexCompany < 0)
		return;
	std::vector<std::wstring> paths;
	for (int i = 1; i < StringGrid4->RowCount; i++)
		paths.push_back(ToWide(BasesDir(nowIndexCompany) +
		StringGrid4->Cells[0][i] + ".txt"));
	std::vector<long long> counts(paths.size(), -1);
	RunBaseJob(tr("Пересчёт баз..."), [&paths, &counts](basetools::Progress & p) {
		basetools::Result all;
		all.ok = true;
		for (size_t i = 0; i < paths.size(); i++) {
			basetools::Result one = basetools::CountLines(paths[i], NULL);
			counts[i] = one.ok ? one.lines : -1;
			all.lines += one.ok ? one.lines : 0;
			p.percent = (int)((i + 1) * 100 / paths.size());
		}
		return all;
	});
	tableInsideCompany[nowIndexCompany]->Clear();
	for (size_t i = 0; i < counts.size(); i++) {
		if (StringGrid4->Cells[0][(int)i + 1].IsEmpty())
			continue;
		StringGrid4->Cells[1][(int)i + 1] = counts[i] >= 0 ?
			IntToStr(counts[i]) : String("");
		tableInsideCompany[nowIndexCompany]->Append(IntToStr(counts[i] >= 0 ?
			counts[i] : 0LL));
	}
	tableInsideCompany[nowIndexCompany]->SaveToFile(ExtractFileDir(ParamStr(0)) +
		"\\Categories\\" + Form1->companies[nowIndexCompany] +
		"\\Options\\TableInsideCompany.txt");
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
					(tr("Ошибка в функции LoadDateBases x01"));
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
			TelegramTick(i, lifeThread > 0);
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
						(tr("ошибка загрузки MessageAllTime.txt"));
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
						(tr("ошибка сохранения MessageAllTime.txt"));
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
			Form1->Memo1->Lines->Append(tr("Ошибка в DateTimer: ") + ex->Message);
		}
		catch (...) {
			//
		}
		ReleaseMutex(hMutex[200][0]);
	}
	catch (...) {
		WaitForSingleObject(hMutex[200][0], INFINITE);
		try {
			Form1->Memo1->Lines->Append(tr("Ошибка в DateTimer"));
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
	if (nowIndexCompany < 0 || StringGrid4->Cells[0][StringGrid4->Row].IsEmpty())
		return;
	std::wstring base = ToWide(BasesDir(nowIndexCompany) +
		StringGrid4->Cells[0][StringGrid4->Row] + ".txt");
	basetools::Result r = RunBaseJob(tr("Перемешивание..."),
		[base](basetools::Progress & p) {
		return basetools::Shuffle(base, &p);
	});
	if (r.ok)
		Label42->Caption = tr("Перемешано строк: ") + Thousands(r.lines);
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
	if (MessageDlg(tr("Вы уверены, что хотите очистить все фильтры?"),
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
	Label46->Caption = "";
	if (nowIndexCompany < 0 || Edit12->Text.Trim().IsEmpty())
		return;
	std::wstring base = ToWide(Edit12->Text.Trim());
	basetools::Result r = RunBaseJob(tr("Подсчёт строк..."),
		[base](basetools::Progress & p) {
		return basetools::CountLines(base, &p);
	});
	if (r.ok)
		Label46->Caption = Thousands(r.lines) + " (" +
			companies[nowIndexCompany] + ")";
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







void __fastcall TForm1::CheckBox24Click(TObject *Sender) {
	if (nowIndexCompany >= 0)
		Ini->WriteBool("CheckBox", "24", CheckBox24->Checked);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton74Click(TObject *Sender) {
	Form23->Show();
}
// ---------------------------------------------------------------------------

// ---- DKIM / DMARC tab --------------------------------------------------------

dkim::DmarcOptions DmarcFromUi() {
	dkim::DmarcOptions options;
	const char *policies[] = {"none", "quarantine", "reject"};
	int index = Form1->DmarcPolicy->ItemIndex;
	options.policy = policies[index >= 0 && index < 3 ? index : 0];
	options.rua = AnsiString(Form1->DmarcRua->Text.Trim()).c_str();
	options.percent = StrToIntDef(Form1->DmarcPct->Text.Trim(), 100);
	if (options.percent < 1 || options.percent > 100)
		options.percent = 100;
	options.strictDkim = Form1->DmarcStrict->Checked;
	options.strictSpf = Form1->DmarcStrict->Checked;
	return options;
}

void TForm1::LoadDmarcOptions() {
	dkimUiLoading = true;
	DmarcPolicy->ItemIndex = ini->ReadInteger("DMARC", "Policy", 0);
	DmarcRua->Text = ini->ReadString("DMARC", "Rua", "");
	DmarcPct->Text = ini->ReadString("DMARC", "Pct", "100");
	DmarcStrict->Checked = ini->ReadBool("DMARC", "Strict", false);
	int bits = DkimBits->Items->IndexOf(ini->ReadString("DKIM", "Bits", "2048"));
	DkimBits->ItemIndex = bits >= 0 ? bits : 1;
	dkimUiLoading = false;
}

void TForm1::SaveDmarcOptions() {
	ini->WriteInteger("DMARC", "Policy", DmarcPolicy->ItemIndex);
	ini->WriteString("DMARC", "Rua", DmarcRua->Text.Trim());
	ini->WriteString("DMARC", "Pct", DmarcPct->Text.Trim());
	ini->WriteBool("DMARC", "Strict", DmarcStrict->Checked);
}

void TForm1::RefreshDkimKeyList(const String &select) {
	DkimKeyList->Items->Clear();
	TSearchRec search;
	if (FindFirst(DkimFolder() + "\\*.txt", faAnyFile, search) == 0) {
		do {
			DkimKeyList->Items->Append(ChangeFileExt(search.Name, ""));
		}
		while (FindNext(search) == 0);
		FindClose(search);
	}
	DkimKeyList->ItemIndex = DkimKeyList->Items->IndexOf(select);
}

void TForm1::UpdateDkimRecords() {
	if (dkimUiLoading || !ini)
		return;
	String domain = Edit59->Text.Trim().LowerCase();
	String selector = Edit35->Text.Trim();
	String shownDomain = domain.IsEmpty() ? String(tr("<домен>")) : domain;
	String shownSelector = selector.IsEmpty() ? String(tr("<селектор>")) : selector;
	TStringList *out = new TStringList;
	AnsiString pem = RichEdit8->Text.Trim();
	dkim::Key key;
	std::string error;
	if (pem.Length() == 0)
		out->Append(tr("Ключа нет: нажмите \"Создать ключ\" или вставьте свой закрытый ключ (PEM)."));
	else if (!key.LoadPem(pem.c_str(), error))
		out->Append(tr("Ключ не распознан: ") + String(error.c_str()));
	else {
		String host = shownSelector + "._domainkey." + shownDomain;
		std::string value = dkim::DkimTxtValue(key.PublicKeyBase64());
		out->Append(tr("DKIM, TXT-запись (ключ RSA ") + IntToStr(key.Bits()) + tr(" бит):"));
		out->Append(tr("  Имя:      ") + host);
		out->Append(tr("  Значение: ") + String(value.c_str()));
		out->Append("  BIND:     " + host + ". IN TXT ( " +
			String(dkim::QuoteTxt(value).c_str()) + " )");
	}
	out->Append("");
	dkim::DmarcOptions dmarc = DmarcFromUi();
	out->Append(tr("DMARC, TXT-запись:"));
	out->Append(tr("  Имя:      _dmarc.") + shownDomain);
	out->Append(tr("  Значение: ") + String(dkim::DmarcTxtValue(dmarc).c_str()));
	if (dmarc.rua.empty())
		out->Append(tr("  Совет: укажите адрес для отчётов (rua), например dmarc@") +
		shownDomain);
	if (dmarc.policy == "none")
		out->Append(tr("  p=none только собирает отчёты. Когда отчёты чистые, переходите на quarantine, затем на reject."));
	DkimDnsMemo->Lines->Text = out->Text;
	delete out;
}

void __fastcall TForm1::DkimFieldsChange(TObject *Sender) {
	UpdateDkimRecords();
}

void __fastcall TForm1::DmarcChange(TObject *Sender) {
	if (dkimUiLoading || !ini)
		return;
	SaveDmarcOptions();
	UpdateDkimRecords();
}

void __fastcall TForm1::DkimKeyListSelect(TObject *Sender) {
	if (DkimKeyList->ItemIndex < 0)
		return;
	String domain = DkimKeyList->Items->Strings[DkimKeyList->ItemIndex];
	String pem, selector;
	if (!ReadDkimFile(DkimFolder() + "\\" + domain + ".txt", pem, selector)) {
		ShowMessage(tr("Не удалось прочитать ключ ") + domain);
		return;
	}
	dkimUiLoading = true;
	Edit59->Text = domain;
	Edit35->Text = selector;
	RichEdit8->Text = pem;
	dkimUiLoading = false;
	UpdateDkimRecords();
}

void __fastcall TForm1::SpeedButton75Click(TObject *Sender) {
	String domain = Edit59->Text.Trim().LowerCase();
	if (domain.Pos(".") == 0) {
		ShowMessage(tr("Укажите домен отправителя, например example.com"));
		return;
	}
	if (RichEdit8->Text.Trim().Length() > 0 &&
		MessageDlg(tr("Заменить текущий ключ новым?"), mtConfirmation,
		TMsgDlgButtons() << mbYes << mbNo, 0) != mrYes)
		return;
	int bits = StrToIntDef(DkimBits->Text, 2048);
	ini->WriteString("DKIM", "Bits", IntToStr(bits));
	dkim::Key key;
	std::string error;
	Screen->Cursor = crHourGlass;
	bool ok = key.Generate(bits, error);
	Screen->Cursor = crDefault;
	if (!ok) {
		ShowMessage(tr("Не удалось создать ключ: ") + String(error.c_str()));
		return;
	}
	dkimUiLoading = true;
	Edit59->Text = domain;
	if (Edit35->Text.Trim().IsEmpty())
		Edit35->Text = "rdm" + FormatDateTime("yyyymm", Now());
	RichEdit8->Text = key.PrivatePem().c_str();
	dkimUiLoading = false;
	UpdateDkimRecords();
	DkimDnsMemo->Lines->Insert(0, tr("Новый ключ создан. Нажмите \"Сохранить\" и добавьте записи ниже в DNS домена."));
	DkimDnsMemo->Lines->Insert(1, "");
}

void __fastcall TForm1::SpeedButton76Click(TObject *Sender) {
	String domain = Edit59->Text.Trim().LowerCase();
	String selector = Edit35->Text.Trim();
	if (domain.Pos(".") == 0) {
		ShowMessage(tr("Укажите домен отправителя, например example.com"));
		return;
	}
	for (int i = 1; i <= selector.Length(); i++) {
		WideChar c = selector[i];
		if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
			(c >= '0' && c <= '9') || c == '-' || c == '_' || c == '.')) {
			selector = "";
			break;
		}
	}
	if (selector.IsEmpty()) {
		ShowMessage(tr("Селектор: латинские буквы, цифры, '-', '_' или '.', например rdm1"));
		return;
	}
	dkim::Key key;
	std::string error;
	if (!key.LoadPem(AnsiString(RichEdit8->Text.Trim()).c_str(), error)) {
		ShowMessage(tr("Ключ не распознан: ") + String(error.c_str()));
		return;
	}
	if (!DirectoryExists(DkimFolder()))
		CreateDir(DkimFolder());
	TStringList *file = new TStringList;
	try {
		file->Text = key.PrivatePem().c_str();
		file->Append("selector=" + selector);
		file->SaveToFile(DkimFolder() + "\\" + domain + ".txt");
	}
	catch (Exception &e) {
		ShowMessage(tr("Не удалось сохранить ключ: ") + e.Message);
	}
	delete file;
	RefreshDkimKeyList(domain);
	UpdateDkimRecords();
	DkimDnsMemo->Lines->Insert(0, tr("Ключ сохранён: PrivateKey\\") + domain + ".txt");
	DkimDnsMemo->Lines->Insert(1, "");
}

void __fastcall TForm1::DkimDeleteBtnClick(TObject *Sender) {
	if (DkimKeyList->ItemIndex < 0)
		return;
	String domain = DkimKeyList->Items->Strings[DkimKeyList->ItemIndex];
	if (MessageDlg(tr("Удалить ключ DKIM для домена ") + domain + "?",
		mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0) != mrYes)
		return;
	DeleteFile(DkimFolder() + "\\" + domain + ".txt");
	dkimUiLoading = true;
	Edit59->Text = "";
	Edit35->Text = "";
	RichEdit8->Text = "";
	dkimUiLoading = false;
	RefreshDkimKeyList("");
	UpdateDkimRecords();
}

void __fastcall TForm1::DkimCheckBtnClick(TObject *Sender) {
	String domain = Edit59->Text.Trim().LowerCase();
	String selector = Edit35->Text.Trim();
	TStringList *log = new TStringList;
	Screen->Cursor = crHourGlass;
	dkim::Key key;
	std::string error, publicKey;
	if (!key.LoadPem(AnsiString(RichEdit8->Text.Trim()).c_str(), error))
		log->Append(tr("Ключ:  ошибка, ") + String(error.c_str()));
	else {
		publicKey = key.PublicKeyBase64();
		log->Append(tr("Ключ:  RSA ") + IntToStr(key.Bits()) + tr(" бит, прочитан"));
		std::string message = dkim::NormalizeCrlf(std::string(AnsiString(
			"From: RDM <test@" + domain + ">\nTo: test@example.com\n"
			"Subject: RDM DKIM test\nDate: " +
			FormatDateTime("ddd, dd mmm yyyy hh:nn:ss", Now()) +
			"\nMessage-ID: <dkim-test@" + domain +
			">\nMIME-Version: 1.0\nContent-Type: text/plain\n\nDKIM test\n").c_str()));
		dkim::SignOptions options;
		options.domain = AnsiString(domain).c_str();
		options.selector = AnsiString(selector).c_str();
		std::string header;
		if (!dkim::Sign(key, options, message, header, error))
			log->Append(tr("Подпись: ошибка, ") + String(error.c_str()));
		else if (!dkim::Verify(key, header + message, error))
			log->Append(tr("Подпись: не проходит проверку, ") + String(error.c_str()));
		else
			log->Append(tr("Подпись: тестовое письмо подписано и проверено (rsa-sha256, relaxed/relaxed)"));
	}
	if (domain.Pos(".") == 0 || selector.IsEmpty())
		log->Append(tr("DNS:   укажите домен и селектор"));
	else {
		std::vector<std::string> records;
		String host = selector + "._domainkey." + domain;
		if (!dkim::LookupTxt(AnsiString(host).c_str(), records, error))
			log->Append("DNS DKIM:  " + host + tr(" не найдена (") +
			String(error.c_str()) + ")");
		else {
			std::string p;
			for (size_t i = 0; i < records.size(); i++)
				if (!dkim::TxtTag(records[i], "p").empty())
					p = dkim::TxtTag(records[i], "p");
			std::string compact;
			for (size_t i = 0; i < p.size(); i++)
				if (p[i] != ' ' && p[i] != '\t')
					compact += p[i];
			if (compact.empty())
				log->Append(tr("DNS DKIM:  запись есть, но без p="));
			else if (!publicKey.empty() && compact == publicKey)
				log->Append(tr("DNS DKIM:  запись найдена, ключ совпадает"));
			else
				log->Append(tr("DNS DKIM:  запись найдена, но ключ в DNS другой"));
		}
		String dmarcHost = "_dmarc." + domain;
		String dmarcValue;
		if (dkim::LookupTxt(AnsiString(dmarcHost).c_str(), records, error))
			for (size_t i = 0; i < records.size(); i++)
				if (records[i].compare(0, 8, "v=DMARC1") == 0)
					dmarcValue = records[i].c_str();
		log->Append(dmarcValue.IsEmpty() ? String("DNS DMARC: " + dmarcHost +
			tr(" не найдена")) : String("DNS DMARC: " + dmarcValue));
		String spf;
		if (dkim::LookupTxt(AnsiString(domain).c_str(), records, error))
			for (size_t i = 0; i < records.size(); i++)
				if (records[i].compare(0, 6, "v=spf1") == 0)
					spf = records[i].c_str();
		log->Append(spf.IsEmpty() ? String(tr("DNS SPF:   не найдена (для DMARC нужна SPF или DKIM)")) :
			String("DNS SPF:   " + spf));
	}
	Screen->Cursor = crDefault;
	UpdateDkimRecords();
	DkimDnsMemo->Lines->Insert(0, "");
	for (int i = log->Count - 1; i >= 0; i--)
		DkimDnsMemo->Lines->Insert(0, log->Strings[i]);
	DkimDnsMemo->Lines->Insert(0, tr("Проверка ") + FormatDateTime("hh:nn:ss", Now()) + ":");
	delete log;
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


void __fastcall TForm1::N10Click(TObject *Sender) {
	int row = StringGrid3->Row;
	if (StringGrid3->Cells[0][row].Pos(tr("Категория:")) < 1) {
		if (MessageDlg
			(tr("Вы уверены, что хотите обнулить статистику кампании - ") +
			StringGrid3->Cells[0][row] + "?", mtConfirmation,
			TMsgDlgButtons() << mbYes << mbNo, 0) == mrYes) {
			int index = -1;
			for (int i = 1; i <= row; i++) {
				if (StringGrid3->Cells[0][i].Pos(tr("Категория:")) < 1) {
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
	bool category = StringGrid3->Cells[0][ARow].Pos(tr("Категория:")) > 0;
	theme::DrawGridCell(StringGrid3, ACol, ARow, Rect, State, ACol > 0,
		category, category);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SpeedButton84Click(TObject *Sender) {
	if (nowIndexCompany < 0 || Edit12->Text.Trim().IsEmpty())
		return;
	std::wstring base = ToWide(Edit12->Text.Trim());
	std::wstring sent = ToWide(ExtractFileDir(ParamStr(0)) + "\\Categories\\" +
		companies[nowIndexCompany] + "\\SaveSended.txt");
	basetools::Result r = RunBaseJob(tr("Подсчёт оставшихся..."),
		[base, sent](basetools::Progress & p) {
		return basetools::CountRemaining(base, sent, &p);
	});
	if (r.ok) {
		Label80->Caption = Thousands(r.lines);
		Label42->Caption = tr("Осталось ") + Thousands(r.lines) + tr(", уже отправлено ") +
			Thousands(r.removed);
	}
	else
		ShowMessage(BaseError(r));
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
			if (MessageDlg(tr("Файл ") + name1 +
				tr(".txt уже существует в выбранной кампании. Перезаписать его?"),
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
		ShowMessage(tr("База добавлена!"));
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
		Form6->Tag = 0;
		Form6->Caption = tr("Редактирование кодировки");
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

// ---------------------------------------------------------------------------
// Look: dark and light theme (Theme.*)
// ---------------------------------------------------------------------------

static bool IsWholeNumber(const String &s) {
	if (s.IsEmpty() || s.Length() > 18)
		return false;
	for (int i = 1; i <= s.Length(); i++)
		if (s[i] < L'0' || s[i] > L'9')
			return false;
	return true;
}

// Stretches the columns of a grid over its width; the first column gets
// what is left after the others take their share.
static void FitColumns(TStringGrid *grid, const double *shares) {
	int width = grid->ClientWidth;
	if (width <= 0)
		return;
	int used = 0;
	for (int i = 1; i < grid->ColCount; i++) {
		int w = (int)(width * shares[i]);
		if (grid->ColWidths[i] != w)
			grid->ColWidths[i] = w;
		used += w;
	}
	int first = width - used - 1;
	if (first > 40 && grid->ColWidths[0] != first)
		grid->ColWidths[0] = first;
}

void TForm1::ApplyTheme() {
	TNotifyEvent change1 = SynEdit1->OnChange;
	TNotifyEvent change2 = SynEdit2->OnChange;
	SynEdit1->OnChange = NULL; // their OnChange saves the template file
	SynEdit2->OnChange = NULL;
	try {
		theme::StyleHighlighters(SynHTMLSyn1, SynGeneralSyn1, SynMultiSyn1);
		theme::StyleEditor(SynEdit1);
		theme::StyleEditor(SynEdit2);
	}
	__finally {
		SynEdit1->OnChange = change1;
		SynEdit2->OnChange = change2;
	}
	theme::RestyleAllRichEdits();
	ShowChangeLog();
	theme::FillTreeIcons(ImageList1);
	TreeView1->Invalidate();
	bool dark = theme::Current() == theme::Dark;
	theme::SetIcon(ThemeBtn, dark ? 0xE706 : 0xE708, 12);
	ThemeBtn->Hint = dark ? tr("Светлая тема") : tr("Тёмная тема");
	StringGrid1->Invalidate();
	StringGrid2->Invalidate();
	StringGrid3->Invalidate();
	StringGrid4->Invalidate();
	DateBaseTable->Invalidate();
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::ThemeBtnClick(TObject *Sender) {
	ChangeTheme(theme::Current() == theme::Dark ? theme::Light : theme::Dark);
}
// ---------------------------------------------------------------------------

// Counters under the campaign tree: label on the left, value on the right.
void __fastcall TForm1::StringGrid1DrawCell(TObject *Sender, int ACol,
	int ARow, TRect &Rect, TGridDrawState State) {
	FitStatsGrid();
	const theme::Palette &p = theme::Colors();
	TCanvas *c = StringGrid1->Canvas;
	c->Brush->Style = bsSolid;
	c->Brush->Color = p.face;
	c->FillRect(Rect);
	String s = StringGrid1->Cells[ACol][ARow];
	if (s.IsEmpty())
		return;
	c->Font->Assign(StringGrid1->Font);
	c->Font->Color = ACol == 0 ? p.muted : p.text;
	TRect r = Rect;
	r.Left += ACol == 0 ? 12 : 4;
	r.Right -= 12;
	TTextFormat f = TTextFormat() << tfSingleLine << tfVerticalCenter <<
		tfEndEllipsis << tfNoPrefix;
	if (ACol == 1)
		f << tfRight;
	c->Brush->Style = bsClear;
	c->TextRect(r, s, f);
	c->Brush->Style = bsSolid;
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::StringGrid4DrawCell(TObject *Sender, int ACol,
	int ARow, TRect &Rect, TGridDrawState State) {
	static const double shares[] = {0, 0.26, 0.32};
	if (ACol == 0 && ARow == 0)
		FitColumns(StringGrid4, shares);
	String cell = StringGrid4->Cells[ACol][ARow];
	if (ARow > 0 && ACol == 1 && IsWholeNumber(cell))
		cell = Thousands(StrToInt64(cell)); // 2000000 -> 2 000 000
	theme::DrawGridCell(StringGrid4, ACol, ARow, Rect, State, ACol == 1,
		false, false, &cell);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::StringGrid2DrawCell(TObject *Sender, int ACol,
	int ARow, TRect &Rect, TGridDrawState State) {
	static const double shares[] = {0, 0.24};
	if (ACol == 0 && ARow == 0 && StringGrid2->ColCount == 2)
		FitColumns(StringGrid2, shares);
	theme::DrawGridCell(StringGrid2, ACol, ARow, Rect, State, ACol > 0);
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::DateBaseTableDrawCell(TObject *Sender, int ACol,
	int ARow, TRect &Rect, TGridDrawState State) {
	static const double shares[] = {0, 0.15, 0.13, 0.15, 0.20, 0.17};
	if (ACol == 0 && ARow == 0 && DateBaseTable->ColCount == 6)
		FitColumns(DateBaseTable, shares);
	theme::DrawGridCell(DateBaseTable, ACol, ARow, Rect, State, ACol > 0);
}
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Language, settings window, what's new, Telegram (3.4)
// ---------------------------------------------------------------------------

void TForm1::SetStatsLabels() {
	// Counters under the campaign tree, in the order Timer1 fills them.
	StringGrid1->Cells[0][0] = tr("В работе");
	StringGrid1->Cells[0][1] = tr("Отправлено");
	StringGrid1->Cells[0][2] = tr("Ошибки");
	StringGrid1->Cells[0][3] = tr("Доставлено, %");
	StringGrid1->Cells[0][4] = tr("Скорость");
	StringGrid1->Cells[0][5] = tr("Потоки");
	StringGrid1->Cells[0][6] = tr("Длительность");
	StringGrid1->Cells[0][7] = tr("Обработано");
	StringGrid1->Cells[0][8] = tr("Ср. тайм-аут");
	StringGrid1->Cells[0][9] = tr("За всё время");
	StringGrid1->Cells[0][10] = tr("Осталось");
	StringGrid1->Cells[0][11] = tr("До конца");
	StringGrid3->Cells[0][0] = tr("Кампании");
	StringGrid3->Cells[1][0] = tr("Успешно");
	StringGrid3->Cells[2][0] = tr("Ошибки");
	StringGrid3->Cells[3][0] = tr("Доставлено, %");
	StringGrid3->Cells[4][0] = tr("Скорость");
	StringGrid3->Cells[5][0] = tr("Длительность");
	StringGrid3->Cells[6][0] = tr("За всё время");
	StringGrid3->Cells[7][0] = tr("Осталось");
	StringGrid3->Cells[8][0] = tr("Последняя");
	StringGrid4->Cells[0][0] = tr("Базы");
	StringGrid4->Cells[1][0] = tr("Количество строк");
	StringGrid4->Cells[2][0] = tr("Дата изменения");
	DateBaseTable->Cells[0][0] = tr("Дата");
	DateBaseTable->Cells[1][0] = tr("Отправлено");
	DateBaseTable->Cells[2][0] = tr("Ошибки");
	DateBaseTable->Cells[3][0] = tr("Время");
	DateBaseTable->Cells[4][0] = tr("Открыто писем");
	DateBaseTable->Cells[5][0] = tr("Переходов");
	SpeedButton60->Hint = tr("Кампания");
	SpeedButton1->Hint = tr("Статистика");
	SpeedButton46->Hint = tr("Список изменений");
	SettingsBtn->Hint = tr("Настройки");
	SpeedButton18->Hint = tr("Тестовые ящики");
	SpeedButton35->Hint = tr("Опции запуска");
	SpeedButton43->Hint = tr("Изменить список кодировок");
	ThemeBtn->Hint = theme::Current() == theme::Dark ? tr("Светлая тема") :
		tr("Тёмная тема");
}
// ---------------------------------------------------------------------------

void TForm1::FillCampaignSummaryNames() {
	StringGrid3->RowCount = Form1->countCategories + 1;
	for (int i = 0; i < Form1->countCategories; i++) {
		if (Form1->categories[i].SubString(1, 3).Compare("-+-") != 0) {
			StringGrid3->Cells[0][i + 1] = Form1->categories[i];
		}
		else {
			StringGrid3->Cells[0][i + 1] =
				tr("Категория: \"") + Form1->categories[i].SubString(4,
				Form1->categories[i].Length() - 3) + "\"";
		};
	};
}
// ---------------------------------------------------------------------------

void TForm1::ApplyLanguage() {
	SetStatsLabels();
	if (StringGrid3->Visible)
		FillCampaignSummaryNames();
	ShowChangeLog();
	StringGrid1->Invalidate();
	StringGrid3->Invalidate();
	StringGrid4->Invalidate();
	DateBaseTable->Invalidate();
}
// ---------------------------------------------------------------------------

// Lines of res/changelog.<lang>.md: "# " title, "## " version, "- " item.
// The text goes in at once; then each paragraph gets its look by position
// (a rich edit keeps one character, CR, between paragraphs).
void TForm1::ShowChangeLog() {
	String text = i18n::Resource(i18n::Current() == i18n::Ru ? "CHANGELOG_RU" :
		"CHANGELOG_EN");
	const theme::Palette &p = theme::Colors();
	TStringList *lines = new TStringList;
	try {
		lines->Text = text;
		std::vector<int> kinds;
		String all;
		for (int i = 0; i < lines->Count; i++) {
			String s = lines->Strings[i].TrimRight();
			int kind = 0;
			if (s.Pos("# ") == 1) {
				s = s.SubString(3, s.Length());
				kind = 1;
			}
			else if (s.Pos("## ") == 1) {
				s = s.SubString(4, s.Length());
				kind = 2;
			}
			else if (s.Pos("- ") == 1) {
				s = String(L"\x2022  ") + s.SubString(3, s.Length());
			}
			lines->Strings[i] = s;
			kinds.push_back(kind);
			all += s;
			if (i + 1 < lines->Count)
				all += "\r\n";
		}
		RichEdit1->ReadOnly = true;
		RichEdit1->Lines->BeginUpdate();
		try {
			RichEdit1->Text = all;
			RichEdit1->SelStart = 0;
			RichEdit1->SelLength = all.Length();
			RichEdit1->Paragraph->Alignment = taLeftJustify;
			RichEdit1->Paragraph->FirstIndent = 6;
			RichEdit1->Paragraph->LeftIndent = 0;
			int pos = 0;
			for (int i = 0; i < lines->Count; i++) {
				int len = lines->Strings[i].Length();
				RichEdit1->SelStart = pos;
				RichEdit1->SelLength = len;
				TFontStyles style;
				if (kinds[i] != 0)
					style << fsBold;
				RichEdit1->SelAttributes->Name = Font->Name;
				RichEdit1->SelAttributes->Size = kinds[i] == 1 ? 15 :
					kinds[i] == 2 ? 12 : 10;
				RichEdit1->SelAttributes->Style = style;
				RichEdit1->SelAttributes->Color = kinds[i] == 2 ? p.accent : p.text;
				if (kinds[i] == 0 && lines->Strings[i].Length() > 0)
					RichEdit1->Paragraph->LeftIndent = 12; // wrapped lines under the text
				pos += len + 1;
			}
			RichEdit1->SelStart = 0;
			RichEdit1->SelLength = 0;
		}
		__finally {
			RichEdit1->Lines->EndUpdate();
		}
	}
	__finally {
		delete lines;
	}
}
// ---------------------------------------------------------------------------

bool TForm1::MailingRunning() {
	for (int i = 0; i < 200; i++)
		if (StatCompany[i].StartCompany)
			return true;
	return false;
}
// ---------------------------------------------------------------------------

bool TForm1::ChangeTheme(int kind) {
	if (MailingRunning()) {
		MessageDlg(tr("Тему можно сменить, когда рассылка остановлена."),
			mtInformation, TMsgDlgButtons() << mbOK, 0);
		return false;
	}
	Screen->Cursor = crHourGlass;
	try {
		if (theme::Apply((theme::Kind)kind))
			ApplyTheme();
	}
	__finally {
		Screen->Cursor = crDefault;
	}
	return true;
}
// ---------------------------------------------------------------------------

bool TForm1::ChangeLanguage(int lang) {
	if (MailingRunning()) {
		MessageDlg(tr("Язык можно сменить, когда рассылка остановлена."),
			mtInformation, TMsgDlgButtons() << mbOK, 0);
		return false;
	}
	Screen->Cursor = crHourGlass;
	try {
		i18n::Set(lang == i18n::Ru ? i18n::Ru : i18n::En);
		ApplyLanguage();
	}
	__finally {
		Screen->Cursor = crDefault;
	}
	return true;
}
// ---------------------------------------------------------------------------

void __fastcall TForm1::SettingsBtnClick(TObject *Sender) {
	ShowView(CurrentView() == 3 ? 0 : 3);
}
// ---------------------------------------------------------------------------

// The right side of the window: 0 - campaign tabs, 1 - all campaigns,
// 2 - what's new, 3 - settings. The settings form is placed inside this
// window on first use and covers the right side like the what's new panel.
void TForm1::ShowView(int view) {
	if (view == 3 && SettingsForm && SettingsForm->Parent != this) {
		SettingsForm->Parent = this;
		SettingsForm->Align = alClient;
	}
	PageControl2->Visible = view == 0;
	StringGrid3->Visible = view == 1;
	if (view == 1)
		FillCampaignSummaryNames();
	Panel30->Visible = view == 2;
	if (SettingsForm && SettingsForm->Parent == this) {
		SettingsForm->Visible = view == 3;
		if (view == 3)
			SettingsForm->BringToFront();
	}
}
// ---------------------------------------------------------------------------

int TForm1::CurrentView() {
	if (SettingsForm && SettingsForm->Parent == this && SettingsForm->Visible)
		return 3;
	if (Panel30->Visible)
		return 2;
	if (StringGrid3->Visible)
		return 1;
	return 0;
}
// ---------------------------------------------------------------------------

// The counters fill their panel: rows share the height (the first rows get
// one pixel of the remainder each), the two columns take the whole width. Only changes sizes
// that differ, so calling it from OnDrawCell does not repaint in a loop.
void TForm1::FitStatsGrid() {
	TStringGrid *g = StringGrid1;
	int rows = g->RowCount;
	if (rows < 1 || g->ClientHeight <= 0 || g->ClientWidth <= 0)
		return;
	int h = g->ClientHeight / rows;
	if (h < 18)
		h = 18;
	if (g->DefaultRowHeight != h)
		g->DefaultRowHeight = h;
	int rest = g->ClientHeight - h * rows;
	for (int i = 0; i < rows; i++) {
		int want = h + (i < rest ? 1 : 0);
		if (g->RowHeights[i] != want)
			g->RowHeights[i] = want;
	}
	int first = g->ClientWidth * 56 / 100;
	int second = g->ClientWidth - first;
	if (g->ColWidths[0] != first)
		g->ColWidths[0] = first;
	if (g->ColCount > 1 && g->ColWidths[1] != second)
		g->ColWidths[1] = second;
}
// ---------------------------------------------------------------------------

namespace {
bool g_tgRunning[200];
int g_tgTicks[200];
}

void TForm1::TelegramTick(int index, bool running) {
	if (index < 0 || index >= 200)
		return;
	if (running) {
		if (!g_tgRunning[index]) {
			g_tgRunning[index] = true;
			g_tgTicks[index] = 0;
			TelegramNotify(index, 0);
			return;
		}
		telegram::Config cfg = telegram::Load();
		if (++g_tgTicks[index] >= cfg.progressMinutes * 6) {
			g_tgTicks[index] = 0;
			TelegramNotify(index, 1);
		}
	}
	else if (g_tgRunning[index]) {
		g_tgRunning[index] = false;
		g_tgTicks[index] = 0;
		TelegramNotify(index, 2);
	}
}
// ---------------------------------------------------------------------------

// kind: 0 - started, 1 - progress, 2 - finished or stopped.
void TForm1::TelegramNotify(int index, int kind) {
	telegram::Config cfg = telegram::Load();
	if (!telegram::Ready(cfg))
		return;
	if ((kind == 0 && !cfg.onStart) || (kind == 1 && !cfg.onProgress) ||
		(kind == 2 && !cfg.onFinish))
		return;
	telegram::SendAsync(cfg, TelegramText(index, kind));
}
// ---------------------------------------------------------------------------

String TForm1::TelegramText(int index, int kind) {
	int sent, errors, base;
	TDateTime begin, end;
	WaitForSingleObject(hMutex[index][1], INFINITE);
	sent = StatCompany[index].statSendSuccess;
	errors = StatCompany[index].statSendError;
	base = StatCompany[index].statFullBaseCount;
	begin = StatCompany[index].statBeginTime;
	end = StatCompany[index].statEndTime;
	ReleaseMutex(hMutex[index][1]);
	int left = base - sent - errors;
	if (left < 0)
		left = 0;
	TDateTime elapsed = (kind == 2 ? end : Now()) - begin;
	if (begin.Val <= 0 || elapsed.Val < 0)
		elapsed = TDateTime(0.0);
	String head;
	if (kind == 0)
		head = tr("Рассылка запущена");
	else if (kind == 1)
		head = tr("Рассылка идёт");
	else
		head = left > 0 ? tr("Рассылка остановлена") : tr("Рассылка завершена");
	String text = "<b>RDM</b>: " + telegram::Html(head) + ": <b>" +
		telegram::Html(companies[index]) + "</b>\n";
	if (kind == 0) {
		text += tr("В базе: ") + Thousands(base);
	}
	else {
		text += tr("Отправлено: ") + Thousands(sent) + tr(", ошибки: ") +
			Thousands(errors) + tr(", осталось: ") + Thousands(left) + "\n" +
			tr("Время: ") + MyTimeString(elapsed);
		double minutes = elapsed.Val * 24.0 * 60.0;
		if (minutes >= 1.0)
			text += tr(", скорость: ") + Thousands((long long)((sent + errors) /
				minutes)) + tr(" писем/мин");
	}
	return text;
}
// ---------------------------------------------------------------------------
