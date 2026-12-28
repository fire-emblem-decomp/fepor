// the battle sequence record at lbl_802FA298 (0x68 bytes): up to 32 (byte, halfword) steps set by vm_NetuzoSet, a position
// and a flag that marks the record as set. the halfwords are read as flag masks by the battle sequence code (BattleStrikeSkills, BattleTakeTurn)
// and written as signed values by vm_NetuzoSet, so they have both views
#ifndef GAME_BATTLE_SEQUENCE_H
#define GAME_BATTLE_SEQUENCE_H
typedef struct Seq802FA298 {
  u8 bytes[0x20];
  union {
    s16 halves[0x20];
    u16 flags[0x20];
  };
  u8 pos;
  u8 flag;
  u8 pad62[0x68 - 0x62];
} Seq802FA298;

// layout check, a negative array size is a compile error
PORT_LAYOUT(Seq802FA298_layout_check,
  (sizeof(Seq802FA298) == 0x68 && PORT_OFFSET(Seq802FA298, halves) == 0x20 && PORT_OFFSET(Seq802FA298, pos) == 0x60))

PORT_C_BEGIN
extern Seq802FA298 lbl_802FA298;
PORT_C_END
#endif
