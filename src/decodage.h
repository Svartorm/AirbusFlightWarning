#ifndef DECODAGE_H
#define DECODAGE_H

#include "fws.h"

/**
 * Decode une trame de 32 bits dans msg.
 * Retourne 1 si un champ vaut un code d'erreur (ou msg == NULL), 0 sinon.
 */
int decode_mesage(uint32_t trame, message_t* msg);

int receive_message(uint32_t *trame);

int output_action(message_t* msg);
#endif /* DECODAGE_H */
