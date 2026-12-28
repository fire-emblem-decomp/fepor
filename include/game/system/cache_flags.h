#ifndef GAME_CACHE_FLAGS_H
#define GAME_CACHE_FLAGS_H

// what the file cache keeps about a file, and what a caller asks for when it loads one. the letter is the one the game's own
// list of the cache prints (CacheDumpImpl)
enum CacheFlags {
  CACHE_ARCHIVE = 0x1,          // I, an archive whose parts can be found by name while it is loaded
  CACHE_TEXT = 0x2,             // Z, a text, a zero is put behind the last byte
  CACHE_FREE_AT_ONCE = 0x4,     // V, goes when its last user lets go of it instead of staying in the cache
  CACHE_KEEP_IN_ARAM = 0x8,     // a copy goes to the console's second memory
  CACHE_BUFFER_AT_END = 0x10,   // the buffer for reading comes from the other end of the heap
  CACHE_COPYING = 0x80,         // the copy to the second memory is under way
  CACHE_LOW_PRIORITY = 0x100,   // with CACHE_PRELOADED: the disc reads everything else first
  CACHE_PRELOADED = 0x200,      // R, loaded ahead, nobody has used it yet
  CACHE_COMPRESSED = 0x400,     // c, a .cmp or .cms file
  CACHE_PACK = 0x800,           // P, a pack with files in it
  CACHE_IN_PACK = 0x1000,       // C, one of the files in a pack, its data belongs to the pack
  CACHE_READY = 0x2000,
  CACHE_UNPACKED = 0x4000,      // U, whoever loaded it has turned its offsets into pointers
  CACHE_NOT_FOUND = 0x8000      // only an answer, never kept
};

#endif
