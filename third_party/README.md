# Third-party components

Everything RDM needs to build is vendored here, so the project compiles from a
fresh clone without installing packages into the IDE. Each component keeps its
own license.

| Directory | Component | Version | License |
|-----------|-----------|---------|---------|
| `synapse/` | [Ararat Synapse](http://www.ararat.cz/synapse/) TCP/IP library by Lukas Gebauer (sockets, HTTP); `ssl_openssl*.pas` removed (RDM patch: TLS plugin is `src/TlsSocket.cpp`) | Release 38 | Modified BSD (see the header of each `.pas` file) |
| `synedit/` | [TurboPack SynEdit](https://github.com/TurboPack/SynEdit) syntax-highlighting editor | `master`, snapshot of 2026-03-30 | MPL 1.1 or LGPL 2.1+ (`synedit/LICENSE`); file headers also allow GPL 2+ |
| `openssl/win64/` | OpenSSL 3.5.9 Win64 DLLs (`libcrypto-3-x64.dll`, `libssl-3-x64.dll`), built from the official source with static zlib and zstd (see below). Used by `src/TlsCore.cpp` for every TLS connection (SMTP, Telegram, HTTPS); DKIM uses Windows CNG instead | 3.5.9 | Apache-2.0 (`openssl/LICENSE.txt`); zlib (`openssl/LICENSE-zlib.txt`); zstd BSD (`openssl/LICENSE-zstd.txt`) |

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
* `synapse/blcksock.pas` (RDM patch): `TBlockSocket.ConnectionTimeout` (ms). When it is
  set, `Connect` puts the socket in non-blocking mode, waits with `select` for
  writability or an error, reads `SO_ERROR` and returns the socket to its old mode.
  Without it a host that does not answer costs the Windows default (~21 s)
  whatever the campaign timeout is. Name resolution is not covered.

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

Only the DLLs are vendored; no C++ code includes OpenSSL headers. `src/TlsCore.cpp`
loads `libcrypto-3-x64.dll` and `libssl-3-x64.dll` by full path from the program folder
and starts OpenSSL with `OPENSSL_INIT_NO_LOAD_CONFIG`, so no `openssl.cnf` or
`OPENSSL_CONF` can change it. The old Synapse plugin (`ssl_openssl*.pas`) and
OpenSSL 1.0.2u are gone; Synapse sockets use `src/TlsSocket.cpp` instead.

The DLLs are OpenSSL **3.5.9** (LTS), cross-compiled on macOS with mingw-w64 14
(GCC 16.2, UCRT, so Windows 10 or newer) from the official release:

- `openssl-3.5.9.tar.gz`, SHA-256 `603f5602e2eef00d77fbd429d34dcd5822bb301757a1bc9cdb24c670f1eb859a`,
  signature checked against the OpenSSL release key from openssl-library.org;
- statically linked compression libraries for certificate compression (RFC 8879):
  zlib 1.4 (`zlib-1.4.tar.gz`, SHA-256 `02dd159783677a749c04adbdd02b55b8a2bcc7e054f51b76b549199a916ad584`)
  and zstd 1.6.0 (`zstd-1.6.0.tar.gz`, SHA-256 `2ba599ae2a257976278e7e71e998433a387bfd18aa7b78678229fd5d84f5e9b8`),
  both signature-checked. TLS record compression stays off (`SSL_OP_NO_COMPRESSION`).

Build steps:

```
# zlib and zstd as static mingw libraries into deps/
make -f win32/Makefile.gcc PREFIX=x86_64-w64-mingw32- libz.a           # in zlib-1.4
make CC=x86_64-w64-mingw32-gcc AR=x86_64-w64-mingw32-ar libzstd.a \
     ZSTD_LEGACY_SUPPORT=0                                             # in zstd-1.6.0/lib
# OpenSSL
./Configure mingw64 shared no-docs no-tests no-legacy no-apps no-engine \
    enable-zlib enable-zstd --with-zlib-include=deps/include --with-zlib-lib=deps/lib \
    --with-zstd-include=deps/include --with-zstd-lib=deps/lib \
    "--prefix=C:/Program Files/Common Files/RDM-OpenSSL" --openssldir=ssl \
    --cross-compile-prefix=x86_64-w64-mingw32- --release
make build_libs
x86_64-w64-mingw32-strip libcrypto-3-x64.dll libssl-3-x64.dll
```

`no-legacy` leaves out the legacy provider; weak ciphers (RC4, SSLv3) are not built.
OPENSSLDIR points under `C:\Program Files` (writable by administrators only) instead of
the default `/usr/local/ssl`. The DLLs import only Windows system DLLs and the UCRT.
`openssl/win64/HashInfo.txt` lists their hashes. Licenses: `openssl/LICENSE.txt`
(Apache-2.0), `openssl/LICENSE-zlib.txt`, `openssl/LICENSE-zstd.txt` (BSD).
