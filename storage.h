#ifndef STORAGE_H
#define STORAGE_H

#include <stdint.h>

typedef struct {
    char login[50];
    char password[50];
    char host[50];
    uint8_t access_level;
} Credential;

int storage_add(const Credential *cred);
int storage_get(const char *host, Credential *out);
void storage_list(int hide_passwords);
int storage_delete(const char *host);

#endif //STORAGE_H
