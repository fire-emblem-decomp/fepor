#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/proto/save_functions.h"
#include "game/unit/unit_record.h"
#include "game/map/mind_record.h"

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID) {
    return &lbl_802BB9C4[ID - 1];
  }
  return NULL;
}

static inline void read_unit(Unit802BB9C4 **TO, void *STREAM) {
  u8 ID = StreamGetU8(STREAM);
  if (ID) {
    *TO = unit_by_id(ID);
  } else {
    *TO = NULL;
  }
}

// reads the order that is under way from a suspended game, in the order BMActionSave writes it
void BMActionLoad(G802F99A8 *STATE, void *STREAM) {
  read_unit(&STATE->UNIT, STREAM);
  read_unit(&STATE->TARGET, STREAM);
  STATE->MODE = StreamGetU8(STREAM);
  STATE->LAST_MODE = StreamGetU8(STREAM);
  STATE->SLOT = StreamGetU8(STREAM);
  STATE->FROM_X = StreamGetU8(STREAM);
  STATE->FROM_Y = StreamGetU8(STREAM);
  STATE->X = StreamGetU8(STREAM);
  STATE->Y = StreamGetU8(STREAM);
  STATE->TARGET_X = StreamGetU8(STREAM);
  STATE->TARGET_Y = StreamGetU8(STREAM);
  STATE->MOVE_LEFT = StreamGetU8(STREAM);
  STATE->GOES_ON = StreamGetU8(STREAM);
  StreamGetBytes(STREAM, 1, &STATE->OPENS);
  STATE->VALUE = StreamGetU8(STREAM);
  STATE->VALUE2 = StreamGetU8(STREAM);
  StreamGetBytes(STREAM, 1, &STATE->USED);
}
