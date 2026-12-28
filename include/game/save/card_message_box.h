#ifndef GAME_CARD_MESSAGE_BOX_H
#define GAME_CARD_MESSAGE_BOX_H

#include "game/save/message_box.h"

PORT_C_BEGIN
extern MessageBox CARD_MESSAGE_BOX;
void MessageBoxOpen(MessageBox *BOX, char *KEY, u8 ASKS, u8 WARNS, s16 TYPE);
PORT_C_END

#endif
