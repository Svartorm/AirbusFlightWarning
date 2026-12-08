//This file and the functions it contains are going to receive the trams
//And sort them into their content
#include <stdio.h>

#include "fws.h"
#include "decodage.h"

#define EQUIP_SHIFT   29
#define EQUIP_MASK    0x7u
#define ACTION_SHIFT  26
#define ACTION_MASK   0x7u
#define TYPE_SHIFT    24
#define TYPE_MASK     0x3u
#define BYTE_MASK     0xFFu

int receive_message(uint32_t *trame)
{
    uint32_t value = 0;
    int count = 0;
    int invalid = 0;
    int c;

    if (trame == NULL)
        return 1;

    while ((c = getchar()) != '\n' && c != EOF)
    {
        if ((c != '0' && c != '1') || count >= 32)
        {
            invalid = 1;
            continue;
        }

        value = (value << 1) | (c - '0');
        count++;
    }

    if (ferror(stdin))
        return -1;

    if (c == EOF && count == 0 && !invalid)
        return -1;

    if (invalid || count != 32)
        return 1;

    *trame = value;

    return 0;
}



//fills out the message_t passed as argument.
//returns 1 if error, 0 else
//output of message will be EQ_RESET for the special 1111111111 message
int decode_mesage(uint32_t trame, message_t* msg)
{
    if (msg == NULL)
        return 1;

    //application des masks pour isoler les parties importantes des trames
    //(on decale d'abord, puis on masque : le resultat tient dans un uint8_t)
    uint8_t equip  = (trame >> EQUIP_SHIFT)  & EQUIP_MASK;
    uint8_t action = (trame >> ACTION_SHIFT) & ACTION_MASK;
    uint8_t type   = (trame >> TYPE_SHIFT)   & TYPE_MASK;

    if (trame == 0xFFFFFFFF) {
        type = EQ_RESET;
    }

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

int output_action(message_t* msg) {

    printf("ACTION-");

    //equipement
    switch (msg -> equimement)
    {
    case EQ_BUS_ERR:
        printf("BUS_ERR-");
        break;
    case EQ_ENG:
        printf("ENG-");
        break;
    case EQ_HYD:
        printf("HYD-");
        break;
    case EQ_PRES:
        printf("PRES-");
        break;
    case EQ_LOAD:
        printf("LOAD-");
        break;
    case EQ_CAB:
        printf("CAB-");
        break;
    case EQ_LG:
        printf("LG-");
        break;
    case EQ_FINFO:
        printf("FINFO-");
        break;
    default:
        printf("UNKNOWN-");
        break;
    }
    //action
    switch (msg -> action)
    {
    case AQ_ERR:
        printf("ERR-");
        break;
    case AQ_SON:
        printf("SON-");
        break;
    case AQ_LUM:
        printf("LUM-");
        break;
    case AQ_TEXT:
        printf("TEXT-");
        break;
    case AQ_SON | AQ_LUM:
        printf("SON & LUM-");
        break;
    case AQ_SON | AQ_TEXT:
        printf("SON & TEXT-");
        break;
    case AQ_LUM | AQ_TEXT:
        printf("LUM & TEXT-");
        break;
    case AQ_SON | AQ_LUM | AQ_TEXT:
        printf("SON & LUM & TEXT-");
        break;
    default:
        printf("UNKNOWN-");
        break;
    }

    //type
    switch (msg -> type)
    {
    case MSG_ERR:
        printf("ERR- %s \n", msg->message);
        return 1;
    case MSG_INF:
        printf("INF-");
        break;
    case MSG_ALE:
        printf("ALE-");
        break;
    case MSG_ALA:
        printf("ALA-");
        break;
    default:
        printf("UNKNOWN-");
        break;
    }

    //msg
    printf("%s\n", msg->message);

    return 0;
}
