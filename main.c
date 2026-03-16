#include "auth.h"
#include "cli.h"
#include "logger.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    log_init("data/audit.log");

    Session session;
    if (!auth_login(&session)) {
        fprintf(stderr, "Authentication failed. Exiting.\n");
        log_close();
        return 1;
    }

    printf("\n=== PassVault ===\n");
    printf("Logged in as: %s\n\n", session.username);

    if (argc > 1) {
        int result = cli_run(argc, argv, &session);
        if (result == -1) {
            fprintf(stderr, "Unknown command: %s\n", argv[1]);
            fprintf(stderr, "Commands: add, get, list, delete, log\n");
            log_close();
            return 1;
        }
        log_close();
        return 0;
    }

    cli_interactive(&session);

    log_event(LOG_INFO, session.username, "session closed");
    log_close();

    return 0;
}
