#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/ident_base.h"
#include "game/proto/stream_write.h"
#include "game/unit/unit_record.h"
#include "game/save/stream_name.h"
typedef struct { u8 pad[4]; u8 b4; u8 pad5[0x1b]; PORT_BE32(u32) w20; } Data;

static inline u8 behaviour_id(Data *ROW) { return PORT_RD32(u32, ROW->w20); }
static inline u8 name_id(Data *ROW) { return ROW->b4; }

// writes the enemy decision part of a unit into a save
void UnitBehavioursSave(Unit802BB9C4 *UNIT, Stream8017C2A4 *SAVE) {
  StreamPutU8(SAVE, behaviour_id(IdentFind2(UNIT->ATTACK_BEHAVIOUR)));
  StreamPutU8(SAVE, behaviour_id(IdentFind2(UNIT->MOVE_BEHAVIOUR)));
  StreamPutU8(SAVE, name_id(IdentFind2(UNIT->HEAL_BEHAVIOUR)));
  StreamPutU8(SAVE, name_id(IdentFind2(UNIT->AI)));
  StreamPutU8(SAVE, UNIT->ATTACK_STEP);
  StreamPutU8(SAVE, UNIT->MOVE_STEP);
  StreamPutU32(SAVE, UNIT->FLAGS2);
  StreamPutU16(SAVE, UNIT->UTIMES_DONE);
  StreamPutU16(SAVE, UNIT->UROUTE_POINT);
  StreamPutU8(SAVE, UNIT->TURN_GROUP);
}
