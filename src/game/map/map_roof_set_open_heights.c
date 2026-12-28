#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/map/map_record_names.h"

extern int __cntlzw(unsigned int);

#include "game/map/map_look.h"

static inline void can_open(u32 KIND, u8 *CAN_OPEN, u32 *IS_GROUND) {
  *IS_GROUND = (KIND & BUILDING_GROUND);
  if (*IS_GROUND) *CAN_OPEN = 0;
  else if (KIND & BUILDING_ROOF) *CAN_OPEN = 1;
  else if (KIND & BUILDING_DOOR) *CAN_OPEN = 1;
  else *CAN_OPEN = 0;
}

static inline u8 is_floor(u32 KIND, u32 IS_GROUND) {
  if (IS_GROUND) return 0;
  if (KIND & BUILDING_ROOF_IS_FLOOR) return 1;
  return 0;
}

static inline u8 is_closed(Ent8037554C *BUILDING) {
  return (u32)__cntlzw(BUILDING->FLAGS & (BUILDING_IS_HIDDEN | BUILDING_IS_OPEN)) >> 5;
}

static inline void open_building(Ent8037554C *BUILDING, Ent8037554C **OPENED, int *COUNT, u8 DOORS_TOO, u32 *KIND, u8 *CAN_OPEN, u32 *IS_GROUND) {
  *KIND = BUILDING->INFO->FLAGS;
  can_open(*KIND, CAN_OPEN, IS_GROUND);
  if (*CAN_OPEN) {
    if (!is_floor(*KIND, *IS_GROUND) && (DOORS_TOO || !(*KIND & BUILDING_DOOR)) && is_closed(BUILDING)) {
      OPENED[(*COUNT)++] = BUILDING;
      BUILDING->FLAGS |= BUILDING_IS_OPEN;
    }
  }
}

#pragma push
#pragma opt_common_subs off
// works the heights and terrains of the map out with every roof open, and with the doors open when asked to. the buildings
// stay as they are
void MapRoofSetOpenHeights(void *PROC, u8 DOORS_TOO) {
  Ent8037554C *OPENED[0x40];
  int COUNT;
  u32 KIND;
  u8 CAN_OPEN;
  u32 IS_GROUND;
  int i;

  Obj8037554C *MAP = (Obj8037554C *)lbl_8037554C;

  if (MAP != NULL) {
    COUNT = 0;
    for (i = 0; i < MAP->COUNT; i++) {
      open_building(&MAP->BUILDINGS[i], OPENED, &COUNT, DOORS_TOO, &KIND, &CAN_OPEN, &IS_GROUND);
    }
    MapUpdateHeights(MAP, 0);
    for (i = 0; i < COUNT; i++) {
      OPENED[i]->FLAGS &= ~BUILDING_IS_OPEN;
    }
  }
}
#pragma pop
