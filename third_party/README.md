# Third-party components

Everything RDM needs to build is vendored here, so the project compiles from a
fresh clone without installing packages into the IDE. Each component keeps its
own license.

| Directory | Component | Version | License |
|-----------|-----------|---------|---------|
| `synapse/` | [Ararat Synapse](http://www.ararat.cz/synapse/) TCP/IP library by Lukas Gebauer (sockets, HTTP, SSL via OpenSSL) | Release 38 | Modified BSD (see the header of each `.pas` file) |
| `synedit/` | [TurboPack SynEdit](https://github.com/TurboPack/SynEdit) syntax-highlighting editor | `master`, snapshot of 2026-03-30 | MPL 1.1 or LGPL 2.1+ (`synedit/LICENSE`); file headers also allow GPL 2+ |
| `openssl/include/` | OpenSSL headers (used by the DKIM code in `src/Unit1.cpp`) | 1.0.2u | OpenSSL / SSLeay license (`openssl/LICENSE.txt`) |
| `openssl/win64/` | OpenSSL 1.0.2u Win64 DLLs (`libeay32.dll`, `ssleay32.dll`), prebuilt by the [Indy project](https://github.com/IndySockets/OpenSSL-Binaries) | 1.0.2u | OpenSSL / SSLeay license |

## Local changes

The Pascal units are compiled by `dcc64` as part of `RDM.cbproj`, which also
generates the C++ headers (`.hpp`) for them into `Win64\<Config>\`. A few small
patches make those generated headers compile with the Clang-based C++Builder
compiler. All of them are marked with `RDM patch` or described below.

### Synapse

* `synapse/sswin32.inc`: `{$EXTERNALSYM ...}` and `{$HPPEMIT '#undef ...'}` for the
  WinSock `E*` error constants and `HOST_NOT_FOUND` / `TRY_AGAIN` / `NO_RECOVERY` /
  `NO_DATA` / `NO_ADDRESS`. Without them they collide with the C runtime `errno`
  macros of the same names.

### SynEdit

* `synedit/Source/SynDWrite.pas`: adds `{$HPPEMIT '#include <d2d1_1.h>'}`,
  `<dwrite.h>`, `<DocumentTarget.h>` and `DECLARE_DINTERFACE_TYPE(IDWriteFactory)`
  so that the generated `SynDWrite.hpp` is self-contained. Upstream's header
  references Direct2D 1.1 and XPS print interfaces that `Winapi.D2D1.hpp` does not
  pull in.
* `synedit/Source/SynEditTextBuffer.pas`: drops the `TSynEditStringList.ObjectsNative`
  property. `dcc` also copies the `SynFunc.TStringsHelper.ObjectsNative` class-helper
  property into the generated class declaration, so the C++ compiler sees a duplicate
  member. Delphi code now resolves `Lines.ObjectsNative[]` to the helper, which
  returns the same object.

Only the `Source/` folder of SynEdit is included. The demos, packages and design-time
editors are not needed to build RDM.

### OpenSSL

The headers are unchanged except `openssl/opensslconf.h`, which is a minimal
hand-written configuration (`OPENSSL_NO_ASM`, `OPENSSL_NO_KRB5`, `OPENSSL_THREADS`).
The DLLs are byte-identical to `openssl-1.0.2u-x64_86-win64.zip` from
IndySockets/OpenSSL-Binaries. `openssl/win64/HashInfo.txt` lists their hashes:

```
libeay32.dll  SHA256 e2908dec495cc6e621358eb7c5d41403f25eb4bdbf3802866eadea378422d412
ssleay32.dll  SHA256 2250edf8968f04eefc1b10502a7a6f5a70461127e892c9f8cdb460d16065b01b
```

OpenSSL 1.0.2 is end-of-life and has received no public security fixes since
December 2019. The bundled Synapse release only supports the 1.0.x API. Moving to
OpenSSL 3.x would require upgrading Synapse (`ssl_openssl3.pas` in Synapse trunk).
