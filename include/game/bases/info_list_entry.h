// the record the InfoListSelected family reads and writes (address-based name, moved from the private view in bases_info_list.c as it was)
#ifndef GAME_INFO_LIST_ENTRY_H
#define GAME_INFO_LIST_ENTRY_H
#include "game/list_link.h"
struct GNode;
struct Unit802BB9C4;

typedef struct InformationEntryData {
  s32 INDEX;
  struct GNode *SPRITE;
  struct Unit802BB9C4 *UNIT;
} InformationEntryData;

typedef struct InformationEntry {
  Link LINK;
  InformationEntryData DATA;
} InformationEntry;

typedef struct Rec801D5AD0 {
  u8 PAD0[0x4E];
  s16 idx;
  u8 PAD50[0x6C - 0x50];
  u32 COUNT;
  Link END;
} Rec801D5AD0;

PORT_LAYOUT(Rec801D5AD0Layout, PORT_OFFSET(Rec801D5AD0, idx) == 0x4E &&
  PORT_OFFSET(Rec801D5AD0, COUNT) == 0x6C && PORT_OFFSET(Rec801D5AD0, END.NEXT) == 0x74)
PORT_LAYOUT(InformationEntryDataLayout, PORT_OFFSET(InformationEntryData, SPRITE) == 4 &&
  PORT_OFFSET(InformationEntry, DATA.UNIT) == 0x10)

#endif
