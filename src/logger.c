#include "logger.h"

FILE *logger_open(unsigned fw_number)
{
    switch (fw_number)
    {
        case 1:
            return fopen("logs/LOG_FW1.txt", "w");
        case 2:
            return fopen("logs/LOG_FW2.txt", "w");
        default:
            return NULL;
    }
}

int logger_write_role(FILE *log, unsigned fw_number, int role)
{
    if (log == NULL)
        return -1;

    switch (role)
    {
        case FWS_ACTIVE:
            return fprintf(log, "FW%u - ACTIVE\n", fw_number);
        case FWS_PASSIVE:
            return fprintf(log, "FW%u - PASSIVE\n", fw_number);
        default:
            return -1;
    }
}

static int logger_write_message(FILE *log, const char *prefix,
                                const message_t *message)
{
    static const char *const equipments[] = {
        NULL, "ENG", "HYD", "PRES", "LOAD", "CAB", "LG", "FINFO"
    };
    static const char *const actions[] = {
        NULL, "SON", "LUM", "SON & LUM",
        "TEXT", "SON & TEXT", "LUM & TEXT", "SON & LUM & TEXT"
    };
    static const char *const types[] = {
        NULL, "INF", "ALE", "ALA"
    };

    if (log == NULL || message == NULL)
        return -1;

    if (message->equimement == EQ_BUS_ERR || message->equimement > EQ_FINFO ||
        message->action == AQ_ERR || message->action > (AQ_SON | AQ_LUM | AQ_TEXT) ||
        message->type == MSG_ERR || message->type > MSG_ALA)
        return -1;

    return fprintf(log, "%s - %s - %s - %s - %.3s\n",
                   prefix,
                   equipments[message->equimement],
                   actions[message->action],
                   types[message->type],
                   (const char *)message->message);
}

int logger_write_trace(FILE *log, const message_t *message)
{
    return logger_write_message(log, "TRACE", message);
}

int logger_write_action(FILE *log, const message_t *message)
{
    return logger_write_message(log, "ACTION", message);
}

int logger_write_error(FILE *log, unsigned error_count)
{
    if (log == NULL)
        return -1;

    return fprintf(log, "ERR - NUM D'ERREUR = %u\n", error_count);
}

int logger_write_end(FILE *log)
{
    if (log == NULL)
        return -1;

    return fputs("END OF ACTIVTIES - BYE BYE\n", log);
}

int logger_write_reinit(FILE *log)
{
    if (log == NULL)
        return -1;

    return fputs("REINIT DEMANDEE au FW ACTIF\n", log);
}