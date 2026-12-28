#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"
#include "game/proto/ident_base.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_equip_weapon.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/unit_map_model.h"
typedef Unit802BB9C4Class Cls;
typedef Unit802BB9C4Person Item;
typedef Unit802BB9C4 Unit;

static inline Cls *counterpart(Cls *CLASS) {
  char *KEY = PORT_PTR(char, CLASS->COUNTERPART);
  return KEY != NULL ? IdentFind(KEY) : NULL;
}

// makes the unit another person or gives it another class. with a new person the class comes from that person, promoted when
// the old class was
void UnitSetPersonOrClass(Unit *UNIT, Item *PERSON, Cls *CLASS) {
    if (PERSON != NULL) {
        UNIT->PERSON = PERSON;
        CLASS = JobGetByJID(PORT_PTR(char, PERSON->CLASS_NAME));
        if (counterpart(CLASS) != NULL) {
            if (UnitTstSkill(UNIT->CLASS->SKILL_BYTES, SID_HIGHER)) {
                if (!UnitTstSkill(CLASS->SKILL_BYTES, SID_HIGHER)) {
                    CLASS = counterpart(CLASS);
                }
            } else if (UnitTstSkill(CLASS->SKILL_BYTES, SID_HIGHER)) {
                CLASS = counterpart(CLASS);
            }
        }
    }
    if (CLASS != NULL) {
        UNIT->CLASS = CLASS;
    }
    UnitEquipWeapon((struct Unit802BB9C4 *)UNIT, -1);
    UnitReloadModel(UNIT, 0);
    UnitUpdatePlace((Unit__59 *)UNIT);
}
