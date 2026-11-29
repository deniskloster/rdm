// ---------------------------------------------------------------------------
// Mac-only check: the OpenSSL constants hard-coded in src/TlsCore.cpp match
// the real OpenSSL 3 headers. Build:
//   clang++ -std=c++17 -I$(brew --prefix openssl@3)/include -fsyntax-only \
//     tests/tls_ctrl_check.cpp
// ---------------------------------------------------------------------------
#include <openssl/crypto.h>
#include <openssl/objects.h>
#include <openssl/ssl.h>
#include <openssl/asn1.h>

static_assert(SSL_CTRL_SET_SESS_CACHE_MODE == 44, "sess cache mode");
static_assert(SSL_CTRL_SET_TLSEXT_HOSTNAME == 55, "hostname");
static_assert(SSL_CTRL_SET_TLSEXT_STATUS_REQ_TYPE == 65, "status type");
static_assert(SSL_CTRL_SET_GROUPS_LIST == 92, "groups list");
static_assert(SSL_CTRL_SET_SIGALGS_LIST == 98, "sigalgs list");
static_assert(SSL_CTRL_SET_MIN_PROTO_VERSION == 123, "min proto");
static_assert(SSL_CTRL_SET_MAX_PROTO_VERSION == 124, "max proto");
static_assert(SSL_SESS_CACHE_CLIENT == 0x0001, "cache client");
static_assert(SSL_SESS_CACHE_NO_INTERNAL == 0x0300, "cache no internal");
static_assert(SSL_OP_NO_EXTENDED_MASTER_SECRET == (1ULL << 0), "no ems");
static_assert(SSL_OP_TLSEXT_PADDING == (1ULL << 4), "padding");
static_assert(SSL_OP_NO_TICKET == (1ULL << 14), "no ticket");
static_assert(SSL_OP_NO_COMPRESSION == (1ULL << 17), "no compression");
static_assert(SSL_OP_NO_ENCRYPT_THEN_MAC == (1ULL << 19), "no etm");
static_assert(SSL_OP_NO_TX_CERTIFICATE_COMPRESSION == (1ULL << 32), "no tx cc");
static_assert(SSL_OP_NO_RX_CERTIFICATE_COMPRESSION == (1ULL << 33), "no rx cc");
static_assert(SSL_OP_ALL == ((1ULL << 31) | (1ULL << 11) | (1ULL << 6) | (1ULL << 4)),
	"SSL_OP_ALL = kOpAllButPadding | padding");
static_assert(SSL_ERROR_WANT_READ == 2 && SSL_ERROR_WANT_WRITE == 3 &&
	SSL_ERROR_SYSCALL == 5 && SSL_ERROR_ZERO_RETURN == 6, "ssl errors");
static_assert(OPENSSL_INIT_NO_LOAD_CONFIG == 0x00000080L, "no load config");
static_assert(OPENSSL_INIT_LOAD_CRYPTO_STRINGS == 0x00000002L, "crypto strings");
static_assert(OPENSSL_INIT_LOAD_SSL_STRINGS == 0x00200000L, "ssl strings");
static_assert(MBSTRING_UTF8 == 0x1000, "utf8");
static_assert(NID_subject_alt_name == 85, "san nid");
static_assert(SSL3_RT_HANDSHAKE == 22, "handshake");
static_assert(TLSEXT_STATUSTYPE_ocsp == 1, "ocsp");
static_assert(TLSEXT_max_fragment_length_512 == 1 &&
	TLSEXT_max_fragment_length_4096 == 4, "max fragment");
