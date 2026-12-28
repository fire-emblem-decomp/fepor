#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/unit/unit_record.h"

// how many partners the unit's person can support
u8 UnitGetSupportPartnerCount(void *RECORD) {
    Unit802BB9C4SupportTable *TABLE;

    TABLE = PORT_PTR(Unit802BB9C4SupportTable, ((Unit802BB9C4 *)RECORD)->PERSON->SUPPORTS);
    if (TABLE == NULL) {
        return 0U;
    }
    return (u8) PORT_RD32(u32, TABLE->COUNT);
}
