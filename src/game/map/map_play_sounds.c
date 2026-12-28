#include "m2c/m2c_prelude.h"
#include "game/sound/ambience_reach.h"
#include "game/map/map_literals.h"
#include "game/proto/sound_manager.h"
#include "game/map/map_record.h"
#pragma force_active off

typedef Rec80146F2C Snd;

// starts the sounds that belong to a map, or fades them out without a NAME. the ones with a place get louder near it
void MapPlaySounds(void *OBJECT, char *NAME) {
  Obj8037554C *MAP = OBJECT;
  Snd *ROWS[10];
  f32 UNIT;
  s32 COUNT;
  Snd **NEXT;
  s32 i;
  Snd *ROW;
  f32 X;
  f32 Y;
  f32 Z;

  UNIT = lbl_80375130;
  if (NAME == 0) {
    ENVStopAll(0xFA);
    MAP->CHANNELS[0] = -1;
    MAP->CHANNELS[1] = -1;
    MAP->CHANNELS[2] = -1;
    MAP->CHANNELS[3] = -1;
    MAP->CHANNELS[4] = -1;
    MAP->CHANNELS[5] = -1;
    MAP->CHANNELS[6] = -1;
    MAP->CHANNELS[7] = -1;
    return;
  }
  COUNT = SoundGetMapSounds(NAME, (Rec80146F2C **)ROWS);
  NEXT = ROWS;
  for (i = 0; i < COUNT; NEXT++, i++) {
    Z = Y = X = lbl_803771F4;
    ROW = *NEXT;
    switch (MAP->MODE) {
    case MAP_FIELD:
      X = (ROW->x + 0.5f) * UNIT;
      Y = (ROW->y + 0.5f) * UNIT;
      Z = ROW->z * UNIT;
      break;
    case MAP_BATTLE:
      X = ROW->x * UNIT;
      Y = ROW->z * UNIT;
      Z = ROW->y * UNIT;
      break;
    }
    switch (ROW->HAS_PLACE) {
    case 0:
      MAP->CHANNELS[i] = ENVPlay(PORT_BPTR(char, ROW->SOUND), ROW->LEVEL, 1);
      break;
    case 1:
      MAP->CHANNELS[i] = ENVPlayAt(PORT_BPTR(char, ROW->SOUND), ROW->LEVEL, 1, X, Y, Z);
      break;
    }
  }
}
