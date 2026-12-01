//This file and the functions it contains are going to receive the trams
//And sort them into their content
#include "fws.h"
#include "decodage.h"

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

    msg->equimement = equip;

    msg->action = action;

    msg->type = type;

    msg->message[0] = (trame >> 16) & BYTE_MASK;
    msg->message[1] = (trame >> 8)  & BYTE_MASK;
    msg->message[2] = trame         & BYTE_MASK;
    msg->message[3] = '\0';

    if (equip == EQ_BUS_ERR || action == AQ_ERR || type == MSG_ERR)
        return 1;

    return 0;
}
