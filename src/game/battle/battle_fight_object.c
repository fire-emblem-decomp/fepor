#include "m2c/m2c_prelude.h"
#include "game/port_map_pace.h"
#include "game/proto/item.h"
#include "game/proto/battle_functions.h"
#include "game/battle/battle_record.h"
#include "game/map/game_state.h"
#include "game/battle/battle_sequence.h"

void BattleLogAdd(void *, s32, s32);
#ifdef __MWERKS__
s32 UnitGetMaxHP(Unit802BB9C4 *arg0);
#else
s8 UnitGetMaxHP(Unit802BB9C4 *u);
#endif

// an attack on a wall, a door or another map object: one turn of strikes and no answer. the second half decides whether the
// battle scene is shown, see BattleFight
void BattleFightObject(Battle8033AEAC *BATTLE) {
  u32 i;
  Unit802BB9C4 *PLAYER_UNIT;

  BattleUpdateValues(BATTLE, &BATTLE->sides[0], NULL, 0);
  BattleLogAdd(&BATTLE->log, EV_DEFENDER_MAX_HP, UnitGetMaxHP(&BATTLE->sides[1].unit));
  BattleLogAdd(&BATTLE->log, EV_DEFENDER_HP, BATTLE->sides[1].unit.UHP);
  BattleLogAdd(&BATTLE->log, EV_VALUES_SET, 0);
  BATTLE->STRIKER = 0;
  BattleLogAdd(&BATTLE->log, EV_ATTACKER_TURN, 0);
  BattleTakeTurn(BATTLE, &BATTLE->sides[0], &BATTLE->sides[1]);
  lbl_802FA298.flag = 0;
  lbl_802FA298.pos = 0;
  for (i = 0; i < 0x20; i++) {
    lbl_802FA298.bytes[i] = 0;
    lbl_802FA298.halves[i] = 0;
  }
  if (!PORT_PHASE_SKIPPED() && !(BATTLE->flags & (BATTLE_ONE_SIDE | BATTLE_NO_FIGHT | BATTLE_MAP_OBJECT | BATTLE_SHOOTER | BATTLE_TRIANGLE)) && (BATTLE->sides[0].unit.GROUP->FACTION == FACTION_PLAYER || BATTLE->sides[1].unit.GROUP->FACTION == FACTION_PLAYER) &&
      (BATTLE->sides[0].HELD.ITEM == 0 || !(*ItemGetFlags(&BATTLE->sides[0].HELD) & (ITEM_LONGFAR | ITEM_FLUTTER)))) {
    switch (lbl_8033A708.OPT.F.ANIMATION) {
    case 1:
      break;
    case 0:
      goto ok;
    case 2:
      PLAYER_UNIT = NULL;
      if (BATTLE->sides[0].unit.GROUP->FACTION == FACTION_PLAYER) {
        PLAYER_UNIT = &BATTLE->sides[0].unit;
      }
      if (BATTLE->sides[1].unit.GROUP->FACTION == FACTION_PLAYER) {
        PLAYER_UNIT = &BATTLE->sides[1].unit;
      }
      if (PLAYER_UNIT == NULL || (PLAYER_UNIT->FLAGS & 0x80000000)) {
        break;
      }
      goto ok;
    }
  }
  BATTLE->flags |= BATTLE_ON_MAP;
  return;
ok:
  if (lbl_8033A708.OPT.F.SIDE_CAMERA) {
    BATTLE->flags |= BATTLE_SIDE_CAMERA;
  }
  BATTLE->flags &= ~BATTLE_ON_MAP;
}
