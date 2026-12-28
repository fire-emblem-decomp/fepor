#include "m2c/m2c_prelude.h"
#include "game/ai/ai_row_record.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_functions.h"
#include "game/proto/ident_base.h"

void UnitSetCpMTypeID(void *RECORD, sptr KEY) {
    AiMoveType *TYPE;

    TYPE = IdentFind((const char *)KEY);
    if (TYPE != NULL) {
        ((Unit802BB9C4 *)RECORD)->AI = PORT_BPTR(char, TYPE->NAME);
    }
}
