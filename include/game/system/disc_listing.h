#ifndef GAME_DISC_LISTING_H
#define GAME_DISC_LISTING_H

// directory listing built by DiscListFolder (0x4004 bytes): up to 256 entries of 0x40 bytes
// (a name and a directory flag) followed by the entry count. null until a listing exists
typedef struct DirEnt8037558C {
  char NAME[0x3f];
  u8 IS_FOLDER;
} DirEnt8037558C;

typedef struct Dir8037558C {
  DirEnt8037558C FILES[256];
  s32 COUNT;
} Dir8037558C;

extern Dir8037558C *DiscListing;

#endif
