#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/save_functions.h"

// reads the order of an army (Selection800152E8) from a save
void ArmyOrderLoad(void *ORDER, sptr SAVE) {
  s8 *BYTES = (s8 *)ORDER;
  // rule: bytes begin copy the four serialized bytes from the stream
  BYTES[0] = StreamGetU8((void *)SAVE);
  BYTES[1] = StreamGetU8((void *)SAVE);
  BYTES[2] = StreamGetU8((void *)SAVE);
  BYTES[3] = StreamGetU8((void *)SAVE);
  // rule: bytes end
}
