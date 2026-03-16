#include "crypto.h"
#include <string.h>

static const char XOR_KEY[] = "s0larP@m$ecret";
static const int  KEY_LEN   = 14;

static void xor_apply(char *buf, int len) {
    for (int i = 0; i < len; i++) {
        if (buf[i] == '\0') break;
        buf[i] ^= XOR_KEY[i % KEY_LEN];
    }
}

void crypto_encrypt(Credential *cred) {
    xor_apply(cred->host,     sizeof(cred->host));
    xor_apply(cred->login,    sizeof(cred->login));
    xor_apply(cred->password, sizeof(cred->password));
}

void crypto_decrypt(Credential *cred) {
    crypto_encrypt(cred);
}
