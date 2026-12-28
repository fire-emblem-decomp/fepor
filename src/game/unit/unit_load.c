#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/item_functions.h"
#include "game/proto/system_functions.h"
#include "game/proto/save_functions.h"
#include "game/proto/unit_stats.h"
#include "game/proto/unit_map_model.h"
#include "game/unit/unit_record.h"
#include "game/save/stream_name.h"
#include "game/save/save_wire.h"
#include "game/proto/item.h"

#include "game/unit/unit_lists.h"

static inline void *unit_by_id(u8 ID) {
  if (ID) return &lbl_802BB9C4[ID - 1];
  return NULL;
}

// reads one unit from a save. a person id of 0 marks an empty record
s32 UnitLoad(Unit802BB9C4 *UNIT, Stream8017C2A4 *SAVE) {
  s32 i;
  u16 PERSON_ID;
  Unit802BB9C4Person *PERSON;
  sptr CLASS;

  PERSON_ID = StreamGetU16(SAVE);
  if (PERSON_ID == 0) {
    return 0;
  }
  PERSON = PersonGetByIndex(PERSON_ID);
  CLASS = JobGetByIndex((u16)StreamGetU16(SAVE));
  UNIT->PERSON = PERSON;
  UNIT->CLASS = (Unit802BB9C4Class *)CLASS;
  UnitSetGroup(UNIT, lbl_802D4744 + StreamGetU8(SAVE));
  UNIT->PREV = unit_by_id(StreamGetU8(SAVE));
  UNIT->NEXT = unit_by_id(StreamGetU8(SAVE));
  UNIT->LINK = unit_by_id(StreamGetU8(SAVE));
  UNIT->AFFILIATION = StreamGetU8(SAVE);
  UNIT->LEVEL = StreamGetU8(SAVE);
  UNIT->EXP = StreamGetU8(SAVE);
  UNIT->GAUGE = StreamGetU8(SAVE);
  UNIT->B19D = StreamGetU8(SAVE);
  UNIT->UX = StreamGetU8(SAVE);
  UNIT->UY = StreamGetU8(SAVE);
  save_get_u32s(SAVE, &UNIT->FLAGS, 1);
  UnitStatesLoad(&UNIT->ST, SAVE);
  UNIT->UHP = StreamGetU8(SAVE);
  UNIT->UBUILD_GAIN = StreamGetU8(SAVE);
  UNIT->UMOVE_GAIN = StreamGetU8(SAVE);
  StreamGetBytes(SAVE, 8, UNIT->GAINS);
  StreamGetBytes(SAVE, 8, UNIT->GROW);
  SkillSetLoad(UNIT->SKILLW, SAVE);
  for (i = 0; i < 8; i++) {
    ItemLoad(UnitGetItemChecked(UNIT, i), SAVE);
  }
  RanksLoad((sptr)UNIT->RANK, (sptr)SAVE);
  UnitCountsLoad(&UNIT->F228, SAVE);
  StreamGetBytes(SAVE, 0xA, UNIT->SUPPORT);
  UnitBehavioursLoad(UNIT, SAVE);
  UnitModelStateLoad(UNIT, SAVE);
  SAVE->CUR += 2;
  UnitUpdateOrderArmy(UNIT);
  return 1;
}
