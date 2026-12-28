// one side of a fight to set up (BattleSetUpSides takes two of them)
#ifndef GAME_BATTLE_TARGET_H
#define GAME_BATTLE_TARGET_H
#include "game/unit/unit_record.h"
typedef struct Tgt801A9EB0 {
  Unit802BB9C4 *UNIT;
  u8 X;
  u8 Y;
  // the slot the unit fights with, -1 for its equipped weapon
  u8 WEAPON_SLOT;
  // the slot may be any of the eight and the distance is not checked (BattleSideTakeItem instead of BattleSideTakeWeapon)
  u8 ANY_SLOT;
  // an item to fight with that is in no slot, a shooter for example
  void *ITEM;
  // the tile under the unit counts
  u8 ON_TILE;
  u8 PADD[3];
} Tgt801A9EB0;

PORT_LAYOUT(Tgt801A9EB0SizeCheck, sizeof(Tgt801A9EB0) == 0x10)

PORT_C_BEGIN
extern Tgt801A9EB0 lbl_8027C1A4;
extern Tgt801A9EB0 lbl_8027C1B4;
extern Tgt801A9EB0 lbl_8027C4D0;
extern Tgt801A9EB0 lbl_8027C4E0;
extern Tgt801A9EB0 lbl_8027CE80;
extern Tgt801A9EB0 lbl_8027CE90;
PORT_C_END

#endif
