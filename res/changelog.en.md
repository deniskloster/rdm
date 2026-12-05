# What's new in RDM

## 1.0.11 — 2026-12-06
- Fixed: Preview, Test and Start asked for an encoding even when no checked template uses the {%ENCODING%} macro (for example, the header says charset=utf-8 directly). Now an encoding is needed only when the macro is used somewhere, and the message names that template.

## 1.0.10 — 2026-12-05
- Header presets: a new "Header presets" tab in the settings. A preset is a whole letter template (headers and body); it can be created, cloned, renamed, deleted and edited in an editor with macro highlight and menu; a preset can carry the boundary format it gives the campaign.
- Ready The Bat! presets: "The Bat! - HTML" (text/html) and "The Bat! - HTML + text" (multipart/alternative: text and HTML). The order and form of the headers follow real letters of The Bat! Professional. "Restore built-ins" brings them back.
- The campaign Headers tab has a "Preset ▾" button after "Macros": the chosen preset fills the selected header (it asks when there is text already; Ctrl+Z brings the old one back), and a The Bat! preset also sets the campaign boundary format to The Bat!.
- New macros: MESSAGE_TEXT — the letter text without HTML for the text/plain part; TIMEZONE — the time zone for the Date header (+0300); QP_OPEN/QP_CLOSE — quoted-printable encoding; MIMEWORD_OPEN/MIMEWORD_CLOSE — RFC 2047 encoding of non-Latin text in a header (subject, sender name).
- A letter now goes in the charset its Content-Type names (utf-8, windows-1251, koi8-r and others). Before, it always went in the Windows code page, and letters with utf-8 or koi8-r from the encoding list arrived garbled. When the charset has no room for a character of the letter, the log warns.
- Fixed: the The Bat! boundary format now matches real letters (10 dashes and 14 upper-case hex characters); "Preview" put the word "DecodingEncoding" in place of the chosen encoding; "Preview" of a utf-8 letter shows the text correctly.

## 1.0.9 — 2026-12-01
- Versions are now numbered 1.0.N: the old 3.1–3.8 became 1.0.1–1.0.8. The version shows in "What's new" and in the log when a mailing starts.
- A right-click menu in the letter and header editors: every macro by group and the campaign's own macros go in where the caret is; paired ones wrap the selected text. The macro under the caret can be opened in the "Macros" window to edit it. The menu also has Undo, Cut, Copy, Paste, Delete and Select all.
- Macro highlight: a nested macro is highlighted whole, and a macro with a typo or an own macro without a file is red with a wavy line (such a macro will not work).
- A new log on the "Log" tab: a table with time, status, thread, recipient, server, proxy or account, filter and the server reply. It shows the log of the selected campaign; the logs of campaigns no longer mix.
- Log filters: all records, only sent, only errors, warnings or messages; by error filter; search by address, domain, proxy and reply; "Follow new lines" and a "Shown N of M" count. Rows can be copied (Ctrl+C or the right button).
- Everything goes into the log: every sent address, refusals with their filter, connection errors with the proxy, start, Resume, Stop, the end of a mailing, an auto stop with the filter name, an account removed by a filter, "DKIM: no key" (once), an unreachable GET page. The log of each run is written to Logs\<date time>.tsv; "Open saved" reads both new and old logs. The "Refresh" and "Auto refresh" buttons are no longer needed and are gone.
- Fixed on the "Log" tab: "Open saved" could crash on a server reply with ";"; a new filter could save its masks so that they never matched; "Clear" in the new filter window did not uncheck the boxes; "Clear" on a filter wiped its "Delete the account" rule; "To base" silently replaced the base — now it asks, keeps the old one as .bak and drops repeats.
- Proxies: when proxies are set, letters never go directly from your IP any more. Empty and wrong lines of the list are left out; if no proxy works or the list did not load from its address (an error page no longer counts as a list), the mailing does not start. In MX mode without proxies the log warns that letters go directly.
- Temporary refusals (4xx, a break before the text was sent, a DNS failure) are no longer final: these addresses go again on "Resume". When DNS does not answer, the letter no longer goes to the MX chosen in the list.
- "Resume" right after "Stop" no longer sends the last letters again. Closing RDM during a mailing asks, stops the mailing and keeps the sent list.
- "Start" and "Resume" wait until the threads of the last run finish; "Test" and "Preview" no longer break a start; campaigns and categories cannot be changed during a mailing.
- Empty lines in the account list and in the base no longer stop threads. A bad account is removed by a filter rule also when its line has macros; "Remove dead" no longer skips the next line or removes similar ones.
- Long lists (more than 1000 subjects, sender names or addresses, more than 100 test mailboxes, more than 50 filters or 100 masks in a filter) no longer corrupt memory: the first ones are used and the log warns. The random choice of proxy and account covers the whole list.

## 1.0.8 — 2026-11-30
- A new "Macros" window (the "Macros" button on the Message and Headers tabs): "System" and "My macros" tabs, search, macros in groups with a plain description and a constructor instead of codes like 1;1;1;0;0, three live samples made by the same code that sends. "Insert" (into the letter or the header) and "Copy" buttons. A macro selected in the letter opens in the constructor and the button becomes "Replace". Paired macros (TAG, STR, RESYM, URL, BASE64) wrap the selected text.
- New macros: EMAIL — the recipient address; RECIPIENT_NAME(text) — the text when the base has no name; DATE(format;shift) — the date in the form you need, shifted by days; MESSAGE_ID(program) — a Message-ID in the format of The Bat!, Outlook, Thunderbird, Apple Mail, Gmail, Exim, Postfix, Exchange Online and others; RND_BOUNDARY(program) — a boundary in the format of a mail program; UUID.
- The campaign boundary and encodings are set in the "Macros" window (BOUNDARY and ENCODING); the campaign "Macros" tab is gone. The boundary has 12 ready formats of mail programs.
- "My macros": a list with line counts, an editor with line numbers, line order and repeat, code and samples, "From file", "Delete" with a question, "To campaigns". While a campaign is sending, its own macros cannot be changed. The Ctrl+Space list works in the header too.
- Fixed: inserting MULTI gave a wrong macro and the text was lost from the letter; "Copy to campaigns" copied the selected macro into every campaign whatever was checked; with "Keep the lists in memory", the "in order, deleting the used line" mode gave every letter the same line; "Preview" deleted lines of such macros; a user macro with a similar name (COLOR and COLORS) could be used instead of the right one, and an unknown one gave the value of the previous macro; RND_SYMBOLS "one symbol" put digits in.
- Fixed: {%BOUNDARY2%}…{%BOUNDARY9%} gave a value with an extra digit at the end; the Date header had no weekday on Sundays and wrote June/July instead of Jun/Jul; RANGE with swapped or very large limits made a sending thread loop forever; new campaigns could not start because their encoding list was empty.

## 1.0.7 — 2026-11-30
- Campaign SMTP dialog: a new "SMTP dialog" tab in the campaign settings. The commands RDM sends to a server are a JSON list of steps; there are Postfix and Exim presets (checked against a real Postfix 3.10 and Exim 4.98: command batches, MAIL parameters, AUTH, waiting for the QUIT reply) and "RDM (as before)". The text is checked before it is saved; an error shows the step and the line.
- New campaigns talk like Postfix; existing ones keep their old commands ("RDM (as before)"). The HELO name moved to the "SMTP dialog" tab; the EHLO/HELO choice is now a step of the dialog.
- Commands go in a batch only if the server announced PIPELINING; SIZE, BODY=8BITMIME and SMTPUTF8 only if the server announced them. Multi-line server replies are read whole.
- The password no longer shows in the "Test" log (*** instead). An "encryption only" TLS profile is kept with any dialog.
- "Pause after N letters" now stops the whole campaign: all threads wait, the log shows when the pause starts and ends. Before, threads slept one by one and sending went on. The filter "freeze" no longer starts when the field is edited.
- The campaign timeout now also limits connecting: a dead server or proxy no longer holds a thread for ~21 seconds. The label says "Timeout, ms".
- A dead server no longer holds a thread forever: 5 connection attempts per letter, then an error with the reason.
- The last addresses of a base are no longer lost when fewer are left than recipients per letter.
- A refusal for one recipient (multi-line too) no longer fails the whole letter: the others get it.
- Sending straight to MX: one letter takes addresses of one domain only; the MX is chosen by preference; a domain without MX gets mail at its own address; "null MX" and unknown domains give a clear error without connecting. Fixed a crash in the MX lookup.
- "Start", "Continue", "Test" and "Preview" check the settings first: timeout, threads, recipients, pause, chosen sender name, address, subject and encoding, accounts, MX, HELO name, the SMTP dialog. Before, an empty subject list crashed "Test".
- An empty HELO name is replaced with the sender domain. Threads get different random numbers.
- "Edit list" for MX no longer creates a stray folder; the DKIM line updates after the senders are edited.
- A TLS profile with TLS 1.0/1.1 and the automatic security level now connects over TLS 1.0. The warning before deleting a profile names its campaigns. Changing the language no longer waits for "Check". At most 200 client certificates are kept. Telegram and HTTPS downloads keep their own timeout.

## 1.0.6 — 2026-11-30
- STARTTLS encryption: mail goes encrypted both through SMTP accounts and directly to MX. When a server cannot encrypt the connection, the message is sent without encryption (like a real Postfix) and the reason goes to the log.
- TLS profiles: Settings, the "TLS" tab. The presets repeat a real Postfix from Debian 13, Ubuntu 24.04 and Debian 12, with the same JA3 and JA4 fingerprints. There are also "Compatible" (old servers) and "Strict" (encryption only, certificate checked).
- Everything in a profile can be changed: TLS versions, ciphers and their order, groups and key shares, signature algorithms, SNI, extensions, session resumption, shuffling on every connection, the server certificate check, a client certificate. The JA3 and JA4 fingerprint is shown right away.
- "Check" on the profile tab connects to a server without sending mail and shows the version, cipher, certificate and fingerprint.
- A campaign picks its TLS profile on the "Connection" tab; by default it uses the shared default profile.
- Encryption runs on OpenSSL 3.5 instead of the outdated OpenSSL 1.0.2, Telegram and HTTPS downloads too.

## 1.0.5 — 2026-11-29
- DKIM keys of all domains in one place: Settings, the "DKIM" tab. A summary at the top shows how many domains there are, with a key, with DNS in order, with DNS errors and without a key; clicking a number shows those domains.
- Keys are created for many domains at once: paste a list of domains or addresses, or click "Create missing keys" to make keys for every sender domain of the campaigns.
- "Check DNS" checks DKIM, DMARC and SPF of all domains in the background; "DNS records" puts the ready records of all domains on the clipboard and into a file.
- For each key: new key, change selector, paste your own key, delete; copy the record name and value.
- The "Message" tab of a campaign shows how many sender domains it has and how many lack a key; the "DKIM keys" button opens its domains.
- The DKIM tab of the campaign settings is gone: keys are shared by all campaigns.

## 1.0.4 — 2026-11-29
- English interface. It is the default on the first start; switch to Russian in Settings.
- Settings: the gear button at the top left opens them on the right side of the main window. Language, theme and notifications in one place.
- Telegram notifications: mailing started, finished or stopped, and a progress report every N minutes. Works through a SOCKS5 or HTTP proxy.
- This list of changes, in the chosen language.
- The statistics table fills its panel, and every row has the right label.
- Removed: the old SMS notification leftovers.
- Fixed: a crash in the preview and at the mailing start (a field of the thread data was not cleared).

## 1.0.3 — 2026-11-29
- Dark and light themes, switched with the sun/moon button.
- Message and header editors: line numbers, current line, HTML and macro highlighting.
- New layout of the main window, the mailing bases tab and all dialogs.
- Icon buttons and tables in the theme colours, numbers with thousands separators.

## 1.0.2 — 2026-11-29
- DKIM rewritten: rsa-sha256, relaxed/relaxed; keys are created in the program.
- DMARC record builder and a DNS check of DKIM, DMARC and SPF.
- Fast base operations: count, subtract a file or URL, shuffle, take lines, count what is left.
- The program is called RDM everywhere; the main window opens at once.
- Removed: profiles, the image section and the IMAGE and GIF macros.

## 1.0.1 — 2026-11-28
- Built with RAD Studio 13 for 64-bit Windows; all libraries are in the project.
- Fixed a crash when the main window opened.
