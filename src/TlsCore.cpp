// ---------------------------------------------------------------------------
// TlsCore - see TlsCore.h.
//
// OpenSSL 3 functions are looked up at run time; the few that are macros in
// <openssl/ssl.h> go through SSL_ctrl / SSL_CTX_ctrl with the constants below
// (tests/tls_ctrl_check.cpp compares them with the real headers on the Mac).
//
// Copyright (C) 2014-2026 Denis Kloster. Licensed under GPL-3.0-or-later.
// ---------------------------------------------------------------------------
#ifdef _WIN32
#include <winsock2.h>
#include <windows.h>
#include <wincrypt.h>
#else
#include <dirent.h>
#include <dlfcn.h>
#include <errno.h>
#include <sys/stat.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/time.h>
#endif

#include "TlsCore.h"

#include <cstdarg>
#include <algorithm>
#include <cstring>
#include <ctime>
#include <fstream>
#include <random>
#include <sstream>

namespace tlscore {

// ---- constants from <openssl/ssl.h> / <openssl/crypto.h> -------------------
const int kCtrlSetSessCacheMode = 44;
const int kCtrlSetTlsextHostname = 55;
const int kCtrlSetTlsextStatusReqType = 65;
const int kCtrlSetGroupsList = 92;
const int kCtrlSetSigalgsList = 98;
const int kCtrlSetMinProtoVersion = 123;
const int kCtrlSetMaxProtoVersion = 124;
const long kSessCacheClient = 0x0001;
const long kSessCacheNoInternal = 0x0300;
const uint64_t kOpNoExtendedMasterSecret = 1ULL << 0;
const uint64_t kOpTlsextPadding = 1ULL << 4;
const uint64_t kOpNoTicket = 1ULL << 14;
const uint64_t kOpNoCompression = 1ULL << 17;
const uint64_t kOpNoEncryptThenMac = 1ULL << 19;
const uint64_t kOpNoTxCertCompression = 1ULL << 32;
const uint64_t kOpNoRxCertCompression = 1ULL << 33;
// SSL_OP_ALL without SSL_OP_TLSEXT_PADDING: CRYPTOPRO_TLSEXT_BUG,
// DONT_INSERT_EMPTY_FRAGMENTS, SAFARI_ECDHE_ECDSA_BUG.
const uint64_t kOpAllButPadding = (1ULL << 31) | (1ULL << 11) | (1ULL << 6);
const int kErrorWantRead = 2;
const int kErrorWantWrite = 3;
const int kErrorSyscall = 5;
const int kErrorZeroReturn = 6;
const uint64_t kInitNoLoadConfig = 0x00000080ULL;
const uint64_t kInitLoadCryptoStrings = 0x00000002ULL;
const uint64_t kInitLoadSslStrings = 0x00200000ULL;
const int kMbstringUtf8 = 0x1000;
const int kNidSubjectAltName = 85;
const int kRtHandshake = 22;

namespace {

// ---- the OpenSSL functions we use ---------------------------------------
struct Api {
	// libcrypto
	unsigned long (*ERR_get_error)(void);
	void (*ERR_error_string_n)(unsigned long, char*, size_t);
	void (*ERR_clear_error)(void);
	const char *(*OpenSSL_version)(int);
	const void *(*BIO_s_mem)(void);
	void *(*BIO_new)(const void*);
	int (*BIO_read)(void*, void*, int);
	int (*BIO_write)(void*, const void*, int);
	int (*BIO_free)(void*);
	long (*BIO_ctrl)(void*, int, long, void*);
	void *(*BIO_new_mem_buf)(const void*, int);
	void (*X509_free)(void*);
	void *(*X509_get_subject_name)(const void*);
	void *(*X509_get_issuer_name)(const void*);
	char *(*X509_NAME_oneline)(const void*, char*, int);
	const void *(*X509_get0_notAfter)(const void*);
	int (*X509_cmp_current_time)(const void*);
	int (*ASN1_TIME_print)(void*, const void*);
	int (*i2d_X509)(const void*, unsigned char**);
	void *(*EVP_PKEY_Q_keygen)(void*, const char*, const char*, ...);
	void (*EVP_PKEY_free)(void*);
	void *(*X509_new)(void);
	int (*X509_set_version)(void*, long);
	void *(*X509_get_serialNumber)(void*);
	int (*ASN1_INTEGER_set)(void*, long);
	void *(*X509_getm_notBefore)(const void*);
	void *(*X509_getm_notAfter)(const void*);
	void *(*X509_gmtime_adj)(void*, long);
	int (*X509_set_pubkey)(void*, void*);
	int (*X509_NAME_add_entry_by_txt)(void*, const char*, int,
		const unsigned char*, int, int, int);
	int (*X509_set_issuer_name)(void*, const void*);
	void *(*X509V3_EXT_nconf_nid)(void*, void*, int, const char*);
	int (*X509_add_ext)(void*, void*, int);
	void (*X509_EXTENSION_free)(void*);
	int (*X509_sign)(void*, void*, const void*);
	const void *(*EVP_sha256)(void);
	int (*PEM_write_bio_X509)(void*, const void*);
	int (*PEM_write_bio_PrivateKey)(void*, const void*, const void*,
		const unsigned char*, int, void*, void*);
	void *(*PEM_read_bio_X509)(void*, void**, void*, void*);
	void *(*PEM_read_bio_PrivateKey)(void*, void**, void*, void*);
	int (*OPENSSL_sk_num)(const void*);
	void *(*OPENSSL_sk_value)(const void*, int);
	const char *(*X509_verify_cert_error_string)(long);
	// libssl
	int (*OPENSSL_init_ssl)(uint64_t, const void*);
	const void *(*TLS_client_method)(void);
	void *(*SSL_CTX_new)(const void*);
	void (*SSL_CTX_free)(void*);
	long (*SSL_CTX_ctrl)(void*, int, long, void*);
	uint64_t (*SSL_CTX_set_options)(void*, uint64_t);
	uint64_t (*SSL_CTX_clear_options)(void*, uint64_t);
	int (*SSL_CTX_set_cipher_list)(void*, const char*);
	int (*SSL_CTX_set_ciphersuites)(void*, const char*);
	void (*SSL_CTX_set_verify)(void*, int, void*);
	int (*SSL_CTX_set_default_verify_paths)(void*);
	void (*SSL_CTX_set_msg_callback)(void*, void (*)(int, int, int,
		const void*, size_t, void*, void*));
	int (*SSL_CTX_set_alpn_protos)(void*, const unsigned char*, unsigned);
	void (*SSL_CTX_sess_set_new_cb)(void*, int (*)(void*, void*));
	void (*SSL_CTX_set_security_level)(void*, int);
	int (*SSL_CTX_set_tlsext_max_fragment_length)(void*, uint8_t);
	int (*SSL_CTX_use_certificate)(void*, void*);
	int (*SSL_CTX_use_PrivateKey)(void*, void*);
	void *(*SSL_new)(void*);
	void (*SSL_free)(void*);
	int (*SSL_set_fd)(void*, int);
	void (*SSL_set_bio)(void*, void*, void*);
	int (*SSL_connect)(void*);
	int (*SSL_read)(void*, void*, int);
	int (*SSL_write)(void*, const void*, int);
	int (*SSL_pending)(const void*);
	int (*SSL_has_pending)(const void*);
	int (*SSL_shutdown)(void*);
	int (*SSL_get_error)(const void*, int);
	long (*SSL_ctrl)(void*, int, long, void*);
	int (*SSL_set_cipher_list)(void*, const char*);
	int (*SSL_set_ciphersuites)(void*, const char*);
	int (*SSL_set_session)(void*, void*);
	void (*SSL_SESSION_free)(void*);
	void *(*SSL_get1_session)(void*);
	int (*SSL_session_reused)(const void*);
	int (*SSL_SESSION_is_resumable)(const void*);
	const char *(*SSL_get_version)(const void*);
	const void *(*SSL_get_current_cipher)(const void*);
	const char *(*SSL_CIPHER_get_name)(const void*);
	const char *(*SSL_CIPHER_get_version)(const void*);
	void *(*SSL_get1_peer_certificate)(const void*);
	void *(*SSL_get_peer_cert_chain)(const void*);
	int (*SSL_set1_host)(void*, const char*);
	long (*SSL_get_verify_result)(const void*);
	const char *(*SSL_get0_group_name)(void*); // optional (3.2+)
	int (*SSL_set_ex_data)(void*, int, void*);
	void *(*SSL_get_ex_data)(const void*, int);
	int (*SSL_use_certificate)(void*, void*);
	int (*SSL_use_PrivateKey)(void*, void*);
	void (*SSL_set_post_handshake_auth)(void*, int);
	void *(*SSL_get_ciphers)(const void*);
};

Api api;
bool loaded = false;
bool loadTried = false;
std::string loadError;
std::mutex loadLock;

#ifdef _WIN32
std::wstring Wide(const std::string &utf8) {
	if (utf8.empty())
		return std::wstring();
	int n = MultiByteToWideChar(CP_UTF8, 0, utf8.data(), (int)utf8.size(), NULL, 0);
	std::wstring w(n, L'\0');
	MultiByteToWideChar(CP_UTF8, 0, utf8.data(), (int)utf8.size(), &w[0], n);
	return w;
}

typedef HMODULE Lib;
Lib OpenLib(const std::string &path) {
	return LoadLibraryExW(Wide(path).c_str(), NULL, LOAD_WITH_ALTERED_SEARCH_PATH);
}
void *Sym(Lib lib, const char *name) {
	return reinterpret_cast<void*>(GetProcAddress(lib, name));
}
const char *kCryptoName = "libcrypto-3-x64.dll";
const char *kSslName = "libssl-3-x64.dll";
const char kSlash = '\\';
#else
typedef void *Lib;
Lib OpenLib(const std::string &path) {
	return dlopen(path.c_str(), RTLD_NOW | RTLD_LOCAL);
}
void *Sym(Lib lib, const char *name) {
	return dlsym(lib, name);
}
const char *kCryptoName = "libcrypto.3.dylib";
const char *kSslName = "libssl.3.dylib";
const char kSlash = '/';
#endif

template <class T> bool Bind(Lib lib, T &fn, const char *name,
	std::string &missing, bool optional = false) {
	fn = reinterpret_cast<T>(Sym(lib, name));
	if (!fn && !optional) {
		if (!missing.empty())
			missing += ", ";
		missing += name;
	}
	return fn != NULL;
}

std::string Errors() {
	std::string s;
	if (!loaded)
		return s;
	unsigned long e;
	while ((e = api.ERR_get_error()) != 0) {
		char buf[256];
		api.ERR_error_string_n(e, buf, sizeof(buf));
		if (!s.empty())
			s += "; ";
		s += buf;
	}
	return s;
}

int LastSocketError() {
#ifdef _WIN32
	return WSAGetLastError();
#else
	return errno;
#endif
}

bool IsTimeoutError(int e) {
#ifdef _WIN32
	return e == WSAETIMEDOUT || e == WSAEWOULDBLOCK;
#else
	return e == EAGAIN || e == EWOULDBLOCK || e == ETIMEDOUT;
#endif
}

void SetSocketTimeout(intptr_t sock, int ms) {
	if (ms <= 0)
		return;
#ifdef _WIN32
	DWORD t = (DWORD)ms;
	setsockopt((SOCKET)sock, SOL_SOCKET, SO_RCVTIMEO, (const char*)&t, sizeof(t));
	setsockopt((SOCKET)sock, SOL_SOCKET, SO_SNDTIMEO, (const char*)&t, sizeof(t));
#else
	timeval tv;
	tv.tv_sec = ms / 1000;
	tv.tv_usec = (ms % 1000) * 1000;
	setsockopt((int)sock, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
	setsockopt((int)sock, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));
#endif
}

// Why an SSL call failed, in English.
std::string Describe(void *ssl, int ret, const char *what) {
	int sockErr = LastSocketError();
	int err = api.SSL_get_error(ssl, ret);
	std::string queue = Errors();
	std::string s = what;
	if (err == kErrorWantRead || err == kErrorWantWrite)
		s += ": timed out";
	else if (err == kErrorSyscall) {
		if (!queue.empty())
			s += ": " + queue;
		else if (IsTimeoutError(sockErr))
			s += ": timed out";
		else if (sockErr != 0)
			s += ": socket error " + std::to_string(sockErr);
		else
			s += ": connection closed by the server";
	}
	else if (err == kErrorZeroReturn)
		s += ": connection closed by the server";
	else if (!queue.empty())
		s += ": " + queue;
	else
		s += ": error " + std::to_string(err);
	return s;
}

std::string BioText(void *bio) {
	std::string s;
	char buf[1024];
	int n;
	while ((n = api.BIO_read(bio, buf, sizeof(buf))) > 0)
		s.append(buf, n);
	return s;
}

std::string NameText(void *name) {
	if (!name)
		return std::string();
	char buf[512];
	buf[0] = 0;
	api.X509_NAME_oneline(name, buf, sizeof(buf));
	return buf;
}

int64_t NowSeconds() {
	return (int64_t)std::time(NULL);
}

// A safe file name for a certificate of host name `name`; empty = unusable.
std::string CertFileName(const std::string &name) {
	if (name.empty() || name.size() > 200 || name.find('.') == std::string::npos)
		return std::string();
	std::string s;
	for (size_t i = 0; i < name.size(); i++) {
		char c = name[i];
		if (c >= 'A' && c <= 'Z')
			c = (char)(c - 'A' + 'a');
		if ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-' || c == '.')
			s += c;
		else
			return std::string();
	}
	if (s[0] == '.' || s.find("..") != std::string::npos)
		return std::string();
	return s;
}

// path is UTF-8 (wide API on Windows, so any folder name works).
FILE *OpenFile(const std::string &path, bool write) {
#ifdef _WIN32
	return _wfopen(Wide(path).c_str(), write ? L"wb" : L"rb");
#else
	return fopen(path.c_str(), write ? "wb" : "rb");
#endif
}

bool ReadFileBytes(const std::string &path, std::string &out) {
	FILE *f = OpenFile(path, false);
	if (!f)
		return false;
	out.clear();
	char buf[4096];
	size_t n;
	while ((n = fread(buf, 1, sizeof(buf), f)) > 0)
		out.append(buf, n);
	fclose(f);
	return true;
}

bool WriteFileBytes(const std::string &path, const std::string &data) {
	FILE *f = OpenFile(path, true);
	if (!f)
		return false;
	bool ok = fwrite(data.data(), 1, data.size(), f) == data.size();
	return fclose(f) == 0 && ok;
}

const size_t kMaxCertFiles = 200;

// Keeps at most `keep` .pem files in the folder (one self-signed client
// certificate per HELO name): the oldest go first, `fresh` always stays.
void PruneCertDir(const std::string &dir, const std::string &fresh, size_t keep) {
	std::vector<std::pair<unsigned long long, std::string> > files;
#ifdef _WIN32
	WIN32_FIND_DATAW fd;
	HANDLE h = FindFirstFileW(Wide(dir + "\\*.pem").c_str(), &fd);
	if (h == INVALID_HANDLE_VALUE)
		return;
	do {
		unsigned long long t = ((unsigned long long)fd.ftLastWriteTime.dwHighDateTime
			<< 32) | fd.ftLastWriteTime.dwLowDateTime;
		std::wstring name = fd.cFileName;
		int n = WideCharToMultiByte(CP_UTF8, 0, name.c_str(), (int)name.size(),
			NULL, 0, NULL, NULL);
		std::string u(n, '\0');
		WideCharToMultiByte(CP_UTF8, 0, name.c_str(), (int)name.size(), &u[0], n,
			NULL, NULL);
		files.push_back(std::make_pair(t, dir + "\\" + u));
	}
	while (FindNextFileW(h, &fd));
	FindClose(h);
#else
	DIR *d = opendir(dir.c_str());
	if (!d)
		return;
	for (struct dirent *e; (e = readdir(d)) != NULL;) {
		std::string name = e->d_name;
		if (name.size() <= 4 || name.compare(name.size() - 4, 4, ".pem") != 0)
			continue;
		std::string path = dir + "/" + name;
		struct stat st;
		if (stat(path.c_str(), &st) == 0)
			files.push_back(std::make_pair((unsigned long long)st.st_mtime, path));
	}
	closedir(d);
#endif
	if (files.size() <= keep)
		return;
	std::stable_sort(files.begin(), files.end(),
		[](const std::pair<unsigned long long, std::string> &a,
		const std::pair<unsigned long long, std::string> &b) {
			return a.first < b.first;
		});
	size_t extra = files.size() - keep;
	for (size_t i = 0; i < files.size() && extra > 0; i++) {
		if (files[i].second == fresh)
			continue;
#ifdef _WIN32
		DeleteFileW(Wide(files[i].second).c_str());
#else
		unlink(files[i].second.c_str());
#endif
		extra--;
	}
}

bool LoadPem(const std::string &pem, void **x509, void **pkey) {
	*x509 = NULL;
	*pkey = NULL;
	void *bio = api.BIO_new_mem_buf(pem.data(), (int)pem.size());
	if (!bio)
		return false;
	*x509 = api.PEM_read_bio_X509(bio, NULL, NULL, NULL);
	api.BIO_free(bio);
	bio = api.BIO_new_mem_buf(pem.data(), (int)pem.size());
	*pkey = api.PEM_read_bio_PrivateKey(bio, NULL, NULL, NULL);
	api.BIO_free(bio);
	if (!*x509 || !*pkey) {
		if (*x509)
			api.X509_free(*x509);
		if (*pkey)
			api.EVP_PKEY_free(*pkey);
		*x509 = *pkey = NULL;
		Errors();
		return false;
	}
	return true;
}

// ---- callbacks -----------------------------------------------------------
void MsgCallback(int writeP, int, int contentType, const void *buf, size_t len,
	void *ssl, void*) {
	if (!writeP || contentType != kRtHandshake || len < 4 ||
		static_cast<const uint8_t*>(buf)[0] != 1)
		return;
	Conn *conn = static_cast<Conn*>(api.SSL_get_ex_data(ssl, 0));
	if (conn)
		conn->OnHello(static_cast<const uint8_t*>(buf), len);
}

int NewSessionCallback(void *ssl, void *session) {
	Conn *conn = static_cast<Conn*>(api.SSL_get_ex_data(ssl, 0));
	if (!conn)
		return 0;
	conn->OnSession(session);
	return 1; // we keep the reference
}

#ifdef _WIN32
// Checks the server chain and name with Windows (CryptoAPI); Windows fetches
// missing roots itself.
bool WindowsVerify(void *ssl, const std::string &host, int timeoutMs,
	bool cacheOnly, std::string &error) {
	void *leaf = api.SSL_get1_peer_certificate(ssl);
	if (!leaf) {
		error = "the server sent no certificate";
		return false;
	}
	std::vector<std::vector<unsigned char> > ders;
	int n = api.i2d_X509(leaf, NULL);
	if (n > 0) {
		std::vector<unsigned char> der(n);
		unsigned char *p = der.data();
		api.i2d_X509(leaf, &p);
		ders.push_back(der);
	}
	api.X509_free(leaf);
	void *chain = api.SSL_get_peer_cert_chain(ssl);
	int count = chain ? api.OPENSSL_sk_num(chain) : 0;
	for (int i = 0; i < count; i++) {
		void *x = api.OPENSSL_sk_value(chain, i);
		int len = api.i2d_X509(x, NULL);
		if (len <= 0)
			continue;
		std::vector<unsigned char> der(len);
		unsigned char *p = der.data();
		api.i2d_X509(x, &p);
		ders.push_back(der);
	}
	if (ders.empty()) {
		error = "the server certificate cannot be read";
		return false;
	}
	HCERTSTORE store = CertOpenStore(CERT_STORE_PROV_MEMORY, 0, 0, 0, NULL);
	for (size_t i = 1; i < ders.size(); i++)
		CertAddEncodedCertificateToStore(store, X509_ASN_ENCODING |
			PKCS_7_ASN_ENCODING, ders[i].data(), (DWORD)ders[i].size(),
			CERT_STORE_ADD_ALWAYS, NULL);
	PCCERT_CONTEXT cert = CertCreateCertificateContext(X509_ASN_ENCODING |
		PKCS_7_ASN_ENCODING, ders[0].data(), (DWORD)ders[0].size());
	bool ok = false;
	if (cert) {
		// CERT_CHAIN_PARA with its extra fields (the SDK shows them only with
		// CERT_CHAIN_PARA_HAS_EXTRA_FIELDS, which a precompiled header may skip).
		struct ChainPara {
			DWORD cbSize;
			CERT_USAGE_MATCH RequestedUsage;
			CERT_USAGE_MATCH RequestedIssuancePolicy;
			DWORD dwUrlRetrievalTimeout;
			BOOL fCheckRevocationFreshnessTime;
			DWORD dwRevocationFreshnessTime;
			LPFILETIME pftCacheResync;
		} para;
		memset(&para, 0, sizeof(para));
		para.cbSize = sizeof(para);
		LPSTR usage[] = {const_cast<LPSTR>(szOID_PKIX_KP_SERVER_AUTH)};
		para.RequestedUsage.dwType = USAGE_MATCH_TYPE_OR;
		para.RequestedUsage.Usage.cUsageIdentifier = 1;
		para.RequestedUsage.Usage.rgpszUsageIdentifier = usage;
		// Missing intermediates may be fetched, but never longer than the
		// socket time-out, and never past a proxy (cache only then).
		para.dwUrlRetrievalTimeout = timeoutMs > 0 ? (DWORD)timeoutMs : 15000;
		DWORD flags = cacheOnly ? CERT_CHAIN_CACHE_ONLY_URL_RETRIEVAL : 0;
		PCCERT_CHAIN_CONTEXT chainCtx = NULL;
		if (CertGetCertificateChain(NULL, cert, NULL, store,
			reinterpret_cast<PCERT_CHAIN_PARA>(&para), flags, NULL, &chainCtx)) {
			std::wstring wide(host.begin(), host.end());
			SSL_EXTRA_CERT_CHAIN_POLICY_PARA extra;
			memset(&extra, 0, sizeof(extra));
			extra.cbSize = sizeof(extra);
			extra.dwAuthType = AUTHTYPE_SERVER;
			extra.pwszServerName = const_cast<wchar_t*>(wide.c_str());
			CERT_CHAIN_POLICY_PARA policy;
			memset(&policy, 0, sizeof(policy));
			policy.cbSize = sizeof(policy);
			policy.pvExtraPolicyPara = &extra;
			CERT_CHAIN_POLICY_STATUS status;
			memset(&status, 0, sizeof(status));
			status.cbSize = sizeof(status);
			if (CertVerifyCertificateChainPolicy(CERT_CHAIN_POLICY_SSL, chainCtx,
				&policy, &status)) {
				ok = status.dwError == 0;
				if (!ok) {
					char buf[32];
					snprintf(buf, sizeof(buf), "0x%08lX", (unsigned long)status.dwError);
					switch (status.dwError) {
					case 0x800B010F: error = "the certificate is for another name"; break;
					case 0x800B0109: error = "the certificate is not trusted (unknown root)"; break;
					case 0x800B0101: error = "the certificate has expired"; break;
					case 0x800B010C: error = "the certificate was revoked"; break;
					default: error = std::string("Windows rejected the certificate (") + buf + ")";
					}
				}
			}
			else
				error = "Windows could not check the certificate";
			CertFreeCertificateChain(chainCtx);
		}
		else
			error = "Windows could not build the certificate chain";
		CertFreeCertificateContext(cert);
	}
	else
		error = "the server certificate cannot be read";
	CertCloseStore(store, 0);
	return ok;
}
#endif

// Settings of one SSL object: SNI, shuffled lists, OCSP, post-handshake auth.
bool PrepareSsl(void *ssl, const tlsprofile::Profile &p, const std::string &host,
	Info &info, std::string &error) {
	using namespace tlsprofile;
	if (p.shuffleCiphers12 && p.minVersion <= 0x0303 &&
		api.SSL_set_cipher_list(ssl, CipherList12(p, true).c_str()) != 1) {
		error = "TLS 1.2 ciphers rejected: " + Errors();
		return false;
	}
	if (p.shuffleCiphers13 && p.maxVersion >= 0x0304 &&
		api.SSL_set_ciphersuites(ssl, CipherSuites13(p, true).c_str()) != 1) {
		error = "TLS 1.3 ciphers rejected: " + Errors();
		return false;
	}
	if (p.shuffleGroups) {
		std::string g = GroupsList(p, true);
		if (api.SSL_ctrl(ssl, kCtrlSetGroupsList, 0, (void*)g.c_str()) != 1) {
			error = "groups rejected: " + Errors();
			return false;
		}
	}
	if (p.shuffleSigalgs) {
		std::string s = SigalgsList(p, true);
		if (api.SSL_ctrl(ssl, kCtrlSetSigalgsList, 0, (void*)s.c_str()) != 1) {
			error = "signature algorithms rejected: " + Errors();
			return false;
		}
	}
	std::string sni;
	if (p.sni == SniAuto && !IsIpLiteral(host))
		sni = host;
	else if (p.sni == SniCustom)
		sni = p.sniValue;
	if (!sni.empty() &&
		api.SSL_ctrl(ssl, kCtrlSetTlsextHostname, 0, (void*)sni.c_str()) != 1) {
		error = "SNI rejected: " + Errors();
		return false;
	}
	info.sni = sni;
	if (p.statusRequest)
		api.SSL_ctrl(ssl, kCtrlSetTlsextStatusReqType, 1, NULL);
	if (p.postHandshakeAuth)
		api.SSL_set_post_handshake_auth(ssl, 1);
#ifndef _WIN32
	if (p.verify == VerifyChainAndName && !host.empty())
		api.SSL_set1_host(ssl, host.c_str());
#endif
	return true;
}

std::string AsnTime(const void *t) {
	if (!t)
		return std::string();
	void *bio = api.BIO_new(api.BIO_s_mem());
	api.ASN1_TIME_print(bio, t);
	std::string s = BioText(bio);
	api.BIO_free(bio);
	return s;
}

} // namespace

// ---- loading ---------------------------------------------------------------
bool Load(const std::string &dir, std::string &error) {
	std::lock_guard<std::mutex> guard(loadLock);
	if (loadTried) {
		error = loadError;
		return loaded;
	}
	loadTried = true;
	std::string base = dir;
	if (!base.empty() && base[base.size() - 1] != kSlash)
		base += kSlash;
	Lib crypto = OpenLib(base + kCryptoName);
	if (!crypto) {
		loadError = std::string("cannot load ") + base + kCryptoName;
		error = loadError;
		return false;
	}
	Lib ssl = OpenLib(base + kSslName);
	if (!ssl) {
		loadError = std::string("cannot load ") + base + kSslName;
		error = loadError;
		return false;
	}
	std::string m;
	Bind(crypto, api.ERR_get_error, "ERR_get_error", m);
	Bind(crypto, api.ERR_error_string_n, "ERR_error_string_n", m);
	Bind(crypto, api.ERR_clear_error, "ERR_clear_error", m);
	Bind(crypto, api.OpenSSL_version, "OpenSSL_version", m);
	Bind(crypto, api.BIO_s_mem, "BIO_s_mem", m);
	Bind(crypto, api.BIO_new, "BIO_new", m);
	Bind(crypto, api.BIO_read, "BIO_read", m);
	Bind(crypto, api.BIO_write, "BIO_write", m);
	Bind(crypto, api.BIO_free, "BIO_free", m);
	Bind(crypto, api.BIO_ctrl, "BIO_ctrl", m);
	Bind(crypto, api.BIO_new_mem_buf, "BIO_new_mem_buf", m);
	Bind(crypto, api.X509_free, "X509_free", m);
	Bind(crypto, api.X509_get_subject_name, "X509_get_subject_name", m);
	Bind(crypto, api.X509_get_issuer_name, "X509_get_issuer_name", m);
	Bind(crypto, api.X509_NAME_oneline, "X509_NAME_oneline", m);
	Bind(crypto, api.X509_get0_notAfter, "X509_get0_notAfter", m);
	Bind(crypto, api.X509_cmp_current_time, "X509_cmp_current_time", m);
	Bind(crypto, api.ASN1_TIME_print, "ASN1_TIME_print", m);
	Bind(crypto, api.i2d_X509, "i2d_X509", m);
	Bind(crypto, api.EVP_PKEY_Q_keygen, "EVP_PKEY_Q_keygen", m);
	Bind(crypto, api.EVP_PKEY_free, "EVP_PKEY_free", m);
	Bind(crypto, api.X509_new, "X509_new", m);
	Bind(crypto, api.X509_set_version, "X509_set_version", m);
	Bind(crypto, api.X509_get_serialNumber, "X509_get_serialNumber", m);
	Bind(crypto, api.ASN1_INTEGER_set, "ASN1_INTEGER_set", m);
	Bind(crypto, api.X509_getm_notBefore, "X509_getm_notBefore", m);
	Bind(crypto, api.X509_getm_notAfter, "X509_getm_notAfter", m);
	Bind(crypto, api.X509_gmtime_adj, "X509_gmtime_adj", m);
	Bind(crypto, api.X509_set_pubkey, "X509_set_pubkey", m);
	Bind(crypto, api.X509_NAME_add_entry_by_txt, "X509_NAME_add_entry_by_txt", m);
	Bind(crypto, api.X509_set_issuer_name, "X509_set_issuer_name", m);
	Bind(crypto, api.X509V3_EXT_nconf_nid, "X509V3_EXT_nconf_nid", m);
	Bind(crypto, api.X509_add_ext, "X509_add_ext", m);
	Bind(crypto, api.X509_EXTENSION_free, "X509_EXTENSION_free", m);
	Bind(crypto, api.X509_sign, "X509_sign", m);
	Bind(crypto, api.EVP_sha256, "EVP_sha256", m);
	Bind(crypto, api.PEM_write_bio_X509, "PEM_write_bio_X509", m);
	Bind(crypto, api.PEM_write_bio_PrivateKey, "PEM_write_bio_PrivateKey", m);
	Bind(crypto, api.PEM_read_bio_X509, "PEM_read_bio_X509", m);
	Bind(crypto, api.PEM_read_bio_PrivateKey, "PEM_read_bio_PrivateKey", m);
	Bind(crypto, api.OPENSSL_sk_num, "OPENSSL_sk_num", m);
	Bind(crypto, api.OPENSSL_sk_value, "OPENSSL_sk_value", m);
	Bind(crypto, api.X509_verify_cert_error_string, "X509_verify_cert_error_string", m);
	Bind(ssl, api.OPENSSL_init_ssl, "OPENSSL_init_ssl", m);
	Bind(ssl, api.TLS_client_method, "TLS_client_method", m);
	Bind(ssl, api.SSL_CTX_new, "SSL_CTX_new", m);
	Bind(ssl, api.SSL_CTX_free, "SSL_CTX_free", m);
	Bind(ssl, api.SSL_CTX_ctrl, "SSL_CTX_ctrl", m);
	Bind(ssl, api.SSL_CTX_set_options, "SSL_CTX_set_options", m);
	Bind(ssl, api.SSL_CTX_clear_options, "SSL_CTX_clear_options", m);
	Bind(ssl, api.SSL_CTX_set_cipher_list, "SSL_CTX_set_cipher_list", m);
	Bind(ssl, api.SSL_CTX_set_ciphersuites, "SSL_CTX_set_ciphersuites", m);
	Bind(ssl, api.SSL_CTX_set_verify, "SSL_CTX_set_verify", m);
	Bind(ssl, api.SSL_CTX_set_default_verify_paths, "SSL_CTX_set_default_verify_paths", m);
	Bind(ssl, api.SSL_CTX_set_msg_callback, "SSL_CTX_set_msg_callback", m);
	Bind(ssl, api.SSL_CTX_set_alpn_protos, "SSL_CTX_set_alpn_protos", m);
	Bind(ssl, api.SSL_CTX_sess_set_new_cb, "SSL_CTX_sess_set_new_cb", m);
	Bind(ssl, api.SSL_CTX_set_security_level, "SSL_CTX_set_security_level", m);
	Bind(ssl, api.SSL_CTX_set_tlsext_max_fragment_length,
		"SSL_CTX_set_tlsext_max_fragment_length", m);
	Bind(ssl, api.SSL_CTX_use_certificate, "SSL_CTX_use_certificate", m);
	Bind(ssl, api.SSL_CTX_use_PrivateKey, "SSL_CTX_use_PrivateKey", m);
	Bind(ssl, api.SSL_new, "SSL_new", m);
	Bind(ssl, api.SSL_free, "SSL_free", m);
	Bind(ssl, api.SSL_set_fd, "SSL_set_fd", m);
	Bind(ssl, api.SSL_set_bio, "SSL_set_bio", m);
	Bind(ssl, api.SSL_connect, "SSL_connect", m);
	Bind(ssl, api.SSL_read, "SSL_read", m);
	Bind(ssl, api.SSL_write, "SSL_write", m);
	Bind(ssl, api.SSL_pending, "SSL_pending", m);
	Bind(ssl, api.SSL_has_pending, "SSL_has_pending", m);
	Bind(ssl, api.SSL_shutdown, "SSL_shutdown", m);
	Bind(ssl, api.SSL_get_error, "SSL_get_error", m);
	Bind(ssl, api.SSL_ctrl, "SSL_ctrl", m);
	Bind(ssl, api.SSL_set_cipher_list, "SSL_set_cipher_list", m);
	Bind(ssl, api.SSL_set_ciphersuites, "SSL_set_ciphersuites", m);
	Bind(ssl, api.SSL_set_session, "SSL_set_session", m);
	Bind(ssl, api.SSL_SESSION_free, "SSL_SESSION_free", m);
	Bind(ssl, api.SSL_get1_session, "SSL_get1_session", m);
	Bind(ssl, api.SSL_session_reused, "SSL_session_reused", m);
	Bind(ssl, api.SSL_SESSION_is_resumable, "SSL_SESSION_is_resumable", m);
	Bind(ssl, api.SSL_get_version, "SSL_get_version", m);
	Bind(ssl, api.SSL_get_current_cipher, "SSL_get_current_cipher", m);
	Bind(ssl, api.SSL_CIPHER_get_name, "SSL_CIPHER_get_name", m);
	Bind(ssl, api.SSL_CIPHER_get_version, "SSL_CIPHER_get_version", m);
	Bind(ssl, api.SSL_get1_peer_certificate, "SSL_get1_peer_certificate", m);
	Bind(ssl, api.SSL_get_peer_cert_chain, "SSL_get_peer_cert_chain", m);
	Bind(ssl, api.SSL_set1_host, "SSL_set1_host", m);
	Bind(ssl, api.SSL_get_verify_result, "SSL_get_verify_result", m);
	Bind(ssl, api.SSL_get0_group_name, "SSL_get0_group_name", m, true);
	Bind(ssl, api.SSL_set_ex_data, "SSL_set_ex_data", m);
	Bind(ssl, api.SSL_get_ex_data, "SSL_get_ex_data", m);
	Bind(ssl, api.SSL_use_certificate, "SSL_use_certificate", m);
	Bind(ssl, api.SSL_use_PrivateKey, "SSL_use_PrivateKey", m);
	Bind(ssl, api.SSL_set_post_handshake_auth, "SSL_set_post_handshake_auth", m);
	Bind(ssl, api.SSL_get_ciphers, "SSL_get_ciphers", m);
	if (!m.empty()) {
		loadError = "OpenSSL lacks: " + m;
		error = loadError;
		return false;
	}
	// No openssl.cnf and no OPENSSL_CONF: nobody else changes our hello.
	if (api.OPENSSL_init_ssl(kInitNoLoadConfig | kInitLoadSslStrings |
		kInitLoadCryptoStrings, NULL) != 1) {
		loadError = "OpenSSL failed to start";
		error = loadError;
		return false;
	}
	loaded = true;
	return true;
}

bool Loaded() {
	return loaded;
}

std::string Version() {
	return loaded ? std::string(api.OpenSSL_version(0)) : std::string();
}

std::vector<std::string> Ciphers12Available() {
	std::vector<std::string> v;
	if (!loaded)
		return v;
	void *ctx = api.SSL_CTX_new(api.TLS_client_method());
	if (!ctx)
		return v;
	api.SSL_CTX_set_security_level(ctx, 0);
	api.SSL_CTX_set_cipher_list(ctx, "ALL:@SECLEVEL=0"); // no eNULL
	void *ssl = api.SSL_new(ctx);
	if (ssl) {
		void *list = api.SSL_get_ciphers(ssl);
		int n = list ? api.OPENSSL_sk_num(list) : 0;
		for (int i = 0; i < n; i++) {
			const void *c = api.OPENSSL_sk_value(list, i);
			std::string ver = api.SSL_CIPHER_get_version(c);
			if (ver != "TLSv1.3")
				v.push_back(api.SSL_CIPHER_get_name(c));
		}
		api.SSL_free(ssl);
	}
	api.SSL_CTX_free(ctx);
	Errors();
	return v;
}

bool IsIpLiteral(const std::string &s) {
	if (s.empty())
		return false;
	if (s.find(':') != std::string::npos)
		return true; // IPv6
	int dots = 0;
	for (size_t i = 0; i < s.size(); i++) {
		if (s[i] == '.')
			dots++;
		else if (s[i] < '0' || s[i] > '9')
			return false;
	}
	return dots == 3;
}

// ---- Context ---------------------------------------------------------------
Context::Context() : ctx_(NULL) {
}

Context::~Context() {
	for (std::map<std::string, Saved>::iterator it = sessions_.begin();
		it != sessions_.end(); ++it)
		api.SSL_SESSION_free(it->second.session);
	for (std::map<std::string, Cert>::iterator it = certs_.begin();
		it != certs_.end(); ++it) {
		api.X509_free(it->second.x509);
		api.EVP_PKEY_free(it->second.pkey);
	}
	if (ctx_)
		api.SSL_CTX_free(ctx_);
}

std::shared_ptr<Context> Context::Create(const tlsprofile::Profile &p,
	const std::string &certDir, std::string &error) {
	using namespace tlsprofile;
	if (!loaded) {
		error = loadError.empty() ? "OpenSSL is not loaded" : loadError;
		return std::shared_ptr<Context>();
	}
	std::vector<std::string> problems = Validate(p);
	if (!problems.empty()) {
		error = problems[0];
		return std::shared_ptr<Context>();
	}
	std::shared_ptr<Context> c(new Context());
	c->profile_ = p;
	c->certDir_ = certDir;
	api.ERR_clear_error();
	void *ctx = api.SSL_CTX_new(api.TLS_client_method());
	if (!ctx) {
		error = "SSL_CTX_new failed: " + Errors();
		return std::shared_ptr<Context>();
	}
	c->ctx_ = ctx;
	api.SSL_CTX_ctrl(ctx, kCtrlSetMinProtoVersion, p.minVersion, NULL);
	api.SSL_CTX_ctrl(ctx, kCtrlSetMaxProtoVersion, p.maxVersion, NULL);
	if (p.securityLevel >= 0)
		api.SSL_CTX_set_security_level(ctx, p.securityLevel);
	uint64_t on = kOpAllButPadding | kOpNoCompression;
	uint64_t off = 0;
	(p.padding ? on : off) |= kOpTlsextPadding;
	(p.sessionTicket ? off : on) |= kOpNoTicket;
	(p.encryptThenMac ? off : on) |= kOpNoEncryptThenMac;
	(p.extendedMasterSecret ? off : on) |= kOpNoExtendedMasterSecret;
	(p.certCompression ? off : on) |= kOpNoRxCertCompression | kOpNoTxCertCompression;
	api.SSL_CTX_set_options(ctx, on);
	api.SSL_CTX_clear_options(ctx, off);
	if (p.minVersion <= 0x0303 &&
		api.SSL_CTX_set_cipher_list(ctx, CipherList12(p, false).c_str()) != 1) {
		error = "TLS 1.2 ciphers rejected: " + Errors();
		return std::shared_ptr<Context>();
	}
	if (p.maxVersion >= 0x0304 &&
		api.SSL_CTX_set_ciphersuites(ctx, CipherSuites13(p, false).c_str()) != 1) {
		error = "TLS 1.3 ciphers rejected: " + Errors();
		return std::shared_ptr<Context>();
	}
	std::string groups = GroupsList(p, false);
	if (api.SSL_CTX_ctrl(ctx, kCtrlSetGroupsList, 0, (void*)groups.c_str()) != 1) {
		error = "groups rejected: " + Errors();
		return std::shared_ptr<Context>();
	}
	std::string sigalgs = SigalgsList(p, false);
	if (api.SSL_CTX_ctrl(ctx, kCtrlSetSigalgsList, 0, (void*)sigalgs.c_str()) != 1) {
		error = "signature algorithms rejected: " + Errors();
		return std::shared_ptr<Context>();
	}
	if (!p.alpn.empty()) {
		std::string wire;
		for (size_t i = 0; i < p.alpn.size(); i++) {
			wire += (char)p.alpn[i].size();
			wire += p.alpn[i];
		}
		if (api.SSL_CTX_set_alpn_protos(ctx, (const unsigned char*)wire.data(),
			(unsigned)wire.size()) != 0) {
			error = "ALPN rejected: " + Errors();
			return std::shared_ptr<Context>();
		}
	}
	if (p.maxFragment) {
		uint8_t mode = p.maxFragment == 512 ? 1 : p.maxFragment == 1024 ? 2 :
			p.maxFragment == 2048 ? 3 : 4;
		api.SSL_CTX_set_tlsext_max_fragment_length(ctx, mode);
	}
	if (p.resume) {
		api.SSL_CTX_ctrl(ctx, kCtrlSetSessCacheMode,
			kSessCacheClient | kSessCacheNoInternal, NULL);
		api.SSL_CTX_sess_set_new_cb(ctx, NewSessionCallback);
	}
	api.SSL_CTX_set_msg_callback(ctx, MsgCallback);
	api.SSL_CTX_set_verify(ctx, 0, NULL);
#ifndef _WIN32
	if (p.verify == VerifyChainAndName) {
		api.SSL_CTX_set_default_verify_paths(ctx);
		api.SSL_CTX_set_verify(ctx, 1, NULL);
	}
#endif
	if (p.clientCert == ClientCertFile) {
		std::string pem;
		void *x = NULL, *k = NULL;
		if (!ReadFileBytes(p.certFile, pem) || !LoadPem(pem, &x, &k)) {
			error = "cannot read the client certificate " + p.certFile;
			return std::shared_ptr<Context>();
		}
		bool ok = api.SSL_CTX_use_certificate(ctx, x) == 1 &&
			api.SSL_CTX_use_PrivateKey(ctx, k) == 1;
		api.X509_free(x);
		api.EVP_PKEY_free(k);
		if (!ok) {
			error = "the client certificate does not fit its key: " + Errors();
			return std::shared_ptr<Context>();
		}
	}
	Errors();
	return c;
}

void *Context::TakeSession(const std::string &key) {
	std::lock_guard<std::mutex> guard(lock_);
	std::map<std::string, Saved>::iterator it = sessions_.find(key);
	if (it == sessions_.end())
		return NULL;
	Saved s = it->second;
	sessions_.erase(it);
	if (NowSeconds() - s.stamp > (int64_t)profile_.resumeMinutes * 60 ||
		!api.SSL_SESSION_is_resumable(s.session)) {
		api.SSL_SESSION_free(s.session);
		return NULL;
	}
	return s.session;
}

void Context::PutSession(const std::string &key, void *session) {
	std::lock_guard<std::mutex> guard(lock_);
	std::map<std::string, Saved>::iterator it = sessions_.find(key);
	if (it != sessions_.end()) {
		api.SSL_SESSION_free(it->second.session);
		sessions_.erase(it);
	}
	while ((int)sessions_.size() >= profile_.resumeCacheSize && !sessions_.empty()) {
		std::map<std::string, Saved>::iterator oldest = sessions_.begin();
		for (it = sessions_.begin(); it != sessions_.end(); ++it)
			if (it->second.stamp < oldest->second.stamp)
				oldest = it;
		api.SSL_SESSION_free(oldest->second.session);
		sessions_.erase(oldest);
	}
	Saved s;
	s.session = session;
	s.stamp = NowSeconds();
	sessions_[key] = s;
}

bool Context::ClientCert(const std::string &name, void **x509, void **pkey,
	std::string &error) {
	using namespace tlsprofile;
	std::string file = CertFileName(name);
	if (file.empty()) {
		error = "no client certificate for \"" + name + "\" (not a host name)";
		return false;
	}
	{
		std::lock_guard<std::mutex> guard(lock_);
		std::map<std::string, Cert>::iterator it = certs_.find(file);
		if (it != certs_.end()) {
			*x509 = it->second.x509;
			*pkey = it->second.pkey;
			return true;
		}
	}
	// Made outside the lock: an RSA 4096 key takes seconds and must not stop
	// the session cache of the other threads.
	std::string path = certDir_.empty() ? std::string() :
		certDir_ + kSlash + file + ".pem";
	std::string pem;
	void *x = NULL, *k = NULL;
	if (!path.empty() && ReadFileBytes(path, pem) && LoadPem(pem, &x, &k)) {
		if (api.X509_cmp_current_time(api.X509_get0_notAfter(x)) < 0) {
			api.X509_free(x);
			api.EVP_PKEY_free(k);
			x = k = NULL;
		}
	}
	if (!x) {
		const Profile &p = profile_;
		if (p.certKeyType == "rsa-2048" || p.certKeyType == "rsa-4096")
			k = api.EVP_PKEY_Q_keygen(NULL, NULL, "RSA",
				(size_t)(p.certKeyType == "rsa-2048" ? 2048 : 4096));
		else
			k = api.EVP_PKEY_Q_keygen(NULL, NULL, "EC",
				p.certKeyType == "ecdsa-p384" ? "P-384" : "P-256");
		if (!k) {
			error = "key generation failed: " + Errors();
			return false;
		}
		x = api.X509_new();
		api.X509_set_version(x, 2);
		std::random_device rd;
		api.ASN1_INTEGER_set(api.X509_get_serialNumber(x),
			(long)(rd() & 0x7fffffff) | 1);
		api.X509_gmtime_adj(api.X509_getm_notBefore(x), -86400L);
		api.X509_gmtime_adj(api.X509_getm_notAfter(x), (long)p.certDays * 86400L);
		api.X509_set_pubkey(x, k);
		void *subject = api.X509_get_subject_name(x);
		api.X509_NAME_add_entry_by_txt(subject, "CN", kMbstringUtf8,
			(const unsigned char*)file.c_str(), -1, -1, 0);
		if (!p.certOrg.empty())
			api.X509_NAME_add_entry_by_txt(subject, "O", kMbstringUtf8,
				(const unsigned char*)p.certOrg.c_str(), -1, -1, 0);
		if (p.certCountry.size() == 2)
			api.X509_NAME_add_entry_by_txt(subject, "C", kMbstringUtf8,
				(const unsigned char*)p.certCountry.c_str(), -1, -1, 0);
		api.X509_set_issuer_name(x, subject);
		std::string san = "DNS:" + file;
		size_t dot = file.find('.');
		std::string parent = file.substr(dot + 1);
		if (parent.find('.') != std::string::npos)
			san += ",DNS:" + parent;
		void *ext = api.X509V3_EXT_nconf_nid(NULL, NULL, kNidSubjectAltName,
			san.c_str());
		if (ext) {
			api.X509_add_ext(x, ext, -1);
			api.X509_EXTENSION_free(ext);
		}
		if (api.X509_sign(x, k, api.EVP_sha256()) <= 0) {
			error = "certificate signing failed: " + Errors();
			api.X509_free(x);
			api.EVP_PKEY_free(k);
			return false;
		}
		if (!path.empty()) {
			void *bio = api.BIO_new(api.BIO_s_mem());
			api.PEM_write_bio_X509(bio, x);
			api.PEM_write_bio_PrivateKey(bio, k, NULL, NULL, 0, NULL, NULL);
			std::string text = BioText(bio);
			api.BIO_free(bio);
			if (WriteFileBytes(path, text))
				PruneCertDir(certDir_, path, kMaxCertFiles);
		}
	}
	std::lock_guard<std::mutex> guard(lock_);
	std::map<std::string, Cert>::iterator it = certs_.find(file);
	if (it != certs_.end()) { // another thread was faster
		api.X509_free(x);
		api.EVP_PKEY_free(k);
		*x509 = it->second.x509;
		*pkey = it->second.pkey;
		return true;
	}
	Cert c;
	c.x509 = x;
	c.pkey = k;
	certs_[file] = c;
	*x509 = x;
	*pkey = k;
	Errors();
	return true;
}

// ---- Conn ------------------------------------------------------------------
Conn::Conn(std::shared_ptr<Context> ctx) : ctx_(ctx), ssl_(NULL), failed_(false),
	inspect_(false), viaProxy_(false) {
}

void Conn::SetOptions(bool inspect, bool viaProxy) {
	inspect_ = inspect;
	viaProxy_ = viaProxy;
}

Conn::~Conn() {
	if (ssl_)
		api.SSL_free(ssl_);
}

void Conn::OnHello(const uint8_t *data, size_t len) {
	if (info_.clientHello.empty())
		info_.clientHello.assign(data, data + len);
}

void Conn::OnSession(void *session) {
	if (sessionKey_.empty() || !ctx_->GetProfile().resume) {
		api.SSL_SESSION_free(session);
		return;
	}
	ctx_->PutSession(sessionKey_, session);
}

bool Conn::Handshake(intptr_t sock, const std::string &host,
	const std::string &sessionKey, const std::string &heloName, int timeoutMs,
	std::string &error) {
	using namespace tlsprofile;
	if (!ctx_ || !loaded) {
		error = "TLS is not ready";
		failed_ = true;
		return false;
	}
	const Profile &p = ctx_->GetProfile();
	api.ERR_clear_error();
	info_ = Info();
	sessionKey_ = sessionKey;
	ssl_ = api.SSL_new(ctx_->Native());
	if (!ssl_) {
		error = "SSL_new failed: " + Errors();
		failed_ = true;
		return false;
	}
	api.SSL_set_ex_data(ssl_, 0, this);
	if (!PrepareSsl(ssl_, p, host, info_, error)) {
		failed_ = true;
		return false;
	}
	if (p.clientCert == ClientCertSelfSigned) {
		void *x = NULL, *k = NULL;
		std::string why;
		if (ctx_->ClientCert(heloName, &x, &k, why) &&
			api.SSL_use_certificate(ssl_, x) == 1 &&
			api.SSL_use_PrivateKey(ssl_, k) == 1)
			info_.clientCertSent = true;
		Errors();
	}
	else if (p.clientCert == ClientCertFile)
		info_.clientCertSent = true;
	if (p.resume && !sessionKey.empty()) {
		void *session = ctx_->TakeSession(sessionKey);
		if (session) {
			api.SSL_set_session(ssl_, session);
			api.SSL_SESSION_free(session);
		}
	}
	SetSocketTimeout(sock, timeoutMs);
	if (api.SSL_set_fd(ssl_, (int)sock) != 1) {
		error = "cannot attach TLS to the socket: " + Errors();
		failed_ = true;
		return false;
	}
	int ret = api.SSL_connect(ssl_);
	if (ret != 1) {
		error = Describe(ssl_, ret, "TLS handshake failed");
		errorText_ = error;
		failed_ = true;
		return false;
	}
	info_.version = api.SSL_get_version(ssl_);
	const void *cipher = api.SSL_get_current_cipher(ssl_);
	if (cipher)
		info_.cipher = api.SSL_CIPHER_get_name(cipher);
	if (api.SSL_get0_group_name) {
		const char *g = api.SSL_get0_group_name(ssl_);
		if (g)
			info_.group = g;
	}
	info_.resumed = api.SSL_session_reused(ssl_) == 1;
	// A resumed TLS 1.2 session brings no new ticket: keep it for next time.
	if (info_.resumed && p.resume && !sessionKey.empty() &&
		info_.version != "TLSv1.3") {
		void *again = api.SSL_get1_session(ssl_);
		if (again)
			ctx_->PutSession(sessionKey, again);
	}
	void *peer = api.SSL_get1_peer_certificate(ssl_);
	if (peer) {
		info_.peerSubject = NameText(api.X509_get_subject_name(peer));
		info_.peerIssuer = NameText(api.X509_get_issuer_name(peer));
		info_.peerNotAfter = AsnTime(api.X509_get0_notAfter(peer));
		api.X509_free(peer);
	}
#ifdef _WIN32
	// Only when asked: building a chain may go to the network.
	if (p.verify == VerifyChainAndName || inspect_) {
		std::string why;
		info_.verified = WindowsVerify(ssl_, host, timeoutMs, viaProxy_, why);
		info_.verifyError = why;
	}
	else
		info_.verifyError = "not checked";
#else
	if (p.verify == VerifyChainAndName) {
		long r = api.SSL_get_verify_result(ssl_);
		info_.verified = r == 0;
		if (r != 0)
			info_.verifyError = api.X509_verify_cert_error_string(r);
	}
	else
		info_.verifyError = "not checked";
#endif
	if (p.verify == VerifyChainAndName && !info_.verified) {
		error = "server certificate rejected: " + info_.verifyError;
		errorText_ = error;
		failed_ = true;
		return false;
	}
	Errors();
	return true;
}

int Conn::Read(void *buf, int len) {
	if (!ssl_ || failed_)
		return -1;
	int n = api.SSL_read(ssl_, buf, len);
	if (n > 0)
		return n;
	int err = api.SSL_get_error(ssl_, n);
	if (err == kErrorZeroReturn)
		return 0;
	errorText_ = Describe(ssl_, n, "TLS read failed");
	failed_ = true;
	return -1;
}

int Conn::Write(const void *buf, int len) {
	if (!ssl_ || failed_)
		return -1;
	int n = api.SSL_write(ssl_, buf, len);
	if (n > 0)
		return n;
	errorText_ = Describe(ssl_, n, "TLS write failed");
	failed_ = true;
	return -1;
}

int Conn::Pending() {
	if (!ssl_ || failed_)
		return 0;
	int n = api.SSL_pending(ssl_);
	if (n > 0)
		return n;
	return api.SSL_has_pending(ssl_) ? 1 : 0;
}

void Conn::Shutdown() {
	if (!ssl_)
		return;
	if (!failed_ && !info_.version.empty())
		api.SSL_shutdown(ssl_);
	api.SSL_free(ssl_);
	ssl_ = NULL;
	if (loaded)
		Errors();
}

// ---- preview -----------------------------------------------------------------
bool PreviewHello(const tlsprofile::Profile &p, const std::string &host,
	std::vector<uint8_t> &hello, std::string &error) {
	hello.clear();
	tlsprofile::Profile q = p;
	q.clientCert = tlsprofile::ClientCertNone; // not part of the hello
	q.resume = false;
	std::shared_ptr<Context> ctx = Context::Create(q, "", error);
	if (!ctx)
		return false;
	void *ssl = api.SSL_new(ctx->Native());
	if (!ssl) {
		error = "SSL_new failed: " + Errors();
		return false;
	}
	Info info;
	bool ok = PrepareSsl(ssl, q, host, info, error);
	if (ok) {
		void *rbio = api.BIO_new(api.BIO_s_mem());
		void *wbio = api.BIO_new(api.BIO_s_mem());
		api.SSL_set_bio(ssl, rbio, wbio); // ssl owns both now
		api.SSL_connect(ssl);              // stops for the server's answer
		std::string bytes = BioText(wbio);
		hello.assign(bytes.begin(), bytes.end());
		if (hello.empty()) {
			error = "OpenSSL wrote no ClientHello: " + Errors();
			ok = false;
		}
	}
	api.SSL_free(ssl);
	Errors();
	return ok;
}

} // namespace tlscore
