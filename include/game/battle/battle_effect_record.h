#ifndef GAME_BATTLE_EFFECT_RECORD_H
#define GAME_BATTLE_EFFECT_RECORD_H

#ifdef __MWERKS__
#include "game/map/mu_effect_work.h"
#include "game/widget/scene_widget_record.h"

// an effect of a battle and the widget that carries it. ID finds the effect again (MuEffectFind). SAVED_POSITION is the other place it
// has to do with, such as the target
typedef struct EffectUnit8015295C {
  SceneWidget800DC430 SCENE;
  s32 ID;
  MuEffectProc *EFFECT;
  SceneVec3 SAVED_POSITION;
  s32 AGE;
  u8 STARTED;
} EffectUnit8015295C;
PORT_LAYOUT(EffectUnit8015295CMembers,
  sizeof(EffectUnit8015295C) == 0xC8 && PORT_OFFSET(EffectUnit8015295C, EFFECT) == 0xB0 &&
  PORT_OFFSET(EffectUnit8015295C, SAVED_POSITION) == 0xB4 && PORT_OFFSET(EffectUnit8015295C, STARTED) == 0xC4)
#elif defined(__cplusplus)
#include "game/map/mu_effect_work.h"
#include "game/widget/scene_widget_record.h"
#include "game/str.h"

PORT_CPP_BEGIN
struct EffectUnit8015295C : SceneWidget800DC430 {
  EffectUnit8015295C(ResIface *SOURCE, const Str &NAME, const Str &EFFECT_NAME, Vec POSITION, Vec ROTATION, s32 MODE = 0);
  virtual ~EffectUnit8015295C();
  virtual void v0();

  s32 ID;
  MuEffectProc *EFFECT;
  SceneVec3 SAVED_POSITION;
  s32 AGE;
  u8 STARTED;
  struct Weapon8019B8E4 *WEAPON;
};
PORT_CPP_END
#endif

#endif
