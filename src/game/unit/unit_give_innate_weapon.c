#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/ident_base.h"
#include "game/proto/unit_add_item.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_stats.h"

static inline const Unit802BB9C4Class *other_form(const Unit802BB9C4Class *CLASS) {
  const char *NAME = PORT_PTR(char, CLASS->COUNTERPART);
  if (NAME != NULL) {
    return (const Unit802BB9C4Class *)IdentFind(NAME);
  }
  return NULL;
}

// gives a laguz its innate weapon, equipped in the first slot. it is named by the class or by the class of the other form
void UnitGiveInnateWeapon(Unit802BB9C4 *UNIT) {
  s32 i;
  const char *WEAPON;
  const Unit802BB9C4Class *CLASS;

  if (UnitTstSkill(UNIT->SKILLS, SID_ANIMALIZE)) {
    for (i = 0; i < 4; i++) {
      ItemSlotClear(UnitGetItem(UNIT, i));
    }
    CLASS = UNIT->CLASS;
    WEAPON = 0;
    if (PORT_PTR(char, CLASS->INNATE_WEAPON) != 0) {
      WEAPON = PORT_PTR(char, CLASS->INNATE_WEAPON);
    }
    if (WEAPON == 0) {
#ifdef __MWERKS__
      if (PORT_PTR(char, other_form(CLASS)->INNATE_WEAPON) != 0) {
        WEAPON = PORT_PTR(char, other_form(UNIT->CLASS)->INNATE_WEAPON);
      }
#else
      const Unit802BB9C4Class *OTHER_FORM = other_form(CLASS);
      if (OTHER_FORM != NULL) {
        WEAPON = PORT_PTR(char, OTHER_FORM->INNATE_WEAPON);
      }
#endif
    }
    if (WEAPON != 0) {
      UnitAddItem(UNIT, (sptr)WEAPON);
      {
        ItemSlot *SLOT = UnitGetItem(UNIT, 0);
        SLOT->EQUIPPED = 1;
      }
    }
  }
}
