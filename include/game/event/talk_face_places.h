#ifndef GAME_TALK_FACE_PLACES_H
#define GAME_TALK_FACE_PLACES_H

// 0x40-byte table at 0x8031C720, 6-byte entries (screen x, screen y, flags), 10 used
typedef struct Slot8031C720 {
  s16 X;
  s16 Y;
  u16 FLAGS;
} Slot8031C720;

PORT_C_BEGIN
extern Slot8031C720 TALK_FACE_PLACES[10];
PORT_C_END
#endif
