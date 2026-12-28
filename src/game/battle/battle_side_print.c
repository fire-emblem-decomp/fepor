#include "m2c/m2c_prelude.h"
#include "game/battle/battle_side_strings.h"
#include "game/battle/empty_weapon_slot.h"
#include "game/battle/battle_record.h"
#include "game/item/item_ids.h"
#include "game/proto/debug_functions.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_get_def.h"
#include "game/proto/unit_get_luck.h"
#include "game/proto/unit_get_max_hp.h"
#include "game/proto/unit_get_mdef.h"
#include "game/proto/unit_get_mpow.h"
#include "game/proto/unit_get_quick.h"
#include "game/proto/unit_get_str.h"
#include "game/proto/unit_get_tech.h"
#include "game/proto/person_get_name.h"
#include "game/proto/class_get_name.h"
#include "game/proto/battle_functions.h"
#include "game/proto/unit_stats.h"
#pragma use_lmw_stmw on

// the texts are japanese
#define STR_NAME (lbl_80285230 + 0x1D) // name, id
#define STR_CLASS (lbl_80285230 + 0x29)
#define STR_LEVEL (lbl_80285230 + 0x35) // "LV:%d(%d) HP:%d/%d "
#define STR_PLACE (lbl_80285230 + 0x49)
#define STR_STATS (lbl_80285230 + 0x57)
#define STR_ATTACK (lbl_80285230 + 0x82) // attack, defense, attack speed, hit
#define STR_AVOID (lbl_80285230 + 0xA3) // avoid, critical, critical avoid
#define STR_RATES (lbl_80285230 + 0xC0)
#define STR_WEAPON (lbl_80285230 + 0xD9)
#define STR_TRIANGLE (lbl_80285230 + 0xEC)
#define STR_HOLD (lbl_80285230 + 0x100) // "Hold:%s %d/%d [%d]"
#define STR_EFFECTIVE (lbl_80285230 + 0x114)
#define STR_WEAK_TO (lbl_80285230 + 0x121)
#define STR_LINE (lbl_80285230 + 0x12E)

static inline ItemSlot *weapon_of(Battle8033AEACSide *SIDE) {
  if (SIDE->USES_LEFT <= 0) {
    return &lbl_803754B8;
  }
  return &SIDE->WEAPON;
}

static inline u8 max_uses(ItemSlot *SLOT) {
  if (SLOT->ITEM != NULL) {
    return SLOT->ITEM->COMBAT[ITEM_MAX_USES];
  }
  return 0;
}

static inline void print_held(Battle8033AEACSide *SIDE) {
  ItemSlot *HELD = &SIDE->HELD;
  u8 USES = weapon_of(SIDE)->USES;
  u32 MAX_USES = max_uses(weapon_of(SIDE));
  DebugPrint(STR_HOLD, ItemSlotGetName(HELD), USES, (u8)MAX_USES, SIDE->WEAPON_SLOT);
}

// prints a side's values, a debug aid. the labels name most fields of Battle8033AEACSide
void BattleSidePrint(Battle8033AEACSide *SIDE) {
  DebugPrint(STR_NAME, PersonGetName(SIDE->unit.PERSON), SIDE->unit.PERSON->ID);
  DebugPrint(STR_CLASS, ClassGetName(SIDE->unit.CLASS), SIDE->unit.CLASS->ID);
  {
    s8 HP = SIDE->unit.HP;
    s8 LEVEL = SIDE->unit.SLEVEL;
    DebugPrint(STR_LEVEL, LEVEL, UnitGetExp(&SIDE->unit), HP, UnitGetMaxHP(&SIDE->unit));
  }
  DebugPrint(STR_PLACE, SIDE->unit.X, SIDE->unit.Y);
  DebugPrint(STR_STATS, UnitGetStr(&SIDE->unit), UnitGetMpow(&SIDE->unit), UnitGetTech(&SIDE->unit), UnitGetQuick(&SIDE->unit),
    UnitGetLuck(&SIDE->unit), UnitGetDef(&SIDE->unit), UnitGetMdef(&SIDE->unit));
  DebugPrint(STR_ATTACK, SIDE->attack, SIDE->defense, SIDE->speed, SIDE->ACCURACY);
  DebugPrint(STR_AVOID, SIDE->AVOID, SIDE->CRITICAL, SIDE->CRITICAL_AVOID);
  DebugPrint(STR_RATES, SIDE->hit, SIDE->CRITICAL_RATE);
  {
    u8 USES = weapon_of(SIDE)->USES;
    s32 MAX_USES = max_uses(weapon_of(SIDE));
    DebugPrint(STR_WEAPON, ItemSlotGetName(weapon_of(SIDE)), USES, MAX_USES, SIDE->WEAPON_SLOT);
  }
  DebugPrint(STR_TRIANGLE, SIDE->TRIANGLE_POWER, SIDE->TRIANGLE_HIT);
  print_held(SIDE);
  DebugPrint(STR_EFFECTIVE, ClassKindsGetText(&SIDE->EFFECTIVE_AGAINST));
  DebugPrint(STR_WEAK_TO, ClassKindsGetText(&SIDE->unit.CLASS->KINDS));
  DebugPrint(STR_LINE);
}
