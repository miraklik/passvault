#include "logger.h"
#include <stdio.h>
#include <time.h>
#include <string.h>

static FILE *log_file = NULL;

void log_init(const char *filepath) {
  log_file = fopen(filepath, "a");
  if (!log_file) {
    fprintf(stderr, "Failed to open file: %s\n", filepath);
  }
}

void log_close() {
  if(log_file) {
    fclose(log_file);
    log_file = NULL;
  }
}

void log_event(LogLevel level, const char *user, const char *action) {
  if (!log_file) return;

  time_t now = time(NULL);
  struct tm *t = localtime(&now);

  char timestamp[32];
  strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", t);

  const char *level_str;
  switch (level) {
      case LOG_INFO:    level_str = "INFO ";   break;
      case LOG_WARNING: level_str = "WARN ";   break;
      case LOG_ERROR:   level_str = "ERROR";   break;
      default:          level_str = "?????";   break;
    }

  fprintf(log_file, "[%s] [%s] user=%-16s action=%s\n",
            timestamp, level_str, user, action);

  fflush(log_file);
}
