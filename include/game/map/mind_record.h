// the 0x18-byte global at 0x802F99A8 (address-based name): the cursor and selection state. UNIT and TARGET
// are unit records (lbl_802BB9C4 entries), MODE is the state byte the action switches test, X and Y are the
// tile the cursor is on and X2 and Y2 a second tile pair. field names are inferred from the code, Fnn names
// are the byte offset. the object gate verifies offset, width and signedness of every accessed field.
// bytes that files read both signed and unsigned are unions (X and UX, FA and FAS), the name picks the
// original load and extend. MODE is read as s8 in two places through an (s8) cast
// files that read UNIT before a call must see it as this struct, not a byte array: a direct field
// read keeps the value in a saved register, a read through a cast pointer is reloaded after the call
#ifndef GAME_MIND_RECORD_H
#define GAME_MIND_RECORD_H

#include "game/unit/unit_record.h"
#include "game/map/mind_ids.h"

typedef struct G802F99A8 {
  Unit802BB9C4 *UNIT;
  Unit802BB9C4 *TARGET;
  u8 MODE;
  u8 LAST_MODE;
  union {
    u8 SLOT;
    s8 SSLOT;
  };
  union {
    s8 FROM_X;
    u8 UFROM_X;
  };
  union {
    s8 FROM_Y;
    u8 UFROM_Y;
  };
  union {
    s8 X;
    u8 UX;
  };
  union {
    s8 Y;
    u8 UY;
  };
  union {
    u8 TARGET_X;
    s8 STARGET_X;
  };
  union {
    u8 TARGET_Y;
    s8 STARGET_Y;
  };
  u8 MOVE_LEFT;
  s8 GOES_ON;
  u8 OPENS;
  u8 VALUE;
  u8 VALUE2;
  u8 USED;
  u8 PAD17;
} G802F99A8;

// layout check, a negative array size is a compile error
#define G802F99A8_OFF(F) PORT_OFFSET(G802F99A8, F)
PORT_LAYOUT(G802F99A8_layout_check,
  (sizeof(G802F99A8) == 0x18 && G802F99A8_OFF(TARGET) == 0x4 && G802F99A8_OFF(MODE) == 0x8 &&
  G802F99A8_OFF(SLOT) == 0xA && G802F99A8_OFF(X) == 0xD && G802F99A8_OFF(Y) == 0xE && G802F99A8_OFF(TARGET_X) == 0xF &&
  G802F99A8_OFF(TARGET_Y) == 0x10 && G802F99A8_OFF(GOES_ON) == 0x12 && G802F99A8_OFF(USED) == 0x16))

// what stands on a tile the player picks, and what can be done with it (UnitGetPickKind)
typedef enum PickedUnit {
  PICKED_NOBODY,
  // asleep or paralysed
  PICKED_HELD,
  PICKED_ENEMY,
  // of an army the player doesn't move in this phase
  PICKED_THIRD,
  PICKED_BROTHER,
  PICKED_ACTED,
  PICKED_READY
} PickedUnit;

PORT_C_BEGIN
extern G802F99A8 lbl_802F99A8;
PORT_C_END

#endif
