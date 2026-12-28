#ifndef GAME_PLACE_NAME_TO_HIDE_H
#define GAME_PLACE_NAME_TO_HIDE_H

// which message has to go, -1 for all of them, and the ticks it has for that
typedef struct {
  s8 ID;
  s32 FADE_OUT;
} S80376530;

PORT_C_BEGIN
extern S80376530 PLACE_NAME_TO_HIDE;
PORT_C_END

#endif
