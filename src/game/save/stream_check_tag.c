#include "m2c/m2c_prelude.h"
#include "game/proto/save_functions.h"
#include "game/save/stream_record.h"

// reads four letters, and says whether they are those of the tag
s32 StreamCheckTag(void *STREAM, void *TAG) {
  Stream8028E1BC *IN = (Stream8028E1BC *)STREAM;
  const s8 *EXPECTED = (const s8 *)TAG;
  u8 *CURSOR;

  CURSOR = IN->CUR;
  IN->CUR = CURSOR + 1;
  if ((s8)*CURSOR == EXPECTED[0]) {
    CURSOR = IN->CUR;
    IN->CUR = CURSOR + 1;
    if ((s8)*CURSOR == EXPECTED[1]) {
      CURSOR = IN->CUR;
      IN->CUR = CURSOR + 1;
      if ((s8)*CURSOR == EXPECTED[2]) {
        CURSOR = IN->CUR;
        IN->CUR = CURSOR + 1;
        if ((s8)*CURSOR == EXPECTED[3]) {
          return 1;
        }
      }
    }
  }
  return 0;
}
