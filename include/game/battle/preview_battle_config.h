// a fight set up by the debug battle editor (BattleWinOk builds it, BattleSetDebugSetup stores it), 0x85C bytes. the battle scene takes
// its names and values from here instead of the battle state while PREVIEW_IS_OPEN is set. MUSIC is a host pointer on a 64 bit host,
// so everything after it moves there and the record is allocated with sizeof
#ifndef GAME_PREVIEW_BATTLE_CONFIG_H
#define GAME_PREVIEW_BATTLE_CONFIG_H
#include "game/battle/battle_record.h"

typedef struct BattleCfgSide80375B24 {
  char MODEL[0x40];
  char WEAPON[0x40];
  char CLASS_NAME[0x80];
  char WEAPON_NAME[0x40];
  s32 HP;
  s32 DAMAGE;
  s32 HIT;
  s32 CRITICAL;
  s32 f150;
  s32 f154;
  u8 pad158[0x164 - 0x158];
  s32 FACTION;
} BattleCfgSide80375B24;

typedef struct BattleCfg80375B24 {
  BattleCfgSide80375B24 SIDES[3];
  // places in the disc's TerrainList and SkyList
  s32 TERRAIN;
  s32 SKY;
#ifdef __MWERKS__
  s32 MUSIC;
#else
  char *MUSIC;
#endif
  // 1 stays in the scene after the last strike, 2 keeps this record when the scene ends
  s32 AT_END;
  u8 LIT;
  u8 CAMERA_QUAKES;
  u8 pad44A[2];
  s32 DISTANCE;
  u8 SIDE_CAMERA;
  u8 pad451[3];
  Battle8033AEACLog LOG;
  u8 LOG_STRIKER;
  u8 pad859[3];
} BattleCfg80375B24;
PORT_LAYOUT(BattleCfg80375B24_layout, sizeof(BattleCfgSide80375B24) == 0x168 && sizeof(BattleCfg80375B24) == 0x85C &&
  PORT_OFFSET(BattleCfgSide80375B24, WEAPON_NAME) == 0x100 && PORT_OFFSET(BattleCfgSide80375B24, FACTION) == 0x164 &&
  PORT_OFFSET(BattleCfg80375B24, TERRAIN) == 0x438 && PORT_OFFSET(BattleCfg80375B24, MUSIC) == 0x440 &&
  PORT_OFFSET(BattleCfg80375B24, LIT) == 0x448 && PORT_OFFSET(BattleCfg80375B24, LOG) == 0x454)
PORT_C_BEGIN
extern BattleCfg80375B24 *lbl_80375B24;
PORT_C_END
#endif
