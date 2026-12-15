/*******************************
 **** Flight Warning System ****
 *******************************/

#ifndef FWS_H
#define FWS_H

/*---- Imports  --------------------------------------------------------------*/
#include <stddef.h>
#include <stdint.h>

/*---- Defines  --------------------------------------------------------------*/
#define FWS_ACTIVE   0
#define FWS_PASSIVE  1
#define FWS_DEAD     2

//catégorie message (REQ 002-006)
#define MSG_ERR 0b00
#define MSG_INF 0b01
#define MSG_ALE 0b10
#define MSG_ALA 0b11

//type équipement
#define EQ_ENG      1
#define EQ_HYD      2
#define EQ_PRES     3
#define EQ_LOAD     4
#define EQ_CAB      5
#define EQ_LG       6
#define EQ_FINFO    7

#define EQ_BUS_ERR  0

//type action
#define AQ_SON  0b001
#define AQ_LUM  0b010
#define AQ_TEXT 0b100
//combinaisons possibles : AQ_SON | AQ_LUM, AQ_SON | AQ_TEXT, ...

#define AQ_ERR  0b000


/*---- Types/Structs ---------------------------------------------------------*/
typedef struct fws_s 
{
    unsigned int number;
    int status;
} fws_t;

typedef struct message_s
{
    uint8_t equimement;
    uint8_t action;
    uint8_t type;
    uint8_t message[4]; // 3 caracteres ASCII + '\0'
} message_t;

/*---- Functions -------------------------------------------------------------*/

/**
 * Check if a flight warning system is already existing.
 * If yes -> become passive 
 * if no -> become active 
 */
int check_active_fw();

/*---- Globals----------------------------------------------------------------*/
/*----------------------------------------------------------------------------*/

#endif /* FWS_H */
