#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/ident_base.h"
#include "game/proto/save_functions.h"
#include "game/unit/unit_record.h"
#include "game/ai/ai_row_record.h"
#include "game/save/stream_name.h"

extern char lbl_80273278[];

// reads the enemy decision part of a saved unit. the four behaviours are saved as rows of the lists in cp_data.bin
void UnitBehavioursLoad(Unit802BB9C4 *UNIT, Stream8017C2A4 *SAVE) {
  // cp_data.bin's id lists (name slots) and the rows they name, big-endian on the host
  PORT_BP32(char) *LIST;
  PORT_BP32(void) *ROW;
  AiMoveType *MTYPE;

  UNIT->ATTACK_BEHAVIOUR = 0;
  UNIT->MOVE_BEHAVIOUR = 0;
  UNIT->HEAL_BEHAVIOUR = 0;
  UNIT->AI = 0;
  UNIT->TURN_GROUP = 0;
  UNIT->TURN_ORDER = 0;
  UNIT->ATTACK_STEP = 0;
  UNIT->MOVE_STEP = 0;
  UNIT->FLAGS2 = 0;
  UNIT->TIMES_DONE = 0;
  UNIT->ROUTE_POINT = 0;
  UNIT->W25C = 0;
  UNIT->ROUTE = 0x10;
  LIST = IdentFind2(lbl_80273278 + 8);
  ROW = IdentFind(PORT_BPTR(char, LIST[StreamGetU8(SAVE)]));
  if (ROW != NULL) {
    UNIT->ATTACK_BEHAVIOUR = PORT_BPTR(void, ROW[5]);
    UNIT->ATTACK_STEP = 0;
  }
  LIST = IdentFind2(lbl_80273278 + 0x17);
  ROW = IdentFind(PORT_BPTR(char, LIST[StreamGetU8(SAVE)]));
  if (ROW != NULL) {
    UNIT->MOVE_BEHAVIOUR = PORT_BPTR(void, ROW[5]);
    UNIT->MOVE_STEP = 0;
  }
  LIST = IdentFind2(lbl_80273278 + 0x26);
  ROW = IdentFind(PORT_BPTR(char, LIST[StreamGetU8(SAVE)]));
  if (ROW != NULL) {
    UNIT->HEAL_BEHAVIOUR = (char *)PORT_BPTR(void, ROW[0]);
  }
  LIST = IdentFind2(lbl_80273278 + 0x36);
  MTYPE = IdentFind(PORT_BPTR(char, LIST[StreamGetU8(SAVE)]));
  if (MTYPE != NULL) {
    UNIT->AI = PORT_BPTR(char, MTYPE->NAME);
  }
  UNIT->ATTACK_STEP = StreamGetU8(SAVE);
  UNIT->MOVE_STEP = StreamGetU8(SAVE);
  UNIT->FLAGS2 = StreamGetU32(SAVE);
  UNIT->TIMES_DONE = StreamGetU16(SAVE);
  UNIT->ROUTE_POINT = StreamGetU16(SAVE);
  UNIT->TURN_GROUP = StreamGetU8(SAVE);
}
