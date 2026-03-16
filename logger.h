#ifndef LOGGER_H
#define LOGGER_H

typedef enum {
    LOG_INFO,
    LOG_WARNING,
    LOG_ERROR
} LogLevel;

void log_event(LogLevel level, const char *user, const char *action);
void log_init(const char *filepath);
void log_close(void);

#endif // LOGGER_H
