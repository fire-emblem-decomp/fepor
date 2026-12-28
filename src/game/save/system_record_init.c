#include "m2c/m2c_prelude.h"
#ifdef PORT_AURORA
#include "game/port_runtime.h"
#define CARDGetSerialNo fepor_card_get_serial_no
#endif
#include "game/save/card_block.h"
#include "game/save/system_record.h"

static inline void make_empty_system(Sys8033BFB8 *RECORD) {
  RECORD->magic = SYSTEM_MAGIC;
  RECORD->version = SYSTEM_FORMAT;
  RECORD->id = new_card_id();
  RECORD->FLAGS = 0;
  RECORD->SCREEN_X = 0;
  RECORD->SCREEN_Y = 0;
  RECORD->SCREEN_BRIGHTNESS = SYSTEM_BRIGHTNESS;
  RECORD->F43 = 0;
  RECORD->lang = console_language();
  RECORD->LAST_FILE = 0;
  memset(RECORD->FINISHED, 0, sizeof(RECORD->FINISHED));
  memset(RECORD->f45, 0, sizeof(RECORD->f45));
}

// the static initializer of this file (.ctors). the system record is empty and doesn't count until a card is read
void SystemRecordInit(void) {
  make_empty_system(&SYSTEM_RECORD);
  SYSTEM_RECORD.PERSONS[3] = 0;
  SYSTEM_RECORD.PERSONS[2] = 0;
  SYSTEM_RECORD.PERSONS[1] = 0;
  SYSTEM_RECORD.PERSONS[0] = 0;
  SYSTEM_RECORD.magic = -1;
  SYSTEM_RECORD.version = -1;
  SYSTEM_RECORD.lang = console_language();
}

// its .ctors entry belongs to this unit
PORT_CTOR_ENTRY static void *const SystemRecordInit__ctor = (void *)SystemRecordInit;
