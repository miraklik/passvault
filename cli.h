#ifndef CLI_H
#define CLI_H

#include "auth.h"

int cli_run(int argc, char *argv[], const Session *session);
void cli_interactive(const Session *session);

#endif // CLI_H
