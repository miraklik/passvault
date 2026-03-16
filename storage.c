#include "storage.h"
#include "crypto.h"
#include <stdio.h>
#include <string.h>

#define VAULT_FILE "data/vault.bin"
#define MAX_CREDS  128

static int load_all(Credential *buf, int max) {
  FILE *f = fopen(VAULT_FILE, "rb");
  if(!f) return 0;

  int count = 0;
  Credential tmp;

  while (count < max && fread(&tmp, sizeof(Credential), 1, f) == 1) {
      crypto_decrypt(&tmp);
      buf[count++] = tmp;
  }

  fclose(f);
  return count;
}

static int save_all(const Credential *buf, int count) {
    FILE *f = fopen(VAULT_FILE, "wb");
    if (!f) return -1;

    for (int i = 0; i < count; i++) {
        Credential tmp = buf[i];
        crypto_encrypt(&tmp);
        fwrite(&tmp, sizeof(Credential), 1, f);
    }

    fclose(f);
    return 0;
}

int storage_add(const Credential *cred) {
    Credential buf[MAX_CREDS];
    int count = load_all(buf, MAX_CREDS);

    for (int i = 0; i < count; i++) {
        if (strcmp(buf[i].host, cred->host) == 0) {
            printf("Error: host '%s' already exists.\n", cred->host);
            return -1;
        }
    }

    if (count >= MAX_CREDS) {
        printf("Error: vault is full.\n");
        return -1;
    }

    buf[count++] = *cred;
    return save_all(buf, count);
}

int storage_get(const char *host, Credential *out) {
    Credential buf[MAX_CREDS];
    int count = load_all(buf, MAX_CREDS);

    for (int i = 0; i < count; i++) {
        if (strcmp(buf[i].host, host) == 0) {
            *out = buf[i];
            return 0;
        }
    }

    return -1;
}

void storage_list(int hide_passwords) {
    Credential buf[MAX_CREDS];
    int count = load_all(buf, MAX_CREDS);

    if (count == 0) {
        printf("Vault is empty.\n");
        return;
    }

    printf("%-20s %-20s %-20s\n", "HOST", "LOGIN", "PASSWORD");
    printf("%-20s %-20s %-20s\n", "----", "-----", "--------");

    for (int i = 0; i < count; i++) {
        printf("%-20s %-20s %-20s\n",
            buf[i].host,
            buf[i].login,
            hide_passwords ? "********" : buf[i].password);
    }
}

int storage_delete(const char *host) {
    Credential buf[MAX_CREDS];
    int count = load_all(buf, MAX_CREDS);

    for (int i = 0; i < count; i++) {
        if (strcmp(buf[i].host, host) == 0) {
            for (int j = i; j < count - 1; j++) {
                buf[j] = buf[j + 1];
            }
            return save_all(buf, count - 1);
        }
    }

    return -1;
}
