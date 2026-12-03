/*******************************
 **** Flight Warning System ****
 *******************************/

#ifndef CONFIRMATION_H
#define CONFIRMATION_H

/*---- Imports --------------------------------------------------------------*/

#include <stdint.h>
#include "fws.h"

/*---- Defines --------------------------------------------------------------*/

#define CONF_INF 1
#define CONF_ALE 3
#define CONF_ALA 5

#define NB_EQUIPMENTS (EQ_FINFO + 1)

/*---- Types/Structs ---------------------------------------------------------*/

typedef struct
{
    uint32_t last_message[NB_EQUIPMENTS];
    int counter[NB_EQUIPMENTS];
} confirmation_t;

/*---- Functions -------------------------------------------------------------*/

void confirmation_init(confirmation_t *confirmation);

int confirmation_check(confirmation_t *confirmation, uint32_t message, int equipment, int type);

/*---- Globals----------------------------------------------------------------*/
/*----------------------------------------------------------------------------*/

#endif