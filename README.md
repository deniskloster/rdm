# RDM

RDM is a desktop bulk e-mail sender for Windows, written in C++Builder (VCL).
It sends to many recipients at once: it delivers directly to the recipients' MX
servers or through your own SMTP accounts, can rotate SOCKS proxies, signs mail
with DKIM and keeps per-campaign statistics.

The application was written in 2014–2015 for RAD Studio XE7 and ported to
**RAD Studio 13 (C++Builder, Win64)** in 2026. The online activation, telemetry,
support-ticket and SMS-notification features depended on the original author's
servers and have been removed. The program now works offline (only the optional
Telegram notifications go online) and stores all its data next to the executable.

> The interface is in **English** (the default on the first start) and
> **Russian**. Switch the language in **Settings** (the gear button).

![Main window, dark theme: campaign tree and header editor with line numbers and macros](assets/screenshots/main-window.png)

## Features

- **Campaigns in a tree.** Each campaign has its own message variants, header
  variants, settings, recipient lists, bounce filters and statistics.
- **HTML editor** for message bodies and headers, with syntax highlighting
  (SynEdit) and a list of variants per campaign. Sender name, sender address and
  subject can be picked at random from lists.
- **Macros** in templates (`{%NAME%}`): sender, subject, recipient (`EMAIL`,
  `LOGIN`, `DOMAIN`, `RECIPIENT_NAME(default)`), random values (`RND_ALL`,
  `RANGE`, `OR`, `RND_IP`, `UUID`, `MULTI`), `DATE(format;shift)`,
  `MESSAGE_ID(program)` and `RND_BOUNDARY(program)` in the formats of The Bat!,
  Outlook, Thunderbird, Apple Mail, Gmail, Exim, Postfix, Exchange Online and
  others, text and HTML helpers, URL/Base64 encoding, and user macros (lists of
  lines). `GET(url)` inserts the response of an HTTP GET request made at send
  time.
- **Macros window** (Message or Headers tab → Macros): macros in groups with a
  plain description, a constructor instead of codes like `1;1;1;0;0`, three
  live samples made by the same code that sends, and Insert/Replace into the
  letter or the header (paired macros wrap the selection). It also holds the
  campaign boundary format and encodings, and the campaign's own macros.
- **Header presets** (Settings → Header presets): whole letter templates
  that can be created, cloned, renamed and edited; the campaign Headers tab
  fills the selected header from one with the "Preset" button. Built in:
  The Bat! text/html and multipart/alternative (text and HTML), with the
  header order, Message-ID and boundary of real The Bat! letters, RFC 2047
  subjects and names, quoted-printable parts. A letter goes in the charset
  its Content-Type names (utf-8, windows-1251, koi8-r...).
- **Right-click macro menu** in the letter and header editors: every macro by
  group and the campaign's own macros go in at the caret; the macro under the
  caret opens in the Macros window to be edited. Whole macros are highlighted
  (nested ones too); an unknown name or an own macro without a file is red with
  a wavy line, because it would not work.
- **Delivery.** Direct-to-MX delivery (DNS MX lookup by preference; one
  letter carries recipients of one domain; null MX and unknown domains are
  reported without connecting) or SMTP with `AUTH LOGIN` / `AUTH PLAIN`,
  STARTTLS or TLS right away (port 465), and SOCKS proxy rotation. When a
  server cannot encrypt, the message goes without encryption (like Postfix with
  `smtp_tls_security_level = may`) and the log says why. The campaign timeout
  also limits connecting; a dead server gets 5 attempts per letter. "Pause
  after N letters for M minutes" stops all threads of the campaign. When
  proxies are set, a letter never goes directly; a mailing with no working
  proxy does not start. Temporary refusals (4xx, a break before the text, a DNS
  failure) are tried again on Resume.
- **SMTP dialog per campaign** (campaign settings → SMTP dialog): the commands
  RDM sends, as a JSON list of steps (`send`, `expect`, `starttls`, `auth`,
  `data`, `sleep`). Presets "Postfix" and "Exim" follow what a stock Postfix
  3.10 and Exim 4.98 send (command batches, MAIL parameters, AUTH method,
  waiting or not for the QUIT reply); "RDM (as before)" keeps the old commands.
  Commands are pipelined only when the server announces PIPELINING, and SIZE,
  BODY=8BITMIME and SMTPUTF8 only go when announced. The text is checked before
  it is saved.
- **TLS profiles** (Settings → TLS) on OpenSSL 3.5: TLS versions, ciphers and
  their order, groups and key shares (including X25519MLKEM768), signature
  algorithms, SNI, extensions, session resumption, per-connection shuffling,
  server certificate check (Windows chain + name) and a client certificate.
  Presets repeat the ClientHello of a stock Postfix in Debian 13, Ubuntu 24.04
  and Debian 12 (same JA3 and JA4, checked against captures of the real
  servers), plus "Compatible" and "Strict". The JA3/JA4 of a profile is shown
  as it is edited, and "Check" connects to a server without sending mail. Each
  campaign picks a profile on its Connection tab.
- **DKIM signing** per RFC 6376: `rsa-sha256`, `relaxed/relaxed`, signed over
  the exact bytes sent (CRLF line endings, SMTP dot-stuffing). Uses Windows
  CNG, not OpenSSL.
- **DKIM keys of all domains in one place** (Settings → DKIM): a summary of
  how many domains have a key, a working DNS record or none; keys (RSA
  1024/2048/4096) are created for many domains at once from a pasted list or
  for every sender domain of the campaigns; DKIM, DMARC and SPF are checked in
  DNS for all domains in the background; the ready TXT records of all domains
  are copied in one go.
- **DMARC.** Builds the `_dmarc` TXT record (policy, reports address, percentage,
  strict or relaxed alignment) for every domain.
- **Fast recipient bases.** Counting, subtracting a black list (file or URL),
  shuffling, taking the first N addresses and "left to send" run in a background
  thread with hash sets: a 5-million-line base is processed in about a second.
- **Multi-threaded sending** with live counters for sent, errors, timeouts,
  queue, threads, speed and time left. Bounce filters ("Invalid user",
  "IP blocked", "Spam", "Timeout", "Try again later" and custom ones) sort
  failed addresses automatically.
- **Send log** per campaign: a table of every sent address, refusal (with its
  filter), connection error, start, stop and end of a run, with filters (all,
  sent, errors, warnings, messages; by bounce filter; text search over address,
  domain, proxy and reply), "follow new lines" and copying. Each run is also
  written to `Categories/<campaign>/Logs/<date time>.tsv` (UTF-8).
- **Daily statistics** per campaign, with date filtering.
- **Dark and light theme.** A graphite dark theme and a light grey one; the
  sun/moon button in the bottom bar switches them, and the choice is kept in
  `Options.ini`. The message and header editors show line numbers and highlight
  HTML and `{%MACROS%}`.
- **Telegram notifications.** A bot of yours reports when a mailing starts,
  when it finishes or stops (with the totals) and, if you want, every N
  minutes. Works directly or through a SOCKS5/HTTP proxy, which is needed where
  `api.telegram.org` is blocked. Set it up in **Settings → Notifications**.
- **Settings** (the gear button at the top left) open on the right side of the
  main window: language, theme and notifications. **What's new** (the clock button) shows the changes of each
  version in the chosen language.

![Settings → DKIM, light theme: keys of all domains, DNS state and DMARC](assets/screenshots/settings.png)

![Settings → TLS, dark theme: the default profile copies a stock Postfix 3.10 (Debian 13), with its JA3 and JA4](assets/screenshots/settings-tls.png)

## Requirements

| | |
|---|---|
| Build | Windows 10/11 x64 with **Embarcadero RAD Studio 13 Florence** or **C++Builder 13** (BDS 37.0), including the Win64 C++ compiler |
| Build machine | *Language for non-Unicode programs* = **Russian** (code page 1251): the compiler stores the Russian strings of the code in that code page |
| Run | Windows 10/11 x64, any system language for the interface. To send Russian text in `windows-1251` messages, set the *Language for non-Unicode programs* to **Russian** |

No other packages or libraries are needed. Synapse, SynEdit and the OpenSSL
Win64 DLLs are vendored in [`third_party/`](third_party/) and built as part of
the project.

## Building

### Command line

```bat
git clone https://github.com/deniskloster/rdm.git
cd rdm
build.cmd                  :: Release build -> Win64\Release\RDM.exe
build.cmd Debug            :: Debug build   -> Win64\Debug\RDM.exe
build.cmd Release Rebuild  :: clean rebuild
```

`build.cmd` finds RAD Studio through the `BDS` environment variable or the
registry, calls `rsvars.bat` and runs MSBuild on `RDM.cbproj` for the **Win64**
platform. A full build takes about 3–4 minutes.

### IDE

1. Open `RDM.cbproj` in RAD Studio 13.
2. Select the **Win64** platform and the **Release** or **Debug** configuration.
3. Run **Project → Build RDM**.

Building in the IDE works without any installed component packages. To open
the main form in the **Form Designer**, though, the IDE needs the SynEdit
design-time package. Install *SynEdit* from GetIt (Tools → GetIt Package
Manager) or from [TurboPack/SynEdit](https://github.com/TurboPack/SynEdit).

### Output

After the build, `Win64\<Config>\` contains `RDM.exe` and the two OpenSSL 3
libraries (`libcrypto-3-x64.dll`, `libssl-3-x64.dll`). A post-build step copies
the libraries there. To install RDM, copy these three files to any folder.

## Running

1. Start `RDM.exe`. The main window opens with the campaign tree.
2. The program keeps its data in the folder where `RDM.exe` lives:
   `Categories\` holds campaigns, messages, headers, recipient bases, filters
   and statistics, `PrivateKey\` the DKIM keys, `Tls\` the TLS profiles, and
   `Options.ini` the window, UI and DMARC settings. Back up the folder to back up everything. Running
   from a write-protected location such as `Program Files` is not supported.
3. Keep `libcrypto-3-x64.dll` and `libssl-3-x64.dll` next to `RDM.exe`.
   Without them TLS (SMTP, Telegram, HTTPS) is unavailable.

### TLS profiles

1. Settings → **TLS** lists the profiles; the star marks the default one. On
   the first start RDM creates "Postfix 3.10 (Debian 13)" and makes it the
   default.
2. **Create** makes a profile from a preset; **Copy**, **Rename**, **Delete**
   and **Default** do what they say. Every change is saved at once; a profile
   that cannot work (for example, no cipher left for a TLS version) is not
   saved and the reason is shown.
3. The tabs of a profile: **Main** (STARTTLS rule, plain-text retry, TLS
   versions, OpenSSL security level, SNI, server certificate check),
   **Ciphers**, **Groups and signatures** (order, on/off, key shares,
   shuffling), **Extensions and sessions**, **Certificates** (client
   certificate) and **Check**.
4. The JA3/JA4 under the editor is the fingerprint of the hello the profile
   sends. The extension order is fixed by OpenSSL.
5. A campaign uses the default profile unless another one is chosen on its
   Connection tab.

### SMTP dialog

1. Campaign settings → **SMTP dialog**. A new campaign uses "Postfix"; a
   campaign from before 1.0.7 gets "RDM (as before)", which sends what RDM sent
   until now. **Load preset** replaces the text with a preset and saves it.
2. Each line is one step:
   `{"action": "send", "raw": "MAIL FROM:<{{FROM}}> SIZE={{SIZE}}"}` sends a
   command, `{"action": "expect", "code": 250}` checks the reply of the
   earliest command still waiting. A `send` with `{{TO}}` goes once per
   recipient and its `expect` checks each of them (a refused recipient is an
   error for that recipient only). `starttls` encrypts by the campaign TLS
   profile and repeats EHLO; `auth` logs in with the SMTP account (`method`
   `login` or `plain`, skipped when sending to MX); `data` sends the message
   and the final dot; `sleep` waits `ms`. Every step can have `comment` and
   `"enabled": false`.
3. Macros: `{{HELO}}`, `{{FROM}}`, `{{TO}}`, `{{SIZE}}`, `{{SIZE_PLUS}}`
   (size + 1024, as Exim declares it). The HELO name is on the same tab; empty
   means the sender domain.
4. **Check** shows the first problem with its step and line; **Save** saves
   only a dialog without problems. "Start" and "Test" refuse a campaign whose
   dialog file has a problem.

### DKIM and DMARC

Keys are shared by all campaigns: one key per domain, stored as
`PrivateKey\<domain>.txt`.

1. **Settings** (the gear button) → **DKIM**. The table lists every domain with
   a key and every sender domain of the campaigns (sender addresses, or the
   account e-mails in SMTP-account mode; public mail services such as gmail.com
   are left out).
2. **Create missing keys** makes keys for the listed domains that have none, or
   **Add domains** takes a pasted list of domains or addresses. **Paste own
   key** takes a PEM key (PKCS#1 or PKCS#8).
3. **DNS records** copies the TXT records of the listed domains
   (`<selector>._domainkey.<domain>` and `_dmarc.<domain>`) to the clipboard and
   `DnsRecords.txt`. Publish them. For DMARC start with `p=none` and an address
   for reports, then move to `quarantine` and `reject`.
4. **Check DNS** looks the records up for all listed domains. The cards at the
   top count them and filter the table.
5. Tick **Sign messages with DKIM** in the campaign (Settings → Message). Each
   message is signed with the key of its From domain (or its parent domain).
   The same tab shows how many sender domains of the campaign lack a key.

`tests/` has a self-test for the signing code: `tests\build-tests.cmd` builds
`dkim_selftest.exe`, and `tests/verify_dkim.py` checks its output with
[dkimpy](https://pypi.org/project/dkimpy/). The same script builds
`tls_selftest.exe`, `smtp_selftest.exe` (SMTP dialog, pause gate,
recipient batches, checks before a start, live MX lookups) and
`macro_selftest.exe` (macro generators and the catalog of the Macros window)
and `log_selftest.exe` (the send log: ring, filters, .tsv files).
`smtp_selftest.cpp`, `macro_selftest.cpp` and `log_selftest.cpp` also build on
macOS/Linux with
`clang++ -std=c++17 -Isrc tests/smtp_selftest.cpp src/SmtpDialog.cpp src/SendLogic.cpp`,
`clang++ -std=c++17 -Isrc tests/macro_selftest.cpp src/MacroGen.cpp src/MacroCatalog.cpp src/HeaderPresets.cpp`
and `clang++ -std=c++17 -Isrc tests/log_selftest.cpp src/SendLog.cpp`.

## Translation

Russian is the source language of the forms and the code. `res/lang.en.tsv`
maps every Russian text to English (one `Russian<TAB>English` line per text)
and is linked into the exe. Code wraps shown texts in `tr("...")` and Russian
data values in `cp("...")` (`src/Lang.h`). `python3 tests/i18n_check.py` lists
texts without English and Russian strings that are not wrapped.

## Project layout

```
RDM.cbproj         C++Builder project (Win64; Debug / Release)
RDM.cpp            WinMain, form creation
RDM_PCH.h          precompiled header
build.cmd          command-line build
RDMData.rc         links res/ into the exe
res/               lang.en.tsv (Russian -> English), changelog.en.md / changelog.ru.md
src/               application units: UnitN.cpp / .h / .dfm (Form1 is the main window),
                   SettingsForm.* (settings), Lang.* (translation), Telegram.*,
                   Dkim.* (DKIM/DMARC), DkimStore.* (keys of all domains), BaseTools.* (recipient base operations), Theme.*,
                   TlsHello.* (ClientHello, JA3/JA4), TlsProfile.* (profiles, presets), TlsCore.* (OpenSSL 3),
                   TlsSocket.* (Synapse TLS plugin), TlsStore.* (profile files), SmtpTls.* (STARTTLS, sending one letter), TlsPage.* (TLS tab),
                   SmtpDialog.* (SMTP dialog: format, checks, presets, run), SmtpDialogStore.* / SmtpDialogPage.* (campaign file and tab),
                   SendLogic.* (pause gate, recipient batches, checks before a start), MxLookup.* (MX records),
                   MacroGen.* (Message-ID, boundary, UUID, DATE), MacroCatalog.* (macros of the Macros window),
                   MacroEdit.* (right-click macro menu, highlight), SendLog.* (structured send log), LogPage.* (Log tab),
                   HeaderPresets.* / HeaderPresetStore.* / HeaderPresetPage.* (header presets)
tests/             DKIM, TLS, SMTP, macro and send log self-tests, dkimpy verifier, i18n_check.py (translation check),
                   tls_vectors/ (ClientHello captures of stock Postfix)
third_party/       vendored Synapse, SynEdit, OpenSSL DLLs (see third_party/README.md)
assets/            screenshots
```

## Known limitations

- **Win64 only.** The Win32 target was dropped during the port.
- **HTML preview** shows the message source as plain text. The old
  Internet Explorer `TWebBrowser` control was replaced, and a `TEdgeBrowser`
  (WebView2) preview has not been implemented yet.
- **TLS extension order** comes from OpenSSL and cannot be changed; GREASE
  and extension shuffling are not available.
- The UI is Russian only, and strings built in C++ code require the Windows
  1251 code page (see [Requirements](#requirements)).

## Responsible use

RDM is a tool for mailing lists whose recipients agreed to receive your mail.
Sending unsolicited bulk e-mail is illegal in many countries (for example under
CAN-SPAM, GDPR, or Russian Federal Law 38-FZ "On Advertising"), and it gets
your domains and IP addresses blacklisted. You are responsible for how you use
this software.

## License

Copyright (C) 2014–2026 Denis Kloster.

RDM is free software, licensed under the **GNU General Public License v3.0 or
later**. See [LICENSE](LICENSE). An additional permission under GPLv3 section 7
allows linking with OpenSSL. See [LICENSE-EXCEPTION.md](LICENSE-EXCEPTION.md).

Third-party components keep their own licenses:

| Component | License |
|-----------|---------|
| [Ararat Synapse](http://www.ararat.cz/synapse/) | Modified BSD |
| [TurboPack SynEdit](https://github.com/TurboPack/SynEdit) | MPL 1.1 / LGPL 2.1+ |
| [OpenSSL 3.5.9](https://openssl-library.org/) (built from source, see third_party/README.md) | Apache-2.0 |
| [zlib 1.4](https://zlib.net/), [zstd 1.6.0](https://facebook.github.io/zstd/) (linked into the OpenSSL DLLs) | zlib, BSD |
| VCL, RTL, Indy (part of RAD Studio) | Embarcadero RAD Studio license |
