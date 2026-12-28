// the u32 locals are needed, reading the fields directly compiles differently
#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/item.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_stats.h"
#include "game/proto/unit_map_model.h"
#include "game/proto/stream_write.h"

#include "game/unit/unit_record.h"
#include "game/save/stream_name.h"
#include "game/save/save_wire.h"

// writes one unit into a save, a person id of 0 marks an empty record
void UnitSave(Unit802BB9C4 *UNIT, Stream8017C2A4 *SAVE) {
    s32 i;
    u8 LINK_ID;
    u32 VALUE;

    if (UNIT->PERSON == NULL) {
        StreamPutU16(SAVE, 0);
        return;
    }
    StreamPutU16(SAVE, UNIT->PERSON->INDEX);
    StreamPutU16(SAVE, UNIT->CLASS->INDEX);
    StreamPutU8(SAVE, UNIT->GROUP->FACTION);
    StreamPutU8(SAVE, UNIT->PREV != NULL ? UNIT->PREV->ID : 0);
    StreamPutU8(SAVE, UNIT->NEXT != NULL ? UNIT->NEXT->ID : 0);
    if (UNIT->LINK != NULL) {
        LINK_ID = UNIT->LINK->ID;
    } else {
        LINK_ID = 0;
    }
    StreamPutU8(SAVE, LINK_ID);
    VALUE = UNIT->AFFILIATION;
    StreamPutU8(SAVE, VALUE);
    VALUE = UNIT->LEVEL;
    StreamPutU8(SAVE, VALUE);
    VALUE = UNIT->EXP;
    StreamPutU8(SAVE, VALUE);
    VALUE = UNIT->GAUGE;
    StreamPutU8(SAVE, VALUE);
    VALUE = UNIT->B19D;
    StreamPutU8(SAVE, VALUE);
    VALUE = UNIT->UX;
    StreamPutU8(SAVE, VALUE);
    VALUE = UNIT->UY;
    StreamPutU8(SAVE, VALUE);
    save_put_u32s(SAVE, &UNIT->FLAGS, 1);
    UnitStatesSave(&UNIT->ST, SAVE);
    StreamPutU8(SAVE, UNIT->UHP);
    StreamPutU8(SAVE, UNIT->UBUILD_GAIN);
    StreamPutU8(SAVE, UNIT->UMOVE_GAIN);
    StreamPutBytes((void *)SAVE, 8, (void *)(UNIT->GAINS));
    StreamPutBytes((void *)SAVE, 8, (void *)(UNIT->GROW));
    SkillSetSave(UNIT->SKILLW, SAVE);
    for (i = 0; i < 8; i++) {
        ItemSave(UnitGetItemChecked(UNIT, i), SAVE);
    }
    RanksSave((sptr)UNIT->RANK, (sptr)SAVE);
    UnitCountsSave(&UNIT->F228, SAVE);
    StreamPutBytes((void *)SAVE, 0xA, (void *)(UNIT->SUPPORT));
    UnitBehavioursSave(UNIT, SAVE);
    UnitModelStateSave(UNIT, SAVE);
    StreamPutU16(SAVE, 0);
}
