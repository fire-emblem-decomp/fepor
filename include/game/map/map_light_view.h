// the record the MapLightUpdate family reads and writes (address-based name, moved from the private view in map_light_quake.c as it was)
#ifndef GAME_MAP_LIGHT_VIEW_H
#define GAME_MAP_LIGHT_VIEW_H
typedef struct Rec8018EB38 {
  u8 pad[0x30];
  s32 cur;
  s32 from;
  s32 to;
  s32 t;
  s32 len;
} Rec8018EB38;
#endif
