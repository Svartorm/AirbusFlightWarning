/*******************************
 **** Flight Warning System ****
 *******************************/

/*---- Imports  --------------------------------------------------------------*/
#include "src/confirmation.h"
#include "src/decodage.h"
#include "src/fws.h"
#include "src/logger.h"
#include <stdio.h>

/*---- Defines  --------------------------------------------------------------*/
/*---- Types/Structs ---------------------------------------------------------*/
/*---- Globals----------------------------------------------------------------*/ 
/*---- Functions -------------------------------------------------------------*/
int main(void)
{
    /* Starts */
    fws_t fws;

    // Check for an active FWS
    // Becomes active if there is not one 
    // Becomes passive else 
    fws.status = check_active_fw();
    fws.number = fws.status == FWS_ACTIVE ? 1 : 2;

    // Init the confirmation checks 
    confirmation_t conf;
    confirmation_init(&conf);

    // Init the logger 
    FILE* log = logger_open(fws.number);

    // Log FWS type 
    logger_write_role(log, fws.number, fws.status);

    /* Main loop 
     * -> read the trame
     * -> decypher it into a message_t
     * -> confirm the message 
     * -> determine signal to emit (or not)
     * -> output 
     * -> */    
    while(1)
    {
        /* Read Trame from stdin */
        uint32_t trame;
        int err = receive_message(&trame);
        if (err)
        {
            fprintf(stderr, "Error: invalid input");
            return 1;
        }
        
        /* Check for errors */
        err = confirmation_error(&conf, trame);
        if (err)
        {
            /* Error detected:
             * -> If active consider itself dead 
             * -> if passive become active
             */
            if (fws.status == FWS_ACTIVE)
            {
                logger_write_end(log);
                return 1;
            }
            else /*(fws.status == FWS_PASSIVE)*/
            {
                fws.status = FWS_ACTIVE;
                logger_write_role(log, fws.number, fws.status);
                continue;
            }
        }

        /* Got a proper msg -> Reset the error counter 
         * -> Log it first 
         */
        logger_write_error(log, 67676767); //TODO: needs the error count 
        confirmation_reset_error(&conf);

        /* Decode the message */
        message_t msg;
        err = decode_mesage(trame, &msg);
        if (err)
        {
            fprintf(stderr, "Error: decoding error");
            return 1;
        }

        /* Log the msg */
        logger_write_trace(log, &msg);
        
        /* Confirm the message recieved */
        int no_output = confirmation_check(&conf, msg.message, msg.equimement, msg.type);
        if (no_output) 
        {
           continue;
        }
        
        /* If FWS is active
         *  -> output the result
         *  -> log it 
         */
        if (fws.status == FWS_ACTIVE)
        {
            output_action(&msg);
            logger_write_action(log, &msg);
        }


        /* End of the loop */
    }

    /**/
    return 0;
}
/*----------------------------------------------------------------------------*/
