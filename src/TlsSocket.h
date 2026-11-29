// ---------------------------------------------------------------------------
// TlsSocket - the SSL plugin of Synapse sockets (TCustomSSL) on top of
// TlsCore (OpenSSL 3). Every TTCPBlockSocket of the program gets it
// (SSLImplementation). Without Attach a socket uses the "system" settings
// (TLS 1.2-1.3, SNI = SNIHost, no certificate check), as Telegram and HTTPS
// downloads did with the old plugin; SMTP sockets Attach a TLS profile.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#ifndef TlsSocketH
#define TlsSocketH

#include <System.hpp>
#include <memory>
#include <blcksock.hpp>
#include "TlsCore.h"

class TRdmSsl : public Blcksock::TCustomSSL {
	typedef Blcksock::TCustomSSL inherited;

public:
	__fastcall virtual TRdmSsl(Blcksock::TTCPBlockSocket* const Value);
	__fastcall virtual ~TRdmSsl();

	// The profile context, the host we connect to (SNI auto, certificate
	// name), the session key (proxy + host + port), the name of a self-signed
	// client certificate (empty = none), the socket time-out for the TLS
	// connection, inspect (check the certificate for the "Check" page) and
	// viaProxy (no direct certificate downloads).
	void Attach(std::shared_ptr<tlscore::Context> ctx, const String &host,
		const String &sessionKey, const String &certName, int timeoutMs,
		bool inspect = false, bool viaProxy = false);
	void Detach();
	const tlscore::Info &ConnInfo() const;
	String TlsError() const; // why the last handshake/read/write failed

	virtual System::UnicodeString __fastcall LibVersion();
	virtual System::UnicodeString __fastcall LibName();
	virtual bool __fastcall Connect();
	virtual bool __fastcall Shutdown();
	virtual bool __fastcall BiShutdown();
	virtual int __fastcall SendBuffer(Synsock::TMemory Buffer, int Len);
	virtual int __fastcall RecvBuffer(Synsock::TMemory Buffer, int Len);
	virtual int __fastcall WaitingData();
	virtual System::UnicodeString __fastcall GetSSLVersion();
	virtual System::UnicodeString __fastcall GetPeerSubject();
	virtual System::UnicodeString __fastcall GetPeerIssuer();
	virtual System::UnicodeString __fastcall GetPeerName();
	virtual System::UnicodeString __fastcall GetCipherName();
	virtual int __fastcall GetVerifyCert();

private:
	struct Impl;
	Impl *impl_;
	void Fail(const String &why);
};

namespace tlssocket {
// Loads OpenSSL 3 from the program folder and makes TRdmSsl the plugin of
// all Synapse sockets. false (with the reason) when OpenSSL cannot be loaded;
// TLS connections then fail with that reason.
bool Init(String &error);
String InitError();
// The plugin of a socket, or NULL when the socket has another plugin.
TRdmSsl *Of(Blcksock::TTCPBlockSocket *tcp);
// Settings for sockets without a profile (Telegram, HTTPS downloads): TLS
// 1.2-1.3, common ciphers, the server certificate is checked by Windows.
std::shared_ptr<tlscore::Context> SystemContext();
}

#endif
