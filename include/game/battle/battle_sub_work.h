#ifndef GAME_BATTLE_SUB_WORK_H
#define GAME_BATTLE_SUB_WORK_H

#include "game/system/proc_view.h"
#include "game/gxcolor.h"
#include "game/model/node_record.h"

// a model on its way from one motion into the next. the new motion starts somewhere else, so the model is moved by what is left of
// the way between the two
typedef struct BattleBlend {
  // NULL for a free one
  GNode *NODE;
  s16 TICKS;
  s16 LENGTH;
  f32 X;
  f32 Y;
  f32 Z;
} BattleBlend;

#define BATTLE_BLENDS 32
#define LIT_ACTORS 64

// the light of the battle scene, 128 in a colour is as bright as the map
typedef struct BattleSubFog {
  GXColor TO;
  GXColor FROM;
  // the colour of the mist before it was changed
  GXColor MIST;
  // the actors that keep the light of the map
  void *ACTORS[LIT_ACTORS];
} BattleSubFog;

// what the battle scene needs beside its actors (E_BattleSubProc)
typedef struct BattleSubState {
  // the picture for the outlines
  void *OUTLINES;
  BattleBlend BLENDS[BATTLE_BLENDS];
  BattleSubFog LIGHT;
} BattleSubState;

#ifdef __MWERKS__
PORT_LAYOUT(BattleSubStateLayout, sizeof(BattleSubState) == 0x390 && PORT_OFFSET(BattleSubState, LIGHT) == 0x284)
#endif

typedef struct BattleSubWork {
  BattleSubState *TABLE;
} BattleSubWork;

PROC_VIEW(BattleSubProc, BattleSubWork)

typedef struct LightChangeWork {
  s32 ELAPSED;
  s32 DURATION;
  s32 PRIORITY;
} LightChangeWork;

PROC_VIEW(LightChangeProc, LightChangeWork)

#endif
