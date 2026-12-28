#ifndef GAME_CARD_JOBS_WORK_H
#define GAME_CARD_JOBS_WORK_H

#include <dolphin/card.h>

// the game's file on a card: a page with its icon, a page about the file with the saved settings, and the saves
#define CARD_FILE_NAME "FIREEMBLEM8"
#define CARD_FILE_BYTES 0x26000
#define CARD_SECTOR_BYTES 0x2000

// one job with the memory card at a time. WORK_AREA belongs to the sdk while the card is mounted. a job goes from OFFSET of the
// file for LENGTH bytes, and COMMENT is where the text is that the console shows for the file, below 0 to leave it as it is
typedef struct CardWork800EA2E0 {
  u8 WORK_AREA[CARD_WORKAREA_SIZE];
  s32 chan;
  s32 state; // a CARD_RESULT_*, or one of the game's own below
  s32 SECTOR_BYTES;
  s32 LENGTH;
  s32 OFFSET;
  s32 COMMENT;
  u8 mounted;
  u8 opened;
  u8 IS_BUSY; // the sdk hasn't called back yet
  u8 pad2;
  CARDFileInfo file[1];
  u32 tick;
  u8 *buffer;
} CardWork800EA2E0;

PORT_LAYOUT(CardWork800EA2E0SizeCheck, sizeof(CardWork800EA2E0) == 0xA038)

// the card has sectors of another size
#define CARD_RESULT_OTHER_SECTORS -0x41

PORT_C_BEGIN
extern CardWork800EA2E0 MCWork;
PORT_C_END

#endif
