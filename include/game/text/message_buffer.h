#ifndef GAME_MESSAGE_BUFFER_H
#define GAME_MESSAGE_BUFFER_H

PORT_C_BEGIN
// messages with something put in stand here one after the other, and where the next one goes. it starts over when it is full,
// so such a text only lasts for a while
#define MESSAGE_BUFFER 0x200
extern char lbl_802B8FF0[MESSAGE_BUFFER];
extern char *lbl_80375048;
PORT_C_END

#endif
