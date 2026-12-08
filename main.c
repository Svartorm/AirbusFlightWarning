/*******************************
 **** Flight Warning System ****
 *******************************/

/*---- Imports  --------------------------------------------------------------*/
#include "src/confirmation.h"
#include "src/decodage.h"
#include "src/fws.h"
#include <stdio.h>

/*---- Defines  --------------------------------------------------------------*/
/*---- Types/Structs ---------------------------------------------------------*/
/*---- Globals----------------------------------------------------------------*/ 

// Global struct 

/*---- Functions -------------------------------------------------------------*/
int main(void)
{
    /* Starts */

    // Check for an active FWS
    // Becomes active if there is not one 
    // Becomes passive else 
    int fws_type = check_active_fw();


    // Init the confirmation checks 
    confirmation_t conf;
    confirmation_init(&conf);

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

        /* Decode the message */
        message_t msg;
        err = decode_mesage(trame, &msg);
        if (err)
        {
            fprintf(stderr, "Error: decoding error");
            return 1;
        }
        
        /* Confirm the message recieved */
        err = confirmation_check(&conf, msg.message, msg.equimement, msg.type);
        if (err) 
        {
            fprintf(stderr, "Error: confirmation_check");
            return 1;
        }

        // TODO : DECISION QUOI FAIRE

        // log + output 


        
    }


    /**/
    return 0;
}
/*----------------------------------------------------------------------------*/
