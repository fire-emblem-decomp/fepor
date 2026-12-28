#ifndef GAME_ITEM_RECORD_H
#define GAME_ITEM_RECORD_H
#include "game/item/item_ids.h"

typedef struct ItemRec {
  char *name;
  // a localisation key string, read as a word in some code
  union {
    sptr f4;
    char *KEY;
  };
  PORT_P32(char) HELP_KEY;
  u16 KINDS;
  // the item index, read signed in some code and unsigned in other code
  union {
    s16 idx;
    u16 uidx;
  };
  // read signed in some code and unsigned in other code
  union {
    s16 SPRICE;
    u16 PRICE;
  };
  // type and weapon class, read signed in some code and unsigned in other code
  union {
    s8 STYPE;
    u8 TYPE;
  };
  union {
    s8 f13;
    // an ItemKindId
    u8 KIND;
  };
  union {
    s8 SUSE;
    u8 USE;
  };
  // its picture on the icon sheet, counted from 0x61
  u8 ICON;
  union {
    s8 SRANK;
    u8 RANK;
  };
  u8 RANK_EXP;
  // 0x1D is b18[5], 0x1F to 0x28 are BONUS[0] to BONUS[9] (the unit code reads 0x1D, 0x1F, 0x21 and 0x24 to 0x28)
  u8 COMBAT[7];
  u8 BONUS[10];
  u8 TRAIL;
  union {
    u8 UGROWTH[8];
    s8 GROWTH[8];
  };
  u8 pad32[0x38 - 0x32];
  u64 flags;
  PORT_P32(char) EFFECT;
  PORT_P32(char) WEAPON_EFFECT;
} ItemRec;
PORT_DISC_CHECK(sizeof(ItemRec) == (sizeof(void *) == 8 ? 0x50 : 0x48))

// layout check, a negative array size is a compile error
PORT_LAYOUT(ItemRec_check,
  (sizeof(ItemRec) == 0x48 && PORT_OFFSET(ItemRec, idx) == 0xE && PORT_OFFSET_IDX(ItemRec, COMBAT, 5) == 0x1D &&
  PORT_OFFSET(ItemRec, flags) == 0x38 &&
  PORT_OFFSET(ItemRec, TYPE) == 0x12 && PORT_OFFSET(ItemRec, ICON) == 0x15))

PORT_C_BEGIN
extern ItemRec *lbl_80375484;
PORT_C_END

#endif
