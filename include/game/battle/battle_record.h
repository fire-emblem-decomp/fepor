// the battle state at lbl_8033AEAC (0xCC4 bytes): the two combatants (and a third record) as 0x2E0 byte sides, the battle event log
// at 0x8A0, then the distance, the flag word and the names read by the battle scene. each side starts with a working copy of the unit
// record (offsets 0x188 and up are the unit's person, class and group pointers, position, flags, status bytes and skills) and keeps the
// source unit pointer at 0x280. fields without a clear meaning keep their offset names
#ifndef GAME_BATTLE_RECORD_H
#define GAME_BATTLE_RECORD_H
#include "game/battle/battle_ids.h"
#include "game/unit/unit_record.h"
#include "game/system/database_tables.h"

typedef struct Battle8033AEACSide {
  Unit802BB9C4 unit;
  void *original;
  ItemSlot WEAPON;
  ItemSlot HELD;
  s8 WEAPON_SLOT;
  union {
    u8 PAD295;
    u8 STRIKE_RESULT;
  };
  u8 EFFECTIVE;
  u8 pad297;
  s16 attack;
  s16 defense;
  s16 speed;
  s16 ACCURACY;
  s16 AVOID;
  s16 hit;
  s16 CRITICAL;
  s16 CRITICAL_AVOID;
  s16 CRITICAL_RATE;
  s16 DAMAGE;
  s16 DRAIN;
  u16 EFFECTIVE_AGAINST;
  // the terrain record BattleSideSetTerrain loads for the unit
  union {
    void *F2B0;
    Tbl8037548C *TERRAIN;
  };
  s8 TILE_DEFENSE;
  s8 TILE_RESISTANCE;
  s8 TILE_AVOID;
  union {
    u8 LOGGED_MAX_HP;
    s8 SLOGGED_MAX_HP;
  };
  u8 LOGGED_HP;
  u8 PAD2B9;
  s16 LOGGED_ATTACK;
  s16 LOGGED_DEFENSE;
  s16 LOGGED_HIT;
  s16 LOGGED_CRITICAL;
  s16 TRIANGLE_POWER;
  s16 TRIANGLE_HIT;
  u8 RANK_UP;
  u8 BROKE;
  s8 USES_LEFT;
  u8 EXP_GAINED;
  u8 TRIANGLE_ATTACK;
  u8 NO_COUNTER;
  u8 REFLECT;
  u8 PAD2CD;
  s16 DAMAGE_TOTAL;
  s32 f2D0;
  u8 f2D4;
  u8 f2D5;
  u8 DID_DAMAGE;
  // the stat gains of a level up, rolled by BattleGainRandomStats (as bytes) and BattleGainFixedStats (as signed bytes)
  union {
    u8 LV[8];
    s8 GAIN[8];
  };
  u8 pad2DF;
} Battle8033AEACSide;

// one event log entry, the first byte is the opcode (or the character for the text events)
typedef struct Battle8033AEACEvent {
  u8 EVENT;
  u8 pad1;
  s16 ARGUMENT;
} Battle8033AEACEvent;

typedef struct Battle8033AEACLog {
  s16 pos;
  // where the block that is being written begins
  s16 GROUP_FIRST;
  union {
    Battle8033AEACEvent events[0x100];
    struct {
      Battle8033AEACEvent ENTRIES[0xff];
      // the event that begins the block, on a host its number
#ifdef __MWERKS__
      Battle8033AEACEvent *OPEN_GROUP;
#else
      s16 OPEN_GROUP;
#endif
    };
  };
} Battle8033AEACLog;

typedef struct Battle8033AEAC {
  Battle8033AEACSide sides[3];
  Battle8033AEACLog log;
  // the battle setup (BattleFightObject, BattleFight) clears the byte at 0xCA4
  u8 STRIKER;
  u8 padCA5[3];
  s32 dist;
  union {
    u32 flags;
    s32 flagsS;
  };
  // the ground the battle scene plays on and its sky, both folders in zbg/. BattleSetScenery takes them from the terrain and the
  // weather
  char *name;
  union {
    s32 nameLen;
    char *name2;
  };
  // BattleFight stores MAP_WEATHER here
  s32 SKY;
  Unit802BB9C4 *TRIANGLE_PARTNERS[2];
} Battle8033AEAC;

// layout check, a negative array size is a compile error
#define BATTLE8033AEAC_OFF(F) PORT_OFFSET(Battle8033AEAC, F)
#ifndef __MWERKS__
PORT_DISC_CHECK(PORT_OFFSET(Battle8033AEACSide, DRAIN) == PORT_OFFSET(Battle8033AEACSide, DAMAGE) + 2 &&
  PORT_OFFSET(Battle8033AEACSide, DAMAGE_TOTAL) == PORT_OFFSET(Battle8033AEACSide, TRIANGLE_ATTACK) + 4)
#endif
PORT_LAYOUT(Battle8033AEAC_size_check, sizeof(Battle8033AEAC) == 0xCC4)
PORT_LAYOUT(Battle8033AEAC_layout_check,
  (sizeof(Battle8033AEACSide) == 0x2E0 && BATTLE8033AEAC_OFF(log) == 0x8A0 &&
  BATTLE8033AEAC_OFF(dist) == 0xCA8 && BATTLE8033AEAC_OFF(flags) == 0xCAC && BATTLE8033AEAC_OFF(name) == 0xCB0 &&
  BATTLE8033AEAC_OFF(TRIANGLE_PARTNERS) == 0xCBC && PORT_OFFSET(Battle8033AEACSide, original) == 0x280 &&
  PORT_OFFSET(Battle8033AEACSide, attack) == 0x298 && PORT_OFFSET(Battle8033AEACSide, DID_DAMAGE) == 0x2D6 &&
  PORT_OFFSET(Battle8033AEACSide, LV) == 0x2D7))

PORT_C_BEGIN
extern Battle8033AEAC lbl_8033AEAC;
PORT_C_END

#ifndef __MWERKS__
PORT_C_BEGIN
s32 BattleGetStrikeCount(Battle8033AEAC *BATTLE, s32 SIDE);
void BattleArmWithItem(Battle8033AEAC *BATTLE, ItemSlot *ITEM);
void BattleSetUpUnits(Battle8033AEAC *BATTLE, Unit802BB9C4 *ATTACKER, Unit802BB9C4 *DEFENDER);
PORT_C_END
#endif
#endif
