#include "auth.h"
#include "logger.h"
#include <stdio.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>

typedef struct {
    char     username[32];
    unsigned int password_hash;
    UserRole role;
} UserRecord;

static UserRecord users[] = {
    { "admin",    0,  ROLE_ADMIN    },
    { "operator", 0,  ROLE_OPERATOR },
    { "viewer",   0,  ROLE_VIEWER   },
};
static int users_count = 3;

unsigned int auth_hash(const char *str) {
    unsigned int hash = 5381;
    int c;
    while ((c = *str++))
        hash = ((hash << 5) + hash) + c;
    return hash;
}

static void init_hashes(void) {
    users[0].password_hash = auth_hash("admin123");
    users[1].password_hash = auth_hash("operator123");
    users[2].password_hash = auth_hash("viewer123");
}

static void get_password(char *buf, int size) {
    struct termios old, new;
    tcgetattr(STDIN_FILENO, &old);
    new = old;
    new.c_lflag &= ~ECHO;
    tcsetattr(STDIN_FILENO, TCSANOW, &new);

    fgets(buf, size, stdin);
    buf[strcspn(buf, "\n")] = '\0';

    tcsetattr(STDIN_FILENO, TCSANOW, &old);
    printf("\n");
}

int auth_login(Session *session) {
    init_hashes();

    char username[32];
    char password[64];
    int  attempts = 0;

    printf("Username: ");
    fgets(username, sizeof(username), stdin);
    username[strcspn(username, "\n")] = '\0';

    UserRecord *found = NULL;
    for (int i = 0; i < users_count; i++) {
        if (strcmp(users[i].username, username) == 0) {
            found = &users[i];
            break;
        }
    }

    if (!found) {
        log_event(LOG_WARNING, username, "login failed — unknown user");
        printf("Access denied.\n");
        return 0;
    }

    while (attempts < 3) {
        printf("Password: ");
        get_password(password, sizeof(password));

        if (auth_hash(password) == found->password_hash) {
            strncpy(session->username, username, sizeof(session->username));
            session->role = found->role;
            log_event(LOG_INFO, username, "login successful");
            return 1;
        }

        attempts++;
        log_event(LOG_WARNING, username, "wrong password attempt");
        printf("Wrong password. Attempts left: %d\n", 3 - attempts);
    }

    log_event(LOG_ERROR, username, "login blocked — 3 failed attempts");
    printf("Access denied.\n");
    return 0;
}

int auth_check(const Session *session, UserRole required) {
    if (session->role >= required)
        return 1;

    log_event(LOG_WARNING, session->username, "access denied — insufficient role");
    return 0;
}
