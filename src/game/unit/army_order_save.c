#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/stream_write.h"

// writes the order of an army into a save
void ArmyOrderSave(void *ORDER, sptr SAVE) {
  // rule: bytes write the four bytes at the cursor in order
  u8 *BYTES = (u8 *)ORDER;
  StreamPutU8((void *)SAVE, *BYTES);
  StreamPutU8((void *)SAVE, *(BYTES + 1));
  StreamPutU8((void *)SAVE, *(BYTES + 2));
  StreamPutU8((void *)SAVE, *(BYTES + 3));
}
