#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/proto/army.h"
#include "game/map/game_state.h"
#include "game/unit/unit_record.h"
#include "game/unit/unit_ids.h"

static inline Unit802BB9C4 *unit_at(u8 INDEX) {
  return INDEX ? &lbl_802BB9C4[INDEX - 1] : 0;
}

// the player's unit with the most battles won, for the report after the chapter. NULL when none has won any
Unit802BB9C4 *BMGetMostWins(Glb8033A708 *STATE) {
  u8 WANTED[0x10];
  Unit802BB9C4 *BEST = NULL;
  s32 MOST = 0;
  s32 i;
  FactionMaskForQuery(FACTIONS_PLAYER_ARMY, WANTED);
  for (i = 1; i < 160; i++) {
    Unit802BB9C4 *UNIT = unit_at(i);
    if (UNIT->PERSON != NULL && WANTED[UNIT->GROUP->FACTION] != 0 && MOST < UNIT->F228.UCHAPTER_KILLS) {
      MOST = UNIT->F228.UCHAPTER_KILLS;
      BEST = UNIT;
    }
  }
  return BEST;
}
