#include "m2c/m2c_prelude.h"
#include "game/proto/gfx_tools.h"
#include "game/map/map_quake_script.h"
#include "game/map/map_quake_work.h"
#include "game/map/map_light_work.h"
#include "game/proto/proc.h"
#include "game/proto/map_light_quake.h"
#pragma force_active off

#pragma push
#include "game/map/map_light_view.h"
#pragma push
#pragma cplusplus on
#include "game/gfx/light_fog.h"
#pragma pop
PORT_C_ENTRY Light80067370 *LightGet(s32 INDEX);

#pragma force_active on
// a tick of the process that makes the light of the map brighter or darker, in percent of what it was. it ends once the
// light is back to 100 and waits in the dark otherwise
void MapLightUpdate(Rec8018EB38 *PROC) {
  Light80067370 *START;
  Light80067370 *LIGHT;
  Light80067370 *OTHER;
  s32 PERCENT;
  s32 LEVEL;

  ((MapLightProc *)PROC)->W.ELAPSED++;
  ((MapLightProc *)PROC)->W.CURRENT = EaseOut(2, ((MapLightProc *)PROC)->W.FROM, ((MapLightProc *)PROC)->W.TO, ((MapLightProc *)PROC)->W.DURATION, ((MapLightProc *)PROC)->W.ELAPSED);
  START = LightGet(1);
  LIGHT = LightGet(0);
  OTHER = LightGet(2);
  PERCENT = ((MapLightProc *)PROC)->W.CURRENT;
  LEVEL = START->DIFFUSE.r * PERCENT / 100;
  if (LEVEL > 0xFF) LEVEL = 0xFF;
  LIGHT->DIFFUSE.r = LEVEL;
  OTHER->DIFFUSE.r = LEVEL;
  LEVEL = START->DIFFUSE.g * PERCENT / 100;
  if (LEVEL > 0xFF) LEVEL = 0xFF;
  LIGHT->DIFFUSE.g = LEVEL;
  OTHER->DIFFUSE.g = LEVEL;
  LEVEL = START->DIFFUSE.b * PERCENT / 100;
  if (LEVEL > 0xFF) LEVEL = 0xFF;
  LIGHT->DIFFUSE.b = LEVEL;
  OTHER->DIFFUSE.b = LEVEL;
  LEVEL = START->AMBIENT.r * PERCENT / 100;
  if (LEVEL > 0xFF) LEVEL = 0xFF;
  LIGHT->AMBIENT.r = LEVEL;
  OTHER->AMBIENT.r = LEVEL;
  LEVEL = START->AMBIENT.g * PERCENT / 100;
  if (LEVEL > 0xFF) LEVEL = 0xFF;
  LIGHT->AMBIENT.g = LEVEL;
  OTHER->AMBIENT.g = LEVEL;
  LEVEL = START->AMBIENT.b * PERCENT / 100;
  if (LEVEL > 0xFF) LEVEL = 0xFF;
  LIGHT->AMBIENT.b = LEVEL;
  OTHER->AMBIENT.b = LEVEL;
  if (((MapLightProc *)PROC)->W.ELAPSED >= ((MapLightProc *)PROC)->W.DURATION) {
    if (((MapLightProc *)PROC)->W.CURRENT == 100) {
      ProcEnd((Proc802B0BB8 *)PROC);
    } else {
      ProcWake((Proc802B0BB8 *)PROC);
    }
  }
}
#pragma pop

#pragma push
#pragma force_active on
// lets a quake run out
void MapQuakeStop(void) {
  void *QUAKE = ProcFind(MAP_QUAKE_SCRIPT);
  if (QUAKE != NULL) {
    ((MapQuakeProc *)QUAKE)->W.REPEATS = 1;
    ((MapQuakeProc *)QUAKE)->W.TARGET_AMPLITUDE = 0;
  }
}
#pragma pop

#pragma push
#pragma force_active on
// makes a quake stronger, or weaker below 0
void MapQuakeChange(s32 CHANGE) {
  void *QUAKE = ProcFind(MAP_QUAKE_SCRIPT);

  if (QUAKE != NULL) {
    CHANGE = ((MapQuakeProc *)QUAKE)->W.AMPLITUDE + CHANGE;
    if (CHANGE < 0) CHANGE = 0;
    if (CHANGE > 100) CHANGE = 100;
    ((MapQuakeProc *)QUAKE)->W.TARGET_AMPLITUDE = CHANGE;
  }
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on

#include "game/proto/map_camera.h"

#pragma force_active on
// starts a quake: how far it swings, the ticks of one swing and how many, 0 for one that goes on. without REPLACE a
// quake that is there already stays the only one
void MapQuakeStart(s32 AMPLITUDE, s32 PERIOD, s32 REPEATS, u8 REPLACE, void *PARENT) {
  void *QUAKE;

  if (MapCameraGet() != NULL) {
    if (REPLACE || ProcFind(MAP_QUAKE_SCRIPT) == NULL) {
      QUAKE = ProcStart(MAP_QUAKE_SCRIPT, (Proc802B0BB8 *)PARENT);
      ((MapQuakeProc *)QUAKE)->W.PERIOD = PERIOD != 0 ? PERIOD : 1;
      ((MapQuakeProc *)QUAKE)->W.AMPLITUDE = AMPLITUDE;
      ((MapQuakeProc *)QUAKE)->W.TARGET_AMPLITUDE = AMPLITUDE;
      ((MapQuakeProc *)QUAKE)->W.REPEATS = REPEATS;
    }
  }
}
#pragma pop

#pragma push
#pragma cplusplus on

#include "game/vec3.h"

extern "C" {
#ifdef PORT_GAME_SDK
double sin(double);
#endif
extern Vec lbl_802832DC;
extern const f32 lbl_803790F8;
extern const f32 lbl_803790FC;
extern const f32 lbl_80379100;
extern const f32 lbl_80379104;

// a quarter of the way to the strength it should have
static inline void change_strength(MapQuakeProc *QUAKE) {
  if (QUAKE->W.TARGET_AMPLITUDE != QUAKE->W.AMPLITUDE) {
    s32 MISSING = QUAKE->W.TARGET_AMPLITUDE - QUAKE->W.AMPLITUDE;
    s32 STEP = MISSING / 4;
    if (STEP != 0) {
      QUAKE->W.AMPLITUDE += STEP;
    } else {
      QUAKE->W.AMPLITUDE += MISSING;
    }
    if (MISSING < 0 && QUAKE->W.AMPLITUDE < QUAKE->W.TARGET_AMPLITUDE) {
      QUAKE->W.AMPLITUDE = QUAKE->W.TARGET_AMPLITUDE;
    }
    if (MISSING > 0 && QUAKE->W.AMPLITUDE > QUAKE->W.TARGET_AMPLITUDE) {
      QUAKE->W.AMPLITUDE = QUAKE->W.TARGET_AMPLITUDE;
    }
  }
}

static inline void set_offset(V8028E0F4 *CAMERA, Vec OFFSET) {
  CAMERA->OFFSET.x = OFFSET.x;
  CAMERA->OFFSET.y = OFFSET.y;
  CAMERA->OFFSET.z = OFFSET.z;
}

static inline Vec swing(f32 WAVE, s32 AMPLITUDE) {
  Vec OFFSET = lbl_802832DC;
  f32 X = lbl_80379100 * WAVE;
  f32 Z = lbl_80379104 * WAVE;
  OFFSET.x = X * AMPLITUDE;
  OFFSET.z = Z * AMPLITUDE;
  return OFFSET;
}

#pragma push
#pragma force_active on
// a tick of a quake
void MapQuakeUpdate(MapQuakeProc *QUAKE) {
  f32 WAVE;

  QUAKE->W.FRAME++;
  change_strength(QUAKE);
  WAVE = sin(EaseStraight(lbl_803790F8, lbl_803790FC, QUAKE->W.PERIOD, QUAKE->W.FRAME));
  set_offset(QUAKE->W.CAMERA, swing(WAVE, QUAKE->W.AMPLITUDE));
  if (QUAKE->W.FRAME >= QUAKE->W.PERIOD) {
    QUAKE->W.FRAME = 0;
    if (QUAKE->W.REPEATS <= 0) {
      return;
    }
    QUAKE->W.REPEATS--;
    if (QUAKE->W.REPEATS == 0) {
      ProcEnd((Proc802B0BB8 *)QUAKE);
      return;
    }
  }
  if (QUAKE->W.AMPLITUDE == 0) {
    ProcEnd((Proc802B0BB8 *)QUAKE);
  }
}
#pragma pop
}
#pragma pop
