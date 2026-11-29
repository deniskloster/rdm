// ---------------------------------------------------------------------------
// TlsCore - TLS client on OpenSSL 3 configured by a TlsProfile.
//
// OpenSSL is loaded at run time from a given folder (Windows:
// libcrypto-3-x64.dll + libssl-3-x64.dll next to RDM.exe; the Mac tests use
// Homebrew's libcrypto.3.dylib + libssl.3.dylib). No OpenSSL headers are
// needed. Pure C++ without VCL.
//
// A Context is built once from a profile and shared by all threads of a
// campaign; a Conn is one TLS connection over a connected socket.
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#ifndef TlsCoreH
#define TlsCoreH

#include <stdint.h>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <vector>
#include "TlsProfile.h"

namespace tlscore {

// Loads OpenSSL from dir once (later calls return the first result). All file
// paths given to TlsCore are UTF-8.
bool Load(const std::string &dir, std::string &error);
bool Loaded();
std::string Version();                         // "OpenSSL 3.5.9 ..."
std::vector<std::string> Ciphers12Available(); // TLS 1.2 and older names

// What a finished (or failed) handshake looked like.
struct Info {
	std::string version;      // TLSv1.3
	std::string cipher;       // TLS_AES_256_GCM_SHA384
	std::string group;        // x25519
	std::string sni;          // sent server name, empty = none
	std::string peerSubject, peerIssuer, peerNotAfter;
	bool verified;            // the server certificate chain and name are fine
	std::string verifyError;  // why not, English
	bool resumed;             // a saved session was reused
	bool clientCertSent;
	std::vector<uint8_t> clientHello; // the first ClientHello we sent
	Info() : verified(false), resumed(false), clientCertSent(false) {
	}
};

class Context {
public:
	// certDir: where self-signed client certificates are kept.
	static std::shared_ptr<Context> Create(const tlsprofile::Profile &p,
		const std::string &certDir, std::string &error);
	~Context();
	const tlsprofile::Profile &GetProfile() const { return profile_; }

	// Internal, used by Conn and the OpenSSL callbacks.
	void *Native() const { return ctx_; }
	void *TakeSession(const std::string &key);
	void PutSession(const std::string &key, void *session);
	bool ClientCert(const std::string &name, void **x509, void **pkey,
		std::string &error);

private:
	Context();
	tlsprofile::Profile profile_;
	std::string certDir_;
	void *ctx_;
	std::mutex lock_;
	struct Saved {
		void *session;
		int64_t stamp;
	};
	std::map<std::string, Saved> sessions_;
	struct Cert {
		void *x509;
		void *pkey;
	};
	std::map<std::string, Cert> certs_;
};

class Conn {
public:
	explicit Conn(std::shared_ptr<Context> ctx);
	~Conn();
	// inspect: check the server certificate even when the profile does not
	// (the "Check" page); viaProxy: the connection goes through a proxy, so
	// Windows must not fetch missing certificates directly.
	void SetOptions(bool inspect, bool viaProxy);
	// sock: a connected TCP socket (SOCKET on Windows). host: the name we
	// connected to (SNI "auto", certificate name, session key part).
	// sessionKey: proxy + host + port. heloName: CN of a self-signed client
	// certificate. timeoutMs: socket send/receive time-out for the whole
	// connection (0 = keep the socket's).
	bool Handshake(intptr_t sock, const std::string &host,
		const std::string &sessionKey, const std::string &heloName,
		int timeoutMs, std::string &error);
	int Read(void *buf, int len);         // >0 bytes, 0 closed, -1 error
	int Write(const void *buf, int len);  // bytes, -1 error
	int Pending();                        // decrypted bytes ready (or 1)
	void Shutdown();                      // close_notify, frees the SSL
	bool Failed() const { return failed_; }
	const std::string &ErrorText() const { return errorText_; }
	const Info &GetInfo() const { return info_; }

	// Internal (callbacks).
	void OnHello(const uint8_t *data, size_t len);
	void OnSession(void *session);

private:
	Conn(const Conn&);
	Conn &operator=(const Conn&);
	std::shared_ptr<Context> ctx_;
	void *ssl_;
	bool failed_;
	bool inspect_;
	bool viaProxy_;
	std::string errorText_;
	std::string sessionKey_;
	Info info_;
};

// Builds the ClientHello of a profile without a network (fresh connection).
bool PreviewHello(const tlsprofile::Profile &p, const std::string &host,
	std::vector<uint8_t> &hello, std::string &error);

// True when s is an IPv4 or IPv6 literal (no SNI for those).
bool IsIpLiteral(const std::string &s);

} // namespace tlscore

#endif
