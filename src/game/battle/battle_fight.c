#include "m2c/m2c_prelude.h"
#include "game/map/game_state.h"
#include "game/battle/battle_sequence.h"
#include "game/map/map_look.h"
#include "game/battle/battle_record.h"
#include "game/port_map_pace.h"
#include "game/vec3.h"
#include "game/proto/battle_functions_apart.h"
#include "game/proto/item.h"
#include "game/proto/unit_map_model.h"
#include "game/proto/battle_scenery.h"

void BattleExchangeBlows(Battle8033AEAC *BATTLE);
void BattleUpdateValues(Battle8033AEAC *BATTLE, void *STRIKER, void *TARGET, u8 QUIET);
void BattleStartSkills(Battle8033AEAC *BATTLE, s32 COMMAND, s32 FORECAST);
void BattleSidePrint(void *SIDE);

// calculates a whole fight and writes it to the battle log, which the map or the battle scene plays afterwards. COMMAND is
// what the unit does, MIND_ATTACK or MIND_GAMBLE
void BattleFight(Battle8033AEAC *BATTLE, s32 COMMAND) {
  u32 i;
  Battle8033AEACSide *SIDE;

  BATTLE->flags |= BATTLE_FOUGHT;
  if (lbl_802FA298.flag) {
    BATTLE->flags |= BATTLE_SCRIPTED;
    lbl_802FA298.flag = 0;
  }
  ((Unit802BB9C4 *)BATTLE->sides[0].original)->F228.URHYTHM++;
  ((Unit802BB9C4 *)BATTLE->sides[1].original)->F228.URHYTHM++;
  BattleStartSkills(BATTLE, COMMAND, 0);
  BATTLE->STRIKER = 0;
  BattleUpdateValues(BATTLE, &BATTLE->sides[0], &BATTLE->sides[1], 0);
  BattleLogAdd(&BATTLE->log, EV_VALUES_SET, 0);
  BattleSidePrint(&BATTLE->sides[0]);
  BattleSidePrint(&BATTLE->sides[1]);
  BattleExchangeBlows(BATTLE);
  lbl_802FA298.flag = 0;
  lbl_802FA298.pos = 0;
  for (i = 0; i < 32; i++) {
    lbl_802FA298.bytes[i] = 0;
    lbl_802FA298.halves[i] = 0;
  }
  SIDE = (BATTLE->flags & BATTLE_ONE_SIDE) ? &BATTLE->sides[0] : &BATTLE->sides[1];
  if (SIDE->TERRAIN == NULL) {
    BATTLE->name = NULL;
  } else {
    BATTLE->name = BattleSceneryForTerrain(BATTLE_TERRAIN_ARG(SIDE->TERRAIN), lbl_8033A708.NAME, 0);
  }
  BATTLE->name2 = (char *)BattleSkyForWeather(MAP_WEATHER);
  BATTLE->SKY = MAP_WEATHER;
  // the battle scene is for fights with a player's unit, when the animation option is on or the unit's own setting says
  // so. everything but a plain fight of two units stays on the map
  if (!PORT_PHASE_SKIPPED() &&
      !(BATTLE->flags & (BATTLE_ONE_SIDE | BATTLE_NO_FIGHT | BATTLE_MAP_OBJECT | BATTLE_SHOOTER | BATTLE_TRIANGLE)) &&
      (BATTLE->sides[0].unit.GROUP->FACTION == FACTION_PLAYER || BATTLE->sides[1].unit.GROUP->FACTION == FACTION_PLAYER) &&
      (BATTLE->sides[0].HELD.ITEM == 0 || !(*ItemGetFlags(&BATTLE->sides[0].HELD) & (ITEM_LONGFAR | ITEM_FLUTTER)))) {
    switch (lbl_8033A708.OPT.F.ANIMATION) {
    case ANIMATION_OFF:
      break;
    case ANIMATION_ON:
      goto in_scene;
    case ANIMATION_BY_UNIT:
      SIDE = NULL;
      if (BATTLE->sides[0].unit.GROUP->FACTION == FACTION_PLAYER) {
        SIDE = &BATTLE->sides[0];
      }
      if (BATTLE->sides[1].unit.GROUP->FACTION == FACTION_PLAYER) {
        SIDE = &BATTLE->sides[1];
      }
      if (SIDE == NULL || (SIDE->unit.FLAGS & UNIT_NO_ANIMATION)) {
        break;
      }
      goto in_scene;
    }
  }
  BATTLE->flags |= BATTLE_ON_MAP;
  goto places;
in_scene:
  if (lbl_8033A708.OPT.F.SIDE_CAMERA) {
    BATTLE->flags |= BATTLE_SIDE_CAMERA;
  }
  BATTLE->flags &= ~BATTLE_ON_MAP;
places:
  // the one further to the left on the screen stands on the left in the scene
  if (!(BATTLE->flags & BATTLE_ONE_SIDE) && BATTLE->sides[1].unit.KEY != 0) {
    if (!(UnitGetScreenPos((Unit802BB9C4 *)BATTLE->sides[1].original, 1).x < UnitGetScreenPos((Unit802BB9C4 *)BATTLE->sides[0].original, 1).x)) {
      BATTLE->flags |= BATTLE_DEFENDER_RIGHT;
      return;
    }
  }
  BATTLE->flags &= ~BATTLE_DEFENDER_RIGHT;
}
