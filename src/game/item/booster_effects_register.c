#include "m2c/m2c_prelude.h"
#include "game/item/booster_effect_table.h"
#include "game/proto/item_functions.h"
#include "game/proto/ident_base.h"
#ifdef __MWERKS__
#define STRING(OFFSET) (lbl_80284268 + (OFFSET))
#else
#include "game/system/process_name_strings.h"
#include "game/item/item_effect.h"
#define STRING(OFFSET) (lbl_80284285 + ((OFFSET) - 0x1D))
#endif
extern char lbl_80284268[];

#define STR_MASTERPROOF_UFX STRING(0x28)
#define STR_HPDROP_UFX STRING(0x3C)
#define STR_POWERDROP_UFX STRING(0x4B)
#define STR_MAGICDROP_UFX STRING(0x5D)
#define STR_TECHDROP_UFX STRING(0x6F)
#define STR_SPEEDDROP_UFX STRING(0x80)
#define STR_LUCKDROP_UFX STRING(0x92)
#define STR_DEFDROP_UFX STRING(0xA3)
#define STR_MDDROP_UFX STRING(0xB3)
#define STR_BOOTS_UFX STRING(0xC2)
#define STR_BODYRING_UFX STRING(0xD0)
#define STR_WEAPONDROP_UFX STRING(0xE1)

#pragma opt_propagation off
// makes the effects of the items that change a unit for good known by name, as ItemEffectsRegister does with the others
void BoosterEffectsRegister(void) {
#ifdef __MWERKS__
  Handlers802A0828 *EFFECTS = &BoosterEffects;
#else
  static struct HostedEffects {
    BattleAction80299298 MASTER_SEAL, STAT_BOOSTER, MOVE_OR_BUILD, ARMS_SCROLL;
  } HOSTED;
  struct HostedEffects *EFFECTS = &HOSTED;
#define COPY_EFFECT(NAME) \
  HOSTED.NAME = port_battle_action((uptr)BoosterEffects.NAME.FIRST, BoosterEffects.NAME.WORD04, BoosterEffects.NAME.WORD08, \
    (uptr)BoosterEffects.NAME.LAST)
  COPY_EFFECT(MASTER_SEAL);
  COPY_EFFECT(STAT_BOOSTER);
  COPY_EFFECT(MOVE_OR_BUILD);
  COPY_EFFECT(ARMS_SCROLL);
#undef COPY_EFFECT
#endif
  IdentAdd(STR_MASTERPROOF_UFX, &EFFECTS->MASTER_SEAL);
  IdentAdd(STR_HPDROP_UFX, &EFFECTS->STAT_BOOSTER);
  IdentAdd(STR_POWERDROP_UFX, &EFFECTS->STAT_BOOSTER);
  IdentAdd(STR_MAGICDROP_UFX, &EFFECTS->STAT_BOOSTER);
  IdentAdd(STR_TECHDROP_UFX, &EFFECTS->STAT_BOOSTER);
  IdentAdd(STR_SPEEDDROP_UFX, &EFFECTS->STAT_BOOSTER);
  IdentAdd(STR_LUCKDROP_UFX, &EFFECTS->STAT_BOOSTER);
  IdentAdd(STR_DEFDROP_UFX, &EFFECTS->STAT_BOOSTER);
  IdentAdd(STR_MDDROP_UFX, &EFFECTS->STAT_BOOSTER);
  IdentAdd(STR_BOOTS_UFX, &EFFECTS->MOVE_OR_BUILD);
  IdentAdd(STR_BODYRING_UFX, &EFFECTS->MOVE_OR_BUILD);
  IdentAdd(STR_WEAPONDROP_UFX, &EFFECTS->ARMS_SCROLL);
}
