#include "m2c/m2c_prelude.h"
#include "game/port_late_free.h"
#ifdef PORT_AURORA
#include "game/port_runtime.h"
#endif
#ifdef FEPOR_RUNTIME
#define DVDOpen fepor_dvd_open
#define DVDReadAsyncPrio fepor_dvd_read_async_prio
#endif
#include "game/proto/file_cache.h"
#include "game/proto/debug_functions.h"
#include "game/proto/system_functions.h"
#include "game/proto/system_functions_apart.h"
#include "game/proto/aram_files.h"
#include "game/proto/sound.h"
#include "game/system/cache_entry.h"
#include "game/system/pack_file.h"

#ifdef __MWERKS__
#define CACHE_TIMER_HZ (*(u32 *)0x800000F8 / 4)
#elif defined(PORT_AURORA)
#define CACHE_TIMER_HZ OS_TIMER_CLOCK
#else
#define CACHE_TIMER_HZ (162000000 / 4)
#endif
// a file loaded ahead that nobody has used yet stays for so long
#define CACHE_PRELOAD_SECONDS 10

#pragma force_active off
#pragma readonly_strings on
#pragma pool_strings on
static void pool_contents(const char **OUT) {
  OUT[0] = "pack";
  OUT[1] = "";
  OUT[2] = "\203t\203@\203C\203\213\203X\203C\201[\203v(%d)\012";
  OUT[3] = "\0072\203v\203\212\203\215\201[\203h\214\34310\225b\210\310\223\340\202\314\202\275\202\337\211\360\225\372\202\263\202\352\202\334\202\271\202\361(%s)\0071\012";
  OUT[4] = "%s(%dbytes)\202\315\211\360\225\372\202\263\202\352\202\334\202\267\012";
  OUT[5] = "ref elap address  length filename\012";
  OUT[6] = "%3d%5d %08X%7d ";
  OUT[7] = "%s\012";
  OUT[8] = "I...ArchiveReader\202\311\202\346\202\301\202\304\203\215\201[\203h\202\263\202\352\202\275\203t\203@\203C\203\213\012";
  OUT[9] = "Z...\217I\222[\202\252\202O\202\305\225\333\217\330\202\263\202\352\202\275\203e\203L\203X\203g\203t\203@\203C\203\213\012";
  OUT[10] = "V...\211\360\225\372\216\236\202\311\203L\203\203\203b\203V\203\205\202\311\216c\202\347\202\270\217\301\226\305\202\267\202\351\012";
  OUT[11] = "c...\210\263\217k\202\263\202\352\202\275\203t\203@\203C\203\213(\212g\222\243\216q.cmp)\012";
  OUT[12] = "P...Pack\203A\201[\203J\203C\203u\202\314\220e\203t\203@\203C\203\213\012";
  OUT[13] = "C...Pack\203A\201[\203J\203C\203u\202\314\216q\203t\203@\203C\203\213\012";
  OUT[14] = "U...\203\215\201[\203h\214\343\202\311Unpack\202\263\202\352\202\275\203t\203@\203C\203\213\012";
  OUT[15] = "R...\203v\203\212\203\215\201[\203h\212\256\227\271\201A\216g\202\355\202\352\202\351\202\314\221\322\202\277\012";
  OUT[16] = "\012";
  OUT[17] = "%d\214\302\202\314\203t\203@\203C\203\213\202\252\221\322\213@\202\265\202\304\202\242\202\334\202\267\201B\012";
  OUT[18] = "%5.2fMB(%5.2f%%)\202\314\203f\201[\203^\202\252\221\322\213@\202\265\202\304\202\242\202\334\202\267\201B\012";
  OUT[19] = "\012\012\012";
  OUT[20] = ".cmp";
  OUT[21] = ".pak";
  OUT[22] = ".cms";
  OUT[23] = "\0078\203t\203@\203C\203\213\203L\203\203\203b\203V\203\205\225s\221\253\202\311\202\346\202\351\203X\203C\201[\203v\0071\012";
  OUT[24] = "";
  OUT[25] = "";
  OUT[26] = "";
  OUT[27] = "";
  OUT[28] = "";
  OUT[29] = "";
}
#include "game/system/disc_listing.h"

void CacheThread(void);
void CacheReadFromAramDone(CacheEntry *ENTRY, void *BUFFER);
void CacheReadFromDiscDone(CacheEntry *ENTRY, void *BUFFER);
void CacheSweepImpl(s8 HEAP);
void CacheDumpImpl(void);
CacheEntry *CacheFindFree(void);
void CacheForgetHeapImpl(s8 HEAP);
void CacheReleasePathImpl(char *PATH);
void CacheReleaseImpl(void *DATA);
void CachePreloadImpl(char *PATH, s32 FLAGS);
void *CacheLoadImpl(char *PATH, u16 FLAGS);
void CacheReleaseEntry(CacheEntry *ENTRY);
void CacheAddPackFiles(CacheEntry *PARENT);
void CacheReadFromAram(CacheEntry *ENTRY, char *PATH, void *BLOCK, u16 FLAGS);
void CacheDecompress(CacheEntry *ENTRY);
void CacheOnDecompressed(void *CONTEXT, char *PACKED, char *UNPACKED);
void CacheOnCopiedToAram(void *CONTEXT);
void CacheOnReadFromAram(void *CONTEXT);
void CacheOnReadFromDisc(s32 RESULT, FileInfo *FI);
void CacheReadFromDisc(CacheEntry *ENTRY, char *PATH, u16 FLAGS);
void *CacheAllocAfterSweep(int HEAP, u32 SIZE, const char *PATH);

/* tu file DiscListFolder */
#pragma push
#ifdef PORT_GAME_SDK
typedef struct DVDDir {
  u32 entryNum;
  u32 location;
  u32 next;
} DVDDir;
typedef struct DVDDirEntry {
  u32 entryNum;
  s32 isDir;
  char *name;
} DVDDirEntry;
s32 DVDOpenDir(const char *, DVDDir *);
s32 DVDReadDir(DVDDir *, DVDDirEntry *);
s32 DVDCloseDir(DVDDir *);
char *strncpy(char *, const char *, u32);
#endif
void *ArenaAllocForFile(s32, char *, s32);

// adds a file or a folder to the listing
static inline void add_name(Dir8037558C *LIST, const char *NAME, s32 IS_FOLDER) {
  LIST->FILES[LIST->COUNT].IS_FOLDER = IS_FOLDER != 0;
  strncpy(LIST->FILES[LIST->COUNT].NAME, NAME, 0x3e);
  LIST->COUNT++;
}

#pragma force_active on
// lists the files of a folder on the disc, once
s32 DiscListFolder(const char *PATH) {
  DVDDir FOLDER;
  DVDDirEntry FOUND;
  Dir8037558C *LIST;
  if (DiscListing != NULL) {
    return 0;
  }
  if (DVDOpenDir(PATH, &FOLDER) == 0) {
    return 0;
  }
  LIST = ArenaAllocForFile(-0x4004, "", 0);
  if (LIST != NULL) {
    LIST->COUNT = 0;
  }
  DiscListing = LIST;
  while (DVDReadDir(&FOLDER, &FOUND)) {
    add_name(DiscListing, FOUND.name, FOUND.isDir);
  }
  DVDCloseDir(&FOLDER);
  return 1;
}
#pragma pop

/* tu file CacheGetHeap */
#pragma push
// the heap that new files go to
extern s8 lbl_80375580;

#pragma force_active on
PORT_C_ENTRY u8 CacheGetHeap(s32 UNUSED) {
  return lbl_80375580;
}
#pragma pop

/* tu file CacheSetHeap */
#pragma push
#pragma force_active on
void CacheSetHeap(s8 HEAP) {
  lbl_80375580 = HEAP;
}
#pragma pop

/* tu file CacheIsReady */
#pragma push
#ifdef PORT_GAME_SDK
s32 strcmp(const char *, const char *);
u32 strlen(const char *);
void OSYieldThread(void);
#endif
void ModuleRemoveSymbols(void *ARCHIVE);
void ArenaFree(u8 *MEMORY);
u32 ArenaGetLargestFree(s32 HEAP);
void *ArenaAllocFrom(s32 HEAP, u32 SIZE, const char *NAME, u32 SAME_SIZE);

#ifndef __MWERKS__
static char cache_fold_char(char C) {
  return (C >= 'A' && C <= 'Z') ? C + ('a' - 'A') : C;
}

// writes the name an entry keeps and gives its hash
static u32 cache_store_name(char *NAME, u32 CAPACITY, const char *PATH) {
  if (*PATH == '/') {
    PATH++;
  }
  u32 HASH = 0;
  u32 i = 0;
  while (i + 1 < CAPACITY && *PATH) {
    char C = cache_fold_char(*PATH++);
    NAME[i++] = C;
    HASH = HASH * 37 + (s8)C;
  }
  NAME[i] = 0;
  return HASH;
}

static CacheEntry *cache_find_path(const char *PATH) {
  char NAME[sizeof(lbl_802FA9C0[0].NAME)];
  if (strlen(PATH + (*PATH == '/')) >= sizeof(NAME)) {
    return NULL;
  }
  u32 HASH = cache_store_name(NAME, sizeof(NAME), PATH);
  for (s32 i = 0; i < CACHE_ENTRIES; i++) {
    CacheEntry *ENTRY = &lbl_802FA9C0[i];
    if (ENTRY->HASH == HASH && strcmp(ENTRY->NAME, NAME) == 0) {
      return ENTRY;
    }
  }
  return NULL;
}
#endif

// the entry of a file. the original writes the path itself in small letters on the way
static inline CacheEntry *entry_by_path(char *PATH) {
#ifdef __MWERKS__
  char *NAME;
  u32 HASH;
  s32 i;
  if (*PATH == '/') {
    PATH++;
  }
  NAME = PATH;
  HASH = 0;
  while (*PATH) {
    if (*PATH >= 'A' && *PATH <= 'Z') {
      *PATH += 'a' - 'A';
    }
    HASH = HASH * 37 + *PATH++;
  }
  for (i = 0; i < CACHE_ENTRIES; i++) {
    if (HASH == lbl_802FA9C0[i].HASH && strcmp(NAME, lbl_802FA9C0[i].NAME) == 0) {
      return &lbl_802FA9C0[i];
    }
  }
  return NULL;
#else
  return cache_find_path(PATH);
#endif
}

// the entry that holds this data, written in two ways in the original
static inline CacheEntry *entry_by_data(void *DATA) {
  u32 i;
  for (i = 0; i < CACHE_ENTRIES; i++) {
    if (lbl_802FA9C0[i].DATA == DATA) {
      return &lbl_802FA9C0[i];
    }
  }
  return NULL;
}

static inline CacheEntry *entry_with_data(void *DATA) {
  CacheEntry *ENTRY = lbl_802FA9C0;
  s32 i;
  for (i = 0; i < CACHE_ENTRIES; ENTRY++, i++) {
    if (ENTRY->DATA == DATA) {
      return &lbl_802FA9C0[i];
    }
  }
  return NULL;
}

static inline void clear_entry(CacheEntry *ENTRY) {
  ENTRY->NAME[0] = 0;
  ENTRY->HASH = 0;
  ENTRY->FLAGS = 0;
  ENTRY->COUNT = 0;
  ENTRY->DATA = NULL;
  ENTRY->SIZE = 0;
}

static inline void clear_all(CacheEntry *ENTRIES) {
  u32 i;
  for (i = 0; i < CACHE_ENTRIES; i++) clear_entry(&ENTRIES[i]);
}

// takes the parts of an archive out of the list of names
static inline void close_archive(CacheEntry *ENTRY) {
  if (ENTRY->FLAGS & CACHE_ARCHIVE) {
    ModuleRemoveSymbols(ENTRY->DATA);
    CACHE_FLAGS_CLEAR(ENTRY, CACHE_ARCHIVE);
  }
}

// the same for a pack, which means every file in it
static inline void close_archives(CacheEntry *ENTRY) {
  if (ENTRY->FLAGS & CACHE_PACK) {
    if (ENTRY->FLAGS & CACHE_READY) {
      PackHdr *PACK = ENTRY->DATA;
      PackEntry *PART = PACK->entries;
      s32 i;
      for (i = 0; i < PACK->count; PART++, i++) {
        CacheEntry *FILE = entry_by_data(PORT_PTR(u8, PART->data));
        if (FILE != NULL) {
          close_archive(FILE);
        }
      }
    }
  } else {
    close_archive(ENTRY);
  }
}

// the files in a pack go with it
static inline void clear_pack(CacheEntry *ENTRY) {
  if ((ENTRY->FLAGS & CACHE_PACK) && (ENTRY->FLAGS & CACHE_READY)) {
    PackHdr *PACK = ENTRY->DATA;
    PackEntry *PART = PACK->entries;
    s32 i;
    for (i = 0; i < PACK->count; PART++, i++) {
      CacheEntry *FILE = entry_by_data(PORT_PTR(u8, PART->data));
      if (FILE != NULL) {
        clear_entry(FILE);
      }
    }
  }
}

// gives a file up with its memory. a file in a pack only goes with the pack
static inline void free_entry(CacheEntry *ENTRY) {
  if (ENTRY->FLAGS & CACHE_IN_PACK) {
    return;
  }
  while (ENTRY->FLAGS & CACHE_COPYING) {
    OSYieldThread();
  }
  close_archives(ENTRY);
  clear_pack(ENTRY);
  ArenaFree(ENTRY->DATA);
  clear_entry(ENTRY);
}

// only gives the entry up, for a heap that goes as a whole
static inline void forget_entry(CacheEntry *ENTRY) {
  if (ENTRY->FLAGS & CACHE_IN_PACK) {
    return;
  }
  while (ENTRY->FLAGS & CACHE_COPYING) {
    OSYieldThread();
  }
  close_archives(ENTRY);
  clear_pack(ENTRY);
  clear_entry(ENTRY);
}

// memory for a file, NULL when no block of the heap is large enough. the last 15 letters of the path go with it as its name
static inline void *allocate(s32 HEAP, u32 SIZE, const char *PATH) {
  s32 SKIP;
  if (ArenaGetLargestFree(HEAP) < SIZE) {
    return NULL;
  }
  SKIP = strlen(PATH) - 15;
  if (SKIP < 0) {
    SKIP = 0;
  }
  return ArenaAllocFrom(HEAP, SIZE, PATH + SKIP, SIZE);
}

// the same with its arguments in the other order
static inline void *allocate_bytes(u32 SIZE, s32 HEAP, const char *PATH) {
  return allocate(HEAP, SIZE, PATH);
}

// whether a name ends in an extension, counted from its first dot
static inline u8 has_extension(const char *NAME, const char *EXTENSION) {
  while (*NAME != 0) {
    if (*NAME == '.') {
      break;
    }
    NAME++;
  }
  while (*NAME != 0) {
    if (*NAME != *EXTENSION) {
      break;
    }
    EXTENSION++;
    NAME++;
    if (*EXTENSION == 0 && *NAME == 0) {
      return 1;
    }
  }
  return 0;
}

// gives an entry its name in small letters and the hash it is found by. it changes the text it gets, too
static inline void set_name(CacheEntry *ENTRY, char *NAME) {
  u32 i;
  if (*NAME == '/') {
    NAME++;
  }
  ENTRY->HASH = 0;
  for (i = 0; i < CACHE_NAME_SIZE; i++) {
    if (*NAME >= 'A' && *NAME <= 'Z') {
      *NAME += 'a' - 'A';
    }
    ENTRY->NAME[i] = *NAME;
    if (*NAME == 0) {
      break;
    }
    ENTRY->HASH = ENTRY->HASH * 37 + *NAME++;
  }
}

#pragma force_active on
// whether nobody has to wait for a file: it is ready or was never asked for
u8 CacheIsReady(char *PATH) {
  CacheEntry *ENTRY;
  u16 FLAGS;

  ENTRY = entry_by_path(PATH);
  if (ENTRY == NULL) {
    FLAGS = CACHE_NOT_FOUND;
  } else {
    FLAGS = ENTRY->FLAGS;
  }
  if (FLAGS & CACHE_READY) {
    return 1;
  }
  return (FLAGS >> 0xF) & 1;
}
#pragma pop

/* tu file vm__pldone */
#pragma push
#ifdef PORT_GAME_SDK
s64 OSGetTime(void);
#endif

// whether every file loaded ahead in the last ten seconds is ready
static inline s32 preloads_done(u32 NOW) {
  CacheEntry *ENTRY = lbl_802FA9C0;
  s32 i;
  for (i = 0; i < CACHE_ENTRIES; i++, ENTRY++) {
    if (ENTRY->NAME[0] && !(ENTRY->FLAGS & CACHE_READY) && (ENTRY->FLAGS & CACHE_PRELOADED) && NOW <= ENTRY->TIME + CACHE_PRELOAD_SECONDS) {
      return 0;
    }
  }
  return 1;
}

#pragma force_active on
// script call _pldone
s32 vm__pldone(void) {
  u32 NOW;

  if (!SndGroupIsLoaded(0)) {
    return 0;
  }
  NOW = OSGetTime() / CACHE_TIMER_HZ;
  return preloads_done(NOW);
}
#pragma pop

/* tu file CacheSweepHeap */
#pragma push
#pragma force_active on
// frees every file of a heap that nobody uses
void CacheSweepHeap(s8 HEAP) {
  CacheSweepImpl(HEAP);
}
#pragma pop

/* tu file CacheSweep */
#pragma push
#pragma force_active on
// the same for all heaps
void CacheSweep(void) {
  CacheSweepImpl(-1);
}
#pragma pop

/* tu file CacheDump */
#pragma push
#pragma force_active on
// prints what is in the cache
void CacheDump(void) {
  CacheDumpImpl();
}
#pragma pop

/* tu file CacheInit */
#pragma push
#ifdef PORT_GAME_SDK
typedef struct { u8 pad[0x318]; } OSThread;
typedef struct { u8 pad[8]; } OSThreadQueue;
s32 OSCreateThread(OSThread *, void (*)(void), void *, void *, u32, s32, u16);
void OSInitThreadQueue(OSThreadQueue *);
s32 OSResumeThread(OSThread *);
#endif
// the thread that finishes the files, its stack, whether it runs, where it reads and where others write in the list of requests
extern OSThread lbl_80319CC0;
#ifdef __MWERKS__
extern u8 lbl_80319FD8[0x2000];
#else
PORT_ALIGNED(32, u8 lbl_80319FD8[0x2000]);
#endif
extern u8 lbl_80375581;
extern volatile u8 lbl_80375582;
extern volatile u8 lbl_80375583;
extern OSThreadQueue lbl_80375584;

#pragma force_active on
#ifdef PORT_AURORA
static void *cache_thread(void *CONTEXT) {
  CacheThread();
  return NULL;
}
#endif

// empties the cache and starts its thread
void CacheInit(void) {
  clear_all(lbl_802FA9C0);
  if (lbl_80375581 == 0) {
    lbl_80375583 = 0;
    lbl_80375582 = 0;
    OSInitThreadQueue(&lbl_80375584);
#ifdef PORT_AURORA
    OSCreateThread(&lbl_80319CC0, cache_thread, NULL, lbl_80319FD8 + 0x2000, 0x2000, 0x10, 1);
#else
    OSCreateThread(&lbl_80319CC0, CacheThread, NULL, lbl_80319FD8 + 0x2000, 0x2000, 0x10, 1);
#endif
    OSResumeThread(&lbl_80319CC0);
    lbl_80375581 = 1;
  }
}
#pragma pop

/* tu file CacheThread */
#pragma push
#ifdef PORT_GAME_SDK
void DCFlushRange(void *, u32);
void OSSleepThread(void *);
#endif

#pragma force_active on
// the thread: what the interrupts say is done goes on from here
void CacheThread(void) {
  for (;;) {
#ifdef PORT_AURORA
    BOOL INTERRUPTS = OSDisableInterrupts();
    while (lbl_80375582 == lbl_80375583 && !fepor_thread_cancelled()) {
      OSSleepThread(&lbl_80375584);
    }
    if (fepor_thread_cancelled()) {
      OSRestoreInterrupts(INTERRUPTS);
      return;
    }
    CacheRequest COPY = lbl_803199C0[lbl_80375582];
    OSRestoreInterrupts(INTERRUPTS);
    CacheRequest *REQUEST = &COPY;
#else
    while (lbl_80375582 != lbl_80375583) {
      CacheRequest *REQUEST = &lbl_803199C0[lbl_80375582];
#endif
      switch (REQUEST->KIND) {
      case CACHE_READ_FROM_DISC:
        CacheReadFromDiscDone(REQUEST->ENTRY, REQUEST->BUFFER);
        break;
      case CACHE_READ_FROM_ARAM:
        CacheReadFromAramDone(REQUEST->ENTRY, REQUEST->BUFFER);
        break;
      case CACHE_COPIED_TO_ARAM: {
        CacheEntry *ENTRY = REQUEST->ENTRY;
        void *PACKED = REQUEST->BUFFER;
        if (ENTRY->FLAGS & CACHE_COMPRESSED) {
          // the compressed bytes are free once both the copy and the unpacking are done
          if (ENTRY->FLAGS & CACHE_READY) ArenaFree(PACKED);
        } else {
          if (ENTRY->FLAGS & CACHE_PACK) CacheAddPackFiles(ENTRY);
          CACHE_FLAGS_SET(ENTRY, CACHE_READY);
        }
        CACHE_FLAGS_CLEAR(ENTRY, CACHE_COPYING);
        break;
      }
      case CACHE_DECOMPRESSED: {
        CacheEntry *ENTRY = REQUEST->ENTRY;
        void *PACKED = REQUEST->BUFFER;
        DCFlushRange(ENTRY->DATA, ENTRY->SIZE);
        if (!(ENTRY->FLAGS & CACHE_COPYING)) ArenaFree(PACKED);
        if (ENTRY->FLAGS & CACHE_PACK) CacheAddPackFiles(ENTRY);
        CACHE_FLAGS_SET(ENTRY, CACHE_READY);
        break;
      }
      }
#ifdef PORT_AURORA
    INTERRUPTS = OSDisableInterrupts();
    lbl_80375582 = (lbl_80375582 + 1) & (CACHE_REQUESTS - 1);
    OSRestoreInterrupts(INTERRUPTS);
#else
      lbl_80375582 = (lbl_80375582 + 1) & (CACHE_REQUESTS - 1);
    }
    OSSleepThread(&lbl_80375584);
#endif
  }
}
#pragma pop

/* tu file CacheReadFromAramDone */
#pragma push
#pragma force_active on
// a file has come from the second memory. the copy there stays, so the cache lets the file go after its last user
void CacheReadFromAramDone(CacheEntry *ENTRY, void *BUFFER) {
  if (ENTRY->FLAGS & CACHE_COMPRESSED) {
    CacheDecompress(ENTRY);
    return;
  }
  if (ENTRY->FLAGS & CACHE_PACK) {
    CacheAddPackFiles(ENTRY);
  }
  CACHE_FLAGS_SET(ENTRY, CACHE_READY | CACHE_FREE_AT_ONCE);
}
#pragma pop

/* tu file CacheReadFromDiscDone */
#pragma push
#ifndef __MWERKS__
// the packed bytes wait in the user data until the copy is done
static s32 postArchiveToAram(CacheEntry *ENTRY, void (*CALLBACK)(void *)) {
  void *USER_DATA = CACHE_USER_DATA(ENTRY->FI);
  CACHE_USER_DATA(ENTRY->FI) = ENTRY->DATA;
  if (AramStoreFile(ENTRY->NAME, ENTRY->DATA, ENTRY->SIZE, CALLBACK, ENTRY)) {
    return 1;
  }
  CACHE_USER_DATA(ENTRY->FI) = USER_DATA;
  return 0;
}
#endif

#pragma force_active on
// a file has come from the disc: starts its copy to the second memory, and unpacks it
void CacheReadFromDiscDone(CacheEntry *ENTRY, void *BUFFER) {
#ifdef __MWERKS__
  if ((ENTRY->FLAGS & CACHE_KEEP_IN_ARAM) && AramFindFile(ENTRY->NAME) == NULL && AramStoreFile(ENTRY->NAME, ENTRY->DATA, ENTRY->SIZE, CacheOnCopiedToAram, ENTRY)) {
#else
  if ((ENTRY->FLAGS & CACHE_KEEP_IN_ARAM) && AramFindFile(ENTRY->NAME) == NULL && postArchiveToAram(ENTRY, CacheOnCopiedToAram)) {
#endif
    CACHE_FLAGS_SET(ENTRY, CACHE_COPYING);
#ifdef __MWERKS__
    CACHE_USER_DATA(ENTRY->FI) = ENTRY->DATA;
#endif
    if (ENTRY->FLAGS & CACHE_COMPRESSED) {
      CacheDecompress(ENTRY);
    }
  } else {
    if (ENTRY->FLAGS & CACHE_COMPRESSED) {
      CacheDecompress(ENTRY);
      return;
    }
    if (ENTRY->FLAGS & CACHE_PACK) {
      CacheAddPackFiles(ENTRY);
    }
    CACHE_FLAGS_SET(ENTRY, CACHE_READY);
  }
}
#pragma pop

/* tu file PathHasExtension */
#pragma push
#ifdef PORT_GAME_SDK
char *strrchr(const char *, int);
char *strcpy(char *, const char *);
#endif
void strlwr(char *);

#pragma force_active on
// whether a path ends in an extension, in any case. an empty one asks for a path without
s32 PathHasExtension(char *PATH, char *EXTENSION) {
  char HAS[16];
  char WANTED[16];
  char *DOT;
  if (*EXTENSION == '.') EXTENSION++;
  DOT = strrchr(PATH, '.');
  if (DOT == NULL) return *EXTENSION == 0;
  strcpy(HAS, DOT + 1);
  strlwr(HAS);
  strcpy(WANTED, EXTENSION);
  strlwr(WANTED);
  return strcmp(HAS, WANTED) == 0;
}
#pragma pop

/* tu file CacheGetFlagsOrDisc */
#pragma push
#pragma use_lmw_stmw on

#ifdef PORT_GAME_SDK
s32 DVDConvertPathToEntrynum(const char *path);
#endif

#pragma force_active on
// the flags of a file, 0 for one that is only on the disc and CACHE_NOT_FOUND for none
s32 CacheGetFlagsOrDisc(char *PATH) {
  CacheEntry *ENTRY;
  s32 FLAGS;
  ENTRY = entry_by_path(PATH);
  FLAGS = (ENTRY == NULL) ? CACHE_NOT_FOUND : ENTRY->FLAGS;
  if (!(FLAGS & CACHE_NOT_FOUND)) {
    return FLAGS;
  }
  return DVDConvertPathToEntrynum(PATH) == -1 ? CACHE_NOT_FOUND : 0;
}
#pragma pop

/* tu file CacheGetSize */
#pragma push
#pragma force_active on
// the size of a loaded file
s32 CacheGetSize(char *PATH) {
  CacheEntry *ENTRY = entry_by_path(PATH);
  if (ENTRY != NULL) {
    return ENTRY->SIZE;
  }
  return 0;
}
#pragma pop

/* tu file CacheGetUsers */
#pragma push
#pragma force_active on
// how many users the file with this data has, -1 for data of no file
s32 CacheGetUsers(void *DATA) {
  CacheEntry *ENTRY = entry_with_data(DATA);
  if (ENTRY == NULL) {
    return -1;
  }
  return ENTRY->COUNT;
}
#pragma pop

/* tu file CacheHas */
#pragma push
#pragma force_active on
u8 CacheHas(char *PATH) {
  if (entry_by_path(PATH) == NULL) {
    return 0;
  }
  return 1;
}
#pragma pop

/* tu file CacheAddFlags */
#pragma push
#pragma use_lmw_stmw on

#pragma force_active on
// gives a loaded file more flags
void CacheAddFlags(char *PATH, s32 FLAGS) {
  CACHE_FLAGS_SET(entry_by_path(PATH), FLAGS);
}
#pragma pop

/* tu file CacheMarkUnpacked */
#pragma push
#pragma force_active on
// marks a file whose offsets are pointers now
void CacheMarkUnpacked(char *PATH) {
  CACHE_FLAGS_SET(entry_by_path(PATH), (u16)CACHE_UNPACKED);
}
#pragma pop

/* tu file CacheGetFlags */
#pragma push
#pragma force_active on
u32 CacheGetFlags(char *PATH) {
  CacheEntry *ENTRY = entry_by_path(PATH);
  if (ENTRY == NULL) {
    return CACHE_NOT_FOUND;
  }
  return ENTRY->FLAGS;
}
#pragma pop

/* tu file CacheForgetHeap */
#pragma push
#pragma force_active on
// drops every file of a heap that is about to go
void CacheForgetHeap(s32 HEAP) {
  CacheForgetHeapImpl((s8)HEAP);
}
#pragma pop

/* tu file CacheReleasePath */
#pragma push
#pragma force_active on
// a user of a file is done with it, by its path or its data
void CacheReleasePath(char *PATH) {
  CacheReleasePathImpl(PATH);
}
#pragma pop

/* tu file CacheRelease */
#pragma push
#pragma force_active on
void CacheRelease(void *DATA) {
  CacheReleaseImpl(DATA);
}
#pragma pop

/* tu file CacheLoadText */
#pragma push
#pragma force_active on
// loads a file and waits for it: as a text, with flags of the caller, and plainly
void *CacheLoadText(char *PATH) {
  return CacheLoadImpl(PATH, CACHE_TEXT);
}
#pragma pop

/* tu file CacheLoadWithFlags */
#pragma push
#pragma force_active on
void *CacheLoadWithFlags(char *PATH, u16 FLAGS) {
  return CacheLoadImpl(PATH, FLAGS);
}
#pragma pop

/* tu file CacheLoad */
#pragma push
#pragma force_active on
void *CacheLoad(char *PATH) {
  return CacheLoadImpl(PATH, 0);
}
#pragma pop

/* tu file CachePreloadWithFlags */
#pragma push
#pragma force_active on
// has a file loaded ahead, without waiting
void CachePreloadWithFlags(char *PATH, s32 FLAGS) {
  CachePreloadImpl(PATH, FLAGS);
}
#pragma pop

/* tu file CachePreloadToAram */
#pragma push
#pragma force_active on
void CachePreloadToAram(void *PATH) {
  CachePreloadImpl(PATH, CACHE_KEEP_IN_ARAM | CACHE_FREE_AT_ONCE);
}
#pragma pop

/* tu file CachePreload */
#pragma push
#pragma force_active on
void CachePreload(void *PATH) {
  CachePreloadImpl(PATH, 0);
}
#pragma pop

/* tu file CacheSweepImpl */
#pragma push
/* tu file CacheSweepImpl */
#pragma push
#pragma opt_loop_invariants off

#pragma use_lmw_stmw on

#pragma force_active on
// the sweep: frees every ready file nobody uses, in one heap or with -1 in all of them
void CacheSweepImpl(s8 HEAP) {
  u32 NOW;
  CacheEntry *ENTRY;
  s32 i;

  // "file sweep"
  DebugPrint(("\203t\203@\203C\203\213\203X\203C\201[\203v(%d)\012"), HEAP);
  NOW = OSGetTime() / CACHE_TIMER_HZ;
  PORT_GX_SETTLE();
  for (i = 0, ENTRY = lbl_802FA9C0; i < CACHE_ENTRIES; i++, ENTRY++) {
    if (ENTRY->NAME[0] == 0) continue;
    if (ENTRY->COUNT != 0) continue;
    if (HEAP >= 0 && ENTRY->HEAP != HEAP) continue;
    if (ENTRY->DATA == NULL) continue;
    if (!(ENTRY->FLAGS & CACHE_READY)) continue;
    if (ENTRY->FLAGS & CACHE_IN_PACK) continue;
    if ((ENTRY->FLAGS & CACHE_PRELOADED) && NOW < ENTRY->TIME + CACHE_PRELOAD_SECONDS) {
      // "not freed, loaded ahead less than ten seconds ago"
      DebugPrint(("\0072\203v\203\212\203\215\201[\203h\214\34310\225b\210\310\223\340\202\314\202\275\202\337\211\360\225\372\202\263\202\352\202\334\202\271\202\361(%s)\0071\012"), ENTRY);
      continue;
    }
    // "is freed"
    DebugPrint(("%s(%dbytes)\202\315\211\360\225\372\202\263\202\352\202\334\202\267\012"), ENTRY, ENTRY->SIZE);
    free_entry(ENTRY);
  }
}
#pragma pop
#pragma pop

/* tu file CacheDumpImpl */
#pragma push
// the flags that have a letter
#define CACHE_PRINTED_FLAGS (CACHE_ARCHIVE | CACHE_TEXT | CACHE_FREE_AT_ONCE | CACHE_PRELOADED | CACHE_COMPRESSED | CACHE_PACK | CACHE_IN_PACK | CACHE_UNPACKED)

static inline void print_flags(u16 FLAGS) {
  char TEXT[16];
  char *LETTER = TEXT;
  *LETTER++ = '[';
  if (FLAGS & CACHE_ARCHIVE) *LETTER++ = 'I';
  if (FLAGS & CACHE_TEXT) *LETTER++ = 'Z';
  if (FLAGS & CACHE_FREE_AT_ONCE) *LETTER++ = 'V';
  if (FLAGS & CACHE_COMPRESSED) *LETTER++ = 'c';
  if (FLAGS & CACHE_PACK) *LETTER++ = 'P';
  if (FLAGS & CACHE_IN_PACK) *LETTER++ = 'C';
  if (FLAGS & CACHE_UNPACKED) *LETTER++ = 'U';
  if (FLAGS & CACHE_PRELOADED) *LETTER++ = 'R';
  *LETTER++ = ']';
  *LETTER = 0;
  DebugPrint(TEXT);
}

#pragma force_active on
// prints the cache: users, seconds since it was asked for, place, size, flags and name of each file
void CacheDumpImpl(void) {
  CacheEntry *ENTRY;
  s32 COUNT;
  s32 TOTAL;
  s32 i;
  u32 NOW;

  DebugPrint("ref elap address  length filename\n");
  COUNT = 0;
  TOTAL = 0;
  for (i = 0; i < CACHE_ENTRIES; i++) {
    ENTRY = &lbl_802FA9C0[i];
    if (ENTRY->NAME[0] == 0) continue;
    NOW = OSGetTime() / CACHE_TIMER_HZ;
    DebugPrint("%3d%5d %08X%7d ", ENTRY->COUNT, NOW - ENTRY->TIME, ENTRY->DATA, ENTRY->SIZE);
    if (ENTRY->FLAGS & CACHE_PRINTED_FLAGS) {
      print_flags(ENTRY->FLAGS);
    }
    DebugPrint("%s\n", ENTRY);
    COUNT++;
    TOTAL += ENTRY->SIZE;
  }
  // the legend of the letters, then how many files wait and how many megabytes they take
  DebugPrint("I...ArchiveReader\x82""\xc9""\x82""\xe6""\x82""\xc1""\x82""\xc4""\x83""\x8d""\x81""[\x83""h\x82""\xb3""\x82""\xea""\x82""\xbd""\x83""t\x83""@\x83""C\x83""\x8b""\n");
  DebugPrint("Z...\x8f""I\x92""[\x82""\xaa""\x82""O\x82""\xc5""\x95""\xdb""\x8f""\xd8""\x82""\xb3""\x82""\xea""\x82""\xbd""\x83""e\x83""L\x83""X\x83""g\x83""t\x83""@\x83""C\x83""\x8b""\n");
  DebugPrint("V...\x89""\xf0""\x95""\xfa""\x8e""\x9e""\x82""\xc9""\x83""L\x83""\x83""\x83""b\x83""V\x83""\x85""\x82""\xc9""\x8e""c\x82""\xe7""\x82""\xb8""\x8f""\xc1""\x96""\xc5""\x82""\xb7""\x82""\xe9""\n");
  DebugPrint("c...\x88""\xb3""\x8f""k\x82""\xb3""\x82""\xea""\x82""\xbd""\x83""t\x83""@\x83""C\x83""\x8b""(\x8a""g\x92""\xa3""\x8e""q.cmp)\n");
  DebugPrint("P...Pack\x83""A\x81""[\x83""J\x83""C\x83""u\x82""\xcc""\x90""e\x83""t\x83""@\x83""C\x83""\x8b""\n");
  DebugPrint("C...Pack\x83""A\x81""[\x83""J\x83""C\x83""u\x82""\xcc""\x8e""q\x83""t\x83""@\x83""C\x83""\x8b""\n");
  DebugPrint("U...\x83""\x8d""\x81""[\x83""h\x8c""\xe3""\x82""\xc9""Unpack\x82""\xb3""\x82""\xea""\x82""\xbd""\x83""t\x83""@\x83""C\x83""\x8b""\n");
  DebugPrint("R...\x83""v\x83""\x8a""\x83""\x8d""\x81""[\x83""h\x8a""\xae""\x97""\xb9""\x81""A\x8e""g\x82""\xed""\x82""\xea""\x82""\xe9""\x82""\xcc""\x91""\xd2""\x82""\xbf""\n");
  DebugPrint("\n");
  DebugPrint("%d\x8c""\xc2""\x82""\xcc""\x83""t\x83""@\x83""C\x83""\x8b""\x82""\xaa""\x91""\xd2""\x8b""@\x82""\xb5""\x82""\xc4""\x82""\xa2""\x82""\xdc""\x82""\xb7""\x81""B\n", COUNT);
  DebugPrint("%5.2fMB(%5.2f%%)\x82""\xcc""\x83""f\x81""[\x83""^\x82""\xaa""\x91""\xd2""\x8b""@\x82""\xb5""\x82""\xc4""\x82""\xa2""\x82""\xdc""\x82""\xb7""\x81""B\n", TOTAL / (1048576.0f), (100.0f) * (TOTAL / (16777216.0f)));
  DebugPrint("\n\n\n");
}
#pragma pop

/* tu file CacheFindFree */
#pragma push
#pragma force_active on
// a free entry, after a sweep when there is none
CacheEntry *CacheFindFree(void) {
  s32 i;
  for (i = 0; i < CACHE_ENTRIES; i++) {
    if (lbl_802FA9C0[i].NAME[0] == 0) {
      return &lbl_802FA9C0[i];
    }
  }
  CacheSweepImpl(-1);
  for (i = 0; i < CACHE_ENTRIES; i++) {
    if (lbl_802FA9C0[i].NAME[0] == 0) {
      return &lbl_802FA9C0[i];
    }
  }
  return NULL;
}
#pragma pop

/* tu file CacheForgetHeapImpl */
#pragma push
#pragma use_lmw_stmw on

#ifdef PORT_GAME_SDK
s32 DVDCancel(void *);
#endif

#pragma force_active on
void CacheForgetHeapImpl(s8 HEAP) {
  CacheEntry *ENTRY = lbl_802FA9C0;
  s32 i;

  for (i = 0; i < CACHE_ENTRIES; i++, ENTRY++) {
    if (ENTRY->NAME[0] != 0 && ENTRY->HEAP == HEAP) {
      if ((ENTRY->FLAGS & CACHE_PRELOADED) && !(ENTRY->FLAGS & CACHE_READY)) {
        // still being read
        DVDCancel(CACHE_DVD_BLOCK(&ENTRY->FI));
        ArenaFree(ENTRY->DATA);
        clear_entry(ENTRY);
      } else {
        forget_entry(ENTRY);
      }
    }
  }
}
#pragma pop

/* tu file CacheReleasePathImpl */
#pragma push
#pragma force_active on
void CacheReleasePathImpl(char *PATH) {
  CacheReleaseEntry(entry_by_path(PATH));
}
#pragma pop

/* tu file CacheReleaseImpl */
#pragma push
#pragma force_active on
void CacheReleaseImpl(void *DATA) {
  CacheReleaseEntry(entry_with_data(DATA));
}
#pragma pop

/* tu file CachePreloadImpl */
#pragma push
#pragma use_lmw_stmw on

#pragma force_active on
// loads a file ahead
void CachePreloadImpl(char *PATH, s32 FLAGS) {
  CacheEntry *ENTRY = entry_by_path(PATH);
  if (ENTRY != NULL) {
    ENTRY->TIME = OSGetTime() / CACHE_TIMER_HZ;
  } else {
#ifdef __MWERKS__
    void *BLOCK = AramFindFile(PATH);
#else
    char NAME[sizeof(lbl_802FA9C0[0].NAME)];
    cache_store_name(NAME, sizeof(NAME), PATH);
    void *BLOCK = AramFindFile(NAME);
#endif
    if (BLOCK != NULL) {
      // it is near enough in the second memory
      AramTouchFile((Aram8033C270 *)BLOCK);
    } else {
      CacheEntry *ADDED = CacheFindFree();
      s32 LOAD = FLAGS & 0xFFFF;
      LOAD |= CACHE_PRELOADED;
      CACHE_FLAGS_SET(ADDED, LOAD);
      CacheReadFromDisc(ADDED, PATH, LOAD);
    }
  }
}
#pragma pop

/* tu file CacheLoadImpl */
#pragma push
#pragma use_lmw_stmw on

// one more user, who gets the data once it is there
static inline void *wait_for(CacheEntry *ENTRY) {
  while (!(ENTRY->FLAGS & CACHE_READY)) {
    OSYieldThread();
  }
  ENTRY->TIME = OSGetTime() / CACHE_TIMER_HZ;
  ENTRY->COUNT++;
  CACHE_FLAGS_CLEAR(ENTRY, CACHE_PRELOADED);
  return ENTRY->DATA;
}

#pragma force_active on
// loads a file from the cache, the second memory or the disc, and waits for it
void *CacheLoadImpl(char *PATH, u16 FLAGS) {
  CacheEntry *ENTRY;
  void *BLOCK;

  ENTRY = entry_by_path(PATH);
  if (ENTRY != NULL) {
    CACHE_FLAGS_SET(ENTRY, FLAGS);
    return wait_for(ENTRY);
  }
#ifdef __MWERKS__
  BLOCK = AramFindFile(PATH);
#else
  char NAME[sizeof(lbl_802FA9C0[0].NAME)];
  cache_store_name(NAME, sizeof(NAME), PATH);
  BLOCK = AramFindFile(NAME);
#endif
  if (BLOCK != NULL) {
    ENTRY = CacheFindFree();
    CacheReadFromAram(ENTRY, PATH, BLOCK, FLAGS);
    return wait_for(ENTRY);
  }
  ENTRY = CacheFindFree();
  CacheReadFromDisc(ENTRY, PATH, FLAGS);
  return wait_for(ENTRY);
}
#pragma pop

/* tu file CacheReleaseEntry */
#pragma push
#pragma use_lmw_stmw on

#pragma force_active on
// one user less. the last one closes the archives, and some files go right then
void CacheReleaseEntry(CacheEntry *ENTRY) {
  ENTRY->COUNT--;
  ENTRY->TIME = OSGetTime() / CACHE_TIMER_HZ;
  if (ENTRY->COUNT != 0) {
    return;
  }
  close_archives(ENTRY);
  if (ENTRY->FLAGS & CACHE_FREE_AT_ONCE) {
    while (ENTRY->FLAGS & CACHE_COPYING) {
      OSYieldThread();
    }
    free_entry(ENTRY);
  }
}
#pragma pop

/* tu file CacheAddPackFiles */
#pragma push
#pragma use_lmw_stmw on

#pragma force_active on
// gives every file in a pack an entry of its own, named as if it were in the folder of the pack
void CacheAddPackFiles(CacheEntry *PARENT) {
  char PATH[0x2C];
  PackHdr *PACK;
  PackEntry *PART;
  s32 i;
  char *FILE_NAME;
  CacheEntry *FILE;
  u32 j;

  if (PARENT->FLAGS & CACHE_PACK) {
    PACK = PARENT->DATA;
#ifndef __MWERKS__
    // the pack is big-endian until this one pass swaps the header and each entry
    port_swap_PackHdr(PACK);
#endif
    PART = PACK->entries;
    for (i = 0; i < PACK->count; i++) {
#ifdef __MWERKS__
      PART->name += (u32)PACK;
      PART->data += (u32)PACK;
#else
      port_swap_PackEntry(PART);
      PORT_P32_WORD(PART->name) += port_addr32(PACK);
      PORT_P32_WORD(PART->data) += port_addr32(PACK);
#endif
      FILE_NAME = PATH;
      for (j = 0; j < CACHE_NAME_SIZE; j++) {
        if (PARENT->NAME[j] == 0) {
          break;
        }
        if (PARENT->NAME[j] == '\\' || PARENT->NAME[j] == '/') {
          FILE_NAME = &PATH[j + 1];
        }
        PATH[j] = PARENT->NAME[j];
      }
      strcpy(FILE_NAME, PORT_PTR(char, PART->name));
      FILE = CacheFindFree();
      FILE->COUNT = 0;
      FILE->FLAGS = CACHE_READY | CACHE_IN_PACK;
      FILE->SIZE = PART->size;
      FILE->DATA = PORT_PTR(u8, PART->data);
      FILE->HEAP = PARENT->HEAP;
      set_name(FILE, PATH);
      FILE->TIME = OSGetTime() / CACHE_TIMER_HZ;
      PART++;
    }
  }
}
#pragma pop

/* tu file CacheReadFromAram */
#pragma push
/* tu file CacheReadFromAram */
#pragma push
#pragma use_lmw_stmw on

#pragma force_active on
// starts loading a file from the second memory
void CacheReadFromAram(CacheEntry *ENTRY, char *PATH, void *BLOCK, u16 FLAGS) {
#ifdef __MWERKS__
  set_name(ENTRY, PATH);
#else
  ENTRY->HASH = cache_store_name(ENTRY->NAME, sizeof(ENTRY->NAME), PATH);
  PATH = ENTRY->NAME;
#endif
  ENTRY->HEAP = lbl_80375580;
  ENTRY->COUNT = 0;
  ENTRY->FLAGS = FLAGS;
  ENTRY->TIME = OSGetTime() / CACHE_TIMER_HZ;
  if (has_extension(PATH, (".cmp"))) {
    ENTRY->FLAGS = CACHE_COMPRESSED | CACHE_PACK;
  }
  if (has_extension(PATH, (".pak"))) {
    ENTRY->FLAGS = CACHE_PACK;
  }
  if (has_extension(PATH, (".cms"))) {
    ENTRY->FLAGS = CACHE_COMPRESSED;
  }
  ENTRY->SIZE = ((Aram8033C270 *)BLOCK)->SIZE;
  if (ENTRY->FLAGS & (CACHE_COMPRESSED | CACHE_BUFFER_AT_END)) {
    ENTRY->DATA = ArenaAllocForFile(-ENTRY->SIZE, (""), 0);
  } else {
    ENTRY->DATA = allocate_bytes(ENTRY->SIZE, ENTRY->HEAP, PATH);
  }
  if (ENTRY->DATA == NULL) {
    ENTRY->DATA = CacheAllocAfterSweep(ENTRY->HEAP, ENTRY->SIZE, PATH);
  }
  AramLoadFile((Aram8033C270 *)BLOCK, ENTRY->DATA, CacheOnReadFromAram, ENTRY);
}
#pragma pop
#pragma pop

/* tu file CacheDecompress */
#pragma push
#pragma force_active on
// unpacks a file into memory of its own
void CacheDecompress(CacheEntry *ENTRY) {
  void *PACKED;

  PACKED = ENTRY->DATA;
  ENTRY->SIZE = DecodedSize(PACKED);
  ENTRY->DATA = allocate_bytes(ENTRY->SIZE, ENTRY->HEAP, ENTRY->NAME);
  if (ENTRY->DATA == NULL) {
    ENTRY->DATA = CacheAllocAfterSweep(ENTRY->HEAP, ENTRY->SIZE, ENTRY->NAME);
  }
  DecodeRequest((char *)PACKED, (char *)ENTRY->DATA, CacheOnDecompressed, ENTRY);
}
#pragma pop

/* tu file CacheOnDecompressed */
#pragma push
#ifdef PORT_GAME_SDK
s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 level);
void OSWakeupThread(void *queue);
#endif

// tells the thread what an interrupt has finished
static inline void post_request(u8 KIND, CacheEntry *ENTRY, void *BUFFER) {
  s32 INTERRUPTS;
  CacheRequest *REQUEST;

  INTERRUPTS = OSDisableInterrupts();
  REQUEST = &lbl_803199C0[lbl_80375583];
  REQUEST->KIND = KIND;
  REQUEST->ENTRY = ENTRY;
  REQUEST->BUFFER = BUFFER;
  lbl_80375583 = (lbl_80375583 + 1) & (CACHE_REQUESTS - 1);
  OSWakeupThread(&lbl_80375584);
  OSRestoreInterrupts(INTERRUPTS);
}

#pragma force_active on
// a file is unpacked
void CacheOnDecompressed(void *CONTEXT, char *PACKED, char *UNPACKED) {
  post_request(CACHE_DECOMPRESSED, (CacheEntry *)CONTEXT, PACKED);
}
#pragma pop

/* tu file CacheOnCopiedToAram */
#pragma push
#pragma force_active on
// the copy to the second memory is done
void CacheOnCopiedToAram(void *CONTEXT) {
  CacheEntry *ENTRY = CONTEXT;
  post_request(CACHE_COPIED_TO_ARAM, ENTRY, CACHE_USER_DATA(ENTRY->FI));
}
#pragma pop

/* tu file CacheOnReadFromAram */
#pragma push
#pragma force_active on
// a file has come from the second memory
void CacheOnReadFromAram(void *CONTEXT) {
  post_request(CACHE_READ_FROM_ARAM, CONTEXT, NULL);
}
#pragma pop

/* tu file CacheOnReadFromDisc */
#pragma push
#ifdef PORT_GAME_SDK
void DVDClose(void *);
#endif

#pragma force_active on
// a file has come from the disc. a cancelled or failed read ends here
void CacheOnReadFromDisc(s32 RESULT, FileInfo *FI) {
  CacheEntry *ENTRY = CACHE_USER_DATA(*FI);

  DVDClose(FI);
  if (RESULT >= 0) {
    post_request(CACHE_READ_FROM_DISC, ENTRY, NULL);
  }
}
#pragma pop

/* tu file CacheStopThread */
#pragma push
#ifdef PORT_GAME_SDK
void OSCancelThread(void *);
#endif

#pragma force_active on
// stops the thread
void CacheStopThread(void) {
  if (lbl_80375581 != 0) {
    OSCancelThread(&lbl_80319CC0);
#ifdef PORT_AURORA
    fepor_join_cancelled_thread(&lbl_80319CC0);
#endif
    lbl_80375581 = 0;
  }
}
#pragma pop

/* tu file CacheReadFromDisc */
#pragma push
#ifdef PORT_GAME_SDK
s32 DVDOpen(const char *, FileInfo *);
s32 DVDReadAsyncPrio(FileInfo *, void *, s32, s32, void (*)(s32, FileInfo *), s32);
#endif

#pragma force_active on
// starts loading a file from the disc
void CacheReadFromDisc(CacheEntry *ENTRY, char *PATH, u16 FLAGS) {
#ifdef __MWERKS__
  set_name(ENTRY, PATH);
#else
  ENTRY->HASH = cache_store_name(ENTRY->NAME, sizeof(ENTRY->NAME), PATH);
#endif
  DVDOpen(PATH, &ENTRY->FI);
#ifndef __MWERKS__
  PATH = ENTRY->NAME;
#endif
  ENTRY->HEAP = lbl_80375580;
  ENTRY->COUNT = 0;
  ENTRY->FLAGS = FLAGS;
  ENTRY->TIME = OSGetTime() / CACHE_TIMER_HZ;
  CACHE_USER_DATA(ENTRY->FI) = ENTRY;
  if (has_extension(PATH, ".cmp")) {
    CACHE_FLAGS_SET(ENTRY, CACHE_COMPRESSED | CACHE_PACK);
  }
  if (has_extension(PATH, ".pak")) {
    CACHE_FLAGS_SET(ENTRY, CACHE_PACK);
  }
  if (has_extension(PATH, ".cms")) {
    CACHE_FLAGS_SET(ENTRY, CACHE_COMPRESSED);
  }
  // the disc reads whole blocks of 32 bytes
  ENTRY->SIZE = (ENTRY->FI.length + 0x1F) & ~0x1F;
  if (ENTRY->FLAGS & (CACHE_COMPRESSED | CACHE_BUFFER_AT_END)) {
    ENTRY->DATA = ArenaAllocForFile(-ENTRY->SIZE, "", 0);
  } else {
    if (ENTRY->FLAGS & CACHE_TEXT) {
      ENTRY->DATA = allocate_bytes(ENTRY->SIZE + 1, ENTRY->HEAP, PATH);
#ifndef __MWERKS__
      // with a full heap the console writes this zero to address 0. here the second try gets room for it
      if (ENTRY->DATA == NULL) ENTRY->DATA = CacheAllocAfterSweep(ENTRY->HEAP, ENTRY->SIZE + 1, PATH);
      if (ENTRY->DATA != NULL)
#endif
      ((u8 *)ENTRY->DATA)[ENTRY->SIZE] = 0;
    } else {
      ENTRY->DATA = allocate(ENTRY->HEAP, ENTRY->SIZE, PATH);
    }
    if (ENTRY->DATA == NULL) {
      ENTRY->DATA = CacheAllocAfterSweep(ENTRY->HEAP, ENTRY->SIZE, PATH);
    }
  }
  if ((ENTRY->FLAGS & (CACHE_PRELOADED | CACHE_LOW_PRIORITY)) == (CACHE_PRELOADED | CACHE_LOW_PRIORITY)) {
    DVDReadAsyncPrio(&ENTRY->FI, ENTRY->DATA, ENTRY->SIZE, 0, CacheOnReadFromDisc, 3);
  } else {
    DVDReadAsyncPrio(&ENTRY->FI, ENTRY->DATA, ENTRY->SIZE, 0, CacheOnReadFromDisc, 2);
  }
}
#pragma pop

/* tu file GetSeconds */
#pragma push
#pragma force_active on
// the time in seconds
s32 GetSeconds(void) {
  return OSGetTime() / CACHE_TIMER_HZ;
}
#pragma pop

/* tu file CacheAllocAfterSweep */
#pragma push
void vm_ArenaDump(void);

#pragma force_active on
// memory for a file after a sweep of its heap
void *CacheAllocAfterSweep(int HEAP, u32 SIZE, const char *PATH) {
  void *MEMORY;
  // "sweep, the file cache is short of memory"
  DebugPrint("\0078\203t\203@\203C\203\213\203L\203\203\203b\203V\203\205\225s\221\253\202\311\202\346\202\351\203X\203C\201[\203v\0071\012");
  CacheSweepHeap(HEAP);
  MEMORY = allocate(HEAP, SIZE, PATH);
  if (MEMORY == NULL) vm_ArenaDump();
  return MEMORY;
}
#pragma pop
