#ifndef GAME_ARENA_HEAPS_H
#define GAME_ARENA_HEAPS_H

// the game's heaps, up to 16 with a name each. they lie in the arena, some from its start upwards and some from its end downwards,
// and only the last one on either side can go. a heap begins with its header, and its blocks follow
struct Heap8032AB88;

typedef struct Blk8032AB88 {
  u8 pad0[8];
  struct Blk8032AB88 *prev;
  struct Blk8032AB88 *next;
  // with the header, a multiple of 32. negative in a block that was taken from the end (ArenaAllocBlockHigh)
  u32 size;
  struct Heap8032AB88 *owner;
} Blk8032AB88;

typedef struct Heap8032AB88 {
  // "HEAP"
  u32 magic;
  char name[0xC];
  // the heap that was the last one before it on the same side
  struct Heap8032AB88 *next;
  Blk8032AB88 *used;
  // in the order of their addresses
  Blk8032AB88 *free;
  s32 size;
} Heap8032AB88;

#define HEAP_COUNT 16

enum {
  HEAP8032AB88_ALIGNMENT = 32,
  HEAP8032AB88_EMPTY_PAYLOAD = 0x80,
  HEAP8032AB88_HEADER = (sizeof(Heap8032AB88) + HEAP8032AB88_ALIGNMENT - 1) & ~(HEAP8032AB88_ALIGNMENT - 1),
  BLK8032AB88_HEADER = (sizeof(Blk8032AB88) + HEAP8032AB88_ALIGNMENT - 1) & ~(HEAP8032AB88_ALIGNMENT - 1)
};

PORT_LAYOUT(Heap8032AB88_layout_check, sizeof(Heap8032AB88) == 0x20 && HEAP8032AB88_HEADER == 0x20)
PORT_LAYOUT(Blk8032AB88_layout_check, sizeof(Blk8032AB88) == 0x18 && BLK8032AB88_HEADER == 0x20)

PORT_C_BEGIN
extern Heap8032AB88 *ARENA_HEAPS[HEAP_COUNT];
// the arena
extern u8 *ARENA_BEGIN;
extern u8 *ARENA_END;
// the last heap from the start and the last one from the end
extern Heap8032AB88 *ARENA_LOW_HEAP;
extern Heap8032AB88 *ARENA_HIGH_HEAP;
// the one that new blocks come from
extern Heap8032AB88 *ARENA_CURRENT_HEAP;
PORT_C_END

#endif
