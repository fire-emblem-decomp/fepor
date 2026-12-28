#include "m2c/m2c_prelude.h"
#include "game/battle/battle_record.h"
#include "game/proto/battle_functions.h"
#ifdef __MWERKS__
void __register_global_object(void *OBJECT, void *DESTROY, void *ENTRY);
extern u8 lbl_8033AEA0[];

// makes the battle at the start of the game
void BattleConstructGlobal(void) {
  __register_global_object(BattleConstruct(&lbl_8033AEAC), BattleDestruct, lbl_8033AEA0);
}

// its .ctors entry belongs to this unit
PORT_CTOR_ENTRY static void *const BattleConstructGlobal__ctor = (void *)BattleConstructGlobal;
#else
#include "m2c/port_runtime.h"

static void destroy_battle(void *OBJECT) {
  BattleDestruct((Battle8033AEAC *)OBJECT, -1);
}

PORT_C_ENTRY void BattleConstructGlobal(void) {
  port_rt_register_global_object(BattleConstruct(&lbl_8033AEAC), destroy_battle);
}
#endif
