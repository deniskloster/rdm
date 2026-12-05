@echo off
rem Builds tests\dkim_selftest.exe, tests\tls_selftest.exe, tests\smtp_selftest.exe, tests\macro_selftest.exe and tests\log_selftest.exe with the RAD Studio command-line compiler.
rem   tests\build-tests.cmd        (run from the repository root)
setlocal
if not defined BDS (
  for /f "tokens=2,*" %%a in ('reg query "HKCU\Software\Embarcadero\BDS\37.0" /v RootDir 2^>nul') do set "BDS=%%b"
)
if not defined BDS (
  for /f "tokens=2,*" %%a in ('reg query "HKLM\SOFTWARE\WOW6432Node\Embarcadero\BDS\37.0" /v RootDir 2^>nul') do set "BDS=%%b"
)
if not defined BDS (
  echo RAD Studio 13 ^(BDS 37.0^) not found.
  exit /b 1
)
call "%BDS%\bin\rsvars.bat"
if not exist tests\out mkdir tests\out
bcc64 -tC -O2 -Isrc -o tests\out\dkim_selftest.exe tests\dkim_selftest.cpp src\Dkim.cpp "%BDS%\lib\win64\release\psdk\BCRYPT.a" "%BDS%\lib\win64\release\psdk\crypt32.a" "%BDS%\lib\win64\release\psdk\DnsAPI.a" || exit /b 1
bcc64 -tC -tM -O2 -Isrc -o tests\out\tls_selftest.exe tests\tls_selftest.cpp src\TlsHello.cpp src\TlsProfile.cpp src\TlsCore.cpp "%BDS%\lib\win64\release\psdk\ws2_32.a" "%BDS%\lib\win64\release\psdk\crypt32.a" || exit /b 1
bcc64 -tC -tM -O2 -Isrc -o tests\out\smtp_selftest.exe tests\smtp_selftest.cpp src\SmtpDialog.cpp src\SendLogic.cpp src\MxLookup.cpp "%BDS%\lib\win64\release\psdk\DnsAPI.a" || exit /b 1
bcc64 -tC -tM -O2 -Isrc -o tests\out\macro_selftest.exe tests\macro_selftest.cpp src\MacroGen.cpp src\MacroCatalog.cpp src\HeaderPresets.cpp || exit /b 1
bcc64 -tC -tM -O2 -Isrc -o tests\out\log_selftest.exe tests\log_selftest.cpp src\SendLog.cpp || exit /b 1
exit /b 0
