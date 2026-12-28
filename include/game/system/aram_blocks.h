#ifndef GAME_ARAM_BLOCKS_H
#define GAME_ARAM_BLOCKS_H

// the auxiliary memory (aram) keeps copies of files that were read from the disc, each in a block of its own. the blocks stand in two
// lists, both by their address: those with a file and those that are free. an entry of the table whose SIZE is 0 is not a block at all.
// when no free block is large enough, AramReconstruct keeps some of the files and makes one free block of the rest
typedef void (*AramCallback)(void *);

#ifdef PORT_AURORA
typedef uintptr_t AramRequestAddress;
#else
typedef u32 AramRequestAddress;
#endif

typedef struct Aram8033C270 {
#ifdef PORT_AURORA
  ARQRequest REQUEST;
#else
  u8 REQUEST[0x20];
#endif
  // called when the copy that runs is done
  AramCallback CALLBACK;
  void *CONTEXT;
  // the path of the file, and its IdentHash
  char NAME[43];
  u8 FLAGS;
  s32 NAME_HASH;
  // when it was last used, in seconds
  u32 USED_AT;
  struct Aram8033C270 *PREV;
  struct Aram8033C270 *NEXT;
  s32 SIZE;
  u32 ADDRESS;
} Aram8033C270;

PORT_LAYOUT(Aram8033C270NativeSize, sizeof(Aram8033C270) == 0x6C)
#ifdef PORT_AURORA
PORT_DISC_CHECK(PORT_OFFSET(Aram8033C270, CALLBACK) >= sizeof(ARQRequest))
#endif

#define ARAM_8033C270_COUNT 256

// the FLAGS: it stays when the files are packed together, and it holds a battle's file (/bf.cmp), which gives way to the next one
#define ARAM_KEPT 0x1
#define ARAM_BATTLE_FILE 0x2

extern Aram8033C270 ARAM_BLOCKS[ARAM_8033C270_COUNT];

// the blocks with a file and the free ones
extern Aram8033C270 *ARAM_USED;
extern Aram8033C270 *ARAM_FREE;
// where the memory for all of them begins, and its size
extern u32 ARAM_BASE;
extern s32 ARAM_SIZE;

// an entry of the table that is no block
static inline Aram8033C270 *unused_block(void) {
  Aram8033C270 *BLOCK = ARAM_BLOCKS;
  s32 i;
  for (i = ARAM_8033C270_COUNT - 1; i >= 0; i--, BLOCK++) {
    if (BLOCK->SIZE == 0) {
      return BLOCK;
    }
  }
  return NULL;
}

// everything is one free block
static inline void free_everything(void) {
  ARAM_USED = 0;
  ARAM_FREE = unused_block();
  ARAM_FREE->NEXT = 0;
  ARAM_FREE->PREV = 0;
  ARAM_FREE->SIZE = ARAM_SIZE;
  ARAM_FREE->ADDRESS = ARAM_BASE;
}

#endif
