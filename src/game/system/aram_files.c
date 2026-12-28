#include "m2c/m2c_prelude.h"
#include "game/port_os_clock.h"
#include "game/system/aram_blocks.h"
#include "game/system/aram_copies.h"
#include "game/proto/debug_functions.h"
#include "game/proto/system_functions_apart.h"
#include "game/proto/ident_base.h"
#include "game/proto/file_cache.h"
#include "game/proto/arena.h"
#include "game/proto/aram_files.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off

#ifdef PORT_GAME_SDK
typedef void (*ARQCallback)(u32);
void ARQPostRequest(void *REQUEST, u32 OWNER, u32 TYPE, u32 PRIORITY, u32 SOURCE, u32 DEST, u32 LENGTH, ARQCallback CALLBACK);
void DCFlushRange(void *ADDRESS, u32 SIZE);
void DCInvalidateRange(void *ADDRESS, u32 SIZE);
u32 OSGetTick(void);
s32 strcmp(const char *TEXT, const char *OTHER);
char *strrchr(const char *TEXT, int LETTER);
char *strcpy(char *TARGET, const char *TEXT);
#endif

// the strings in the order the original has them. the last three belong to a list of all blocks that is not in the game
static void tu_pool_lbl_80289100(const char **P) {
  P[0] = "ARAM::Reconstruct\222\206...\012";
  P[1] = "";
  P[2] = "ARAM::Reconstruct\216\236\212\324=%dms\012";
  P[3] = "/bf.cmp";
  P[4] = "C%06X A%06X(%7d)%4d %s\012";
  P[5] = "Total Size: %08X(%8d)\012";
  P[6] = "Cell Count: %8d\012";
}

#ifdef PORT_AURORA
Aram8033C270 ARAM_BLOCKS[ARAM_8033C270_COUNT];
Aram8033C270 *ARAM_KEPT_BLOCKS[ARAM_8033C270_COUNT];
Aram8033C270 *ARAM_USED;
Aram8033C270 *ARAM_FREE;
u32 ARAM_BASE;
s32 ARAM_SIZE;
volatile s32 ARAM_COPIES;
#else
// the blocks that stay, in their new order
extern Aram8033C270 *ARAM_KEPT_BLOCKS[ARAM_8033C270_COUNT];
#endif

static inline void forget_all_files(void) {
  u32 i;
  Aram8033C270 *BLOCK;

  BLOCK = ARAM_BLOCKS;
  for (i = ARAM_8033C270_COUNT; i != 0; i--) {
    BLOCK->SIZE = 0;
    BLOCK->FLAGS = 0;
    BLOCK++;
  }
  free_everything();
}

static inline u32 milliseconds(u32 TICKS) {
  return TICKS / ((GAME_OS_BUS_CLOCK / 4) / 1000);
}

static inline void drop_the_others(s32 *INDEX) {
  Aram8033C270 *BLOCK = ARAM_BLOCKS;

  for (*INDEX = 0; *INDEX < ARAM_8033C270_COUNT; BLOCK++, (*INDEX)++) {
    if (BLOCK->FLAGS & ARAM_KEPT) {
      BLOCK->FLAGS &= ~ARAM_KEPT;
    } else {
      BLOCK->FLAGS = (BLOCK->SIZE = 0);
    }
  }
}

static inline void clear_marks(void) {
  Aram8033C270 *BLOCK;
  for (BLOCK = ARAM_USED; BLOCK != NULL; BLOCK = BLOCK->NEXT) {
    BLOCK->FLAGS &= ~ARAM_KEPT;
  }
}

// marks the next file to keep, the one that was used the longest ago
static inline Aram8033C270 *keep_next(void) {
  u32 USED_AT = -1;
  Aram8033C270 *OLDEST = NULL;
  Aram8033C270 *BLOCK;
  for (BLOCK = ARAM_USED; BLOCK != NULL; BLOCK = BLOCK->NEXT) {
    if (!(BLOCK->FLAGS & ARAM_KEPT) && USED_AT > BLOCK->USED_AT) {
      USED_AT = BLOCK->USED_AT;
      OLDEST = BLOCK;
    }
  }
  if (OLDEST != NULL) OLDEST->FLAGS |= ARAM_KEPT;
  return OLDEST;
}

// the original passes nothing
#ifdef __MWERKS__
#define CACHE_HEAP() (*(u8 (*)(void))&CacheGetHeap)()
#else
#define CACHE_HEAP() CacheGetHeap(0)
#endif

#pragma push
#pragma use_lmw_stmw on
#pragma opt_lifetimes off
#pragma force_active on
// makes room: keeps files up to half of the memory, packs them together at its end and forgets the others. everything before them is
// one free block then. they are copied through the main memory, and without room for that all files are forgotten
void AramReconstruct(void) {
  u32 START;
  u32 HALF;
  u8 *TARGET;
  u8 *BUFFER;
  u32 USED;
  s32 COUNT;
  s32 i;
  s32 INDEX;
  Aram8033C270 *BLOCK;

  DebugPrint("ARAM::Reconstruct\222\206...\012");
  START = OSGetTick();
  while (ARAM_COPIES != 0) {
  }
  HALF = ARAM_SIZE >> 1;
  if (ArenaGetLargestFree((s8)CACHE_HEAP()) >= HALF) {
    TARGET = ArenaAllocForFile(-HALF, "", 0);
  } else {
    forget_all_files();
    return;
  }
  // the files that stay come into the buffer
  BUFFER = TARGET;
  USED = 0;
  clear_marks();
  COUNT = 0;
  do {
    ARAM_KEPT_BLOCKS[COUNT] = keep_next();
    BLOCK = ARAM_KEPT_BLOCKS[COUNT];
    if (BLOCK == NULL) break;
    if (HALF < USED + BLOCK->SIZE) {
      ARAM_KEPT_BLOCKS[COUNT] = NULL;
      break;
    }
    DCInvalidateRange(TARGET, BLOCK->SIZE);
    ARAM_COPIES++;
    ARQPostRequest(&BLOCK->REQUEST, 0, 1, 1, BLOCK->ADDRESS, (uptr)TARGET, BLOCK->SIZE, AramMoveDone);
    COUNT++;
    ARAM_KEPT_BLOCKS[COUNT - 1]->ADDRESS = ARAM_BASE + USED;
    USED += ARAM_KEPT_BLOCKS[COUNT - 1]->SIZE;
    TARGET += ARAM_KEPT_BLOCKS[COUNT - 1]->SIZE;
  } while (COUNT < ARAM_8033C270_COUNT);
  // the new list of the files
  for (i = 0; i < ARAM_8033C270_COUNT; i++) {
    if (ARAM_KEPT_BLOCKS[i] == NULL) break;
    if (i == 0) {
      ARAM_KEPT_BLOCKS[i]->PREV = NULL;
    } else {
      ARAM_KEPT_BLOCKS[i]->PREV = ARAM_KEPT_BLOCKS[i - 1];
    }
    if (i < ARAM_8033C270_COUNT - 1) {
      ARAM_KEPT_BLOCKS[i]->NEXT = ARAM_KEPT_BLOCKS[i + 1];
    } else {
      ARAM_KEPT_BLOCKS[i]->NEXT = NULL;
    }
  }
  ARAM_USED = ARAM_KEPT_BLOCKS[0];
  drop_the_others(&INDEX);
  // the free block, and the files behind it
  ARAM_FREE = unused_block();
  ARAM_FREE->PREV = NULL;
  ARAM_FREE->NEXT = NULL;
  ARAM_FREE->ADDRESS = ARAM_BASE;
  ARAM_FREE->SIZE = ARAM_SIZE - USED;
  for (i = 0; i < ARAM_8033C270_COUNT; i++) {
    if (ARAM_KEPT_BLOCKS[i] == NULL) break;
    ARAM_KEPT_BLOCKS[i]->ADDRESS += ARAM_FREE->SIZE;
  }
  ARAM_COPIES++;
  ARQPostRequest(&ARAM_FREE->REQUEST, 0, 0, 1, (uptr)BUFFER, ARAM_BASE + ARAM_FREE->SIZE, USED, AramMoveDone);
  while (ARAM_COPIES != 0) {
  }
  ArenaFree(BUFFER);
  DebugPrint("ARAM::Reconstruct\216\236\212\324=%dms\012", milliseconds(OSGetTick() - START));
}
#pragma pop

#pragma push
#pragma force_active on
// the block of a file, NULL when it isn't there
Aram8033C270 *AramFindFile(char *NAME) {
  u32 HASH = IdentHash(NAME);
  Aram8033C270 *BLOCK;
  for (BLOCK = ARAM_USED; BLOCK; BLOCK = BLOCK->NEXT) {
    if (BLOCK->SIZE != 0 && BLOCK->NAME_HASH == HASH && strcmp(BLOCK->NAME, NAME) == 0) {
      return BLOCK;
    }
  }
  return NULL;
}
#pragma pop

// takes a block out of its list and gives back the new first one
static inline Aram8033C270 *unlink_block(Aram8033C270 *LIST, Aram8033C270 *BLOCK) {
  if (BLOCK->NEXT != NULL) {
    BLOCK->NEXT->PREV = BLOCK->PREV;
  }
  if (BLOCK->PREV != NULL) {
    BLOCK->PREV->NEXT = BLOCK->NEXT;
  } else {
    LIST = BLOCK->NEXT;
  }
  return LIST;
}

static inline void drop_battle_files(void) {
  s32 i;
  Aram8033C270 *BLOCK;
  BLOCK = ARAM_BLOCKS;
  for (i = 0; i < ARAM_8033C270_COUNT; i++, BLOCK++) {
    if ((BLOCK->FLAGS & ARAM_BATTLE_FILE) && BLOCK->SIZE != 0) {
      ARAM_USED = unlink_block(ARAM_USED, BLOCK);
      ARAM_FREE = AramFreeBlock(ARAM_FREE, BLOCK);
    }
  }
}

#pragma push
#pragma use_lmw_stmw on
#pragma force_active on
// copies a file to the aram, CALLBACK gets CONTEXT when that is done. 0 when it doesn't fit
u8 AramStoreFile(char *NAME, void *DATA, s32 SIZE, AramCallback CALLBACK, void *CONTEXT) {
  Aram8033C270 *BLOCK;
  u8 FLAGS;
  char *FILE;

  if (ARAM_SIZE < SIZE) {
    return 0;
  }
  if (unused_block() == NULL) {
    return 0;
  }
  FLAGS = 0;
  // there is only one battle file, and its block always has the same size
  FILE = strrchr(NAME, '/');
  if (FILE != NULL && strcmp(FILE, "/bf.cmp") == 0) {
    drop_battle_files();
    FLAGS = ARAM_BATTLE_FILE;
    SIZE = 0x180000;
  }
  BLOCK = AramAllocBlock(SIZE);
  if (BLOCK == NULL) {
    return 0;
  }
  BLOCK->FLAGS |= FLAGS;
  ARAM_COPIES++;
  strcpy(BLOCK->NAME, NAME);
  BLOCK->CONTEXT = CONTEXT;
  BLOCK->CALLBACK = CALLBACK;
  BLOCK->NAME_HASH = IdentHash(NAME);
  BLOCK->USED_AT = GetSeconds();
  DCFlushRange(DATA, BLOCK->SIZE);
  ARQPostRequest(&BLOCK->REQUEST, 0, 0, 0, (uptr)DATA, BLOCK->ADDRESS, BLOCK->SIZE, AramCopyDone);
  return 1;
}
#pragma pop
