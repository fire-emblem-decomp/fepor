// the open file of the memory card
#ifndef GAME_CARD_MANAGER_H
#define GAME_CARD_MANAGER_H
#include "game/save/save_slot.h"

typedef struct CardMgr {
  // the buffer with all of it (CardFile801E6198), NULL while it is closed
  u8 *BASE;
  // the save in it that the game writes to or goes on from
  SaveSlot801E4640 *SAVE;
} CardMgr;

PORT_C_BEGIN
extern CardMgr MEMORY_CARD;
PORT_C_END
#endif
