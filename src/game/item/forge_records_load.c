#include "m2c/m2c_prelude.h"
#include "game/battle/battle_record.h"
#include "game/proto/save_functions.h"
#include "game/proto/item_functions.h"
#include "game/proto/battle_functions.h"

// reads the forge records from a save
void ForgeRecordsLoad(ForgeRecord *RECORDS, void *SAVE) {
  BattleClear(&lbl_8033AEAC);
  StreamGetBytes(SAVE, FORGE_RECORDS * sizeof(ForgeRecord), RECORDS);
}
