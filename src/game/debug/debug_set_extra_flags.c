#include "m2c/m2c_prelude.h"
#include "game/menu/menu_work.h"
#include "game/proto/memory_card.h"
#include "game/save/system_record.h"

// marks the game as cleared, with every extra. a save written after it keeps that
s32 DebugSetExtraFlags(void) {
  s32 i;

  SYSTEM_RECORD.FLAGS |= 1;
  SYSTEM_RECORD.FLAGS |= 2;
  SYSTEM_RECORD.FLAGS |= 4;
  SYSTEM_RECORD.FLAGS |= 8;
  SYSTEM_RECORD.FLAGS |= 0x10;
  SYSTEM_RECORD.FLAGS |= 0x20;
  for (i = 0; i < 0x80; i++) {
    SystemAddPersonByIndex(&SYSTEM_RECORD, i);
  }
  return MENU_CLOSE_ALL | MENU_SOUND_SELECT;
}
