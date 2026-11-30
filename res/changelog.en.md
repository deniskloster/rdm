# What's new in RDM

## 3.8.0 — 2026-11-30
- A new "Macros" window (the "Macros" button on the Message and Headers tabs): "System" and "My macros" tabs, search, macros in groups with a plain description and a constructor instead of codes like 1;1;1;0;0, three live samples made by the same code that sends. "Insert" (into the letter or the header) and "Copy" buttons. A macro selected in the letter opens in the constructor and the button becomes "Replace". Paired macros (TAG, STR, RESYM, URL, BASE64) wrap the selected text.
- New macros: EMAIL — the recipient address; RECIPIENT_NAME(text) — the text when the base has no name; DATE(format;shift) — the date in the form you need, shifted by days; MESSAGE_ID(program) — a Message-ID in the format of The Bat!, Outlook, Thunderbird, Apple Mail, Gmail, Exim, Postfix, Exchange Online and others; RND_BOUNDARY(program) — a boundary in the format of a mail program; UUID.
- The campaign boundary and encodings are set in the "Macros" window (BOUNDARY and ENCODING); the campaign "Macros" tab is gone. The boundary has 12 ready formats of mail programs.
- "My macros": a list with line counts, an editor with line numbers, line order and repeat, code and samples, "From file", "Delete" with a question, "To campaigns". While a campaign is sending, its own macros cannot be changed. The Ctrl+Space list works in the header too.
- Fixed: inserting MULTI gave a wrong macro and the text was lost from the letter; "Copy to campaigns" copied the selected macro into every campaign whatever was checked; with "Keep the lists in memory", the "in order, deleting the used line" mode gave every letter the same line; "Preview" deleted lines of such macros; a user macro with a similar name (COLOR and COLORS) could be used instead of the right one, and an unknown one gave the value of the previous macro; RND_SYMBOLS "one symbol" put digits in.
- Fixed: {%BOUNDARY2%}…{%BOUNDARY9%} gave a value with an extra digit at the end; the Date header had no weekday on Sundays and wrote June/July instead of Jun/Jul; RANGE with swapped or very large limits made a sending thread loop forever; new campaigns could not start because their encoding list was empty.

## 3.7.0 — 2026-11-30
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

## 3.6.0 — 2026-11-30
- STARTTLS encryption: mail goes encrypted both through SMTP accounts and directly to MX. When a server cannot encrypt the connection, the message is sent without encryption (like a real Postfix) and the reason goes to the log.
- TLS profiles: Settings, the "TLS" tab. The presets repeat a real Postfix from Debian 13, Ubuntu 24.04 and Debian 12, with the same JA3 and JA4 fingerprints. There are also "Compatible" (old servers) and "Strict" (encryption only, certificate checked).
- Everything in a profile can be changed: TLS versions, ciphers and their order, groups and key shares, signature algorithms, SNI, extensions, session resumption, shuffling on every connection, the server certificate check, a client certificate. The JA3 and JA4 fingerprint is shown right away.
- "Check" on the profile tab connects to a server without sending mail and shows the version, cipher, certificate and fingerprint.
- A campaign picks its TLS profile on the "Connection" tab; by default it uses the shared default profile.
- Encryption runs on OpenSSL 3.5 instead of the outdated OpenSSL 1.0.2, Telegram and HTTPS downloads too.

## 3.5.0 — 2026-11-29
- DKIM keys of all domains in one place: Settings, the "DKIM" tab. A summary at the top shows how many domains there are, with a key, with DNS in order, with DNS errors and without a key; clicking a number shows those domains.
- Keys are created for many domains at once: paste a list of domains or addresses, or click "Create missing keys" to make keys for every sender domain of the campaigns.
- "Check DNS" checks DKIM, DMARC and SPF of all domains in the background; "DNS records" puts the ready records of all domains on the clipboard and into a file.
- For each key: new key, change selector, paste your own key, delete; copy the record name and value.
- The "Message" tab of a campaign shows how many sender domains it has and how many lack a key; the "DKIM keys" button opens its domains.
- The DKIM tab of the campaign settings is gone: keys are shared by all campaigns.

## 3.4.0 — 2026-11-29
- English interface. It is the default on the first start; switch to Russian in Settings.
- Settings: the gear button at the top left opens them on the right side of the main window. Language, theme and notifications in one place.
- Telegram notifications: mailing started, finished or stopped, and a progress report every N minutes. Works through a SOCKS5 or HTTP proxy.
- This list of changes, in the chosen language.
- The statistics table fills its panel, and every row has the right label.
- Removed: the old SMS notification leftovers.
- Fixed: a crash in the preview and at the mailing start (a field of the thread data was not cleared).

## 3.3.0 — 2026-11-29
- Dark and light themes, switched with the sun/moon button.
- Message and header editors: line numbers, current line, HTML and macro highlighting.
- New layout of the main window, the mailing bases tab and all dialogs.
- Icon buttons and tables in the theme colours, numbers with thousands separators.

## 3.2.0 — 2026-11-29
- DKIM rewritten: rsa-sha256, relaxed/relaxed; keys are created in the program.
- DMARC record builder and a DNS check of DKIM, DMARC and SPF.
- Fast base operations: count, subtract a file or URL, shuffle, take lines, count what is left.
- The program is called RDM everywhere; the main window opens at once.
- Removed: profiles, the image section and the IMAGE and GIF macros.

## 3.1.0 — 2026-11-28
- Built with RAD Studio 13 for 64-bit Windows; all libraries are in the project.
- Fixed a crash when the main window opened.
