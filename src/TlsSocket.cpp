// ---------------------------------------------------------------------------
// TlsSocket - see TlsSocket.h.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "TlsSocket.h"
#include <mutex>

#pragma package(smart_init)

namespace {

String initError;
std::mutex systemLock;
std::shared_ptr<tlscore::Context> systemContext;

std::string Narrow(const String &s) {
	return std::string(AnsiString(s).c_str());
}

String Wide(const std::string &s) {
	return String(s.c_str());
}

} // namespace

struct TRdmSsl::Impl {
	std::shared_ptr<tlscore::Context> ctx;
	std::unique_ptr<tlscore::Conn> conn;
	std::string host, sessionKey, heloName;
	int timeoutMs;
	bool attached, inspect, viaProxy;
	tlscore::Info info;
	String error;
	Impl() : timeoutMs(0), attached(false), inspect(false), viaProxy(false) {
	}
};

__fastcall TRdmSsl::TRdmSsl(Blcksock::TTCPBlockSocket* const Value)
	: Blcksock::TCustomSSL(Value), impl_(new Impl()) {
}

__fastcall TRdmSsl::~TRdmSsl() {
	try {
		if (impl_->conn)
			impl_->conn->Shutdown();
	}
	catch (...) {
	}
	delete impl_;
}

void TRdmSsl::Attach(std::shared_ptr<tlscore::Context> ctx, const String &host,
	const String &sessionKey, const String &certName, int timeoutMs,
	bool inspect, bool viaProxy) {
	impl_->ctx = ctx;
	impl_->host = Narrow(host);
	impl_->sessionKey = Narrow(sessionKey);
	impl_->heloName = Narrow(certName);
	impl_->timeoutMs = timeoutMs;
	impl_->inspect = inspect;
	impl_->viaProxy = viaProxy;
	impl_->attached = ctx != NULL;
}

void TRdmSsl::Detach() {
	impl_->ctx.reset();
	impl_->attached = false;
}

const tlscore::Info &TRdmSsl::ConnInfo() const {
	return impl_->info;
}

String TRdmSsl::TlsError() const {
	return impl_->error;
}

void TRdmSsl::Fail(const String &why) {
	impl_->error = why;
	FLastError = 1;
	FLastErrorDesc = why;
}

System::UnicodeString __fastcall TRdmSsl::LibVersion() {
	return Wide(tlscore::Version());
}

System::UnicodeString __fastcall TRdmSsl::LibName() {
	return "ssl_rdm";
}

bool __fastcall TRdmSsl::Connect() {
	try {
		FLastError = 0;
		FLastErrorDesc = "";
		impl_->error = "";
		impl_->info = tlscore::Info();
		if (FSocket->Socket == INVALID_SOCKET) {
			Fail("no socket");
			return false;
		}
		std::shared_ptr<tlscore::Context> ctx = impl_->ctx;
		std::string host = impl_->host;
		int timeout = impl_->timeoutMs;
		if (!impl_->attached) {
			ctx = tlssocket::SystemContext();
			host = Narrow(FSNIHost);
			// The caller's limit (Telegram, HTTPS downloads set it), else 60 s.
			timeout = FSocket->ConnectionTimeout > 0 ? FSocket->ConnectionTimeout :
				60000;
		}
		if (!ctx) {
			Fail(initError.IsEmpty() ? String("TLS is not available") : initError);
			return false;
		}
		if (impl_->conn)
			impl_->conn->Shutdown();
		impl_->conn.reset(new tlscore::Conn(ctx));
		impl_->conn->SetOptions(impl_->attached && impl_->inspect,
			impl_->attached ? impl_->viaProxy : !FSocket->SocksIP.IsEmpty());
		std::string error;
		bool ok = impl_->conn->Handshake((intptr_t)FSocket->Socket, host,
			impl_->attached ? impl_->sessionKey : std::string(),
			impl_->heloName, timeout, error);
		impl_->info = impl_->conn->GetInfo();
		if (!ok) {
			Fail(Wide(error));
			impl_->conn.reset();
			return false;
		}
		FSSLEnabled = true;
		return true;
	}
	catch (...) {
		Fail("TLS handshake crashed");
		impl_->conn.reset();
		return false;
	}
}

bool __fastcall TRdmSsl::Shutdown() {
	try {
		if (impl_->conn)
			impl_->conn->Shutdown();
		impl_->conn.reset();
	}
	catch (...) {
	}
	FSSLEnabled = false;
	return true;
}

bool __fastcall TRdmSsl::BiShutdown() {
	return Shutdown();
}

int __fastcall TRdmSsl::SendBuffer(Synsock::TMemory Buffer, int Len) {
	try {
		FLastError = 0;
		FLastErrorDesc = "";
		if (!impl_->conn) {
			Fail("TLS is not connected");
			return -1;
		}
		int n = impl_->conn->Write(Buffer, Len);
		if (n < 0)
			Fail(Wide(impl_->conn->ErrorText()));
		return n;
	}
	catch (...) {
		Fail("TLS write crashed");
		return -1;
	}
}

int __fastcall TRdmSsl::RecvBuffer(Synsock::TMemory Buffer, int Len) {
	try {
		FLastError = 0;
		FLastErrorDesc = "";
		if (!impl_->conn) {
			Fail("TLS is not connected");
			return -1;
		}
		int n = impl_->conn->Read(Buffer, Len);
		if (n < 0)
			Fail(Wide(impl_->conn->ErrorText()));
		return n;
	}
	catch (...) {
		Fail("TLS read crashed");
		return -1;
	}
}

int __fastcall TRdmSsl::WaitingData() {
	try {
		return impl_->conn ? impl_->conn->Pending() : 0;
	}
	catch (...) {
		return 0;
	}
}

System::UnicodeString __fastcall TRdmSsl::GetSSLVersion() {
	return Wide(impl_->info.version);
}

System::UnicodeString __fastcall TRdmSsl::GetPeerSubject() {
	return Wide(impl_->info.peerSubject);
}

System::UnicodeString __fastcall TRdmSsl::GetPeerIssuer() {
	return Wide(impl_->info.peerIssuer);
}

System::UnicodeString __fastcall TRdmSsl::GetPeerName() {
	return Wide(impl_->info.peerSubject);
}

System::UnicodeString __fastcall TRdmSsl::GetCipherName() {
	return Wide(impl_->info.cipher);
}

int __fastcall TRdmSsl::GetVerifyCert() {
	return impl_->info.verified ? 0 : 1;
}

namespace tlssocket {

bool Init(String &error) {
	Blcksock::SSLImplementation = __classid(TRdmSsl);
	std::string why;
	UTF8String dir(ExtractFileDir(ParamStr(0))); // any folder name
	if (!tlscore::Load(std::string(dir.c_str(), dir.Length()), why)) {
		initError = Wide(why);
		error = initError;
		return false;
	}
	return true;
}

String InitError() {
	return initError;
}

TRdmSsl *Of(Blcksock::TTCPBlockSocket *tcp) {
	return tcp ? dynamic_cast<TRdmSsl*>(tcp->SSL) : NULL;
}

std::shared_ptr<tlscore::Context> SystemContext() {
	std::lock_guard<std::mutex> guard(systemLock);
	if (!systemContext && tlscore::Loaded()) {
		// Telegram and HTTPS downloads: the certificate is checked (a proxy
		// must not read the bot token), with the ciphers of a common client.
		tlsprofile::Profile p;
		tlsprofile::FromPreset("strict", p);
		p.name = "system";
		p.verify = tlsprofile::VerifyChainAndName;
		p.startTls = tlsprofile::StartTlsNever;
		p.securityLevel = 1;
		tlsprofile::Profile wide;
		tlsprofile::FromPreset("postfix-3.10-debian13", wide);
		p.ciphers12.clear();
		for (size_t i = 0; i < wide.ciphers12.size(); i++)
			if (wide.ciphers12[i].name.find("ADH-") != 0 &&
				wide.ciphers12[i].name.find("AECDH-") != 0)
				p.ciphers12.push_back(wide.ciphers12[i]);
		p.groups.push_back(tlsprofile::Item("secp521r1", true, false));
		p.groups.push_back(tlsprofile::Item("ffdhe2048", true, false));
		p.groups.push_back(tlsprofile::Item("ffdhe3072", true, false));
		p.resume = false;
		std::string error;
		systemContext = tlscore::Context::Create(p, "", error);
		if (!systemContext)
			initError = Wide(error);
	}
	return systemContext;
}

} // namespace tlssocket
