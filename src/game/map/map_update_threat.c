#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/proto/map_route.h"
#include "game/unit/unit_lists.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"

#ifdef PORT_GAME_SDK
u32 OSGetTick(void);
#endif
#include "game/map/map_look.h"

static inline u8 has_fog(void) {
  return lbl_80375529 == 1 || lbl_80375529 == 2;
}

#pragma use_lmw_stmw on
// fills the THREAT grid: the tiles that the enemies the player has marked can get to, and on which sides each needs an edge
void MapUpdateThreat(Map802D49F8 *MAP) {
  u8 UP;
  u8 DOWN;
  u8 LEFT;
  s8 Y;
  s8 ROW;
  s8 COLUMN;
  u16 PICTURE;
  u16 MARKED;
  Unit802BB9C4 *UNIT;
  Unit802BB9C4 *NEXT;
  s8 X;
  u8 RIGHT;
  u16 TILE;

  OSGetTick();
  MapFillGrid(MAP, MAP_GRID_THREAT, 0);
  for (UNIT = lbl_802D4744[FACTION_ENEMY].first; UNIT != NULL; UNIT = NEXT) {
    NEXT = UNIT->NEXT;
    if ((UNIT->FLAGS & UNIT_REACH_MARKED) && !(UNIT->FLAGS & UNIT_NOT_SHOWN)) {
      UnitMarkReach(UNIT);
      for (Y = MAP->H - 1; Y >= 0; Y--) {
        for (X = MAP->W - 1; X >= 0; X--) {
          if (MAP->NO_STOP[(Y << 6) + X] == 0 && MAP->REACH[X + (Y << 6)] != 0) {
            MAP->TAIL.THREAT[X + (Y << 6)] |= THREAT_MARKED;
          }
        }
      }
    }
  }
  // an edge belongs between a marked tile and one that isn't, but not at the edge of the map
  for (ROW = MAP->H - 1; ROW >= 0; ROW--) {
    for (COLUMN = MAP->W - 1; COLUMN >= 0; COLUMN--) {
      TILE = MAP->TAIL.THREAT[COLUMN + (ROW << 6)];
      if (TILE != 0) {
        MARKED = (TILE >> 13) & 1;
        if (ROW == 0) {
          UP = 0;
        } else {
          UP = !(MAP->TAIL.THREAT[COLUMN + ((s8)(ROW - 1) << 6)] & THREAT_MARKED);
        }
        if (ROW == MAP->H - 1) {
          DOWN = 0;
        } else {
          DOWN = !(MAP->TAIL.THREAT[COLUMN + ((s8)(ROW + 1) << 6)] & THREAT_MARKED);
        }
        if (COLUMN == 0) {
          LEFT = 0;
        } else {
          LEFT = !(MAP->TAIL.THREAT[(s8)(COLUMN - 1) + (ROW << 6)] & THREAT_MARKED);
        }
        if (COLUMN == MAP->W - 1) {
          RIGHT = 0;
        } else {
          RIGHT = !(MAP->TAIL.THREAT[(s8)(COLUMN + 1) + (ROW << 6)] & THREAT_MARKED);
        }
        // the mark, then five empty bits, a bit for each side and four empty ones
        PICTURE = 0;
        PICTURE <<= 1;
        PICTURE |= MARKED;
        if (MARKED) {
          PICTURE <<= 6;
          PICTURE |= UP;
          PICTURE <<= 1;
          PICTURE |= DOWN;
          PICTURE <<= 1;
          PICTURE |= RIGHT;
          PICTURE <<= 1;
          PICTURE |= LEFT;
        } else {
          PICTURE <<= 9;
        }
        MAP->TAIL.THREAT[COLUMN + (ROW << 6)] = PICTURE << 4;
      }
    }
  }
  // nothing shows in the fog
  if (has_fog()) {
    for (Y = MAP->H - 1; Y >= 0; Y--) {
      for (X = MAP->W - 1; X >= 0; X--) {
        if (MAP->SIGHT[(Y << 6) + X] == 0) {
          MAP->TAIL.THREAT[X + (Y << 6)] = 0;
        }
      }
    }
  }
  OSGetTick();
}
