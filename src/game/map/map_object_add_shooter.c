#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"

// puts a shooter on a tile
void MapObjectAddShooter(EvList80335B58 *LIST, s8 X, s8 Y, u8 FACING, ItemRec *ITEM)
{
  EvEntry80335B58 *ENTRY = &LIST->entries[LIST->count];
  u16 NUMBER = ITEM->uidx;
  s32 VALUE;
  u8 SHOTS = ITEM->COMBAT[ITEM_MAX_USES];
  VALUE = Y;
  ENTRY->ux = X;
  ENTRY->uy = VALUE;
  ENTRY->type = MAP_EVENT_SHOOTER;
  ENTRY->arg = FACING;
  ENTRY[1].type = 0;
  LIST->count++;
  ENTRY->ITEM = NUMBER;
  ENTRY->SHOTS = SHOTS;
  ENTRY->f6 = 0;
  ENTRY->ROUTE = 0;
}
