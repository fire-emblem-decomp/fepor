#ifndef GAME_CACHE_ENTRY_H
#define GAME_CACHE_ENTRY_H
#include "game/system/cache_flags.h"

#define CACHE_ENTRIES 1024
#define CACHE_NAME_SIZE 0x29
#define CACHE_REQUESTS 64

#ifdef PORT_GAME_SDK
typedef struct {
  u8 PAD[0x2C];
  void *userData;
  u32 startAddr;
  u32 length;
  void *callback;
} FileInfo;
#define CACHE_USER_DATA(F) ((F).userData)
#define CACHE_DVD_BLOCK(F) (F)
#else
typedef DVDFileInfo FileInfo;
#define CACHE_USER_DATA(F) ((F).cb.userData)
#define CACHE_DVD_BLOCK(F) (&(F)->cb)
#endif

// one file that is loaded or on its way
typedef struct CacheEntry {
  char NAME[CACHE_NAME_SIZE]; // empty: the entry is free
  s8 HEAP;         // the heap its data is in
  u8 PAD2A[2];
  u32 HASH;
  volatile u16 FLAGS; // CacheFlags
  u16 COUNT;          // how many users it has
  u32 TIME;           // when it was last asked for, in seconds
  void *DATA;
  u32 SIZE;
  FileInfo FI;
} CacheEntry;

// what has happened to a file, the cache's thread does the rest
enum CacheRequestKind {
  CACHE_READ_FROM_DISC,
  CACHE_READ_FROM_ARAM,
  CACHE_COPIED_TO_ARAM,
  CACHE_DECOMPRESSED
};

typedef struct CacheRequest {
  u8 KIND;
  CacheEntry *ENTRY;
  void *BUFFER;
} CacheRequest;

PORT_LAYOUT(CacheEntryLayout, sizeof(CacheEntry) == 0x7C && PORT_OFFSET(CacheEntry, DATA) == 0x38 &&
  PORT_OFFSET(CacheEntry, FI) == 0x40)
PORT_DISC_CHECK(sizeof(void *) != 8 || (PORT_OFFSET(CacheEntry, DATA) == 0x38 &&
  PORT_OFFSET(CacheEntry, SIZE) == 0x40 && PORT_OFFSET(CacheEntry, FI) == 0x48 &&
  sizeof(CacheEntry) == 0x48 + sizeof(FileInfo)))

// the cache thread and the game thread share one priority on the GameCube, so a flag update never interleaves
// with another. host threads run in parallel, so every flag update is one atomic operation there
#ifdef __MWERKS__
#define CACHE_FLAGS_SET(E, M) ((E)->FLAGS |= (M))
#define CACHE_FLAGS_CLEAR(E, M) ((E)->FLAGS &= ~(M))
#else
PORT_C_BEGIN
void port_cache_flags_set(volatile u16 *FLAGS, u16 MASK);
void port_cache_flags_clear(volatile u16 *FLAGS, u16 MASK);
PORT_C_END
#define CACHE_FLAGS_SET(E, M) port_cache_flags_set(&(E)->FLAGS, (u16)(M))
#define CACHE_FLAGS_CLEAR(E, M) port_cache_flags_clear(&(E)->FLAGS, (u16)(M))
#endif

PORT_C_BEGIN
extern CacheEntry lbl_802FA9C0[];
extern CacheRequest lbl_803199C0[];
PORT_C_END

#endif
