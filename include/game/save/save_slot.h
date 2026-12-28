#ifndef GAME_SAVE_SLOT_H
#define GAME_SAVE_SLOT_H

#include "game/save/system_record.h"

// the tick count in the header. the host holds the two words in the byte order of a card and reads the whole count through
// SAVE_TIME_RD and SAVE_TIME_WR
typedef union {
  struct {
    PORT_BE32(s32) A;
    PORT_BE32(s32) B;
  } W;
#ifdef __MWERKS__
  s64 v;
#endif
} SaveSlot801E4640Time;

#ifdef __MWERKS__
#define SAVE_TIME_RD(X) ((X).v)
#define SAVE_TIME_WR(X, V) ((X).v = (V))
#else
#define SAVE_TIME_RD(X) ((s64)((u64)(u32)PORT_RD32(s32, (X).W.A) << 32 | (u32)PORT_RD32(s32, (X).W.B)))
#define SAVE_TIME_WR(X, V) \
  (PORT_WR32(s32, (X).W.A, (s32)((u64)(V) >> 32)), PORT_WR32(s32, (X).W.B, (s32)(u32)(u64)(V)))
#endif

// what the console's card menu shows for the game, two lines
typedef struct CardComments {
  char TITLE[0x20];
  char DATE[0x20];
} CardComments;

// MAGIC and SAVE_VERSION, "FE8X" and a date
#define SAVE_MAGIC 0x46453858
#define SAVE_FORMAT 0x20050801
// a SUM with this value is not checked
#define SAVE_SUM_SKIP 0x12345678
// a higher SERIAL counts as 0
#define SAVE_SERIAL_LIMIT 0x100000

// what a block of the card holds
enum SaveState {
  SAVE_ERASED = 1,
  SAVE_FILE = 2,
  SAVE_SUSPEND = 3
};

// where the game goes on from a save (KIND). the names in the file menu are FM_BASES, FM_SALLY, FM_PART2 to 4 and FM_CLEAR
enum SaveKind {
  SAVE_IN_BASES = 1,
  SAVE_AT_DEPLOYMENT = 2,
  SAVE_NEW_GAME = 3,
  // made after a chapter, the next one comes
  SAVE_NEXT_CHAPTER = 4,
  // before a later part of a chapter
  SAVE_PART_2 = 5,
  SAVE_PART_3 = 6,
  SAVE_PART_4 = 7,
  SAVE_SUSPENDED = 8,
  // only the file menu shows it, for a save that was just made after a chapter
  SAVE_CHAPTER_CLEARED = 9,
  SAVE_TRIAL_MAP = 10
};

// a block header keeps the bytes of a card, the words are read with PORT_RD32 and written with PORT_WR32
typedef struct SaveSlot801E4640 {
  union {
    char TEXT[0x40];
    CardComments COMMENTS;
  };
  PORT_BE32(u32) MAGIC;
  PORT_BE32(u32) SAVE_VERSION;
  // counts up with every block that is written, so the highest is the newest
  PORT_BE32(u32) SERIAL;
  PORT_BE32(s32) SIZE;
  // over everything behind the header
  PORT_BE32(u32) SUM;
  u8 PAD54[4];
  SaveSlot801E4640Time TIME;
  u8 STATE;
  // tells the games the player has begun from each other
  u8 GAME_ID;
  // the place in the file menu, 0 to 4
  u8 FILE_ID;
  // for a suspend: the file it was made from
  u8 SUSPENDED_FILE;
  u8 CHAPTER;
  u8 KIND;
  u8 DIFFICULTY;
  u8 PAD67[0x70 - 0x67];
  Sys8033BFB8Wire SYS;
  u8 DATA[0x4000 - 0xB8];
} SaveSlot801E4640;

PORT_LAYOUT(SaveSlot801E4640_layout,
  sizeof(SaveSlot801E4640) == 0x4000 &&
  PORT_OFFSET(SaveSlot801E4640, MAGIC) == 0x40 && PORT_OFFSET(SaveSlot801E4640, COMMENTS.DATE) == 0x20 &&
  PORT_OFFSET(SaveSlot801E4640, SERIAL) == 0x48 &&
  PORT_OFFSET(SaveSlot801E4640, SUSPENDED_FILE) == 0x63 &&
  PORT_OFFSET(SaveSlot801E4640, SUM) == 0x50 && PORT_OFFSET(SaveSlot801E4640, SYS) == 0x70 &&
  PORT_OFFSET(SaveSlot801E4640, DATA) == 0xB8)

// a suspend has 0x2000 more bytes
typedef struct SaveBlock801E4640 {
  SaveSlot801E4640 SLOT;
  u8 TAIL[0x2000];
} SaveBlock801E4640;

// the file of the game on a card: a block for the console with the banner and the icon, six blocks for the five files of the menu and
// two for the suspend. a save goes to a block that is not in use, so the old one is still there when the write fails
#define CARD_FILE_SIZE 0x26000
#define SAVE_BLOCKS 6
#define SAVE_FILES 5
#define SUSPEND_BLOCKS 2
// the header and the system record of a block, all that is written to erase one
#define CARD_SECTOR 0x2000
typedef struct CardFile801E6198 {
  u8 ICON_BLOCK[0x2000];
  SaveSlot801E4640 CHAPTERS[6];
  SaveBlock801E4640 BLOCKS[2];
} CardFile801E6198;

PORT_LAYOUT(CardFile801E6198Layout,
  PORT_OFFSET(CardFile801E6198, CHAPTERS) == 0x2000 &&
  PORT_OFFSET(CardFile801E6198, BLOCKS) == 0x1A000 && sizeof(CardFile801E6198) == CARD_FILE_SIZE)

#endif
