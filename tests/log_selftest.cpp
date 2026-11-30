// ---------------------------------------------------------------------------
// Send log self-test (1.0.9): the structured log of a campaign - the ring in
// memory, filters of the "Log" tab, the .tsv file of a run and the old
// ";"-separated files.
//
//   log_selftest           (Mac: clang++ -std=c++17; VM: tests\build-tests.cmd)
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#include <cstdio>
#include <string>
#include <thread>
#include <vector>
#include "SendLog.h"

using namespace sendlog;

static int failures = 0;

static void Expect(bool ok, const std::string &what) {
	std::printf("%s %s\n", ok ? "PASS" : "FAIL", what.c_str());
	if (!ok)
		failures++;
}

static Record R(Kind kind, const std::wstring &recipient,
	const std::wstring &text, const std::wstring &bucket = L"") {
	Record r;
	r.time = 46357.5; // 2026-12-01 12:00
	r.thread = 3;
	r.kind = kind;
	r.from = L"news@example.test";
	r.recipient = recipient;
	r.server = L"mx.example.test:25";
	r.via = L"10.0.0.5:1080";
	r.bucket = bucket;
	r.text = text;
	return r;
}

static void TestStore() {
	Store s(5);
	Expect(s.First() == 1 && s.Next() == 1, "empty store: first == next == 1");
	for (int i = 0; i < 7; i++)
		s.Add(R(KInfo, L"", L"line " + std::to_wstring(i)));
	Expect(s.Next() == 8, "seq goes on: next 8 after 7 records");
	Expect(s.First() == 3, "the ring keeps the last 5: first 3");
	Record r;
	Expect(!s.Get(2, r), "a dropped record is gone");
	Expect(s.Get(3, r) && r.text == L"line 2" && r.seq == 3, "Get by seq");
	Expect(s.Get(7, r) && r.text == L"line 6", "Get the last");
	Expect(!s.Get(8, r), "Get after the last -> false");
	std::vector<Record> unsaved;
	s.TakeUnsaved(unsaved);
	Expect(unsaved.size() == 7 && unsaved[0].text == L"line 0",
		"the file queue keeps what the ring dropped");
	unsaved.clear();
	s.TakeUnsaved(unsaved);
	Expect(unsaved.empty(), "taken once");
	s.Clear();
	Expect(s.First() == 8 && s.Next() == 8, "Clear: empty, seq goes on");
	s.Add(R(KSent, L"a@b.test", L""));
	Expect(s.First() == 8 && s.Next() == 9, "after Clear the next record is 8");
}

static void TestUnsavedLimit() {
	Store s(10, 4);
	for (int i = 0; i < 6; i++)
		s.Add(R(KInfo, L"", L"x"));
	std::vector<Record> unsaved;
	Expect(s.TakeUnsaved(unsaved) == 2 && unsaved.size() == 4,
		"the file queue is bounded, the lost count is returned");
}

static void TestThreads() {
	Store s(100000);
	std::vector<std::thread> t;
	for (int k = 0; k < 4; k++)
		t.push_back(std::thread([&s]() {
			for (int i = 0; i < 2000; i++)
				s.Add(R(KSent, L"a@b.test", L""));
		}));
	for (size_t k = 0; k < t.size(); k++)
		t[k].join();
	Expect(s.Next() == 8001, "4 threads x 2000 records, no seq lost");
}

static void TestFilter() {
	Filter all;
	Expect(all.kinds == KindsAll, "a new filter shows everything");
	Record sent = R(KSent, L"Ivan@Mail.test", L"250 ok");
	Record err = R(KError, L"x@yandex.test", L"550 5.1.1 User unknown",
		L"Invalid user");
	Record info = R(KInfo, L"", L"\u041f\u0430\u0443\u0437\u0430 5 \u043c\u0438\u043d \u043f\u043e\u0441\u043b\u0435 100 \u043f\u0438\u0441\u0435\u043c");
	Expect(Matches(sent, all) && Matches(err, all) && Matches(info, all),
		"all kinds");
	Filter f;
	f.kinds = KindBit(KSent);
	Expect(Matches(sent, f) && !Matches(err, f) && !Matches(info, f), "only sent");
	f.kinds = KindBit(KError);
	Expect(!Matches(sent, f) && Matches(err, f), "only errors");
	f.kinds = KindBit(KError) | KindBit(KWarn);
	Expect(Matches(err, f) && !Matches(info, f), "errors and warnings");
	f = Filter();
	f.bucket = L"Invalid user";
	Expect(Matches(err, f) && !Matches(sent, f), "by error filter");
	f = Filter();
	f.text = L"MAIL.TEST";
	Expect(Matches(sent, f) && !Matches(err, f), "text: case-insensitive Latin");
	f.text = L"\u043f\u0430\u0443\u0437\u0430";
	Expect(Matches(info, f) && !Matches(sent, f), "text: case-insensitive Cyrillic");
	f.text = L"10.0.0.5";
	Expect(Matches(sent, f) && Matches(err, f), "text: the proxy");
	f.text = L"  ";
	Expect(Matches(sent, f), "text of spaces = no text");
	f = Filter();
	f.kinds = KindBit(KSent);
	f.text = L"yandex";
	Expect(!Matches(err, f) && !Matches(sent, f), "kind and text together");
}

static void TestTsv() {
	Record r = R(KError, L"x@b.test", L"550-first\r\n550 second\tend \\ ok",
		L"Spam");
	r.seq = 42;
	r.text += L" \u041f\u0440\u0438\u0432\u0435\u0442";
	std::string line = ToTsv(r);
	Expect(line.find('\n') == std::string::npos &&
		line.find('\r') == std::string::npos, "one line");
	Record back;
	Expect(FromTsv(line, back), "parsed back");
	Expect(back.text == r.text && back.bucket == L"Spam" && back.kind == KError &&
		back.thread == 3 && back.recipient == L"x@b.test" &&
		back.via == r.via && back.server == r.server && back.from == r.from,
		"round trip with tabs, newlines, backslash and Cyrillic");
	Expect(back.time > 46357.4999 && back.time < 46357.5001, "time round trip");
	Expect(!FromTsv(std::string(kTsvHeader), back), "the header is not a record");
	Expect(!FromTsv("garbage", back), "garbage -> false");
	Expect(TimeText(46357.5) == "2026-12-01 12:00:00.000", "TimeText noon");
	Expect(TimeText(46357.0 + (3600.0 + 2 * 60 + 3.25) / 86400.0) ==
		"2026-12-01 01:02:03.250", "TimeText with ms");
	Expect(TimeText(45658.0) == "2025-01-01 00:00:00.000", "TimeText new year");
}

static void TestOldLine() {
	Record r;
	Expect(FromOldLine(L"3/50;14:02:11;from@x.test;to@y.test;1.2.3.4:1080;550 no; really",
		r), "old line parsed");
	Expect(r.thread == 3 && r.from == L"from@x.test" && r.recipient ==
		L"to@y.test" && r.via == L"1.2.3.4:1080" && r.text ==
		L"550 no; really" && r.kind == KError, "a reply with ';' stays whole");
	Expect(FromOldLine(L"1/1;10:00:00;a@x.test;b@y.test;not used;sent successfully", r)
		&& r.kind == KSent, "old success line");
	Expect(FromOldLine(L"1/1;10:00:00;a@x.test;b@y.test;\u043d\u0435 \u0438\u0441\u043f\u043e\u043b\u044c\u0437\u0443\u0435\u0442\u0441\u044f;\u0443\u0441\u043f\u0435\u0448\u043d\u043e \u043e\u0442\u043f\u0440\u0430\u0432\u043b\u0435\u043d\u043e",
		r) && r.kind == KSent, "old success line in Russian");
	Expect(!FromOldLine(L"no separators", r), "not an old line");
}

int main() {
	TestStore();
	TestUnsavedLimit();
	TestThreads();
	TestFilter();
	TestTsv();
	TestOldLine();
	std::printf("%s (%d failed)\n", failures ? "SOME FAILED" : "ALL PASS", failures);
	return failures ? 1 : 0;
}
