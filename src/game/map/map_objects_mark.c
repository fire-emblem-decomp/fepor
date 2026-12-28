#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/map/map_grids.h"
#include "game/map/map_objects_list.h"
#pragma force_active off
void MapRevealAround(void *MAP, u8 CENTRE_X, u8 CENTRE_Y, s8 RADIUS);

// puts the objects into the grids of the map: a torch lights the tiles around it, and a pitfall nobody stands on is hidden
void MapObjectsMark(void) {
  EvList80335B58 *LIST;
  EvEntry80335B58 *ENTRY;
  Map802D49F8 *TILE;
  s32 i;
  s32 Y;
  LIST = &MAP_OBJECTS;
  for (i = 0, ENTRY = LIST->entries; i < LIST->count; ENTRY++, i++) {
    switch (ENTRY->type) {
    case MAP_EVENT_TORCH:
      MapRevealAround(&lbl_802D49F8, ENTRY->ux, ENTRY->uy, ENTRY->arg);
      break;
    case MAP_EVENT_PITFALL:
      Y = ENTRY->uy;
      TILE = (Map802D49F8 *)((u8 *)&lbl_802D49F8 + (s8)ENTRY->ux);
      Y = (s8)Y * 64;
      TILE = (Map802D49F8 *)((u8 *)TILE + Y);
      if (TILE->units[0] == 0) {
        TILE->HIDDEN[0] |= 2;
      }
      break;
    }
  }
}
