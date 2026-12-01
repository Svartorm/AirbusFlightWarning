/*******************************
 * Init.c - Start of FWS       *
 *******************************/

/*---- Imports  --------------------------------------------------------------*/
#include "fws.h"
#include <stdio.h>

/*---- Defines  --------------------------------------------------------------*/
/*---- Types/Structs ---------------------------------------------------------*/
/*---- Globals----------------------------------------------------------------*/
/*---- Functions -------------------------------------------------------------*/

/**
 * Check if a flight warning system is already existing.
 * If yes -> becomes passive fws 
 * if no -> becomes active fws
 */
int check_active_fw()
{
    /* Try to open the active fws file */
    FILE* fd_log = fopen("logs/fws_active.log", "r");
    if (fd_log != NULL)
    {
        fclose(fd_log);
        return FWS_PASSIVE;
    }

    return FWS_ACTIVE;
}


/*----------------------------------------------------------------------------*/
