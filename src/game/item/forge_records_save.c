#include "m2c/m2c_prelude.h"
#include "game/battle/battle_record.h"
#include "game/proto/item_functions.h"
#include "game/proto/battle_functions.h"
#include "game/proto/stream_write.h"

void ForgeRecordsSave(ForgeRecord *RECORDS, void *SAVE) {
  BattleClear(&lbl_8033AEAC);
  StreamPutBytes(SAVE, FORGE_RECORDS * sizeof(ForgeRecord), RECORDS);
}
