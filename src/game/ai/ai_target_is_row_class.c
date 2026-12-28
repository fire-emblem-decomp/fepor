#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/ai/ai_row_record.h"
#include "game/proto/steal_target_filters.h"

#ifdef PORT_GAME_SDK
s32 strcmp(const char *, const char *);
#endif

// a unit of the class the row names
s32 AiTargetIsRowClass(Unit802BB9C4 *TARGET) {
    return strcmp(PORT_BPTR(char, lbl_80375BA0->x14.name), (const char *)TARGET->CLASS->ID) == 0;
}
