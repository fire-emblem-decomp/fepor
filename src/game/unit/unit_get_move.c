#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/unit_tst_skill.h"
#include "game/unit/unit_record.h"
#include "game/system/game_settings.h"

static inline s8 weapon_index(Unit802BB9C4 *UNIT) {
  s32 i;
  for (i = 0; i < 4; i++) {
    if (UNIT->ITEMS[i].EQUIPPED && UNIT->ITEMS[i].ITEM) return i;
  }
  return -1;
}

static inline s8 accessory_index(Unit802BB9C4 *UNIT) {
  s32 i;
  for (i = 0; i < 4; i++) {
    if ((&UNIT->ITEMS[4])[i].EQUIPPED && (&UNIT->ITEMS[4])[i].ITEM) return i;
  }
  return -1;
}

static inline ItemSlot *equipped_weapon(Unit802BB9C4 *UNIT) {
  s8 i = weapon_index(UNIT);
  if (i < 0) return NULL;
  return &UNIT->ITEMS[i];
}

static inline ItemSlot *equipped_accessory(Unit802BB9C4 *UNIT) {
  s8 i = accessory_index(UNIT);
  if (i < 0) return NULL;
  return &(&UNIT->ITEMS[4])[i];
}

#define ITEM_BONUS(NAME, F, T) \
  static inline s32 NAME(Unit802BB9C4 *UNIT) { \
    ItemSlot *SLOT; \
    s32 BONUS = 0; \
    SLOT = equipped_weapon(UNIT); \
    if (SLOT) BONUS = (T)SLOT->ITEM->F; \
    SLOT = equipped_accessory(UNIT); \
    if (SLOT) BONUS = (s8)(BONUS + SLOT->ITEM->F); \
    return BONUS; \
  }
ITEM_BONUS(item_bonus, BONUS[ITEM_BONUS_MOVE], s8)
static inline s8 total_move(Unit802BB9C4 *UNIT) {
  s32 TOTAL;
  if (UNIT->ST.SHOCK) return 0;
  TOTAL = UNIT->CLASS->MOVE;
  TOTAL += UNIT->MOVE_GAIN;
  TOTAL += UnitTstSkill(UNIT->SKILLS, SID_SWIFT) ? 2 : 0;
  TOTAL += (s8)item_bonus(UNIT);
  if (TOTAL > MOVE_CAP) TOTAL = MOVE_CAP;
  if (TOTAL < 0) TOTAL = 0;
  return TOTAL;
}

// movement: class, gains, two more with celerity and the equipped items. a unit in shock can't move
s8 UnitGetMove(Unit802BB9C4 *UNIT) {
  return total_move(UNIT);
}
