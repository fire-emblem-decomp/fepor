#include "m2c/m2c_prelude.h"
#include "game/map/map_objects_list.h"

static inline void copy_entry(EvEntry80335B58 *TO, EvEntry80335B58 *FROM) {
  TO->x = FROM->x;
  TO->y = FROM->y;
  TO->type = FROM->type;
  TO->arg = FROM->arg;
  TO->HP = FROM->HP;
  TO->MAX_HP = FROM->MAX_HP;
  TO->f6 = FROM->f6;
  TO->ROUTE = FROM->ROUTE;
}

// takes every object of a KIND on a tile out of the list, 0 for all of them
void MapObjectsRemove(EvList80335B58 *LIST, s8 X, s8 Y, u8 KIND) {
  s32 i;
  s32 j;
again:
  for (i = 0; i < LIST->count; i++) {
    if (X == LIST->entries[i].x && Y == LIST->entries[i].y && (KIND == 0 || KIND == LIST->entries[i].type)) {
      for (j = i; j < LIST->count - 1; j++) {
        EvEntry80335B58 *NEXT = &LIST->entries[j + 1];
        copy_entry(&LIST->entries[j], NEXT);
      }
      LIST->count--;
      goto again;
    }
  }
}
