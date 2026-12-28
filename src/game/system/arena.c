#include "m2c/m2c_prelude.h"
#include "game/system/arena_heaps.h"
#include "game/game_new.h"
#include "game/port_heap_lock.h"
#include "game/port_late_free.h"
#include "game/proto/debug_functions.h"
#include "game/proto/system_functions.h"
#include "game/proto/arena.h"
#include "game/proto/face_files.h"
#ifdef FEPOR_RUNTIME
#include "game/port_runtime.h"
#endif
#pragma force_active off
#pragma pool_strings on
#pragma readonly_strings on

#ifdef PORT_GAME_SDK
void *OSGetArenaHi(void);
void *OSGetArenaLo(void);
s32 strcmp(const char *, const char *);
char *strncpy(char *, const char *, u32);
#endif

PORT_C_BEGIN
void CacheForgetHeap(s32 HEAP);
void CacheSetHeap(s8 HEAP);
void CacheSweepHeap(s8 HEAP);
#ifdef __MWERKS__
s8 CacheGetHeap(s32 SIZE);
#else
u8 CacheGetHeap(s32 SIZE);
#endif
void ArenaFreeBlock(Heap8032AB88 *HEAP, Blk8032AB88 *BLOCK);
PORT_C_END

// where the header of a heap or a block ends, both are longer on a host
#ifdef __MWERKS__
#define HEADER_END(HEADER) ((u8 *)(HEADER) + sizeof(Heap8032AB88))
#else
template <typename T> static inline void *header_end(T *HEADER) {
  return reinterpret_cast<u8 *>(HEADER) +
    ((sizeof(*HEADER) + HEAP8032AB88_ALIGNMENT - 1) & ~(HEAP8032AB88_ALIGNMENT - 1u));
}
#define HEADER_END(HEADER) header_end(HEADER)
#endif

// the memory of a block. the original doesn't look whether there is a block
static inline void *payload_of(Blk8032AB88 *BLOCK) {
#ifndef __MWERKS__
  if (BLOCK == NULL) return NULL;
#endif
  return HEADER_END(BLOCK);
}

#pragma push
#pragma opt_loop_invariants off
// reports free blocks that touch each other, which must not happen
void ArenaCheckFreeBlocks(void) {
  Blk8032AB88 *OTHER;
  Blk8032AB88 *BLOCK;
  Blk8032AB88 *FIRST = ARENA_CURRENT_HEAP->free;

  for (BLOCK = FIRST; BLOCK != NULL; BLOCK = BLOCK->next) {
    for (OTHER = FIRST; OTHER != NULL; OTHER = OTHER->next) {
      if (BLOCK != OTHER) {
        if ((u8 *)OTHER == (u8 *)BLOCK + BLOCK->size) {
          DebugPrint("me+size=ta\012");
        }
        if ((u8 *)BLOCK == (u8 *)OTHER + OTHER->size) {
          DebugPrint("me=ta+size\012");
        }
      }
    }
  }
}
#pragma pop

// new and delete of the c++ code, and further down malloc and free with the file and the line of the caller
void *ArenaAllocTagged(u32 SIZE, void *TAG) {
#ifndef __MWERKS__
  if (SIZE > 0x7FFFFFFFu) return NULL;
#endif
  return payload_of(ArenaAllocBlock(ARENA_CURRENT_HEAP, SIZE));
}

void ArenaFreeTagged(void *MEMORY) {
  ArenaFree((u8 *)MEMORY);
}

PORT_C_ENTRY void __dl__FPv(void *MEMORY) {
  ArenaFree((u8 *)MEMORY);
}

void *ArenaAllocPlain(s32 SIZE) {
  return payload_of(ArenaAllocBlock(ARENA_CURRENT_HEAP, SIZE));
}

#ifdef __MWERKS__
sptr __nw__FUl(s32 SIZE) {
  return (sptr)payload_of(ArenaAllocBlock(ARENA_CURRENT_HEAP, SIZE));
}
#else
PORT_C_ENTRY void *__nw__FUl(u32 SIZE) {
  if (SIZE > 0x7FFFFFFFu) return NULL;
  return ArenaAllocPlain((s32)SIZE);
}
#endif

static inline s32 number_by_name(const char *NAME, Heap8032AB88 **HEAP) {
  s32 i;
  for (i = 0; i < HEAP_COUNT; i++, HEAP++) {
    if (*HEAP != NULL && strcmp(NAME, (*HEAP)->name) == 0) {
      return i;
    }
  }
  return -1;
}

// the number of a heap by its name
s32 ArenaFindHeap(char *NAME) {
  return number_by_name(NAME, ARENA_HEAPS);
}

#ifdef __MWERKS__
#define HEAP_GAME_ADDRESS(ADDRESS) ((uptr)(ADDRESS))
#else
#define HEAP_GAME_ADDRESS(ADDRESS) (0x80000000u + (u32)PORT_ADDR32(ADDRESS))
#endif

#pragma push
#pragma opt_loop_invariants off
#pragma force_active on
static inline void print_heaps(void) {
  Heap8032AB88 *HEAP;
  Heap8032AB88 **SLOT;
  s32 SIZE;
  s32 i;

  for (i = 0, SLOT = ARENA_HEAPS; i < HEAP_COUNT; i++, SLOT++) {
    HEAP = *SLOT;
    if (HEAP != NULL) {
      SIZE = HEAP->size;
      DebugPrint("\012");
      DebugPrint("================================================\012");
      DebugPrint("#%2d:[%08X-%08X](%7d) %s\012", i, HEAP, (u8 *)HEAP + SIZE, SIZE, (*SLOT)->name);
    }
  }
}

// a development kit has 48 megabytes
static inline void print_memory(void) {
  s32 MEGABYTES;

  MEGABYTES = 24;
  if (HEAP_GAME_ADDRESS(ARENA_BEGIN) > 0x81800000) {
    MEGABYTES = 48;
  }
  DebugPrint("\012");
  DebugPrint("%08X-%08X(%8d)  \203Q\201[\203\200\203L\203\205\201[\203u\202\314\203\201\203\202\203\212\213\363\212\324\012", 0x80000000, 0x80000000 + (MEGABYTES << 20), MEGABYTES << 20);
}

// script call ArenaDump: prints the memory of the console, the arena, what is free between the heaps, and the heaps
void vm_ArenaDump(void) {
  u8 *FREE_BEGIN;
  u8 *BEGIN;
  u8 *END;
  u8 *FREE_END;

  print_memory();
  BEGIN = ARENA_BEGIN;
  END = ARENA_END;
  DebugPrint("%08X-%08X(%8d)  \203}\203l\201[\203W\203\203\202\252\212\307\227\235\202\265\202\304\202\242\202\351\203\201\203\202\203\212\213\363\212\324\012", BEGIN, END, END - BEGIN);
  if (ARENA_LOW_HEAP != NULL) {
    FREE_BEGIN = (u8 *)ARENA_LOW_HEAP + ARENA_LOW_HEAP->size;
  } else {
    FREE_BEGIN = ARENA_BEGIN;
  }
  FREE_END = ARENA_HIGH_HEAP ? (u8 *)ARENA_HIGH_HEAP : ARENA_END;
  DebugPrint("%08X-%08X(%8d)  \214\273\215\335\202\314\213\363\202\253\203A\203\212\201[\203i\213\363\212\324\012", FREE_BEGIN, FREE_END, FREE_END - FREE_BEGIN);
  print_heaps();
}
#pragma pop

static inline u8 is_greater(u32 A, u32 B) { return A > B; }

static inline u32 largest_payload(Heap8032AB88 *HEAP) {
  Blk8032AB88 *BLOCK;
  u32 LARGEST = 0;
  for (BLOCK = HEAP->free; BLOCK != NULL; BLOCK = BLOCK->next) {
    if (!is_greater(LARGEST, BLOCK->size)) {
      LARGEST = BLOCK->size;
    }
  }
#ifdef __MWERKS__
  return LARGEST - BLK8032AB88_HEADER;
#else
  return LARGEST >= BLK8032AB88_HEADER ? LARGEST - BLK8032AB88_HEADER : 0;
#endif
}

// the largest block a heap could give, or the current heap for a negative number
u32 ArenaGetLargestFree(s32 NUMBER) {
  u32 SIZE;

#ifdef FEPOR_RUNTIME
  fepor_late_free_size_asked();
#endif
  PORT_HEAP_LOCK();
  if (NUMBER < 0) {
    SIZE = largest_payload(ARENA_CURRENT_HEAP);
    PORT_HEAP_UNLOCK();
    return SIZE;
  }
  SIZE = largest_payload(ARENA_HEAPS[NUMBER]);
  PORT_HEAP_UNLOCK();
  return SIZE;
}

// gives memory back to the heap it came from
void ArenaFree(u8 *MEMORY) {
  if (MEMORY != NULL) {
    // rule: bytes the allocator stores a header before the allocation
    Blk8032AB88 *BLOCK = (Blk8032AB88 *)(MEMORY - BLK8032AB88_HEADER);
#ifdef FEPOR_RUNTIME
    if (fepor_late_free(MEMORY)) return;
    fepor_heap_freeing(BLOCK);
#endif
    ArenaFreeBlock(BLOCK->owner, BLOCK);
  }
}

// memory from the heap that the file cache uses for a file of this size, from another heap, and from the current one. for a
// negative size the block comes from the end of the heap
void *ArenaAllocForFile(s32 SIZE, char *FILE, s32 LINE) {
  return payload_of(ArenaAllocBlock(ARENA_HEAPS[CacheGetHeap(SIZE)], SIZE));
}

void *ArenaAllocFrom(s32 NUMBER, s32 SIZE, void *FILE, s32 LINE) {
  return payload_of(ArenaAllocBlock(ARENA_HEAPS[NUMBER], SIZE));
}

void *ArenaAlloc(s32 SIZE, char *FILE, s32 LINE) {
  return payload_of(ArenaAllocBlock(ARENA_CURRENT_HEAP, SIZE));
}

static inline Blk8032AB88 *last_block(Blk8032AB88 *BLOCK) {
  while (BLOCK->next != NULL) {
    BLOCK = BLOCK->next;
  }
  return BLOCK;
}

// makes the last heap from the start longer, or shorter for a negative number
void ArenaExtendLowHeap(s32 BYTES) {
  Heap8032AB88 *HEAP;
  Blk8032AB88 *LAST;

  PORT_HEAP_LOCK();
  HEAP = ARENA_LOW_HEAP;
  LAST = last_block(HEAP->free);
  HEAP->size += BYTES;
  LAST->size += BYTES;
  PORT_HEAP_UNLOCK();
}

static inline void use_by_name(const char *NAME, Heap8032AB88 **HEAP) {
  s32 i;
  for (i = 0; i < HEAP_COUNT; i++, HEAP++) {
    if (*HEAP != NULL && strcmp(NAME, (*HEAP)->name) == 0) {
      ARENA_CURRENT_HEAP = ARENA_HEAPS[i];
      return;
    }
  }
}

// makes another heap the current one, by its name or its number
void ArenaUseHeapByName(const char *NAME) {
  use_by_name(NAME, ARENA_HEAPS);
}

void ArenaUseHeap(sptr NUMBER) {
  ARENA_CURRENT_HEAP = ARENA_HEAPS[NUMBER];
}

static inline s32 number_of(Heap8032AB88 *HEAP) {
  s32 i;
  for (i = 0; i < HEAP_COUNT; i++) {
    if (ARENA_HEAPS[i] == HEAP) return i;
  }
  return -1;
}

// the number of the current heap
sptr ArenaGetHeap(void) {
  return number_of(ARENA_CURRENT_HEAP);
}

#pragma push
#pragma use_lmw_stmw on
// ends the last heap from the end, with all that is in it. when it was the current one, the heap before it is that now. the
// other one ends the last heap from the start
void ArenaDestroyHighHeap(void) {
  s32 NUMBER;
  s32 CURRENT;
  s32 BEFORE;
  s32 WAS_CURRENT;
  Heap8032AB88 *HEAP;

  NUMBER = number_of(ARENA_HIGH_HEAP);
  DebugPrint("\203q\201[\203v%s\202\315\224j\212\374\202\263\202\352\202\334\202\267\012", ARENA_HIGH_HEAP->name);
  CURRENT = number_of(ARENA_CURRENT_HEAP);
  WAS_CURRENT = !(CURRENT - NUMBER);
  ARENA_HIGH_HEAP = ARENA_HIGH_HEAP->next;
  HEAP = ARENA_HEAPS[NUMBER];
#ifdef FEPOR_RUNTIME
  while (fepor_late_free_need()) {}
#endif
  FacesFreeInRange((uptr)HEAP, HEAP->size);
  CacheForgetHeap(number_of(HEAP));
#ifdef FEPOR_RUNTIME
  fepor_heap_destroyed(HEAP);
#endif
  ARENA_HEAPS[NUMBER] = NULL;
  if (ARENA_HIGH_HEAP != NULL) {
    BEFORE = number_of(ARENA_HIGH_HEAP);
    if ((u8)WAS_CURRENT) {
      ARENA_CURRENT_HEAP = ARENA_HEAPS[BEFORE];
      CacheSetHeap(BEFORE);
    }
  }
}

void ArenaDestroyLowHeap(void) {
  s32 NUMBER;
  s32 WAS_CURRENT;
  Heap8032AB88 *HEAP;
  s32 BEFORE;

  NUMBER = number_of(ARENA_LOW_HEAP);
  DebugPrint("\203q\201[\203v%s\202\315\224j\212\374\202\263\202\352\202\334\202\267\012", ARENA_LOW_HEAP->name);
  WAS_CURRENT = !(number_of(ARENA_CURRENT_HEAP) - NUMBER);
  ARENA_LOW_HEAP = ARENA_LOW_HEAP->next;
  HEAP = ARENA_HEAPS[NUMBER];
#ifdef FEPOR_RUNTIME
  while (fepor_late_free_need()) {}
#endif
  FacesFreeInRange((uptr)HEAP, HEAP->size);
  CacheForgetHeap(number_of(HEAP));
#ifdef FEPOR_RUNTIME
  fepor_heap_destroyed(HEAP);
#endif
  ARENA_HEAPS[NUMBER] = NULL;
  if (ARENA_LOW_HEAP != NULL) {
    BEFORE = number_of(ARENA_LOW_HEAP);
    if ((u8)WAS_CURRENT) {
      ARENA_CURRENT_HEAP = ARENA_HEAPS[BEFORE];
      CacheSetHeap(BEFORE);
    }
  }
}
#pragma pop

static inline void find_free_number(s32 *NUMBER) {
  s32 i;
  for (i = 0; i < HEAP_COUNT; i++) {
    if (ARENA_HEAPS[i] == NULL) {
      *NUMBER = i;
      return;
    }
  }
  *NUMBER = -1;
}

#pragma push
#pragma cplusplus on
inline void *operator new(PORT_SIZE_T SIZE, void *STORAGE) { return STORAGE; }

struct FreeNumber { s32 VALUE; };

// where a new heap goes: below the last one from the end, or above the last one from the start
struct HeapFromEnd {
  u32 SIZE;
  Heap8032AB88 *HEAP;
  HeapFromEnd(u32 BYTES) {
    SIZE = (BYTES + HEAP8032AB88_ALIGNMENT - 1) & ~(HEAP8032AB88_ALIGNMENT - 1);
    if (ARENA_HIGH_HEAP != 0) {
      HEAP = (Heap8032AB88 *)((u8 *)ARENA_HIGH_HEAP - SIZE);
    } else {
      HEAP = (Heap8032AB88 *)(ARENA_END - SIZE);
    }
  }
};

struct HeapFromStart {
  u32 SIZE;
  Heap8032AB88 *HEAP;
  HeapFromStart(u32 BYTES) {
    SIZE = (BYTES + HEAP8032AB88_ALIGNMENT - 1) & ~(HEAP8032AB88_ALIGNMENT - 1);
    if (ARENA_LOW_HEAP != 0) {
      HEAP = (Heap8032AB88 *)((u8 *)ARENA_LOW_HEAP + ARENA_LOW_HEAP->size);
    } else {
      HEAP = (Heap8032AB88 *)ARENA_BEGIN;
    }
  }
};

// the header of a heap with one free block for all of it
#define INIT_HEAP(PLACE, NAME) \
  new (PLACE.HEAP) Heap8032AB88; \
  strncpy(PLACE.HEAP->name, NAME, sizeof(PLACE.HEAP->name) - 1); \
  PLACE.HEAP->name[sizeof(PLACE.HEAP->name) - 1] = 0; \
  PLACE.HEAP->next = 0; \
  PLACE.HEAP->size = PLACE.SIZE; \
  PLACE.HEAP->used = 0; \
  PLACE.HEAP->free = new (HEADER_END(PLACE.HEAP)) Blk8032AB88; \
  PLACE.HEAP->magic = 0x48454150; \
  PLACE.HEAP->free->next = 0; \
  PLACE.HEAP->free->prev = 0; \
  PLACE.HEAP->free->size = PLACE.HEAP->size - HEAP8032AB88_HEADER

// makes a heap at the end of the arena, and the next one a heap at its start. both become the current heap. returns the number
extern "C" s32 ArenaCreateHighHeap(const char *NAME, s32 BYTES) {
  FreeNumber NUMBER;

  HeapFromEnd PLACE(BYTES);
  find_free_number(&NUMBER.VALUE);
  INIT_HEAP(PLACE, NAME);
#ifdef FEPOR_RUNTIME
  fepor_heap_created(PLACE.HEAP);
#endif
  ARENA_HEAPS[NUMBER.VALUE] = PLACE.HEAP;
  ARENA_CURRENT_HEAP = ARENA_HEAPS[NUMBER.VALUE];
  CacheSetHeap(NUMBER.VALUE);
  DebugPrint("0x%08X\202\311%s\202\306\226\274\225t\202\257\202\347\202\352\202\275%dkbyte\202\314\203q\201[\203v\202\360\215\354\220\254\202\265\202\334\202\265\202\275\012", PLACE.HEAP, NAME, PLACE.SIZE >> 10);
  PLACE.HEAP->next = ARENA_HIGH_HEAP;
  ARENA_HIGH_HEAP = PLACE.HEAP;
  return NUMBER.VALUE;
}

extern "C" s32 ArenaCreateLowHeap(const char *NAME, u32 BYTES) {
  FreeNumber NUMBER;

  HeapFromStart PLACE(BYTES);
  find_free_number(&NUMBER.VALUE);
  INIT_HEAP(PLACE, NAME);
#ifdef FEPOR_RUNTIME
  fepor_heap_created(PLACE.HEAP);
#endif
  ARENA_HEAPS[NUMBER.VALUE] = PLACE.HEAP;
  ARENA_CURRENT_HEAP = ARENA_HEAPS[NUMBER.VALUE];
  CacheSetHeap(NUMBER.VALUE);
  DebugPrint("0x%08X\202\311%s\202\306\226\274\225t\202\257\202\347\202\352\202\275%dkbyte\202\314\203q\201[\203v\202\360\215\354\220\254\202\265\202\334\202\265\202\275\012", PLACE.HEAP, NAME, PLACE.SIZE >> 10);
  PLACE.HEAP->next = ARENA_LOW_HEAP;
  ARENA_LOW_HEAP = PLACE.HEAP;
  return NUMBER.VALUE;
}
#pragma pop

// what is left between the heaps on both sides
s32 ArenaGetFreeSize(void) {
  u8 *BEGIN = ARENA_LOW_HEAP ? (u8 *)ARENA_LOW_HEAP + ARENA_LOW_HEAP->size : ARENA_BEGIN;
  u8 *END = ARENA_HIGH_HEAP ? (u8 *)ARENA_HIGH_HEAP : ARENA_END;
  return END - BEGIN;
}

#pragma push
#pragma force_active on
// takes the arena over when the game starts
void ArenaInitialize(void) {
  u32 i;

  ARENA_BEGIN = (u8 *)OSGetArenaLo();
  ARENA_END = (u8 *)OSGetArenaHi();
  ARENA_LOW_HEAP = NULL;
  ARENA_HIGH_HEAP = NULL;
  for (i = 0; i < HEAP_COUNT; i++) {
    ARENA_HEAPS[i] = 0;
  }
  DebugPrint("Arena::Initialize()\012");
  DebugPrint("\210\310\211\272\202\314\203\201\203\202\203\212\227\314\210\346\202\360\212\307\227\235\202\265\202\334\202\267(0x%08X-0x%08X)\012", ARENA_BEGIN, ARENA_END);
}
#pragma pop

static inline Blk8032AB88 *unlink_block(Blk8032AB88 *FIRST, Blk8032AB88 *BLOCK) {
  if (BLOCK->next != 0) {
    BLOCK->next->prev = BLOCK->prev;
  }
  if (BLOCK->prev != 0) {
    BLOCK->prev->next = BLOCK->next;
  } else {
    FIRST = BLOCK->next;
  }
  return FIRST;
}

// puts a free block between two others and joins it with those it touches
#define LINK_FREE_BLOCK(FIRST, BLOCK, PREV, NEXT) \
  BLOCK->next = NEXT; \
  BLOCK->prev = PREV; \
  if (NEXT != NULL) { \
    NEXT->prev = BLOCK; \
    if ((u8 *)BLOCK + BLOCK->size == (u8 *)NEXT) { \
      BLOCK->size += NEXT->size; \
      NEXT = NEXT->next; \
      BLOCK->next = NEXT; \
      if (NEXT != NULL) { \
        NEXT->prev = BLOCK; \
      } \
    } \
  } \
  if (PREV != NULL) { \
    PREV->next = BLOCK; \
    if ((u8 *)PREV + PREV->size == (u8 *)BLOCK) { \
      PREV->size += BLOCK->size; \
      PREV->next = NEXT; \
      if (NEXT != NULL) { \
        NEXT->prev = PREV; \
      } \
    } \
  } else { \
    FIRST = BLOCK; \
  }

// looks for the place from the end of the list, where blocks taken from the end of the heap belong
static inline Blk8032AB88 *free_from_end(Blk8032AB88 *FIRST, Blk8032AB88 *BLOCK) {
  Blk8032AB88 *PREV;
  Blk8032AB88 *NEXT;

  PREV = NULL;
  NEXT = FIRST;
  while (NEXT != NULL) {
    PREV = NEXT;
    NEXT = NEXT->next;
  }
  while (PREV != NULL) {
    if (PREV <= BLOCK) break;
    NEXT = PREV;
    PREV = PREV->prev;
  }
  LINK_FREE_BLOCK(FIRST, BLOCK, PREV, NEXT)
  return FIRST;
}

static inline Blk8032AB88 *free_from_start(Blk8032AB88 *FIRST, Blk8032AB88 *BLOCK) {
  Blk8032AB88 *PREV;
  Blk8032AB88 *NEXT;

  PREV = NULL;
  NEXT = FIRST;
  while (NEXT != NULL) {
    if (BLOCK <= NEXT) break;
    PREV = NEXT;
    NEXT = NEXT->next;
  }
  LINK_FREE_BLOCK(FIRST, BLOCK, PREV, NEXT)
  return FIRST;
}

PORT_C_ENTRY void ArenaFreeBlock(Heap8032AB88 *HEAP, Blk8032AB88 *BLOCK) {
  PORT_HEAP_LOCK();
  if ((s32)BLOCK->size < 0) {
    BLOCK->size = -BLOCK->size;
    HEAP->used = unlink_block(HEAP->used, BLOCK);
    HEAP->free = free_from_end(HEAP->free, BLOCK);
  } else {
    HEAP->used = unlink_block(HEAP->used, BLOCK);
    HEAP->free = free_from_start(HEAP->free, BLOCK);
  }
  PORT_HEAP_UNLOCK();
}

#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on
// the smallest free block that is large enough
static inline Blk8032AB88 *find_free_block(Heap8032AB88 *HEAP, u32 SIZE) {
  Blk8032AB88 *BLOCK;
  Blk8032AB88 *BEST = 0;
  u32 SMALLEST = 0x7FFFFFFF;
  for (BLOCK = HEAP->free; BLOCK != 0; BLOCK = BLOCK->next) {
    if (BLOCK->size <= SMALLEST && BLOCK->size >= SIZE) {
      SMALLEST = BLOCK->size;
      BEST = BLOCK;
    }
  }
  return BEST;
}

static inline Blk8032AB88 *append_block(Blk8032AB88 *FIRST, Blk8032AB88 *BLOCK) {
  Blk8032AB88 *LAST = FIRST;
  if (LAST != 0) {
    while (LAST->next != 0) {
      LAST = LAST->next;
    }
  }
  BLOCK->next = 0;
  BLOCK->prev = LAST;
  if (LAST != 0) {
    LAST->next = BLOCK;
  }
  return FIRST ? FIRST : BLOCK;
}

struct HeapDumpEntry {
  Heap8032AB88 *HEAP;
  s32 SIZE;
  HeapDumpEntry(Heap8032AB88 *OWNER) : HEAP(OWNER), SIZE(HEAP->size) {}
};

// what ArenaDump prints. SHOWN is the heap it is at
static inline void print_all(Heap8032AB88 *&SHOWN) {
  s32 i;
  u8 *BEGIN;
  u8 *END;
  s32 MEGABYTES;

  MEGABYTES = 24;
  if (HEAP_GAME_ADDRESS(ARENA_BEGIN) > 0x81800000) {
    MEGABYTES = 48;
  }
  DebugPrint("\n");
  DebugPrint("%08X-%08X(%8d)  \203Q\201[\203\200\203L\203\205\201[\203u\202\314\203\201\203\202\203\212\213\363\212\324\n", 0x80000000u, (unsigned int)((MEGABYTES << 20) + 0x80000000u), (int)(MEGABYTES << 20));
  DebugPrint("%08X-%08X(%8d)  \203}\203l\201[\203W\203\203\202\252\212\307\227\235\202\265\202\304\202\242\202\351\203\201\203\202\203\212\213\363\212\324\n", HEAP_GAME_ADDRESS(ARENA_BEGIN), HEAP_GAME_ADDRESS(ARENA_END), (int)(ARENA_END - ARENA_BEGIN));
  BEGIN = ARENA_LOW_HEAP ? (u8 *)ARENA_LOW_HEAP + ARENA_LOW_HEAP->size : ARENA_BEGIN;
  END = ARENA_HIGH_HEAP ? (u8 *)ARENA_HIGH_HEAP : ARENA_END;
  DebugPrint("%08X-%08X(%8d)  \214\273\215\335\202\314\213\363\202\253\203A\203\212\201[\203i\213\363\212\324\n", HEAP_GAME_ADDRESS(BEGIN), HEAP_GAME_ADDRESS(END), (int)(END - BEGIN));
  for (i = 0; i < HEAP_COUNT; i++) {
    SHOWN = ARENA_HEAPS[i];
    if (SHOWN != 0) {
      HeapDumpEntry ENTRY(SHOWN);
      DebugPrint("\n");
      DebugPrint("================================================\n");
      DebugPrint("#%2d:[%08X-%08X](%7d) %s\n", (int)i, HEAP_GAME_ADDRESS(ENTRY.HEAP), HEAP_GAME_ADDRESS((u8 *)ENTRY.HEAP + ENTRY.SIZE), (int)ENTRY.SIZE, ARENA_HEAPS[i]->name);
    }
  }
}

struct AllocationRequest {
  Heap8032AB88 *HEAP;
  u32 SIZE;
  AllocationRequest(Heap8032AB88 *OWNER, u32 BYTES) : HEAP(OWNER), SIZE((BYTES + BLK8032AB88_HEADER + HEAP8032AB88_ALIGNMENT - 1) & ~(HEAP8032AB88_ALIGNMENT - 1)) {}
};

// a block from the end of a heap, ArenaAllocBlock has the ones from the start. a heap without a block that is large enough first
// makes the file cache give memory back
extern "C" Blk8032AB88 *ArenaAllocBlockHigh(Heap8032AB88 *HEAP, u32 BYTES) {
#ifdef __MWERKS__
  Heap8032AB88 *SHOWN;
#else
  Heap8032AB88 *SHOWN = HEAP;
#endif
  Blk8032AB88 *BLOCK;
  u32 REMAINING;

#ifndef __MWERKS__
  if (!HEAP || BYTES > 0x7FFFFFFFu - BLK8032AB88_HEADER - HEAP8032AB88_ALIGNMENT) return NULL;
#endif
  AllocationRequest REQUEST(HEAP, BYTES);
  PORT_HEAP_LOCK();
  BLOCK = find_free_block(REQUEST.HEAP, REQUEST.SIZE);
#ifdef FEPOR_RUNTIME
  while (BLOCK == 0) {
    PORT_HEAP_UNLOCK();
    const int MORE = fepor_late_free_need();
    PORT_HEAP_LOCK();
    if (!MORE) break;
    BLOCK = find_free_block(REQUEST.HEAP, REQUEST.SIZE);
  }
#endif
  if (BLOCK == 0) {
    // the purge waits for the cache thread, which frees blocks through the lock
    PORT_HEAP_UNLOCK();
    print_all(SHOWN);
    CacheSweepHeap(number_of(REQUEST.HEAP));
    PORT_HEAP_LOCK();
    BLOCK = find_free_block(REQUEST.HEAP, REQUEST.SIZE);
    print_all(SHOWN);
#ifndef __MWERKS__
    if (!BLOCK) {
      PORT_HEAP_UNLOCK();
      return NULL;
    }
#endif
  }
  REMAINING = BLOCK->size - REQUEST.SIZE;
  if (REMAINING < BLK8032AB88_HEADER + HEAP8032AB88_ALIGNMENT) {
    // nothing worth keeping would be left, so it goes as a whole
    REQUEST.HEAP->free = unlink_block(REQUEST.HEAP->free, BLOCK);
    BLOCK->owner = REQUEST.HEAP;
  } else {
    BLOCK->size = REMAINING;
    BLOCK = (Blk8032AB88 *)((u8 *)BLOCK + REMAINING);
    BLOCK->size = -REQUEST.SIZE;
    BLOCK->owner = REQUEST.HEAP;
  }
  REQUEST.HEAP->used = append_block(REQUEST.HEAP->used, BLOCK);
  PORT_HEAP_UNLOCK();
#ifdef FEPOR_RUNTIME
  fepor_heap_allocated(BLOCK);
#endif
  return BLOCK;
}
#pragma pop
