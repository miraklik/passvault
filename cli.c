#include "cli.h"
#include "storage.h"
#include "logger.h"
#include "auth.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

static const char *get_flag(int argc, char *argv[], const char *flag) {
    for (int i = 1; i < argc - 1; i++) {
        if (strcmp(argv[i], flag) == 0) {
            if (argv[i + 1] != NULL && argv[i + 1][0] != '-') {
                return argv[i + 1];
            }
        }
    }
    return NULL;
}

static int has_flag(int argc, char *argv[], const char *flag) {
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], flag) == 0) {
            return 1;
        }
    }
    return 0;
}

static void trim_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len-1] == '\n') {
        str[len-1] = '\0';
    }
}

static void cmd_add(int argc, char *argv[], const Session *session) {
    if (!auth_check(session, ROLE_OPERATOR)) {
        printf("Permission denied.\n");
        return;
    }

    const char *host     = get_flag(argc, argv, "--host");
    const char *login    = get_flag(argc, argv, "--login");
    const char *password = get_flag(argc, argv, "--password");

    if (!host || !login || !password) {
        printf("Usage: add --host <host> --login <login> --password <pass>\n");
        return;
    }

    Credential cred;
    memset(&cred, 0, sizeof(Credential));
    strncpy(cred.host, host, sizeof(cred.host) - 1);
    strncpy(cred.login, login, sizeof(cred.login) - 1);
    strncpy(cred.password, password, sizeof(cred.password) - 1);
    cred.access_level = session->role;

    if (storage_add(&cred) == 0) {
        printf("Credential added.\n");
        log_event(LOG_INFO, session->username, "add credential");
    } else {
        printf("Error: failed to save.\n");
        log_event(LOG_ERROR, session->username, "add credential failed");
    }
}

static void cmd_get(int argc, char *argv[], const Session *session) {
    if (!auth_check(session, ROLE_OPERATOR)) {
        printf("Permission denied.\n");
        return;
    }

    const char *host = get_flag(argc, argv, "--host");
    if (!host) {
        printf("Usage: get --host <host>\n");
        return;
    }

    Credential cred;
    if (storage_get(host, &cred) == 0) {
        printf("Host:     %s\n", cred.host);
        printf("Login:    %s\n", cred.login);
        printf("Password: %s\n", cred.password);
        log_event(LOG_INFO, session->username, "get credential");
    } else {
        printf("Not found: %s\n", host);
    }
}

static void cmd_list(int argc, char *argv[], const Session *session) {
    int show_passwords = has_flag(argc, argv, "--show") && session->role == ROLE_ADMIN;
    int hide_passwords = !show_passwords && (session->role == ROLE_VIEWER);
    storage_list(hide_passwords);
    log_event(LOG_INFO, session->username, "list credentials");
}

static void cmd_delete(int argc, char *argv[], const Session *session) {
    if (!auth_check(session, ROLE_ADMIN)) {
        printf("Permission denied. Admin only.\n");
        return;
    }

    const char *host = get_flag(argc, argv, "--host");
    if (!host) {
        printf("Usage: delete --host <host>\n");
        return;
    }

    const char *confirm = get_flag(argc, argv, "--force");
    if (!confirm) {
        printf("Are you sure? Use --force to confirm.\n");
        return;
    }

    if (storage_delete(host) == 0) {
        printf("Deleted: %s\n", host);
        log_event(LOG_WARNING, session->username, "delete credential");
    } else {
        printf("Not found: %s\n", host);
    }
}

static void cmd_log(int argc, char *argv[], const Session *session) {
    if (!auth_check(session, ROLE_ADMIN)) {
        printf("Permission denied. Admin only.\n");
        return;
    }

    FILE *f = fopen("data/audit.log", "r");
    if (!f) {
        printf("Log file not found.\n");
        return;
    }

    int lines = 0;
    const char *n_flag = get_flag(argc, argv, "-n");
    int max_lines = n_flag ? atoi(n_flag) : 0;

    if (max_lines > 0) {
        char **buffer = malloc(max_lines * sizeof(char*));
        for (int i = 0; i < max_lines; i++) {
            buffer[i] = malloc(256);
        }

        int index = 0;
        char line[256];
        while (fgets(line, sizeof(line), f)) {
            strncpy(buffer[index % max_lines], line, 255);
            buffer[index % max_lines][255] = '\0';
            index++;
        }

        int start = index > max_lines ? index % max_lines : 0;
        int count = index > max_lines ? max_lines : index;

        for (int i = 0; i < count; i++) {
            printf("%s", buffer[(start + i) % max_lines]);
        }

        for (int i = 0; i < max_lines; i++) {
            free(buffer[i]);
        }
        free(buffer);
    } else {
        char line[256];
        while (fgets(line, sizeof(line), f)) {
            printf("%s", line);
        }
    }

    fclose(f);
}

int cli_run(int argc, char *argv[], const Session *session) {
    if (argc < 2) return -1;

    const char *cmd = argv[1];

    if (strcmp(cmd, "add") == 0) cmd_add(argc, argv, session);
    else if (strcmp(cmd, "get") == 0) cmd_get(argc, argv, session);
    else if (strcmp(cmd, "list") == 0) cmd_list(argc, argv, session);
    else if (strcmp(cmd, "delete") == 0) cmd_delete(argc, argv, session);
    else if (strcmp(cmd, "log") == 0) cmd_log(argc, argv, session);
    else {
        printf("Unknown command: %s\n", cmd);
        printf("Commands: add, get, list, delete, log\n");
        return -1;
    }

    return 0;
}

void cli_interactive(const Session *session) {
    char input[256];
    printf("Welcome, %s. Type 'help' for commands.\n\n", session->username);

    while (1) {
        printf("> ");
        if (!fgets(input, sizeof(input), stdin)) break;
        trim_newline(input);

        if (strcmp(input, "exit") == 0 || strcmp(input, "quit") == 0) break;

        if (strcmp(input, "help") == 0) {
            printf("Commands:\n");
            printf("  add    --host <h> --login <l> --password <p>\n");
            printf("  get    --host <h>\n");
            printf("  list   [--show]\n");
            printf("  delete --host <h> --force\n");
            printf("  log    [-n <lines>]\n");
            printf("  exit, quit\n");
            printf("  help\n");
            continue;
        }

        if (strlen(input) == 0) continue;

        char *fake_argv[16];
        int fake_argc = 0;
        char *token = strtok(input, " ");

        fake_argv[fake_argc++] = "passvault";

        while (token && fake_argc < 16) {
            fake_argv[fake_argc++] = token;
            token = strtok(NULL, " ");
        }

        cli_run(fake_argc, fake_argv, session);
    }

    printf("Bye.\n");
}
