/*******************************
 **** Flight Warning System ****
 *******************************/

/*---- Imports  --------------------------------------------------------------*/
#include "src/confirmation.h"
#include "src/decodage.h"
#include "src/fws.h"
#include "src/logger.h"
#include <stdint.h>
#include <stdio.h>

/*---- Defines  --------------------------------------------------------------*/
#define NB_FW        2
#define RESET_FRAME  0xFFFFFFFFu   // REQ 005-007
#define BUS_ERR_MASK 0xFF000000u   // REQ 004-002 : 8 first bits at 0

/*---- Types/Structs ---------------------------------------------------------*/

/* One Flight Warning instance. FW1 and FW2 run in the same process and see
 * exactly the same frames (REQ 005-001). */
typedef struct
{
    unsigned number;        // 1 or 2
    int role;               // FWS_ACTIVE, FWS_PASSIVE or FWS_DEAD
    FILE *log;              // LOG_FW<number>.txt (REQ 005-006)
    confirmation_t conf;    // own confirmation state
} fw_t;

/*---- Functions -------------------------------------------------------------*/

static fw_t *find_role(fw_t fws[NB_FW], int role)
{
    for (int i = 0; i < NB_FW; i++)
        if (fws[i].role == role)
            return &fws[i];
    return NULL;
}

static void close_logs(fw_t fws[NB_FW])
{
    for (int i = 0; i < NB_FW; i++)
    {
        if (fws[i].log != NULL)
            fclose(fws[i].log);
        fws[i].log = NULL;
    }
}

/* REQ 004-004 : last line, then the FW never writes again. */
static void fw_shutdown(fw_t *fw)
{
    logger_write_end(fw->log);
    fclose(fw->log);
    fw->log = NULL;
    fw->role = FWS_DEAD;
}

/**
 * Bus error frame (REQ 004-002 to 004-005, 005-004, 005-005).
 * Only the active FW counts the errors. On the tenth one it stops and the
 * passive FW takes over, starting with a fresh counter.
 * Returns 1 when no FW is left alive, 0 otherwise.
 */
static int handle_bus_error(fw_t fws[NB_FW], uint32_t trame)
{
    fw_t *active = find_role(fws, FWS_ACTIVE);
    int confirmed = confirmation_error(&active->conf, trame);

    logger_write_error(active->log, (unsigned)active->conf.error_counter);
    if (!confirmed)
        return 0;

    fw_shutdown(active);

    fw_t *passive = find_role(fws, FWS_PASSIVE);
    if (passive == NULL)
        return 1;

    passive->role = FWS_ACTIVE;
    logger_write_role(passive->log, passive->number, FWS_ACTIVE);
    return 0;
}

/**
 * Reset command (REQ 005-007) : the active FW restarts its error count,
 * the passive FW only writes it in its log.
 */
static void handle_reset(fw_t fws[NB_FW])
{
    fw_t *active = find_role(fws, FWS_ACTIVE);
    fw_t *passive = find_role(fws, FWS_PASSIVE);

    confirmation_reset_error(&active->conf);
    if (passive != NULL)
        logger_write_reinit(passive->log);
}

/**
 * Valid frame : every living FW traces it (REQ 002-008), only the active
 * one writes the ACTION line and outputs it once confirmed
 * (REQ 003-001 to 003-003, 004-001, 005-003).
 */
static void handle_message(fw_t fws[NB_FW], uint32_t trame, message_t *msg)
{
    for (int i = 0; i < NB_FW; i++)
    {
        fw_t *fw = &fws[i];
        if (fw->role == FWS_DEAD)
            continue;

        logger_write_trace(fw->log, msg);

        int confirmed = confirmation_check(&fw->conf, trame,
                                           msg->equimement, msg->type);
        if (confirmed && fw->role == FWS_ACTIVE)
        {
            logger_write_action(fw->log, msg);
            output_action(msg);
        }
    }
}

int main(void)
{
    /* Start : FW1 is active, FW2 is passive (REQ 005-002) */
    fw_t fws[NB_FW];
    for (int i = 0; i < NB_FW; i++)
    {
        fws[i].number = (unsigned)(i + 1);
        fws[i].role = (i == 0) ? FWS_ACTIVE : FWS_PASSIVE;
        fws[i].log = NULL;
        confirmation_init(&fws[i].conf);
    }

    for (int i = 0; i < NB_FW; i++)
    {
        fws[i].log = logger_open(fws[i].number);
        if (fws[i].log == NULL)
        {
            fprintf(stderr, "Error: cannot open the log of FW%u\n",
                    fws[i].number);
            close_logs(fws);
            return 1;
        }
        logger_write_role(fws[i].log, fws[i].number, fws[i].role);
    }

    /* Main loop : read -> special frames -> decode -> confirm -> log/output */
    int status = 0;
    while (1)
    {
        uint32_t trame;
        int err = receive_message(&trame);
        if (err < 0)            // end of input
            break;
        if (err > 0)
        {
            fprintf(stderr, "Error: invalid input\n");
            status = 1;
            break;
        }

        if (trame == RESET_FRAME)
        {
            handle_reset(fws);
            continue;
        }

        if ((trame & BUS_ERR_MASK) == 0)
        {
            if (handle_bus_error(fws, trame))
                break;          // both FW are down (REQ 005-005)
            continue;
        }

        message_t msg;
        if (decode_mesage(trame, &msg))
        {
            fprintf(stderr, "Warning: frame with an error code ignored\n");
            continue;
        }

        handle_message(fws, trame, &msg);
    }

    close_logs(fws);
    return status;
}
/*----------------------------------------------------------------------------*/
