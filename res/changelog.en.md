# What's new in RDM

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
