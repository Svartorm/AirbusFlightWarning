/*******************************
 **** Flight Warning System ****
 *******************************/

/*---- Imports  --------------------------------------------------------------*/
#include "src/fws.h"

/*---- Defines  --------------------------------------------------------------*/
/*---- Types/Structs ---------------------------------------------------------*/
/*---- Globals----------------------------------------------------------------*/ 

// Global struct 

/*---- Functions -------------------------------------------------------------*/
static void main(void)
{
    /* Starts */

    // Check for an active FWS
    // Becomes active if there is not one 
    // Becomes passive else 
    int fws_type = check_active_fw();

    /* Main loop 
     * -> read the trame
     * -> decypher it into a message_t
     * -> confirm the message 
     * -> determine signal to emit (or not)
     * -> output 
     * -> */    

    /**/
    return;
}
/*----------------------------------------------------------------------------*/
