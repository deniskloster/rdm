// ---------------------------------------------------------------------------
// SendLog (1.0.9) - the structured log of a campaign: records with time,
// kind, thread, sender, recipient, server, proxy or account, error filter
// and text; a ring in memory for the "Log" tab, a queue for the .tsv file of
// the run, the filters of the tab and the old ";"-separated files. Pure C++,
// no VCL; one Store is written by many sending threads.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#ifndef SendLogH
#define SendLogH

#include <deque>
#include <mutex>
#include <string>
#include <vector>

namespace sendlog {

enum Kind { KSent = 0, KError = 1, KWarn = 2, KInfo = 3 };
inline unsigned KindBit(Kind k) { return 1u << (unsigned)k; }
const unsigned KindsAll = 0xF;

struct Record {
	unsigned long long seq;            // set by Store::Add, 1, 2, ...
	double time;                       // TDateTime: days since 1899-12-30
	int thread;                        // 0 = not a sending thread
	Kind kind;
	std::wstring from, recipient, server, via, bucket, text;
	Record();
};

class Store {
public:
	// cap: records kept for the tab; unsavedCap: records waiting for the file.
	explicit Store(size_t cap = 50000, size_t unsavedCap = 20000);
	unsigned long long Add(const Record &r);
	unsigned long long First() const;  // seq of the oldest record kept
	unsigned long long Next() const;   // seq the next Add gets
	bool Get(unsigned long long seq, Record &r) const;
	// Empties the ring (the tab); the file queue stays, seq goes on.
	void Clear();
	// Moves the records waiting for the file to `out`; returns how many were
	// dropped because the queue was full since the last call.
	size_t TakeUnsaved(std::vector<Record> &out);

private:
	Store(const Store &);
	Store &operator=(const Store &);
	mutable std::mutex m_;
	std::deque<Record> ring_, unsaved_;
	size_t cap_, unsavedCap_, lost_;
	unsigned long long first_, next_;
};

struct Filter {
	unsigned kinds;                    // KindBit() mask
	std::wstring bucket;               // the error filter, "" = any
	std::wstring text;                 // in any field, case-insensitive
	Filter();
};
bool Matches(const Record &r, const Filter &f);
// Latin and Cyrillic to lower case (towlower knows only ASCII in the "C" locale).
std::wstring Lower(const std::wstring &s);

// The .tsv file of a run: the header line, then one record per line (UTF-8).
extern const char *const kTsvHeader;
std::string ToTsv(const Record &r);
bool FromTsv(const std::string &line, Record &r);
std::string TimeText(double time);          // "2026-12-01 00:15:03.123"
bool ParseTime(const std::string &text, double &time);
const char *KindName(Kind k);               // "sent", "error", "warning", "info"

// A line of the files before 1.0.9: "thread/threads;hh:mm:ss;from;to;proxy;reply"
// (the reply may have ';'). A success line ends with "sent successfully".
bool FromOldLine(const std::wstring &line, Record &r);

std::string Utf8(const std::wstring &s);
std::wstring FromUtf8(const std::string &s);

} // namespace sendlog

#endif
