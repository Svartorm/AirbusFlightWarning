/*******************************
 **** Flight Warning System ****
 *******************************/

/*---- Imports --------------------------------------------------------------*/

#include "confirmation.h"

/*---- Defines --------------------------------------------------------------*/
/*---- Types/Structs ---------------------------------------------------------*/
/*---- Functions -------------------------------------------------------------*/

void confirmation_init(confirmation_t *confirmation)
{
    for (int i = 0; i < NB_EQUIPMENTS; i++)
    {
        confirmation->last_message[i] = 0;
        confirmation->counter[i] = 0;
    }
    
    confirmation->error_counter = 0;
}

int confirmation_check(confirmation_t *confirmation,
                       uint32_t message,
                       int equipment,
                       int type)
{
    int threshold;

    if (equipment < EQ_ENG || equipment >= NB_EQUIPMENTS)
        return 0;

    switch (type)
    {
        case MSG_INF:
            threshold = CONF_INF;
            break;

        case MSG_ALE:
            threshold = CONF_ALE;
            break;

        case MSG_ALA:
            threshold = CONF_ALA;
            break;

        default:
            return 0;
    }

    if (confirmation->last_message[equipment] == message)
    {
        confirmation->counter[equipment]++;
    }
    else
    {
        confirmation->last_message[equipment] = message;
        confirmation->counter[equipment] = 1;
    }

    if (confirmation->counter[equipment] >= threshold)
    {
        confirmation->counter[equipment] = 0;
        return 1;
    }

    return 0;
}

int confirmation_error(confirmation_t *confirmation,
                       uint32_t message)
{
    if ((message >> 24) != 0)
        return 0;

    if (confirmation->error_counter < CONF_ERR)
    {
        confirmation->error_counter++;

        if (confirmation->error_counter == CONF_ERR)
            return 1;
    }

    return 0;
}

void confirmation_reset_error(confirmation_t *confirmation)
{
    confirmation->error_counter = 0;
}

/*---- Globals----------------------------------------------------------------*/
/*----------------------------------------------------------------------------*/