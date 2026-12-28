#include "m2c/m2c_prelude.h"
#include "game/ai/ai_row.h"
#include "game/ai/ai_row_record.h"
#include "game/unit/unit_record.h"

u8 AiPushListedRock(AiRoutePoint *ARG0, u8 ARG1, void *ARG2);

// row 114: pushes one of the rocks at the places the row lists, or any in reach
void AiRowPushListedRock(void *UNIT) {
    AiPushListedRock((AiRoutePoint *)PORT_BPTR(void, lbl_80375BA0->x14.ptr), MIND_PUSH_ROCK, lbl_80375BA0);
    next_row((Unit802BB9C4 *)UNIT);
}
