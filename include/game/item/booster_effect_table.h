#ifndef GAME_BOOSTER_EFFECT_TABLE_H
#define GAME_BOOSTER_EFFECT_TABLE_H

#include "m2c/m2c_prelude.h"

// what using an item does, BattleAction80299298 as the words of the disc: whether the item is of use to the unit, two words of
// numbers, and the function that uses it
typedef struct Handler802A0828 {
  void (*FIRST)(void);
  u32 WORD04;
  u32 WORD08;
  void (*LAST)(void);
} Handler802A0828;

// the script E_CC_Kari?, then the effects of the items that change a unit for good
typedef struct Handlers802A0828 {
  u32 WORD00;
  const char *NAME;
  u32 WORD08;
  u32 WORD0C;
  void (*FN10)(void);
  u32 WORD14;
  u32 WORD18;
  void (*FN1C)(void);
  u32 WORD20;
  void (*FN24)(void);
  u32 WORD28;
  void (*FN2C)(void);
  u32 WORD30;
  Handler802A0828 MASTER_SEAL;
  Handler802A0828 STAT_BOOSTER;
  // the boots and the body ring
  Handler802A0828 MOVE_OR_BUILD;
  Handler802A0828 ARMS_SCROLL;
} Handlers802A0828;

PORT_LAYOUT(Handlers802A0828Layout, PORT_OFFSET(Handlers802A0828, MASTER_SEAL) == 0x34 &&
  PORT_OFFSET(Handlers802A0828, STAT_BOOSTER) == 0x44 && PORT_OFFSET(Handlers802A0828, MOVE_OR_BUILD) == 0x54 &&
  PORT_OFFSET(Handlers802A0828, ARMS_SCROLL) == 0x64 && sizeof(Handlers802A0828) == 0x74)

PORT_C_BEGIN
extern Handlers802A0828 BoosterEffects;
PORT_C_END

#endif
