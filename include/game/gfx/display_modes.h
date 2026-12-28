// the two picture modes of the television the console is connected to (GXRenderModeObj), out of the tables at 0x802A23A0 to
// 0x802A2490: the usual one, and the better one the player can pick, progressive or with 60 hz. DisplayInit chooses them
#ifndef GAME_DISPLAY_MODES_H
#define GAME_DISPLAY_MODES_H
PORT_C_BEGIN
extern void *DISPLAY_USUAL_MODE;
extern void *DISPLAY_BETTER_MODE;
PORT_C_END
#endif
