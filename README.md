# RDM — RUSdot Mailer

RDM is a desktop bulk e-mail sender for Windows, written in C++Builder (VCL).
It sends to many recipients at once: it delivers directly to the recipients' MX
servers or through your own SMTP accounts, can rotate SOCKS proxies, signs mail
with DKIM and keeps per-campaign statistics.

The application was written in 2014–2015 for RAD Studio XE7 and ported to
**RAD Studio 13 (C++Builder, Win64)** in 2026. The online activation, telemetry,
support-ticket and SMS-notification features depended on the original author's
servers and have been removed. The program now works fully offline and stores
all its data next to the executable.

> The user interface is in **Russian**.

![Main window: campaign tree and message editor](assets/screenshots/main-window.png)

## Features

- **Campaigns in a tree.** Each campaign has its own message variants, header
  variants, settings, recipient lists, bounce filters and statistics. Profiles let
  you switch between separate sets of campaigns.
- **HTML editor** for message bodies and headers, with syntax highlighting
  (SynEdit) and a list of variants per campaign. Sender name, sender address and
  subject can be picked at random from lists.
- **Macros** in templates: `FROM_NAME`, `FROM_ADDRESS`, `SUBJECT`, `DOMAIN`,
  `LOGIN`, `PROXY`, `BOUNDARY`, `DATE_TIME`, `RND_ALL`, `RND_SYMBOLS`, `RND_IP`,
  `OR` (random choice) and user-defined macros. `GET(url)` inserts the response
  of an HTTP GET request made at send time.
- **Delivery.** Direct-to-MX delivery (DNS MX lookup) or SMTP with
  `AUTH LOGIN` / `AUTH PLAIN`, SMTP over SSL/TLS (OpenSSL), and SOCKS proxy
  rotation.
- **DKIM signing** (RSA-SHA1) with your own keys.
- **Image generation.** Text can be rendered into JPEG/GIF images with
  configurable font, colour, alignment and offset.
- **Multi-threaded sending** with live counters for sent, errors, timeouts,
  queue, threads, speed and time left. Bounce filters ("Invalid user",
  "IP blocked", "Spam", "Timeout", "Try again later" and custom ones) sort
  failed addresses automatically.
- **Daily statistics** per campaign, with date filtering.

![Settings: image generation](assets/screenshots/settings.png)

## Requirements

| | |
|---|---|
| Build | Windows 10/11 x64 with **Embarcadero RAD Studio 13 Florence** or **C++Builder 13** (BDS 37.0), including the Win64 C++ compiler |
| Run | Windows 10/11 x64. Set the *Language for non-Unicode programs* to **Russian** (code page 1251), otherwise strings built in C++ code show up garbled |

No other packages or libraries are needed. Synapse, SynEdit and OpenSSL (headers
and Win64 DLLs) are vendored in [`third_party/`](third_party/) and built as part
of the project.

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

After the build, `Win64\<Config>\` contains `RDM.exe` and the two OpenSSL
libraries (`libeay32.dll`, `ssleay32.dll`). A post-build step copies the
libraries there. To install RDM, copy these three files to any folder.

## Running

1. Start `RDM.exe`, choose a profile in the start window and click **Запуск**
   (*Start*). The button next to the profile list manages profiles.
2. The program keeps its data in the folder where `RDM.exe` lives:
   `Categories\` holds campaigns, messages, headers, recipient bases, filters
   and statistics, `Profiles\` holds the profiles, and `Options.ini` the
   window and UI settings. Back up the folder to back up everything. Running
   from a write-protected location such as `Program Files` is not supported.
3. Keep `libeay32.dll` and `ssleay32.dll` next to `RDM.exe`. Without them
   SMTP over SSL and DKIM signing are unavailable.

## Project layout

```
RDM.cbproj         C++Builder project (Win64; Debug / Release)
RDM.cpp            WinMain, form creation
RDM_PCH.h          precompiled header
build.cmd          command-line build
src/               application units: UnitN.cpp / .h / .dfm (26 forms; Form11 is the start form, Form1 the main window)
third_party/       vendored Synapse, SynEdit, OpenSSL (see third_party/README.md)
assets/            screenshots
```

## Known limitations

- **Win64 only.** The Win32 target was dropped during the port.
- **HTML preview** shows the message source as plain text. The old
  Internet Explorer `TWebBrowser` control was replaced, and a `TEdgeBrowser`
  (WebView2) preview has not been implemented yet.
- **OpenSSL 1.0.2u** has been end-of-life since 2019. The bundled Synapse
  release only supports the 1.0.x API, so moving to OpenSSL 3 means upgrading
  Synapse first.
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
| [OpenSSL 1.0.2u](https://www.openssl.org/) (binaries from [IndySockets/OpenSSL-Binaries](https://github.com/IndySockets/OpenSSL-Binaries)) | OpenSSL / SSLeay |
| VCL, RTL, Indy (part of RAD Studio) | Embarcadero RAD Studio license |
