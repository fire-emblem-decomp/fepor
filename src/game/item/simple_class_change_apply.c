#include "m2c/m2c_prelude.h"
#include "game/battle/battle_ids.h"
#include "game/unit/unit_record_names.h"
#include "game/item/simple_class_change_work.h"
#include "game/unit/unit_record.h"
#include "game/battle/battle_record.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_map_model.h"

// the script E_CC_Kari? is a simple class change that no item starts. its last step: the unit gets its new class and its model
void SimpleClassChangeApply(ItemClassChangeProc *PROC) {
  UnitFreeModel((Anim_8004B3D8 *)PROC->W.UNIT, 0);
  UnitPromote(PROC->W.UNIT);
  lbl_8033AEAC.flagsS |= BATTLE_CLASS_CHANGE_DUE;
  UnitLoadModel((Unit__42 *)PROC->W.UNIT, 0);
  UnitUpdatePlace((Unit__59 *)PROC->W.UNIT);
}
