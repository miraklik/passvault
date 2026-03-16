#ifndef AUTH_H
#define AUTH_H

typedef enum {
    ROLE_VIEWER = 0,
    ROLE_ADMIN = 1,
    ROLE_OPERATOR = 2,
} UserRole;

typedef struct {
    char     username[32];
    UserRole role;
} Session;

int auth_login(Session *session);
int auth_check(const Session *session, UserRole required);
unsigned int auth_hash(const char *str);

#endif // AUTH_H
