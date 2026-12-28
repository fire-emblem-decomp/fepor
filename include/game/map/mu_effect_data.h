#ifndef GAME_MU_EFFECT_DATA_H
#define GAME_MU_EFFECT_DATA_H

#include "game/system/proc_record.h"
#include "game/unit/unit_model_data.h"
#include "game/gxcolor.h"
#include "game/vec3.h"

struct GNode;
struct Unit802BB9C4;

// the flags of an effect
#define MU_EFFECT_LIT 0x1
#define MU_EFFECT_IN_MIST 0x2
#define MU_EFFECT_LOOPS 0x4
// on the 2d layer, where POS is in pixels
#define MU_EFFECT_FLAT 0x8
#define MU_EFFECT_HIDDEN 0x10
// only while the map is shown
#define MU_EFFECT_WITH_MAP 0x20
// lies on the slope of the ground
#define MU_EFFECT_ON_SLOPE 0x40
#define MU_EFFECT_IN_FRONT 0x80
#define MU_EFFECT_KEEP_IN_ARAM 0x100
#define MU_EFFECT_PAUSED 0x800
#define MU_EFFECT_RANDOM_START 0x1000
// hasn't been drawn yet
#define MU_EFFECT_NEW 0x08000000
// takes its place and size from the effect it belongs to
#define MU_EFFECT_FOLLOWS 0x10000000
#define MU_EFFECT_AT_ATTACKER 0x20000000
#define MU_EFFECT_SLOWS 0x40000000
#define MU_EFFECT_ENDED 0x80000000

typedef union MuEffectArg {
  s32 NUMBER;
  void *POINTER;
  uptr WORD;
} MuEffectArg;

// an effect on the map. PRIMARY is the defender and SECONDARY the attacker
typedef struct MuEffectData {
  u16 ID;
  u8 PAD02;
  s8 FADE;   // the ticks until it has faded out, -1 while it doesn't fade
  s8 LINGER; // the ticks its afterimages stay behind its end, -1 for none
  u8 CHANNEL; // the LAYER of its model
  u8 PAD06[2];
  u32 FLAGS;
  Vec POS;
  f32 SCALE;
  f32 DEPTH; // on the 2d layer
  f32 ROT[3]; // in degrees
  Effect8037549C *INFO;
  struct Unit802BB9C4 *PRIMARY;
  struct Unit802BB9C4 *SECONDARY;
  GXColor COLOR;
  s32 (*ON_START)(void *);
  // 1 when it has set the matrix of the model itself
  s32 (*ON_UPDATE)(void *);
  void (*ON_CLOSE)(void *);
  Proc802B0BB8 *LIGHT;
  MuEffectArg ARGS[4];
  struct GNode *MODEL;
} MuEffectData;

PORT_LAYOUT(MuEffectNativeLayout, sizeof(MuEffectData) == 0x60 &&
  PORT_OFFSET(MuEffectData, ON_UPDATE) == 0x40 &&
  PORT_OFFSET(MuEffectData, ARGS) == 0x4C &&
  PORT_OFFSET(MuEffectData, MODEL) == 0x5C)

#endif
