// matching note: the flags argument WANTED | (BUILDING_JOINED | KIND) repeats an OR that
// WANTED already holds.
// it changes no value, but mwcc only emits the native `or r6,R,R` (the `mr` in the DOL) in that slot from such an OR,
// and no natural source reproduces it
#include "m2c/m2c_prelude.h"
#include "game/proto/map_buildings.h"
#include "game/map/building_helpers.h"
#include "game/proto/map_functions.h"
#pragma force_active off
#pragma use_lmw_stmw on

static inline Info8037554C *kind_of(Ent8037554C *BUILDING) {
  return BUILDING->INFO;
}

// first inline owns its count through a caller local, which flips the R/n callee-saved pair
static inline s32 list_parts_first(Obj8037554C *MAP, Ent8037554C *PART, Ent8037554C **LIST, s32 *COUNT) {
  s32 i;
  u32 WANTED;
  u32 KIND;

  if (PART == NULL) {
    return *COUNT;
  }
  for (i = 0; i < (*COUNT); i++) {
    if (LIST[i] == PART) {
      return *COUNT;
    }
  }
  LIST[(*COUNT)++] = PART;
  KIND = ((Info8037554C *)BuildGetInfo(PART))->FLAGS;
  WANTED = KIND | BUILDING_JOINED;
  {
    s32 X = PART->X0 - 1;
    s32 Y = (PART->Y0 + PART->Y1) / 2;
    Ent8037554C *NEXT = MapFindBuilding(MAP, X, Y, WANTED | (BUILDING_JOINED | KIND), BUILDING_GROUND);
    *COUNT = MapAddRoofParts(MAP, NEXT, LIST, *COUNT);
  }
  {
    s32 X = PART->X1 + 1;
    s32 Y = (PART->Y0 + PART->Y1) / 2;
    Ent8037554C *NEXT = MapFindBuilding(MAP, X, Y, WANTED, BUILDING_GROUND);
    *COUNT = MapAddRoofParts(MAP, NEXT, LIST, *COUNT);
  }
  {
    s32 X = (PART->X0 + PART->X1) / 2;
    s32 Y = PART->Y0 - 1;
    Ent8037554C *NEXT = MapFindBuilding(MAP, X, Y, WANTED, BUILDING_GROUND);
    *COUNT = MapAddRoofParts(MAP, NEXT, LIST, *COUNT);
  }
  {
    s32 X = (PART->X0 + PART->X1) / 2;
    s32 Y = PART->Y1 + 1;
    Ent8037554C *NEXT = MapFindBuilding(MAP, X, Y, WANTED, BUILDING_GROUND);
    *COUNT = MapAddRoofParts(MAP, NEXT, LIST, *COUNT);
  }
  return *COUNT;
}

static inline s32 list_parts(Obj8037554C *MAP, Ent8037554C *PART, Ent8037554C **LIST, s32 COUNT) {
  s32 i;
  u32 WANTED;
  u32 KIND;

  if (PART == NULL) {
    return COUNT;
  }
  for (i = 0; i < COUNT; i++) {
    if (LIST[i] == PART) {
      return COUNT;
    }
  }
  LIST[COUNT++] = PART;
  KIND = ((Info8037554C *)BuildGetInfo(PART))->FLAGS;
  WANTED = KIND | BUILDING_JOINED;
  {
    s32 X = PART->X0 - 1;
    s32 Y = (PART->Y0 + PART->Y1) / 2;
    Ent8037554C *NEXT = MapFindBuilding(MAP, X, Y, WANTED | (BUILDING_JOINED | KIND), BUILDING_GROUND);
    COUNT = MapAddRoofParts(MAP, NEXT, LIST, COUNT);
  }
  {
    s32 X = PART->X1 + 1;
    s32 Y = (PART->Y0 + PART->Y1) / 2;
    Ent8037554C *NEXT = MapFindBuilding(MAP, X, Y, WANTED, BUILDING_GROUND);
    COUNT = MapAddRoofParts(MAP, NEXT, LIST, COUNT);
  }
  {
    s32 X = (PART->X0 + PART->X1) / 2;
    s32 Y = PART->Y0 - 1;
    Ent8037554C *NEXT = MapFindBuilding(MAP, X, Y, WANTED, BUILDING_GROUND);
    COUNT = MapAddRoofParts(MAP, NEXT, LIST, COUNT);
  }
  {
    s32 X = (PART->X0 + PART->X1) / 2;
    s32 Y = PART->Y1 + 1;
    Ent8037554C *NEXT = MapFindBuilding(MAP, X, Y, WANTED, BUILDING_GROUND);
    COUNT = MapAddRoofParts(MAP, NEXT, LIST, COUNT);
  }
  return COUNT;
}

// adds a part of a roof to the list, and then the parts at the middle of its four sides. they have the same flags and
// BUILDING_JOINED
s32 MapAddRoofParts(Obj8037554C *MAP, Ent8037554C *PART, Ent8037554C **LIST, s32 COUNT) {
  s32 FIRST_COUNT;
  s32 i;
  u32 WANTED;

  if (PART == NULL) {
    return COUNT;
  }
  for (i = 0; i < COUNT; i++) {
    if (LIST[i] == PART) {
      return COUNT;
    }
  }
  LIST[COUNT++] = PART;
  WANTED = kind_of(PART)->FLAGS | BUILDING_JOINED;
  {
    s32 X = PART->X0 - 1;
    s32 Y = (PART->Y0 + PART->Y1) / 2;
    Ent8037554C *NEXT = building_at(MAP, X, Y, WANTED, BUILDING_GROUND);
    FIRST_COUNT = COUNT;
    COUNT = list_parts_first(MAP, NEXT, LIST, &FIRST_COUNT);
  }
  {
    s32 X = PART->X1 + 1;
    s32 Y = (PART->Y0 + PART->Y1) / 2;
    Ent8037554C *NEXT = building_at(MAP, X, Y, WANTED, BUILDING_GROUND);
    COUNT = list_parts(MAP, NEXT, LIST, COUNT);
  }
  {
    s32 X = (PART->X0 + PART->X1) / 2;
    s32 Y = PART->Y0 - 1;
    Ent8037554C *NEXT = building_at(MAP, X, Y, WANTED, BUILDING_GROUND);
    COUNT = list_parts(MAP, NEXT, LIST, COUNT);
  }
  {
    s32 X = (PART->X0 + PART->X1) / 2;
    s32 Y = PART->Y1 + 1;
    Ent8037554C *NEXT = building_at(MAP, X, Y, WANTED, BUILDING_GROUND);
    COUNT = list_parts(MAP, NEXT, LIST, COUNT);
  }
  return COUNT;
}
