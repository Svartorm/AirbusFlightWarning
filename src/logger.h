#ifndef LOGGER_H
#define LOGGER_H

#include <stdio.h>
#include "fws.h"

FILE *logger_open(unsigned fw_number);
int logger_write_role(FILE *log, unsigned fw_number, int role);
int logger_write_trace(FILE *log, const message_t *message);
int logger_write_action(FILE *log, const message_t *message);
int logger_write_error(FILE *log, unsigned error_count);
int logger_write_end(FILE *log);
int logger_write_reinit(FILE *log);

#endif
