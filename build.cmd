@echo off
rem ===========================================================================
rem  Build RDM (RUSdot Mailer) from the command line.
rem
rem  Usage:  build.cmd [Release^|Debug] [Build^|Rebuild^|Clean]
rem          build.cmd                -> Release, Build
rem          build.cmd Debug Rebuild  -> clean Debug rebuild
rem
rem  Requires Embarcadero RAD Studio / C++Builder 13 (BDS 37.0) with the
rem  Win64 C++ compiler. The script finds it through the BDS environment
rem  variable (if rsvars.bat was already called) or through the registry.
rem  The result is Win64\<Config>\RDM.exe with the OpenSSL DLLs next to it.
rem ===========================================================================
setlocal EnableExtensions

set "CONFIG=%~1"
if "%CONFIG%"=="" set "CONFIG=Release"
set "TARGET=%~2"
if "%TARGET%"=="" set "TARGET=Build"

if defined BDS if exist "%BDS%\bin\rsvars.bat" goto have_bds
set "BDS="
for %%V in (37.0) do (
  if not defined BDS for /f "tokens=2,*" %%A in ('reg query "HKCU\Software\Embarcadero\BDS\%%V" /v RootDir 2^>nul ^| find "RootDir"') do set "BDS=%%B"
  if not defined BDS for /f "tokens=2,*" %%A in ('reg query "HKLM\SOFTWARE\WOW6432Node\Embarcadero\BDS\%%V" /v RootDir 2^>nul ^| find "RootDir"') do set "BDS=%%B"
)
if not defined BDS if exist "%ProgramFiles(x86)%\Embarcadero\Studio\37.0\bin\rsvars.bat" set "BDS=%ProgramFiles(x86)%\Embarcadero\Studio\37.0"
if not defined BDS (
  echo ERROR: RAD Studio 13 ^(BDS 37.0^) was not found. Install C++Builder 13 or run rsvars.bat first.
  exit /b 1
)
if "%BDS:~-1%"=="\" set "BDS=%BDS:~0,-1%"

:have_bds
call "%BDS%\bin\rsvars.bat" || exit /b 1
cd /d "%~dp0"

echo Building RDM: %CONFIG% / Win64 / %TARGET%  (RAD Studio: %BDS%)
msbuild RDM.cbproj /nologo /v:minimal /t:%TARGET% /p:Config=%CONFIG% /p:Platform=Win64
if errorlevel 1 (
  echo.
  echo BUILD FAILED.
  exit /b 1
)
if /i "%TARGET%"=="Clean" exit /b 0

echo.
echo Done: %~dp0Win64\%CONFIG%\RDM.exe
exit /b 0
