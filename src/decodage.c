//This file and the functions it contains are going to receive the trams
//And sort them into their content
#include "fws.h"
#include "decodage.h"

/*
 * Layout d'une trame (32 bits, cf Annexe / REQ 002-007) :
 *   bits 31-29 : equipement      (3 bits)
 *   bits 28-26 : action (sortie) (3 bits)
 *   bits 25-24 : type de message (2 bits)
 *   bits 23-0  : message ASCII   (24 bits = 3 caracteres)
 */
#define EQUIP_SHIFT   29
#define EQUIP_MASK    0x7u
#define ACTION_SHIFT  26
#define ACTION_MASK   0x7u
#define TYPE_SHIFT    24
#define TYPE_MASK     0x3u
#define BYTE_MASK     0xFFu

//fills out the message_t passed as argument.
//returns 1 if error, 0 else
int decode_mesage(uint32_t trame, message_t* msg)
{
    if (msg == NULL)
        return 1;

    //application des masks pour isoler les parties importantes des trames
    //(on decale d'abord, puis on masque : le resultat tient dans un uint8_t)
    uint8_t equip  = (trame >> EQUIP_SHIFT)  & EQUIP_MASK;
    uint8_t action = (trame >> ACTION_SHIFT) & ACTION_MASK;
    uint8_t type   = (trame >> TYPE_SHIFT)   & TYPE_MASK;

    //Sur 3 bits, toutes les valeurs 1..7 sont des equipements valides
    //(ENG, HYD, PRES, LOAD, CAB, LG, FINFO), 0 = erreur de bus (REQ 002-004)
    msg->equimement = equip;

    //L'action est un champ de bits : SON=001, LUM=010, TEXT=100,
    //toutes les combinaisons sont valides (REQ 002-005), 000 = erreur
    msg->action = action;

    //00 = erreur, 01 = INF, 10 = ALE, 11 = ALA (REQ 002-006)
    msg->type = type;

    //24 bits de message -> 3 caracteres ASCII, octet de poids fort en premier
    //Exemple : 01001000 01101001 00100001 -> "Hi!"
    msg->message[0] = (trame >> 16) & BYTE_MASK;
    msg->message[1] = (trame >> 8)  & BYTE_MASK;
    msg->message[2] = trame         & BYTE_MASK;
    msg->message[3] = '\0';

    if (equip == EQ_BUS_ERR || action == AQ_ERR || type == MSG_ERR)
        return 1;

    return 0;
}
