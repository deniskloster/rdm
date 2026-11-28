// Precompiled header for RDM (bcc64, Win64).
//
// <wininet.h> must come before <shlobj.h>: Winapi.ShlObj.hpp references
// _tagCOMPSTATEINFO / _tagIE4COMPONENT / _tagCOMPONENT, which the Windows SDK
// shlobj.h only declares when _WININET_ is defined. Without it the build fails
// with "unknown type name '_tagCOMPSTATEINFO'".
#undef MANAGED_INTERFACE_OPERATORS
#include <windows.h>
#include <wininet.h>
#include <shlobj.h>
#include <vcl.h>
#pragma hdrstop
