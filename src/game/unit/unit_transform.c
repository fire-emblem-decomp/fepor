#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/ident_base.h"
#include "game/proto/unit_transform.h"

// turns a laguz into its other form without any check: class, class skills and gauge change
void UnitTransform(Unit802BB9C4 *UNIT) {
    Unit802BB9C4Class *CLASS = UNIT->CLASS;
    const char *NEXT;
    Unit802BB9C4Class *REPLACEMENT;

    UNIT->SKILLW[0] &= ~CLASS->SKILLW[0];
    UNIT->SKILLW[1] &= ~CLASS->SKILLW[1];
    UNIT->SKILLW[2] &= ~CLASS->SKILLW[2];
    UNIT->SKILLW[3] &= ~CLASS->SKILLW[3];
    NEXT = PORT_PTR(char, UNIT->CLASS->COUNTERPART);
    if (NEXT != NULL) {
        REPLACEMENT = (Unit802BB9C4Class *)IdentFind(NEXT);
    } else {
        REPLACEMENT = NULL;
    }
    UNIT->CLASS = REPLACEMENT;
    CLASS = UNIT->CLASS;
    UNIT->SKILLW[0] |= CLASS->SKILLW[0];
    UNIT->SKILLW[1] |= CLASS->SKILLW[1];
    UNIT->SKILLW[2] |= CLASS->SKILLW[2];
    UNIT->SKILLW[3] |= CLASS->SKILLW[3];
    UNIT->FLAGS &= ~0x2000u;
    if (UnitTstSkill(UNIT->SKILLW, SID_LYCANTHROPE) != 0) {
        UNIT->GAUGE = TRANSFORM_FULL;
    } else {
        UNIT->GAUGE = 0;
    }
    UnitNoteBeastAccessory(UNIT);
}
