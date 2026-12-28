// E_CC, a class change with its scene
#ifndef GAME_CLASS_CHANGE_WORK_H
#define GAME_CLASS_CHANGE_WORK_H

#include "game/system/proc_view.h"

#include "game/battle/battle_record.h"
#include "game/screen/class_change_camera_work.h"
struct ClassChangeScene;

// where the class change was started
typedef enum ClassChangeOrigin {
  CLASS_CHANGE_ON_MAP,
  // the map is away already
  CLASS_CHANGE_AFTER_BATTLE,
  // the base opens again, with the bonus experience or with the outfit
  CLASS_CHANGE_AT_EXP,
  CLASS_CHANGE_AT_OUTFIT
} ClassChangeOrigin;

typedef struct ClassChangeWork {
  Unit802BB9C4 *UNIT;
  // EVENT_NO_SKIP as it was before
  u32 NO_SKIP;
  // a ClassChangeOrigin
  u8 ORIGIN;
  u8 MAP_WAS_LOADED;
  // the sound slot of its music
  s16 MUSIC;
  // a ClassChangeStep
  u16 STEP;
  u16 WAIT;
  // draws the scene on every tick
  Proc802B0BB8 *DRAWING;
  CCCameraProc *CAMERA;
  struct ClassChangeScene *SCENE;
  // the two sides of the battle record as they were. the scene needs the record for the unit before and after the change
  Battle8033AEACSide *SAVED_ATTACKER;
  Battle8033AEACSide *SAVED_DEFENDER;
} ClassChangeWork;

PROC_VIEW(ClassChangeProc, ClassChangeWork)
PORT_LAYOUT(ClassChangeWorkLayout,
  PORT_OFFSET(ClassChangeProc, W.UNIT) == 0x30 &&
  PORT_OFFSET(ClassChangeProc, W.NO_SKIP) == 0x34 &&
  PORT_OFFSET(ClassChangeProc, W.ORIGIN) == 0x38 &&
  PORT_OFFSET(ClassChangeProc, W.MAP_WAS_LOADED) == 0x39 &&
  PORT_OFFSET(ClassChangeProc, W.MUSIC) == 0x3a &&
  PORT_OFFSET(ClassChangeProc, W.STEP) == 0x3c &&
  PORT_OFFSET(ClassChangeProc, W.WAIT) == 0x3e &&
  PORT_OFFSET(ClassChangeProc, W.DRAWING) == 0x40 &&
  PORT_OFFSET(ClassChangeProc, W.CAMERA) == 0x44 &&
  PORT_OFFSET(ClassChangeProc, W.SCENE) == 0x48 &&
  PORT_OFFSET(ClassChangeProc, W.SAVED_ATTACKER) == 0x4c &&
  PORT_OFFSET(ClassChangeProc, W.SAVED_DEFENDER) == 0x50)

#endif
