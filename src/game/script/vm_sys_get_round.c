#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/save/system_record.h"
#include "game/proto/memory_card.h"

// script call SysGetRound
u8 vm_SysGetRound(void) {
  return (s32)SystemGetPlaythrough(&SYSTEM_RECORD);
}
