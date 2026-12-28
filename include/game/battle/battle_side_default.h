// the default for one side of a fight, the same layout as Tgt801A9EB0. the setups for a single unit
// (BattleSetUpUnitWithItem, BattleSetUpForStatus, BattleSetUpUnit) copy it and then fill in the fields
#ifndef GAME_BATTLE_SIDE_DEFAULT_H
#define GAME_BATTLE_SIDE_DEFAULT_H
typedef struct {
  void *unit;
  u8 x;
  u8 y;
  s8 weapon_slot;
  u8 any_slot;
  void *item;
  u8 on_tile;
  u8 pad0D[3];
} Cmd80285220;

extern Cmd80285220 lbl_80285220;
#endif
