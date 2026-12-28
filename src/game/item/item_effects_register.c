#include "m2c/m2c_prelude.h"
#include "game/proto/item_functions.h"
#include "game/proto/ident_base.h"
#include "game/item/item_effect_table.h"
#ifndef __MWERKS__
#include "game/item/item_effect.h"
#endif
extern char lbl_802772B8[];

#define STR_VULNERARY_UFX (lbl_802772B8 + 0xCE)
#define STR_ELIXIR_UFX (lbl_802772B8 + 0xE0)
#define STR_DETOXDRUG_UFX (lbl_802772B8 + 0xEF)
#define STR_HOLYWATER_UFX (lbl_802772B8 + 0x101)
#define STR_JACKLIGHT_UFX (lbl_802772B8 + 0x113)
#define STR_CHANGESTONE_UFX (lbl_802772B8 + 0x125)
#define STR_CHANGESTONE1_UFX (lbl_802772B8 + 0x139)

// ITEM_EFFECT_TABLE holds the script of the change stones, then what each item does (BattleAction80299298 has the parts)
enum ItemEffect { EFFECT_VULNERARY, EFFECT_ELIXIR, EFFECT_ANTITOXIN, EFFECT_PURE_WATER, EFFECT_TORCH, EFFECT_CHANGE_STONE, ITEM_EFFECTS };
#define EFFECT_SCRIPT_WORDS 6
#define EFFECT_WORDS 4

#ifdef __MWERKS__
typedef struct {
  u32 SCRIPT[EFFECT_SCRIPT_WORDS];
  u32 EFFECTS[ITEM_EFFECTS][EFFECT_WORDS];
} Tbl80296668;
#endif

#pragma opt_propagation off
// makes the effects of the items known by name: the id of the item and "_UFX" (ItemUse looks them up)
void ItemEffectsRegister(void) {
#ifdef __MWERKS__
  Tbl80296668 *TABLE = (Tbl80296668 *)ITEM_EFFECT_TABLE;
#define EFFECT_ENTRY(N) TABLE->EFFECTS[N]
#else
  static BattleAction80299298 EFFECTS[ITEM_EFFECTS];
  for (u32 i = 0; i < ITEM_EFFECTS; i++) {
    const ProcWord *ROW = &ITEM_EFFECT_TABLE[EFFECT_SCRIPT_WORDS + i * EFFECT_WORDS];
    EFFECTS[i] = port_battle_action(ROW[0], (u32)ROW[1], ROW[2], ROW[3]);
  }
#define EFFECT_ENTRY(N) (&EFFECTS[N])
#endif
  IdentAdd(STR_VULNERARY_UFX, EFFECT_ENTRY(EFFECT_VULNERARY));
  IdentAdd(STR_ELIXIR_UFX, EFFECT_ENTRY(EFFECT_ELIXIR));
  IdentAdd(STR_DETOXDRUG_UFX, EFFECT_ENTRY(EFFECT_ANTITOXIN));
  IdentAdd(STR_HOLYWATER_UFX, EFFECT_ENTRY(EFFECT_PURE_WATER));
  IdentAdd(STR_JACKLIGHT_UFX, EFFECT_ENTRY(EFFECT_TORCH));
  IdentAdd(STR_CHANGESTONE_UFX, EFFECT_ENTRY(EFFECT_CHANGE_STONE));
  IdentAdd(STR_CHANGESTONE1_UFX, EFFECT_ENTRY(EFFECT_CHANGE_STONE));
#undef EFFECT_ENTRY
  KeyEffectsRegister();
  BoosterEffectsRegister();
}
