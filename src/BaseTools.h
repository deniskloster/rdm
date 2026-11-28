// ---------------------------------------------------------------------------
// BaseTools - fast operations on mailing bases (plain text, one address per
// line). Pure C++ and Win32, no VCL, so it can run in a worker thread.
//
// Lines are compared after trimming spaces/tabs/CR and ignoring ASCII case.
// Empty lines are skipped. Files may be ANSI, UTF-8 (with or without BOM) or
// UTF-16 LE with BOM; the original encoding is kept when a file is rewritten.
// Rewrites go to "<file>.tmp" first and then replace the original, so a crash
// never leaves a half-written base.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#ifndef BaseToolsH
#define BaseToolsH

#include <atomic>
#include <string>
#include <vector>

namespace basetools {

struct Progress {
	std::atomic<int> percent; // 0..100, written by the worker
	std::atomic<bool> cancel; // set by the UI to stop early
	Progress() : percent(0), cancel(false) {}
};

enum ErrorCode {
	ErrNone = 0,
	ErrOpen,      // cannot open the file (path says which)
	ErrRead,      // read failed
	ErrWrite,     // cannot write or replace the file
	ErrTooBig,    // file is larger than 4 GB
	ErrMemory,    // not enough memory
	ErrCancelled  // Progress::cancel was set
};

struct Result {
	bool ok;
	ErrorCode error;   // set when ok == false
	std::wstring path; // file the error is about
	long long lines;   // lines in the result (or counted lines)
	long long removed; // lines removed by Subtract / skipped as already sent
	long long taken;   // lines moved by Take
	Result() : ok(false), error(ErrNone), lines(0), removed(0), taken(0) {}
};

// Number of non-empty lines.
Result CountLines(const std::wstring &path, Progress *progress);

// Number of non-empty base lines that are not listed in sentPath.
// A missing sentPath counts as an empty list.
Result CountRemaining(const std::wstring &basePath, const std::wstring &sentPath,
	Progress *progress);

// Removes from the base every line listed in the black list file.
Result SubtractFile(const std::wstring &basePath, const std::wstring &blackPath,
	Progress *progress);

// Same, with the black list already in memory (for example downloaded by URL).
Result SubtractData(const std::wstring &basePath, const std::string &blackData,
	Progress *progress);

// Shuffles the base in place (Fisher-Yates, 64-bit Mersenne Twister).
Result Shuffle(const std::wstring &path, Progress *progress);

// Moves the first count lines into takenPath (overwritten) and keeps the rest
// in basePath.
Result Take(const std::wstring &basePath, long long count,
	const std::wstring &takenPath, Progress *progress);

// Normalised key of an address: trimmed, ASCII lower case.
std::string NormalizeKey(const std::string &line);

} // namespace basetools

#endif
