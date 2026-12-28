#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/proto/map_functions_apart.h"
#include "game/proto/map_buildings.h"
#include "game/map/map_grids.h"

static inline s32 same(s32 VALUE) { return VALUE; }
// two orders of the same sum, reading and writing a tile takes one each
static inline u16 *tile_to_read(Map802D49F8 *MAP, s32 X, s32 Y) {
  return &MAP->SIDES[(s8)X + ((s8)Y << 6)];
}
static inline u16 *tile_to_write(Map802D49F8 *MAP, s32 X, s32 Y) {
  return &MAP->SIDES[((s8)Y << 6) + (s8)X];
}
// closes one side of a tile for units, fliers included. the bit that says a weapon passes goes as well
#define OPEN_BITS(STEP) ((STEP) | (STEP) << 8)
#define CLOSED_BITS(STEP) ((STEP) << 4)
#define CLOSE_SIDE(X, Y, STEP) \
  SIDES = *tile_to_read(MAP, X, Y); \
  SIDES &= ~OPEN_BITS(STEP); \
  SIDES |= CLOSED_BITS(STEP); \
  *tile_to_write(MAP, X, Y) = SIDES;
#define CLOSE_SIDE_BELOW(X, Y, STEP) \
  SIDES = MAP->SIDES[(s8)(X) + ((s8)(Y) << 6)]; \
  SIDES &= ~OPEN_BITS(STEP); \
  SIDES |= CLOSED_BITS(STEP); \
  MAP->SIDES[((s8)(Y) << 6) + (s8)(X)] = SIDES;
#define CLOSE_SIDE_RIGHT(X, Y, STEP) \
  SIDES = MAP->SIDES[(s8)(X) + ((s8)(Y) << 6)]; \
  SIDES &= ~OPEN_BITS(STEP); \
  SIDES |= CLOSED_BITS(STEP); \
  MAP->SIDES[(s8)(X) + ((s8)(Y) << 6)] = SIDES;

// closes the map along its border, so nobody walks off it
void MapCloseBorder(Map802D49F8 *MAP) {
  u8 BORDER;
  s32 x;
  u16 SIDES;
  s32 y;

  BORDER = MapGetBorder(MapGetCurrent());
  for (x = BORDER; x < MAP->W - BORDER; x++) {
    CLOSE_SIDE(x, BORDER, STEP_UP)
    CLOSE_SIDE_BELOW(x, MAP->H - BORDER - 1, STEP_DOWN)
  }
  for (y = BORDER; y < MAP->H - BORDER; y++) {
    CLOSE_SIDE(BORDER, y, STEP_LEFT)
    CLOSE_SIDE_RIGHT(MAP->W - BORDER - 1, same(y), STEP_RIGHT)
  }
}
