// an empty block for the memory card, with a new system record. for the file that makes a card's file, and those that empty a block
#ifndef GAME_CARD_BLOCK_H
#define GAME_CARD_BLOCK_H

#include "game/save/save_slot.h"

#ifdef PORT_GAME_SDK
PORT_C_BEGIN
s32 CARDGetSerialNo(s32 CHANNEL, u64 *SERIAL);
u16 OSGetFontEncode(void);
u8 OSGetLanguage(void);
s64 OSGetTime(void);
u32 VIGetRetraceCount(void);
void *memset(void *MEMORY, s32 VALUE, u32 SIZE);
PORT_C_END
#endif

// the language of the console. the european game has no japanese and no dutch, it shows english then
static inline s32 console_language(void) {
  s32 LANGUAGE;

  if (OSGetFontEncode() == 1) {
    LANGUAGE = LANGUAGE_ENGLISH;
  } else {
    switch (OSGetLanguage()) {
    case 0:
      LANGUAGE = LANGUAGE_ENGLISH;
      break;
    case 1:
      LANGUAGE = LANGUAGE_GERMAN;
      break;
    case 2:
      LANGUAGE = LANGUAGE_FRENCH;
      break;
    case 3:
      LANGUAGE = LANGUAGE_SPANISH;
      break;
    case 4:
      LANGUAGE = LANGUAGE_ITALIAN;
      break;
    case 5:
      LANGUAGE = LANGUAGE_ENGLISH;
      break;
    }
  }
  return LANGUAGE;
}

// an id no other card has: from the card, the clock and the time since the console was switched on
static inline u64 new_card_id(void) {
  u64 ID = 0;

  CARDGetSerialNo(0, &ID);
  ID += OSGetTime();
  ID += VIGetRetraceCount() * 123;
  return ID;
}

static inline void make_empty_block(SaveSlot801E4640 *BLOCK) {
  memset(BLOCK, 0, CARD_SECTOR);
  PORT_WR32(u32, BLOCK->SYS.magic, SYSTEM_MAGIC);
  PORT_WR32(u32, BLOCK->SYS.version, SYSTEM_FORMAT);
  PORT_WIRE_WR64(u64, BLOCK->SYS.id, new_card_id());
  PORT_WR16(u16, BLOCK->SYS.FLAGS, 0);
  BLOCK->SYS.SCREEN_X = 0;
  BLOCK->SYS.SCREEN_Y = 0;
  BLOCK->SYS.SCREEN_BRIGHTNESS = SYSTEM_BRIGHTNESS;
  BLOCK->SYS.F43 = 0;
  BLOCK->SYS.lang = console_language();
  BLOCK->SYS.LAST_FILE = 0;
  memset(BLOCK->SYS.FINISHED, 0, sizeof(BLOCK->SYS.FINISHED));
  memset(BLOCK->SYS.f45, 0, sizeof(BLOCK->SYS.f45));
  PORT_WR32(u32, BLOCK->SYS.PERSONS[3], 0);
  PORT_WR32(u32, BLOCK->SYS.PERSONS[2], 0);
  PORT_WR32(u32, BLOCK->SYS.PERSONS[1], 0);
  PORT_WR32(u32, BLOCK->SYS.PERSONS[0], 0);
  PORT_WR32(u32, BLOCK->MAGIC, 0);
  PORT_WR32(u32, BLOCK->SERIAL, 1);
}

#endif
