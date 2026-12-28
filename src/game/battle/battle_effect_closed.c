#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions.h"
#include "game/map/mu_effect_work.h"
#pragma cplusplus on

// the effect is over: the layout takes its widget out
#ifdef __MWERKS__
// the layout of the scene, the first word of a widget points to it
struct EffectLayout {
  u8 pad[0x10];
  virtual void v0(void);
  virtual void v1(void);
  virtual void v2(void);
  virtual void v3(void);
  virtual void v4(void);
  virtual void v5(void);
  virtual void v6(void);
  virtual void v7(void);
  virtual void remove(void *WIDGET);
};

extern "C" {

s32 BattleEffectClosed(void *EFFECT) {
  EffectLayout **UNIT = (EffectLayout **)((MuEffectProc *)EFFECT)->W.DATA->ARGS[0].POINTER;

  (*UNIT)->remove(UNIT);
  return 0;
}

}
#else
#include "game/battle/battle_effect_record.h"
#include "game/widget/res_iface.h"

PORT_C_ENTRY s32 BattleEffectClosed(void *EFFECT) {
  MuEffectData *DATA = static_cast<MuEffectProc *>(EFFECT)->W.DATA;
  EffectUnit8015295C *UNIT = static_cast<EffectUnit8015295C *>(DATA->ARGS[0].POINTER);
  DATA->ARGS[0].POINTER = NULL;
  if (UNIT != NULL) {
    UNIT->EFFECT = NULL;
    UNIT->RES->v8(UNIT);
  }
  return 0;
}
#endif
