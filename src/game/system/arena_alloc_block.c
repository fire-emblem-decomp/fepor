#include "m2c/m2c_prelude.h"
#include "game/system/arena_heaps.h"
#include "game/port_heap_lock.h"
#include "game/port_late_free.h"
#include "game/proto/debug_functions.h"
#include "game/proto/system_functions.h"
#include "game/proto/file_cache.h"
#include "game/proto/arena.h"
#ifdef FEPOR_RUNTIME
#include "game/port_runtime.h"
#endif
#ifndef __MWERKS__
#ifdef PORT_AURORA
#include <string.h>
#else
void *memset(void *, s32, u32);
#endif
#endif
#pragma force_active off
#pragma use_lmw_stmw on
#pragma pool_strings on

// the linker leaves it out. it puts the first texts of the heaps' string pool in front (arena.c)
void ArenaAllocBlock_pad(void) {
  DebugPrint("me+size=ta\n");
  DebugPrint("me=ta+size\n");
}

static inline s32 number_of(Heap8032AB88 *HEAP) {
  s32 i;
  for (i = 0; i < HEAP_COUNT; i++) {
    if (ARENA_HEAPS[i] == HEAP) return i;
  }
  return -1;
}

// the smallest free block that is large enough
static inline Blk8032AB88 *find_free_block(Heap8032AB88 *HEAP, u32 SIZE) {
  Blk8032AB88 *BLOCK;
  Blk8032AB88 *BEST = NULL;
  u32 SMALLEST = 0x7FFFFFFF;
  for (BLOCK = HEAP->free; BLOCK != NULL; BLOCK = BLOCK->next) {
    if (BLOCK->size <= SMALLEST && BLOCK->size >= SIZE) {
      SMALLEST = BLOCK->size;
      BEST = BLOCK;
    }
  }
  return BEST;
}

static inline Blk8032AB88 *unlink_block(Blk8032AB88 *FIRST, Blk8032AB88 *BLOCK) {
  if (BLOCK->next != NULL) {
    BLOCK->next->prev = BLOCK->prev;
  }
  if (BLOCK->prev != NULL) {
    BLOCK->prev->next = BLOCK->next;
  } else {
    FIRST = BLOCK->next;
  }
  return FIRST;
}

#ifdef __MWERKS__
#define HEAP_GAME_ADDRESS(ADDRESS) ((u32)(ADDRESS))
#else
#define HEAP_GAME_ADDRESS(ADDRESS) (0x80000000u + (u32)PORT_ADDR32(ADDRESS))
#endif

typedef struct MemoryRange {
  u32 BEGIN;
  u32 END;
} MemoryRange;

static inline void print_heap(s32 NUMBER, Heap8032AB88 **SLOT) {
  u32 BEGIN = HEAP_GAME_ADDRESS(*SLOT);
  s32 SIZE = (*SLOT)->size;
  DebugPrint("\n");
  DebugPrint("================================================\n");
  DebugPrint("#%2d:[%08X-%08X](%7d) %s\n", NUMBER, BEGIN, BEGIN + SIZE, SIZE, (*SLOT)->name);
}

// what ArenaDump prints. a development kit has 48 megabytes
static inline void print_all(void) {
  Heap8032AB88 *HEAP;
  s32 i;
  s32 MEGABYTES;
  MemoryRange MANAGED;
  MemoryRange FREE;

  MEGABYTES = 24;
  if (HEAP_GAME_ADDRESS(ARENA_BEGIN) > 0x81800000) {
    MEGABYTES = 48;
  }
  DebugPrint("\n");
  DebugPrint("%08X-%08X(%8d)  \203Q\201[\203\200\203L\203\205\201[\203u\202\314\203\201\203\202\203\212\213\363\212\324\n", 0x80000000, (MEGABYTES << 20) + 0x80000000, MEGABYTES << 20);
  MANAGED.END = HEAP_GAME_ADDRESS(ARENA_END);
  MANAGED.BEGIN = HEAP_GAME_ADDRESS(ARENA_BEGIN);
  DebugPrint("%08X-%08X(%8d)  \203}\203l\201[\203W\203\203\202\252\212\307\227\235\202\265\202\304\202\242\202\351\203\201\203\202\203\212\213\363\212\324\n", MANAGED.BEGIN, MANAGED.END, MANAGED.END - MANAGED.BEGIN);
  FREE.BEGIN = HEAP_GAME_ADDRESS(ARENA_LOW_HEAP ? (u8 *)ARENA_LOW_HEAP + ARENA_LOW_HEAP->size : ARENA_BEGIN);
  FREE.END = HEAP_GAME_ADDRESS(ARENA_HIGH_HEAP ? (u8 *)ARENA_HIGH_HEAP : ARENA_END);
  DebugPrint("%08X-%08X(%8d)  \214\273\215\335\202\314\213\363\202\253\203A\203\212\201[\203i\213\363\212\324\n", FREE.BEGIN, FREE.END, FREE.END - FREE.BEGIN);
  for (i = 0; i < HEAP_COUNT; i++) {
    HEAP = ARENA_HEAPS[i];
    if (HEAP != NULL) {
      print_heap(i, &ARENA_HEAPS[i]);
    }
  }
}

// a block from the start of a heap, or from its end for a negative size. a heap without a block that is large enough first makes
// the file cache give memory back
Blk8032AB88 *ArenaAllocBlock(Heap8032AB88 *HEAP, s32 REQUEST) {
  Blk8032AB88 *BLOCK;
  Blk8032AB88 *NEXT;
  u32 REMAINING;
#ifndef __MWERKS__
  s32 EMPTY;

  if (!HEAP || REQUEST == (-0x7FFFFFFF - 1) ||
      REQUEST > 0x7FFFFFFF - BLK8032AB88_HEADER - HEAP8032AB88_ALIGNMENT) return NULL;
#endif
  if (REQUEST < 0) {
    return ArenaAllocBlockHigh(HEAP, -REQUEST);
  }
#ifndef __MWERKS__
  // natively a zero byte block's payload address is the next block's header and the words after it,
  // which the loaders of an empty file read and byte swap as their header and body. here the block gets
  // zeroed payload for the largest such read: a 0x20 module header and the 0x60 model header behind it
  EMPTY = REQUEST == 0;
  if (EMPTY) REQUEST = HEAP8032AB88_EMPTY_PAYLOAD;
#endif
  REQUEST = (REQUEST + BLK8032AB88_HEADER + HEAP8032AB88_ALIGNMENT - 1) & ~(HEAP8032AB88_ALIGNMENT - 1);
  PORT_HEAP_LOCK();
  BLOCK = find_free_block(HEAP, REQUEST);
#ifdef FEPOR_RUNTIME
  while (BLOCK == NULL) {
    s32 MORE;
    PORT_HEAP_UNLOCK();
    MORE = fepor_late_free_need();
    PORT_HEAP_LOCK();
    if (!MORE) break;
    BLOCK = find_free_block(HEAP, REQUEST);
  }
#endif
  if (BLOCK == NULL) {
    // the purge waits for the cache thread, which frees blocks through the lock
    PORT_HEAP_UNLOCK();
    print_all();
    CacheSweepHeap(number_of(HEAP));
    PORT_HEAP_LOCK();
    BLOCK = find_free_block(HEAP, REQUEST);
    print_all();
#ifndef __MWERKS__
    if (!BLOCK) {
      PORT_HEAP_UNLOCK();
      return NULL;
    }
#endif
  }
  REMAINING = BLOCK->size - REQUEST;
  if (REMAINING < BLK8032AB88_HEADER + HEAP8032AB88_ALIGNMENT) {
    // nothing worth keeping would be left, so it goes as a whole
    HEAP->free = unlink_block(HEAP->free, BLOCK);
    BLOCK->owner = HEAP;
  } else {
    BLOCK->size = REQUEST;
    NEXT = (Blk8032AB88 *)((u8 *)BLOCK + REQUEST);
    BLOCK->owner = HEAP;
    NEXT->size = REMAINING;
    NEXT->prev = BLOCK->prev;
    NEXT->next = BLOCK->next;
    if (NEXT->next != NULL) {
      NEXT->next->prev = NEXT;
    }
    if (NEXT->prev != NULL) {
      NEXT->prev->next = NEXT;
    } else {
      HEAP->free = NEXT;
    }
  }
  NEXT = HEAP->used;
  BLOCK->next = NEXT;
  BLOCK->prev = NULL;
  if (NEXT != NULL) {
    NEXT->prev = BLOCK;
  }
  HEAP->used = BLOCK;
  PORT_HEAP_UNLOCK();
#ifdef FEPOR_RUNTIME
  fepor_heap_allocated(BLOCK);
#endif
#ifndef __MWERKS__
  // the payload starts after the aligned block header
  if (EMPTY) memset((void *)((uptr)BLOCK + BLK8032AB88_HEADER), 0, HEAP8032AB88_EMPTY_PAYLOAD);
#endif
  return BLOCK;
}
