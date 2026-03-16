#ifndef CRYPTO_H
#define CRYPTO_H

#include "storage.h"

void crypto_encrypt(Credential *cred);
void crypto_decrypt(Credential *cred);

#endif // CRYPTO_H
