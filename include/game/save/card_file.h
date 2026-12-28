// the blocks in the buffer of an open memory card (card_manager.h) and what stands in them
#ifndef GAME_CARD_FILE_H
#define GAME_CARD_FILE_H

#include "game/save/card_manager.h"

// the offset of a block is worked out before the buffer is added
static inline SaveSlot801E4640 *save_block(CardMgr *CARD, s32 i) {
  return (SaveSlot801E4640 *)(CARD->BASE + (PORT_OFFSET(CardFile801E6198, CHAPTERS) + i * (s32)sizeof(SaveSlot801E4640)));
}

static inline SaveSlot801E4640 *suspend_block(CardMgr *CARD, s32 i) {
  return (SaveSlot801E4640 *)(CARD->BASE + (PORT_OFFSET(CardFile801E6198, BLOCKS) + i * (s32)sizeof(SaveBlock801E4640)));
}

static inline u8 is_save(SaveSlot801E4640 *SAVE) {
  if (PORT_RD32(u32, SAVE->MAGIC) != SAVE_MAGIC) return 0;
  if (PORT_RD32(u32, SAVE->SAVE_VERSION) != SAVE_FORMAT) return 0;
  return 1;
}

static inline u8 has_system(SaveSlot801E4640 *SAVE) {
  if (PORT_RD32(u32, SAVE->SYS.magic) != SYSTEM_MAGIC) return 0;
  if (PORT_RD32(u32, SAVE->SYS.version) != SYSTEM_FORMAT) return 0;
  return 1;
}

static inline u32 capped(u32 SERIAL) {
  return SERIAL > SAVE_SERIAL_LIMIT ? 0 : SERIAL;
}

static inline u32 serial_of(SaveSlot801E4640 *SAVE) {
  return PORT_RD32(u32, SAVE->SERIAL) > SAVE_SERIAL_LIMIT ? 0 : PORT_RD32(u32, SAVE->SERIAL);
}

#endif
