#include "m2c/m2c_prelude.h"
#include "game/proto/bm_state.h"
#include "game/proto/skill_set_find.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/unit_functions.h"
#include "game/unit/unit_motion_strings.h"
#include "game/model/node.h"
#include "game/unit/mu_warp_work.h"
#include "game/map/mu_effect_work.h"
#include "game/unit/mu_motion_work.h"
#include "game/unit/mu_push_work.h"
#include "game/unit/mu_tackle_work.h"
#include "game/unit/mu_rescue_work.h"
#include "game/unit/mu_drop_off_work.h"
#include "game/unit/mu_transform_work.h"
#include "game/unit/unit_walk_work.h"
#include "game/unit/unit_away_work.h"
#include "game/unit/unit_model_data.h"
#include "game/proto/unit_motion.h"
#include "game/proto/system_functions.h"
#include "game/proto/map_functions.h"
#include "game/proto/person_get_name.h"
#include "game/proto/proc.h"
#include "game/proto/ident_base.h"
#include "game/proto/map_route.h"
#include "game/proto/terrain_soft_ground.h"
#include "game/proto/file_cache.h"
#include "game/proto/map_sight.h"
#include "game/proto/arena.h"
#include "game/proto/building_events.h"
#include "game/proto/map_light_quake.h"
#include "game/model/node_names.h"
#include "game/unit/unit_animation_ids.h"
#include "game/port_fast_waits.h"
#include "game/system/proc_record.h"
#include "game/battle/battle_window_place.h"
#include "game/model/anim_file.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#include "game/map/game_state.h"
#include "game/sound/sound_slots.h"
#include "game/system/pad_record.h"
#include "game/proto/unit_model_files.h"
#pragma force_active off
static inline GNode *unit_sprite_node(Unit802BB9C4 *UNIT) {
#ifdef __MWERKS__
  return (GNode *)&UNIT->SPR;
#else
  return &UNIT->SPR.NODE;
#endif
}

static const u32 QUARTER_BITS = 0x3E800000;
#define QUARTER (*(const f32 *)&QUARTER_BITS)
static inline s32 F_EQ(f32 LEFT, f32 RIGHT) { return LEFT == RIGHT; }
static inline f32 F_ADD(f32 LEFT, f32 RIGHT) { return LEFT + RIGHT; }
static inline f32 F_MUL(f32 LEFT, f32 RIGHT) { return LEFT * RIGHT; }

void UnitSetAnim(Unit802BB9C4 *, s32);

/* tu file UnitMotionsAreRunning */
#pragma push
/* tu file UnitMotionsAreRunning */
#pragma push
void MuEffectsEnd(void);
u8 MuEffectsAreRunning(void);

s32 MuRotationIsRunning();
void MuDeadVanish(MuDeadProc *PROC);
void MuDeadPale(MuDeadProc *PROC);
void MuDeadWait(MuDeadProc *PROC);
void MuDeadFall(MuDeadProc *PROC);
void MuDeadLoad(MuDeadProc *PROC);
void MuDeadKill(MuDeadProc *PROC);
void MuTransformKill(MuTransformProc *PROC);
void MuTransformAppear(MuTransformProc *PROC);
void MuTransformLight(MuTransformProc *PROC);
void MuTransformWait(MuTransformProc *PROC);
void MuTransformPlay(MuTransformProc *PROC);
void MuTransformLoad(MuTransformProc *PROC);
void MuWarpAppear(MuWarpProc *PROC);
void MuWarpMoveLight(MuWarpProc *PROC);
void MuWarpMoveUnit(MuWarpProc *PROC);
void MuWarpVanish(MuWarpProc *PROC);
void MuWarpStart(MuWarpProc *PROC);
void MuWarpLight(MuWarpProc *PROC);
void MuWarpLoad(MuWarpProc *PROC);
void MuDropOffStand(MuDropOffProc *PROC);
void MuDropOffUpdate(MuDropOffProc *PROC);
void MuDropOffWalk(MuDropOffProc *PROC);
void MuDropOffInit(MuDropOffProc *PROC);
void MuRescueStand(MuRescueProc *PROC);
void MuRescueUpdate(MuRescueProc *PROC);
void MuRescueWalk(MuRescueProc *PROC);
void MuRescueInit(MuRescueProc *PROC);
void MuTackleKill(MuTackleProc *PROC);
void MuTackleStand(MuTackleProc *PROC);
void MuTackleHit(MuTackleProc *PROC);
void MuTacklePlay(MuTackleProc *PROC);
void MuTackleInit(MuTackleProc *PROC);
void MuPushStand(MuPushProc *PROC);
void MuPushUpdate(MuPushProc *PROC);
void MuPushInit(MuPushProc *PROC);
void UnitWalkFace(UnitWalkProc *WALK);
void UnitWalkFadeUpdate(UnitWalkProc *WALK);
void UnitWalkFadeInit(UnitWalkProc *WALK);
void UnitWalkKill(UnitWalkProc *WALK);
void UnitWalkUpdate(UnitWalkProc *WALK);
void UnitWalkNextStep(UnitWalkProc *WALK);
void UnitWalkStart(UnitWalkProc *WALK);
void UnitWalkInit(UnitWalkProc *WALK);
void UnitAwayKill(UnitAwayProc *PROC);
void UnitAwayBack(UnitAwayProc *PROC);
void UnitAwayUpdate(UnitAwayProc *PROC);
void UnitAwayInit(UnitAwayProc *PROC);
void MuTrajectUpdate(MuTrajectProc *PROC);
void MuTrajectInit(MuTrajectProc *PROC);
void MuThrowKill(MuThrowProc *PROC);
void MuThrowUpdate(MuThrowProc *PROC);
void MuThrowInit(MuThrowProc *PROC);
void MuBounceKill(MuBounceProc *PROC);
void MuBounceUpdate(MuBounceProc *PROC);
void MuBounceInit(MuBounceProc *PROC);
void MuColorChangeKill(MuColourProc *PROC);
void MuColorChangeUpdate(MuColourProc *PROC);
void MuColorChangeInit(MuColourProc *PROC);
void MuFlashKill(MuFlashProc *PROC);
void MuFlashUpdate(MuFlashProc *PROC);
void MuFlashInit(MuFlashProc *PROC);
void MuQuakeKill(MuQuakeProc *PROC);
void MuQuakeUpdate(MuQuakeProc *PROC);
void MuQuakeInit(MuQuakeProc *PROC);
void MuRotationUpdate(MuRotationProc *PROC);
void MuRotationInit(MuRotationProc *PROC);
void MuFootUpdate(MuTargetProc *PROC);
void MuFlagUpdate(MuTargetProc *PROC);
void MuFlagInit(MuTargetProc *PROC);
void MuTransferEnd(MuBlendProc *PROC);
void MuTransferWait(MuTargetProc *PROC);
void MuBlendEnd(MuBlendProc *PROC);
void MuBlendUpdate(MuBlendProc *PROC);
extern char lbl_80282A02[];
extern char lbl_80282A0C[];
extern char lbl_80282A19[];
extern char lbl_80282A22[];
extern char lbl_80282A2B[];
extern char lbl_80282A38[];
extern char lbl_80282A42[];
extern char lbl_80282A4C[];
extern char lbl_80282A5C[];
extern char lbl_80282A67[];
extern char lbl_80282A71[];
extern char lbl_80282A7D[];
extern char lbl_80282A88[];
extern char lbl_80282A93[];
extern char lbl_80282A9C[];
extern char lbl_80282AA7[];
extern char lbl_80282AB0[];
extern char lbl_80282ABC[];
extern char lbl_80282AC5[];

ProcWord lbl_8029FB28[8] = {
  0x2003,
  (ProcWord)&lbl_80282A02,
  0x100A,
  0x201A,
  (ProcWord)&MuBlendUpdate,
  0x200F,
  (ProcWord)&MuBlendEnd,
  0
};
ProcWord lbl_8029FB48[8] = {
  0x2003,
  (ProcWord)&lbl_80282A0C,
  0x100A,
  0x201A,
  (ProcWord)&MuTransferWait,
  0x200F,
  (ProcWord)&MuTransferEnd,
  0
};
ProcWord lbl_8029FB68[8] = {
  0x2003,
  (ProcWord)&lbl_80282A19,
  0x100A,
  0x200F,
  (ProcWord)&MuFlagInit,
  0x201A,
  (ProcWord)&MuFlagUpdate,
  0
};
ProcWord lbl_8029FB88[6] = {
  0x2003,
  (ProcWord)&lbl_80282A22,
  0x100A,
  0x201A,
  (ProcWord)&MuFootUpdate,
  0
};
ProcWord lbl_8029FBA0[8] = {
  0x2003,
  (ProcWord)&lbl_80282A2B,
  0x100A,
  0x200F,
  (ProcWord)&MuRotationInit,
  0x201A,
  (ProcWord)&MuRotationUpdate,
  0
};
ProcWord lbl_8029FBC0[10] = {
  0x2003,
  (ProcWord)&lbl_80282A38,
  0x100A,
  0x2004,
  (ProcWord)&MuQuakeKill,
  0x200F,
  (ProcWord)&MuQuakeInit,
  0x201A,
  (ProcWord)&MuQuakeUpdate,
  0
};
ProcWord lbl_8029FBE8[10] = {
  0x2003,
  (ProcWord)&lbl_80282A42,
  0x100A,
  0x2004,
  (ProcWord)&MuFlashKill,
  0x200F,
  (ProcWord)&MuFlashInit,
  0x201A,
  (ProcWord)&MuFlashUpdate,
  0
};
ProcWord lbl_8029FC10[10] = {
  0x2003,
  (ProcWord)&lbl_80282A4C,
  0x2004,
  (ProcWord)&MuColorChangeKill,
  0x100A,
  0x200F,
  (ProcWord)&MuColorChangeInit,
  0x201A,
  (ProcWord)&MuColorChangeUpdate,
  0
};
ProcWord lbl_8029FC38[10] = {
  0x2003,
  (ProcWord)&lbl_80282A5C,
  0x100A,
  0x2004,
  (ProcWord)&MuBounceKill,
  0x200F,
  (ProcWord)&MuBounceInit,
  0x201A,
  (ProcWord)&MuBounceUpdate,
  0
};
ProcWord lbl_8029FC60[11] = {
  0x2003,
  (ProcWord)&lbl_80282A67,
  0x100A,
  0x2004,
  (ProcWord)&MuThrowKill,
  0x200F,
  (ProcWord)&MuThrowInit,
  0x100A,
  0x201A,
  (ProcWord)&MuThrowUpdate,
  0
};
ProcWord lbl_8029FC8C[8] = {
  0x2003,
  (ProcWord)&lbl_80282A71,
  0x100A,
  0x200F,
  (ProcWord)&MuTrajectInit,
  0x201A,
  (ProcWord)&MuTrajectUpdate,
  0
};
ProcWord lbl_8029FCAC[15] = {
  0x2003,
  (ProcWord)&lbl_80282A7D,
  0x100A,
  0x2004,
  (ProcWord)&UnitAwayKill,
  0x200F,
  (ProcWord)&UnitAwayInit,
  0x201A,
  (ProcWord)&UnitAwayUpdate,
  0x5100A,
  0x200F,
  (ProcWord)&UnitAwayBack,
  0x201A,
  (ProcWord)&UnitAwayUpdate,
  0
};
ProcWord lbl_8029FCE8[30] = {
  0x2003,
  (ProcWord)&lbl_80282A88,
  0x2004,
  (ProcWord)&UnitWalkKill,
  0x100A,
  0x200F,
  (ProcWord)&UnitWalkInit,
  0x1206,
  0x2014,
  (ProcWord)&MapSightIsChanging,
  0x200F,
  (ProcWord)&UnitWalkStart,
  0x11001,
  0x200F,
  (ProcWord)&UnitWalkNextStep,
  0x201A,
  (ProcWord)&UnitWalkUpdate,
  0x1100C,
  0x21001,
  0x200F,
  (ProcWord)&UnitWalkFadeInit,
  0x201A,
  (ProcWord)&UnitWalkFadeUpdate,
  0x100C,
  0x1001,
  0x200F,
  (ProcWord)&UnitWalkFace,
  0x2014,
  (ProcWord)&MuRotationIsRunning,
  0
};
ProcWord lbl_8029FD60[10] = {
  0x2003,
  (ProcWord)&lbl_80282A93,
  0x100A,
  0x200F,
  (ProcWord)&MuPushInit,
  0x201A,
  (ProcWord)&MuPushUpdate,
  0x200F,
  (ProcWord)&MuPushStand,
  0
};
ProcWord lbl_8029FD88[19] = {
  0x2003,
  (ProcWord)&lbl_80282A9C,
  0x2004,
  (ProcWord)&MuTackleKill,
  0x100A,
  0x200F,
  (ProcWord)&MuTackleInit,
  0x2015,
  (ProcWord)&vm__pldone,
  0x100A,
  0x200F,
  (ProcWord)&MuTacklePlay,
  0x201A,
  (ProcWord)&MuTackleHit,
  0xA100A,
  0x200F,
  (ProcWord)&MuTackleStand,
  0x100A,
  0
};
ProcWord lbl_8029FDD4[14] = {
  0x2003,
  (ProcWord)&lbl_80282AA7,
  0x100A,
  0x200F,
  (ProcWord)&MuRescueInit,
  0x100A,
  0x200F,
  (ProcWord)&MuRescueWalk,
  0x201A,
  (ProcWord)&MuRescueUpdate,
  0x200F,
  (ProcWord)&MuRescueStand,
  0x100A,
  0
};
ProcWord lbl_8029FE0C[14] = {
  0x2003,
  (ProcWord)&lbl_80282AB0,
  0x100A,
  0x200F,
  (ProcWord)&MuDropOffInit,
  0x100A,
  0x200F,
  (ProcWord)&MuDropOffWalk,
  0x201A,
  (ProcWord)&MuDropOffUpdate,
  0x200F,
  (ProcWord)&MuDropOffStand,
  0x100A,
  0
};
ProcWord lbl_8029FE44[28] = {
  0x2003,
  (ProcWord)&lbl_80282ABC,
  0x2004,
  (ProcWord)&MuEffectsEnd,
  0x100A,
  0x200F,
  (ProcWord)&MuWarpLoad,
  0x2015,
  (ProcWord)&vm__pldone,
  0x200F,
  (ProcWord)&MuWarpLight,
  0x201A,
  (ProcWord)&MuWarpStart,
  0x1001,
  0x201A,
  (ProcWord)&MuWarpVanish,
  0x11001,
  0x200F,
  (ProcWord)&MuWarpMoveUnit,
  0x1206,
  0x200F,
  (ProcWord)&MuWarpMoveLight,
  0x201A,
  (ProcWord)&MuWarpAppear,
  0x2014,
  (ProcWord)&MuEffectsAreRunning,
  0x21001,
  0
};
ProcWord lbl_8029FEB4[25] = {
  0x2003,
  (ProcWord)&lbl_80282AC5,
  0x2004,
  (ProcWord)&MuTransformKill,
  0x100A,
  0x200F,
  (ProcWord)&MuTransformLoad,
  0x2015,
  (ProcWord)&vm__pldone,
  0x200F,
  (ProcWord)&MuTransformPlay,
  0x201A,
  (ProcWord)&MuTransformWait,
  0x1001,
  0x200F,
  (ProcWord)&MuTransformLight,
  0x2100A,
  0x200F,
  (ProcWord)&MuTransformAppear,
  0x100A,
  0x2014,
  (ProcWord)&MuEffectsAreRunning,
  0xA100A,
  0x11001,
  0
};
ProcWord lbl_8029FF18[24] = {
  0x2003,
  (ProcWord)&lbl_80282AD3,
  0x100A,
  0x2004,
  (ProcWord)&MuDeadKill,
  0x200F,
  (ProcWord)&MuDeadLoad,
  0x2015,
  (ProcWord)&vm__pldone,
  0x200F,
  (ProcWord)&MuDeadFall,
  0x201A,
  (ProcWord)&MuDeadWait,
  0x200F,
  (ProcWord)&MuDeadPale,
  0x100A,
  0x200F,
  (ProcWord)&MuDeadVanish,
  0x100A,
  0x63100C,
  0xA1001,
  0xA100A,
  0x631001,
  0
};
#pragma force_active on
// whether a unit is still busy with something an event script waits for: a blend, a turn, a shake, a flash, a bounce, a
// change of colour or its death
s32 UnitMotionsAreRunning(void) {
  if (ProcFind(lbl_8029FB28)) {
    return 1;
  }
  if (ProcFind(lbl_8029FBA0)) {
    return 1;
  }
  if (ProcFind(lbl_8029FBC0)) {
    return 1;
  }
  if (ProcFind(lbl_8029FBE8)) {
    return 1;
  }
  if (ProcFind(lbl_8029FC38)) {
    return 1;
  }
  if (ProcFind(lbl_8029FC10)) {
    return 1;
  }
  if (ProcFind(lbl_8029FB48)) {
    return 1;
  }
  return ProcFind(lbl_8029FF18) != NULL;
}
#pragma pop
#pragma pop

/* tu file MuRotationIsRunning */
#pragma push
#pragma force_active on
// whether a unit is still turning
s32 MuRotationIsRunning(void) {
  return ProcFind(lbl_8029FBA0) != 0;
}
#pragma pop

/* tu file UnitStandAtOnce */
#pragma push
#pragma force_active on
// a unit stands still at once
void UnitStandAtOnce(void *UNIT) {
  UnitSetAnim(UNIT, UNIT_ANIM_WAIT);
}
#pragma pop

/* tu file MuWarpOpen */
#pragma push
#pragma force_active on
// a unit warps, with the WARP flags
void MuWarpOpen(void *UNIT, s16 FLAGS, s32 X, s32 Y, void *PARENT) {
  MuWarpProc *PROC = PROC_VIEW_OF(MuWarpProc, ProcStartUnder(lbl_8029FE44, (uptr)PARENT));
  PROC->W.FLAGS_S = FLAGS;
  PROC->W.UNIT = UNIT;
  PROC->W.X = X;
  PROC->W.Y = Y;
}
#pragma pop

/* tu file MuDeadOpen */
#pragma push
#pragma force_active on
// a unit dies on the map
void MuDeadOpen(sptr UNIT, sptr PARENT) {
  PROC_VIEW_OF(MuDeadProc, ProcStartUnder(lbl_8029FF18, PARENT))->W.UNIT = (Unit802BB9C4 *)UNIT;
}
#pragma pop

/* tu file MuTransformOpen */
#pragma push
#pragma force_active on
// a laguz changes its form. without a model on the map nothing is shown
u8 *MuTransformOpen(Unit802BB9C4 *UNIT, void *PARENT) {
  MuTransformProc *PROC = PROC_VIEW_OF(MuTransformProc, ProcStartUnder(lbl_8029FEB4, (uptr)PARENT));

  PROC->W.UNIT = UNIT;
  PROC->W.STARTED = 0;
  PROC->W.ANIMATE = 1;
  PROC->W.FAST = 0;
  if (UNIT->FLAGS & UNIT_NOT_SHOWN) {
    PROC->W.ANIMATE = 0;
  }
  if (!(u8)MapViewIsShown()) {
    PROC->W.ANIMATE = 0;
  }
  return (u8 *)PROC;
}
#pragma pop

/* tu file MuTransformOpenHurried */
#pragma push
#pragma force_active on
// the same with a held to hurry it
u8 *MuTransformOpenHurried(Unit802BB9C4 *UNIT, void *PARENT) {
  MuTransformProc *PROC = PROC_VIEW_OF(MuTransformProc, ProcStartUnder(lbl_8029FEB4, (uptr)PARENT));

  PROC->W.UNIT = UNIT;
  PROC->W.STARTED = 0;
  PROC->W.ANIMATE = 1;
  PROC->W.FAST = 1;
  if (UNIT->FLAGS & UNIT_NOT_SHOWN) {
    PROC->W.ANIMATE = 0;
  }
  if (!(u8)MapViewIsShown()) {
    PROC->W.ANIMATE = 0;
  }
  return (u8 *)PROC;
}
#pragma pop

/* tu file MuThrowOpen */
#pragma push
#pragma use_lmw_stmw on
#include "game/unit/mu_throw_name.h"

#pragma force_active on
// a unit flies in an arc from one tile to another, as the passenger of a unit that falls does
Proc80185AC0 *MuThrowOpen(Unit802BB9C4 *UNIT, s32 FROM_X, s32 FROM_Y, s32 TO_X, s32 TO_Y, Proc802B0BB8 *PARENT) {
    Proc80185AC0 *PROC;

    PROC = (Proc80185AC0 *)ProcStartUnder(lbl_8029FC60, (uptr)PARENT);
    PROC->W.UNIT = UNIT;
    PROC->W.X0 = (0.5f) + FROM_X;
    PROC->W.Y0 = (0.5f) + FROM_Y;
    PROC->W.H0 = MapGetHeight(&lbl_802D49F8, PROC->W.X0, PROC->W.Y0);
    PROC->W.X1 = (0.5f) + TO_X;
    PROC->W.Y1 = (0.5f) + TO_Y;
    PROC->W.H1 = MapGetHeight(&lbl_802D49F8, PROC->W.X1, PROC->W.Y1);
    return PROC;
}
#pragma pop

/* tu file MuDropOffOpen */
#pragma push
#pragma force_active on
// a unit sets its passenger down
void MuDropOffOpen(sptr CARRIER, sptr PASSENGER, s32 X, s32 Y, Proc802B0BB8 *PARENT) {
  MuDropOffProc *PROC = PROC_VIEW_OF(MuDropOffProc, ProcStartUnder(lbl_8029FE0C, (uptr)PARENT));
  PROC->W.CARRIER = (Unit802BB9C4 *)CARRIER;
  PROC->W.UNIT = (Unit802BB9C4 *)PASSENGER;
  PROC->W.X1 = X;
  PROC->W.Y1 = Y;
}
#pragma pop

/* tu file MuRescueOpen */
#pragma push
#pragma force_active on
// a unit picks another one up
void MuRescueOpen(sptr CARRIER, sptr TARGET, Proc802B0BB8 *PARENT) {
  MuRescueProc *PROC = PROC_VIEW_OF(MuRescueProc, ProcStartUnder(lbl_8029FDD4, (uptr)PARENT));
  PROC->W.CARRIER = (Unit802BB9C4 *)CARRIER;
  PROC->W.UNIT = (Unit802BB9C4 *)TARGET;
}
#pragma pop

/* tu file MuTackleTileOpen */
#pragma push
#pragma use_lmw_stmw on

#pragma force_active on
// a unit rams a tile, which is how it pushes a rock. ON_HIT is called when the blow lands
void MuTackleTileOpen(sptr UNIT, sptr ON_HIT, sptr ARG, s8 X, s8 Y, s32 PARENT) {
  MuTackleProc *PROC = PROC_VIEW_OF(MuTackleProc, ProcStartUnder(lbl_8029FD88, PARENT));
  PROC->W.ACTOR = (Unit802BB9C4 *)UNIT;
  PROC->W.TARGET = 0;
  PROC->W.X1 = X;
  PROC->W.Y1 = Y;
  PROC->W.COMPLETE = (MuTackleCallback)ON_HIT;
  PROC->W.ARG = (void *)ARG;
  PROC->W.STARTED = 0;
  PROC->W.FINISHED = 0;
}
#pragma pop

/* tu file MuTackleOpen */
#pragma push
#pragma optimization_level 2
#pragma force_active on
// a unit shoves another one to a tile
void MuTackleOpen(sptr UNIT, void *TARGET, u8 X, u8 Y, void *PARENT) {
  MuTackleProc *PROC;

  PROC = PROC_VIEW_OF(MuTackleProc, ProcStartUnder(lbl_8029FD88, (sptr)PARENT));
  PROC->W.ACTOR = (Unit802BB9C4 *)UNIT;
  PROC->W.TARGET = (Unit802BB9C4 *)TARGET;
  PROC->W.X1 = X;
  PROC->W.Y1 = Y;
  PROC->W.COMPLETE = 0;
  PROC->W.ARG = 0;
  PROC->W.STARTED = 0;
  PROC->W.FINISHED = 0;
}
#pragma pop

/* tu file UnitWalkMapRoute */
#pragma push
#pragma use_lmw_stmw on

typedef struct WalkSearch {
#ifdef __MWERKS__
  u8 pad[0x30];
#endif
  Unit802BB9C4 *UNIT;
  UnitWalkProc *FOUND;
} WalkSearch;

void UnitSetAlpha(sptr UNIT, u8 ALPHA);

#ifdef __MWERKS__
extern char lbl_80282934[];
#endif

// a route is a row of STEP values up to STEP_END
static inline s32 route_length(u8 *STEPS) {
  s32 COUNT;
  u8 *STEP;
  if (STEPS == NULL) {
    return 0;
  }
  COUNT = 0;
  STEP = STEPS;
  for (;;) {
    if (*STEP == STEP_END) {
      break;
    }
    COUNT++;
    STEP++;
  }
  return COUNT;
}

static inline s32 append_route(UnitWalkProc *WALK, u8 *STEPS) {
  s32 i;
  s32 COUNT = route_length(STEPS);
  for (i = 0; i < COUNT; i++) {
    WALK->W.DIRS[i + WALK->W.LEN] = *STEPS;
    WALK->W.LAST = *STEPS;
    STEPS++;
  }
  WALK->W.DIRS[i + WALK->W.LEN] = STEP_END;
  return COUNT;
}

void UnitWalkSetHeights(UnitWalkProc *WALK);
void UnitWalkMatchUnit(Proc802B0BB8 *PROC, sptr SEARCH);

#pragma opt_common_subs off
#pragma force_active on
// the player's unit walks the route the map keeps for it, and the cursor goes along. a unit that walks already gets the
// steps added
Proc802B0BB8 *UnitWalkMapRoute(Unit802BB9C4 *UNIT, Proc802B0BB8 *PARENT) {
  WalkSearch SEARCH;
  UnitWalkProc *WALK;
  u8 *STEPS;
  s32 COUNT;
  s32 i;

  STEPS = (u8 *)MapRouteGet((sptr)&lbl_802D49F8);
  SEARCH.UNIT = UNIT;
  SEARCH.FOUND = NULL;
  ProcForEachOfScript2(lbl_8029FCE8, UnitWalkMatchUnit, (sptr)&SEARCH);
  WALK = SEARCH.FOUND;
  if (WALK == NULL) {
    WALK = PROC_VIEW_OF(UnitWalkProc, ProcStartBlocking(lbl_8029FCE8, PARENT));
    WALK->W.UNIT = UNIT;
    WALK->W.FLAGS = WALK_CURSOR;
    WALK->W.DIRS = ArenaAllocForFile(-0x80, POOL(EMPTY), 0);
    WALK->W.LEN = 0;
    WALK->W.LAST = STEP_END;
    WALK->W.SOUND = -1;
    WALK->W.PTS = ArenaAllocForFile(-0x600, POOL(EMPTY), 0);
    if (WALK->W.FLAGS & WALK_APPEARS) {
      UnitSetAlpha((sptr)UNIT, 0);
    }
    if (UNIT->CLASS->MOVE_TYPE == MOVE_TYPE_FLIER) {
      WALK->W.FLAGS |= WALK_FLIES;
    }
    WALK->W.X1 = WALK->W.X0 = UNIT->MODEL_X;
    WALK->W.Y1 = WALK->W.Y0 = UNIT->MODEL_Y;
  }
  COUNT = route_length(STEPS);
  for (i = 0; i < COUNT; i++) {
    WALK->W.DIRS[i + WALK->W.LEN] = *STEPS;
    WALK->W.LAST = *STEPS;
    STEPS++;
  }
  WALK->W.DIRS[i + WALK->W.LEN] = STEP_END;
  if (WALK->W.FLAGS & WALK_FACING) {
    WALK->W.LAST = WALK->W.FLAGS & WALK_FACING;
  }
  WALK->W.LEN += COUNT;
  UnitWalkSetHeights(WALK);
  return (Proc802B0BB8 *)WALK;
}
#pragma pop

/* tu file UnitWalkOpen */
#pragma push
#pragma use_lmw_stmw on

#pragma opt_common_subs off
#pragma force_active on
// the same for any route and with the FLAGS of the caller, the WALK ones
Proc802B0BB8 *UnitWalkOpen(Unit802BB9C4 *UNIT, void *STEPS, u16 FLAGS, void *PARENT) {
  WalkSearch SEARCH;
  UnitWalkProc *WALK;
  s32 COUNT;

  SEARCH.UNIT = UNIT;
  SEARCH.FOUND = NULL;
  ProcForEachOfScript2(lbl_8029FCE8, UnitWalkMatchUnit, (sptr)&SEARCH);
  WALK = SEARCH.FOUND;
  if (WALK == NULL) {
    WALK = PROC_VIEW_OF(UnitWalkProc, ProcStartBlocking(lbl_8029FCE8, PARENT));
    WALK->W.UNIT = UNIT;
    WALK->W.FLAGS = FLAGS;
    WALK->W.DIRS = ArenaAllocForFile(-0x80, POOL(EMPTY), 0);
    WALK->W.LEN = 0;
    WALK->W.LAST = STEP_END;
    WALK->W.SOUND = -1;
    WALK->W.PTS = ArenaAllocForFile(-0x600, POOL(EMPTY), 0);
    if (WALK->W.FLAGS & WALK_APPEARS) {
      UnitSetAlpha((sptr)UNIT, 0);
    }
    if (UNIT->CLASS->MOVE_TYPE == MOVE_TYPE_FLIER) {
      WALK->W.FLAGS |= WALK_FLIES;
    }
    WALK->W.X1 = WALK->W.X0 = UNIT->MODEL_X;
    WALK->W.Y1 = WALK->W.Y0 = UNIT->MODEL_Y;
  }
  COUNT = append_route(WALK, STEPS);
  if (WALK->W.FLAGS & WALK_FACING) {
    WALK->W.LAST = WALK->W.FLAGS & WALK_FACING;
  }
  WALK->W.LEN += COUNT;
  UnitWalkSetHeights(WALK);
  return (Proc802B0BB8 *)WALK;
}
#pragma pop

// a process of a unit from its header on, which MuEndIfUnit compares the others with. the original has it in several lengths
typedef struct { u8 PAD[0x30]; Unit802BB9C4 *UNIT; } UnitKey34;
typedef struct { u8 PAD[0x30]; Unit802BB9C4 *UNIT; u8 PAD34[4]; } UnitKey38;
typedef struct { u8 PAD[0x30]; Unit802BB9C4 *UNIT; u8 PAD34[8]; } UnitKey3C;
typedef struct { u8 PAD[0x30]; Unit802BB9C4 *UNIT; u8 PAD34[0xC]; } UnitKey40;
typedef struct { u8 PAD[0x30]; Unit802BB9C4 *UNIT; u8 PAD34[0x10]; } UnitKey44;

void MuEndIfUnit(Proc802B0BB8 *PROC, sptr KEY);

#ifdef __MWERKS__
#define MU_TARGET_KEY(KEY) ((sptr)(&(KEY)))
#else
#define MU_TARGET_KEY(KEY) ((sptr)((KEY).UNIT))
#endif

/* tu file MuTrajectOpen */
#pragma push
#include "game/gxcolor.h"

#pragma force_active on
// the weapon of a unit leaves a trail in a colour while it strikes
void MuTrajectOpen(sptr UNIT, GXColor COLOUR, uptr PARENT) {
  UnitKey34 KEY;
  MuTrajectProc *PROC;
  KEY.UNIT = (Unit802BB9C4 *)UNIT;
  ProcForEachOfScript2(lbl_8029FC8C, MuEndIfUnit, MU_TARGET_KEY(KEY));
  if (PARENT == 0) {
    PARENT = 3;
  }
  PROC = PROC_VIEW_OF(MuTrajectProc, ProcStart(lbl_8029FC8C, (void *)PARENT));
  PROC->W.UNIT = (Unit802BB9C4 *)UNIT;
  PROC->W.COLOUR.r = COLOUR.r;
  PROC->W.COLOUR.g = COLOUR.g;
  PROC->W.COLOUR.b = COLOUR.b;
  PROC->W.COLOUR.a = COLOUR.a;
}
#pragma pop

/* tu file MuFlagOpen */
#pragma push
// follows the frames of a unit's animation, which set off its step sounds and the shakes of the camera
static inline void start_flags(Unit802BB9C4 *UNIT, uptr PARENT) {
  UnitKey38 KEY;

  KEY.UNIT = UNIT;
  ProcForEachOfScript2(lbl_8029FB68, MuEndIfUnit, MU_TARGET_KEY(KEY));
  if (PARENT == 0) {
    PARENT = 3;
  }
  PROC_VIEW_OF(MuTargetProc, ProcStart(lbl_8029FB68, (Proc802B0BB8 *)PARENT))->W.UNIT = UNIT;
}

// the same for the traces of its feet
static inline void start_feet(Unit802BB9C4 *UNIT, uptr PARENT) {
  UnitKey38 KEY;

  KEY.UNIT = UNIT;
  ProcForEachOfScript2(lbl_8029FB88, MuEndIfUnit, MU_TARGET_KEY(KEY));
  if (PARENT == 0) {
    PARENT = 3;
  }
  PROC_VIEW_OF(MuTargetProc, ProcStart(lbl_8029FB88, (Proc802B0BB8 *)PARENT))->W.UNIT = UNIT;
}

#pragma force_active on
void MuFlagOpen(void *UNIT, void *PARENT) {
  UnitKey40 KEY;
  KEY.UNIT = UNIT;
  ProcForEachOfScript2(lbl_8029FB68, MuEndIfUnit, MU_TARGET_KEY(KEY));
  if (PARENT == 0) {
    PARENT = (void *)3;
  }
  PROC_VIEW_OF(MuTargetProc, ProcStart(lbl_8029FB68, (Proc802B0BB8 *)PARENT))->W.UNIT = UNIT;
}
#pragma pop

/* tu file MuFlashOpen */
#pragma push
u32 UnitTintGetColor(s32);

// a unit goes over to a tint within TICKS
static inline MuFlashProc *flash(Unit802BB9C4 *UNIT, s32 TINT, s32 TICKS, uptr PARENT) {
  UnitKey38 KEY;
  MuFlashProc *FLASH;
  GXColor COLOUR;

  KEY.UNIT = UNIT;
  ProcForEachOfScript2(lbl_8029FBE8, MuEndIfUnit, MU_TARGET_KEY(KEY));
  if (PARENT == 0) {
    PARENT = 3;
  }
  FLASH = PROC_VIEW_OF(MuFlashProc, ProcStart(lbl_8029FBE8, (Proc802B0BB8 *)PARENT));
  FLASH->W.UNIT = UNIT;
  FLASH->W.DURATION = TICKS;
  PORT_GXCOLOR_ASSIGN_WORD(COLOUR, UnitTintGetColor(TINT));
  FLASH->W.TO.r = COLOUR.r;
  FLASH->W.TO.g = COLOUR.g;
  FLASH->W.TO.b = COLOUR.b;
  FLASH->W.TO.a = COLOUR.a;
  return FLASH;
}

#pragma force_active on
Proc802B0BB8 *MuFlashOpen(sptr UNIT, s32 TINT, s32 TICKS, uptr PARENT) {
  UnitKey44 KEY;
  MuFlashProc *FLASH;
  GXColor COLOUR;

  KEY.UNIT = (Unit802BB9C4 *)UNIT;
  ProcForEachOfScript2(lbl_8029FBE8, MuEndIfUnit, MU_TARGET_KEY(KEY));
  if (PARENT == 0) {
    PARENT = 3;
  }
  FLASH = PROC_VIEW_OF(MuFlashProc, ProcStart(lbl_8029FBE8, (Proc802B0BB8 *)PARENT));
  FLASH->W.UNIT = (Unit802BB9C4 *)UNIT;
  FLASH->W.DURATION = TICKS;
  PORT_GXCOLOR_ASSIGN_WORD(COLOUR, UnitTintGetColor(TINT));
  FLASH->W.TO.r = COLOUR.r;
  FLASH->W.TO.g = COLOUR.g;
  FLASH->W.TO.b = COLOUR.b;
  FLASH->W.TO.a = COLOUR.a;
  return (Proc802B0BB8 *)FLASH;
}
#pragma pop

/* tu file MuRotationToStep */
#pragma push
// the angle a unit looks at when it takes a step, two at once for the diagonals
static inline s16 step_angle(u8 STEP) {
  s16 ANGLE;
  switch (STEP) {
  case STEP_DOWN: ANGLE = 0; break;
  case STEP_RIGHT | STEP_DOWN: ANGLE = 45; break;
  case STEP_RIGHT: ANGLE = 90; break;
  case STEP_RIGHT | STEP_UP: ANGLE = 135; break;
  case STEP_UP: ANGLE = 180; break;
  case STEP_LEFT | STEP_UP: ANGLE = 225; break;
  case STEP_LEFT: ANGLE = 270; break;
  case STEP_LEFT | STEP_DOWN: ANGLE = 315; break;
  default: ANGLE = 0; break;
  }
  return ANGLE;
}

// a unit turns to an angle within TICKS, at once for 0
static inline MuRotationProc *turn_to(Unit802BB9C4 *UNIT, f32 ANGLE, s32 TICKS, uptr PARENT) {
  UnitKey38 KEY;
  MuRotationProc *TURN;

  KEY.UNIT = UNIT;
  ProcForEachOfScript2(lbl_8029FBA0, MuEndIfUnit, MU_TARGET_KEY(KEY));
  if (ANGLE == UNIT->ANGLE / 50.0f) {
    return NULL;
  }
  if (TICKS <= 0) {
    UNIT->ANGLE = 50.0f * ANGLE;
    return NULL;
  }
  TURN = PROC_VIEW_OF(MuRotationProc, ProcStartUnder(lbl_8029FBA0, PARENT));
  TURN->W.UNIT = UNIT;
  TURN->W.ANGLE = ANGLE;
  TURN->W.DURATION = TICKS;
  return TURN;
}

#pragma force_active on
// turns a unit the way a step goes
void *MuRotationToStep(void *UNIT, u8 STEP, s32 TICKS, Proc802B0BB8 *PARENT) {
  s32 ANGLE = step_angle(STEP);
  return turn_to(UNIT, ANGLE, TICKS, (uptr)PARENT);
}
#pragma pop

/* tu file MuRotationToTile */
#pragma push
f32 UnitGetAngleToPoint(void *UNIT, f32 X, f32 Y);

static inline MuRotationProc *turn_to_tile(Unit802BB9C4 *UNIT, s32 X, s32 Y, s32 TICKS, uptr PARENT) {
  return turn_to(UNIT, UnitGetAngleToPoint(UNIT, 0.5f + X, 0.5f + Y), TICKS, PARENT);
}

#pragma force_active on
// turns a unit to a tile
void *MuRotationToTile(void *UNIT, s32 X, s32 Y, s32 TICKS, uptr PARENT) {
  return turn_to_tile(UNIT, X, Y, TICKS, PARENT);
}
#pragma pop

/* tu file MuRotationToUnit */
#pragma push
f32 UnitGetAngleToUnit(void *UNIT, void *OTHER);

static inline MuRotationProc *turn_to_unit(Unit802BB9C4 *UNIT, Unit802BB9C4 *OTHER, s32 TICKS, uptr PARENT) {
  if (OTHER == NULL) {
    return NULL;
  }
  return turn_to(UNIT, UnitGetAngleToUnit(UNIT, OTHER), TICKS, PARENT);
}

#pragma force_active on
// turns a unit to another one
void *MuRotationToUnit(void *UNIT, void *OTHER, s32 TICKS, void *PARENT) {
  return turn_to_unit(UNIT, OTHER, TICKS, (uptr)PARENT);
}
#pragma pop

/* tu file MuRotationOpen */
#pragma push
#pragma force_active on
u8 *MuRotationOpen(void *UNIT, s32 TICKS, sptr PARENT, f32 ANGLE) {
  return (u8 *)turn_to(UNIT, ANGLE, TICKS, PARENT);
}
#pragma pop

/* tu file MuTransferOpen */
#pragma push
#pragma force_active on
// blends a unit into an animation as soon as the one it plays is over
void MuTransferOpen(void *UNIT, s32 ANIMATION, s32 TICKS, uptr PARENT) {
  UnitKey34 KEY;
  MuBlendProc *PROC;

  KEY.UNIT = UNIT;
  ProcForEachOfScript2(lbl_8029FB48, MuEndIfUnit, MU_TARGET_KEY(KEY));
  if (PARENT == 0) {
    PARENT = 3;
  }
  PROC = PROC_VIEW_OF(MuBlendProc, ProcStart(lbl_8029FB48, (Proc802B0BB8 *)PARENT));
  PROC->W.UNIT = UNIT;
  PROC->W.ANIMATION = ANIMATION;
  PROC->W.DURATION = TICKS;
}
#pragma pop

/* tu file MuBlendOpen */
#pragma push
u8 UnitHasModel(Unit802BB9C4 *UNIT);
Anim80375494 *UnitGetModel(Unit802BB9C4 *UNIT);
f32 EaseStraight(f32 FROM, f32 TO, f32 DURATION, f32 TIME);
s32 ActorCountAnimations(Unit802BB9C4Spr *SPRITE);
void *UnitGetAnimPath(Unit802BB9C4 *UNIT, s32 ANIMATION);
Unit802BB9C4SprPt *AnimLoad(void *NAME);
void GActorBlendCreate(Unit802BB9C4Spr *SPRITE, Unit802BB9C4SprPt *NEXT, sptr LAYERS);
void ActorSetFrame(Unit802BB9C4Spr *SPRITE, f32 FRAME);
void UnitSetAnimId(Unit802BB9C4 *UNIT, u8 ANIMATION);

// blends a unit into another animation within TICKS, up to twice as many for a slow walker
static inline MuBlendProc *blend_to(Unit802BB9C4 *UNIT, s32 ANIMATION, s32 TICKS, uptr PARENT) {
  MuBlendProc *BLEND;
  Unit802BB9C4SprPt *NEXT;
  s32 START;
  s32 PACE;
  UnitKey38 KEY2;
  UnitKey38 KEY1;

  if (!UnitHasModel(UNIT)) {
    return NULL;
  }
  KEY1.UNIT = UNIT;
  ProcForEachOfScript2(lbl_8029FB28, MuEndIfUnit, MU_TARGET_KEY(KEY1));
  KEY2.UNIT = UNIT;
  ProcForEachOfScript2(lbl_8029FB48, MuEndIfUnit, MU_TARGET_KEY(KEY2));
  PACE = UnitGetModel(UNIT)->b[1];
  if (PACE > 20) {
    if (PACE > 40) {
      TICKS *= 2;
    } else {
      TICKS += EaseStraight(0.0f, TICKS, (20.0f), PACE - 20);
    }
  }
  if (TICKS == 0 || ActorCountAnimations(&UNIT->SPR) >= 4) {
    UnitSetAnim(UNIT, ANIMATION);
    return NULL;
  }
  BLEND = PROC_VIEW_OF(MuBlendProc, ProcStartUnder(lbl_8029FB28, PARENT));
  BLEND->W.UNIT = UNIT;
  BLEND->W.SPRITE = &UNIT->SPR;
  BLEND->W.ANIMATION = ANIMATION;
  BLEND->W.DURATION = TICKS;
  BLEND->W.TIME = 0;
  NEXT = AnimLoad(UnitGetAnimPath(BLEND->W.UNIT, ANIMATION));
  START = 0;
  // these four go round and round, so the new one starts as far into its round as the old one was
  switch (ANIMATION) {
  case UNIT_ANIM_WAIT:
  case UNIT_ANIM_MOVE:
  case UNIT_ANIM_READY:
  case UNIT_ANIM_MOVE2: {
    Unit802BB9C4Spr *SPRITE = BLEND->W.SPRITE;
    Unit802BB9C4SprPt *CURRENT = SPRITE->ANIMATION;
    if (CURRENT != NULL) {
      f32 FIRST = CURRENT->FIRST_FRAME;
      START = EaseStraight(NEXT->FIRST_FRAME, NEXT->LAST_FRAME, CURRENT->LAST_FRAME - FIRST, SPRITE->FRAME - FIRST);
    }
    break;
  }
  }
  GActorBlendCreate(BLEND->W.SPRITE, NEXT, 1);
  ActorSetFrame(BLEND->W.SPRITE, START);
  UnitSetAnimId(BLEND->W.UNIT, BLEND->W.ANIMATION);
  return BLEND;
}

#pragma force_active on
Proc802B0BB8 *MuBlendOpen(Unit802BB9C4 *UNIT, s32 ANIMATION, s32 TICKS, sptr PARENT) {
  UnitKey38 KEY1;
  s32 START;
  MuBlendProc *BLEND;
  Unit802BB9C4SprPt *NEXT;
  s32 PACE;
  UnitKey38 KEY2;

  if (!UnitHasModel(UNIT)) {
    return NULL;
  }
  KEY1.UNIT = UNIT;
  ProcForEachOfScript2(lbl_8029FB28, MuEndIfUnit, MU_TARGET_KEY(KEY1));
  KEY2.UNIT = UNIT;
  ProcForEachOfScript2(lbl_8029FB48, MuEndIfUnit, MU_TARGET_KEY(KEY2));
  PACE = UnitGetModel(UNIT)->b[1];
  if (PACE > 20) {
    if (PACE > 40) {
      TICKS *= 2;
    } else {
      TICKS = TICKS + EaseStraight(0.0f, TICKS, (20.0f), PACE - 20);
    }
  }
  if (TICKS == 0 || ActorCountAnimations(&UNIT->SPR) >= 4) {
    UnitSetAnim(UNIT, ANIMATION);
    return NULL;
  }
  BLEND = PROC_VIEW_OF(MuBlendProc, ProcStartUnder(lbl_8029FB28, PARENT));
  BLEND->W.UNIT = UNIT;
  BLEND->W.SPRITE = &UNIT->SPR;
  BLEND->W.ANIMATION = ANIMATION;
  BLEND->W.DURATION = TICKS;
  BLEND->W.TIME = 0;
  NEXT = AnimLoad(UnitGetAnimPath(BLEND->W.UNIT, ANIMATION));
  START = 0;
  switch (ANIMATION) {
  case UNIT_ANIM_WAIT:
  case UNIT_ANIM_MOVE:
  case UNIT_ANIM_READY:
  case UNIT_ANIM_MOVE2: {
    Unit802BB9C4Spr *SPRITE = BLEND->W.SPRITE;
    Unit802BB9C4SprPt *CURRENT = SPRITE->ANIMATION;
    if (CURRENT != NULL) {
      f32 FIRST = CURRENT->FIRST_FRAME;
      START = EaseStraight(NEXT->FIRST_FRAME, NEXT->LAST_FRAME, CURRENT->LAST_FRAME - FIRST, SPRITE->FRAME - FIRST);
    }
    break;
  }
  }
  GActorBlendCreate(BLEND->W.SPRITE, NEXT, 1);
  ActorSetFrame(BLEND->W.SPRITE, START);
  UnitSetAnimId(BLEND->W.UNIT, BLEND->W.ANIMATION);
  return (Proc802B0BB8 *)BLEND;
}
#pragma pop

/* tu file UnitMotionsEnd */
#pragma push
// ends the processes of a script that are for this unit
static inline void end_all(ProcWord *SCRIPT, Unit802BB9C4 *UNIT) {
  UnitKey38 KEY;

  KEY.UNIT = UNIT;
  ProcForEachOfScript2(SCRIPT, MuEndIfUnit, MU_TARGET_KEY(KEY));
}

#pragma force_active on
// ends everything that still runs on a unit
void UnitMotionsEnd(sptr UNIT) {
  end_all(lbl_8029FB28, (Unit802BB9C4 *)UNIT);
  end_all(lbl_8029FB48, (Unit802BB9C4 *)UNIT);
  end_all(lbl_8029FBA0, (Unit802BB9C4 *)UNIT);
  end_all(lbl_8029FBC0, (Unit802BB9C4 *)UNIT);
  end_all(lbl_8029FBE8, (Unit802BB9C4 *)UNIT);
  end_all(lbl_8029FC38, (Unit802BB9C4 *)UNIT);
  end_all(lbl_8029FC10, (Unit802BB9C4 *)UNIT);
  end_all(lbl_8029FB68, (Unit802BB9C4 *)UNIT);
  end_all(lbl_8029FB88, (Unit802BB9C4 *)UNIT);
  end_all(lbl_8029FC8C, (Unit802BB9C4 *)UNIT);
  end_all(lbl_8029FF18, (Unit802BB9C4 *)UNIT);
}
#pragma pop

/* tu file UnitWalkMatchUnit */
#pragma push
#pragma force_active on
// finds the walk of a unit
void UnitWalkMatchUnit(Proc802B0BB8 *PROC, sptr SEARCH) {
    if (PROC_VIEW_OF(UnitWalkProc, PROC)->W.UNIT == ((WalkSearch *)SEARCH)->UNIT) {
        ((WalkSearch *)SEARCH)->FOUND = PROC_VIEW_OF(UnitWalkProc, PROC);
    }
}
#pragma pop

/* tu file MuEndIfUnit */
#pragma push
#pragma force_active on
// ends a process when it is for the unit of KEY
void MuEndIfUnit(Proc802B0BB8 *PROC, sptr KEY) {
  if (PROC_VIEW_OF(MuTargetProc, PROC)->W.UNIT ==
#ifdef __MWERKS__
      ((MuTargetProc *)KEY)->W.UNIT
#else
      (Unit802BB9C4 *)KEY
#endif
  ) {
    ProcEnd(PROC);
  }
}
#pragma pop

/* tu file MuDeadVanish */
#pragma push
// a unit changes its tint within TICKS, and how much of it shows
static inline MuColourProc *colour_to(Unit802BB9C4 *UNIT, s32 TINT, s32 TICKS, uptr PARENT) {
  UnitKey38 KEY;
  MuColourProc *CHANGE;
  GXColor COLOUR;

  KEY.UNIT = UNIT;
  ProcForEachOfScript2(lbl_8029FC10, MuEndIfUnit, MU_TARGET_KEY(KEY));
  CHANGE = PROC_VIEW_OF(MuColourProc, ProcStartUnder(lbl_8029FC10, PARENT));
  CHANGE->W.UNIT = UNIT;
  CHANGE->W.DURATION = TICKS;
  PORT_GXCOLOR_ASSIGN_WORD(COLOUR, UnitTintGetColor(TINT));
  CHANGE->W.TO.r = COLOUR.r;
  CHANGE->W.TO.g = COLOUR.g;
  CHANGE->W.TO.b = COLOUR.b;
  CHANGE->W.TO.a = COLOUR.a;
  CHANGE->W.FROM.r = unit_sprite_node(UNIT)->col.r;
  CHANGE->W.FROM.g = unit_sprite_node(UNIT)->col.g;
  CHANGE->W.FROM.b = unit_sprite_node(UNIT)->col.b;
  CHANGE->W.FROM.a = unit_sprite_node(UNIT)->col.a;
  return CHANGE;
}

#pragma force_active on
// the last step of a death: it goes
void MuDeadVanish(MuDeadProc *PROC) {
  colour_to(PROC->W.UNIT, UNIT_TINT_PALE_INVISIBLE, 0x10, (uptr)PROC);
}
#pragma pop

/* tu file MuDeadPale */
#pragma push
PORT_C_ENTRY s8 SFXPlayAt(const char *NAME, s32 VOLUME, f32 X, f32 Y, f32 Z);

#pragma force_active on
// it turns pale
void MuDeadPale(MuDeadProc *PROC) {
  SFXPlayAt(POOL(SFX_BMP_FADE_DIE_AWAY1), 0x64, PROC->W.UNIT->MODEL_X, PROC->W.UNIT->MODEL_Y, PROC->W.UNIT->MODEL_Z);
  colour_to(PROC->W.UNIT, UNIT_TINT_PALE, 8, (uptr)PROC);
}
#pragma pop

/* tu file MuDeadWait */
#pragma push
#pragma force_active on
// waits until the unit lies
void MuDeadWait(MuDeadProc *PROC) {
    PROC->W.TIME = (s32) (PROC->W.TIME + 1);
    if ((s32) PROC->W.TIME > (s32) PROC->W.DURATION) {
        ProcWake(PROC_OF(PROC));
    }
}
#pragma pop

/* tu file MuDeadFall */
#pragma push
Anim8006387C *ActorGetAnimation(void *SPRITE);

#pragma force_active on
// a unit falls. one that can't die (SID_IMMORTAL) stays on the map
void MuDeadFall(MuDeadProc *PROC) {
  Anim8006387C *ANIMATION;

  blend_to(PROC->W.UNIT, UNIT_ANIM_DEAD, 0x10, 0);
  if (UnitTstSkill(PROC->W.UNIT->SKILLS, SID_IMMORTAL)) {
    ProcGoto(PROC_OF(PROC), 0xA);
  } else {
    ANIMATION = ActorGetAnimation(&PROC->W.UNIT->SPR);
    PROC->W.DURATION = ANIMATION->LAST_FRAME - ANIMATION->FIRST_FRAME - 8;
    if (PROC->W.DURATION < 0) {
      PROC->W.DURATION = 0;
    }
    PROC->W.TIME = 0;
  }
}
#pragma pop

/* tu file MuDeadLoad */
#pragma push
M2C_UNK UnitRequestAnim(sptr, M2C_UNK);

#pragma force_active on
// loads the animation of its death
void MuDeadLoad(MuDeadProc *PROC) {
    UnitRequestAnim((sptr)PROC->W.UNIT, UNIT_ANIM_DEAD);
}
#pragma pop

/* tu file MuDeadKill */
#pragma push
#pragma force_active on
// the death is over: the model goes, or stays down for a unit that can't die
void MuDeadKill(MuDeadProc *PROC) {
    UnitModelHideDead((char *)PROC->W.UNIT);
}
#pragma pop

/* tu file MuTransformKill */
#pragma push
void UnitReloadModel(void *, s32);
void UnitUpdatePlace(void *);

#pragma force_active on
// the change of form is over, or was cut short before the new model came
void MuTransformKill(MuTransformProc *PROC) {
  PROC->W.UNIT->SPR.SPEED = (1.0f);
  if (!PROC->W.STARTED) {
    PROC->W.UNIT->B03 |= UNIT_MODEL_REPLACE;
    UnitReloadModel(PROC->W.UNIT, 0);
    PROC->W.UNIT->B03 &= ~UNIT_MODEL_REPLACE;
    UnitUpdatePlace(PROC->W.UNIT);
  }
  if (PROC->W.ANIMATE) UnitSetAlpha((sptr)PROC->W.UNIT, 0xff);
}
#pragma pop

/* tu file MuTransformAppear */
#pragma push
#pragma force_active on
// the new model takes the place of the old one and comes out of the light
void MuTransformAppear(MuTransformProc *PROC) {
    PROC->W.STARTED = 1;
    PROC->W.UNIT->B03 |= UNIT_MODEL_REPLACE;
    UnitReloadModel(PROC->W.UNIT, 0);
    PROC->W.UNIT->B03 &= ~UNIT_MODEL_REPLACE;
    colour_to(PROC->W.UNIT, UNIT_TINT_NORMAL, 16 / PROC->W.SPEED, (uptr)PROC);
    PROC->W.TIME = 0;
}
#pragma pop

/* tu file MuTransformLight */
#pragma push
Proc802B0BB8 *MuEffectStart(const char *NAME, void *PARENT);
void MuEffectSetPosition(void *EFFECT, f32 X, f32 Y, f32 Z);
// the original also passes the unit, which the function never reads
#ifdef __MWERKS__
#define WARP_AT_80053838(EFFECT, UNIT, X, Y, Z) (*(M2C_UNK (*)(void *, void *, f32, f32, f32))&(*(M2C_UNK (*)(void *, void *, f32, f32, f32))&MuEffectSetPosition))(EFFECT, UNIT, X, Y, Z)
#else
#define WARP_AT_80053838(EFFECT, UNIT, X, Y, Z) MuEffectSetPosition(EFFECT, X, Y, Z)
#endif
void MuEffectSetPointer(void *EFFECT, s32 INDEX, void *ARG);
s32 DebugPrint(const char *FORMAT, ...);

#pragma force_active on
// the light of the change, the cry of the tribe, and the old model fades
void MuTransformLight(MuTransformProc *PROC) {
  extern char *MuTransformGetCry(Unit802BB9C4 *UNIT);
  extern s32 MuTransformLightUpdate(void *EFFECT);
  Unit802BB9C4 *UNIT;
  void *EFFECT;
  void *CRY;

  EFFECT = MuEffectStart(POOL(EID_TRANS), PROC);
  UNIT = PROC->W.UNIT;
  MuEffectSetPosition(EFFECT, UNIT->MODEL_X, UNIT->MODEL_Y, UNIT->MODEL_Z - (0.0500000007f));
  ((MuEffectProc *)EFFECT)->W.DATA->ON_UPDATE = MuTransformLightUpdate;
  MuEffectSetPointer(EFFECT, 0, PROC);
  ((MuEffectProc *)EFFECT)->W.DATA->CHANNEL = 4;
  colour_to(PROC->W.UNIT, UNIT_TINT_INVISIBLE, 0x10 / PROC->W.SPEED, (uptr)PROC);
  PROC->W.TIME = 0;
  CRY = MuTransformGetCry(PROC->W.UNIT);
  if (CRY != NULL) {
    UNIT = PROC->W.UNIT;
    SFXPlayAt(CRY, 0x64, UNIT->MODEL_X, UNIT->MODEL_Y, UNIT->MODEL_Z);
    DebugPrint(POOL(LOG_CRY), CRY);
  }
}
#pragma pop

/* tu file MuTransformWait */
#pragma push
u8 UnitAnimIsOver(Unit802BB9C4 *UNIT);

#pragma force_active on
// waits for the end of the animation
void MuTransformWait(MuTransformProc *PROC) {
    if (UnitAnimIsOver(PROC->W.UNIT) != 0) {
        ProcWake(PROC_OF(PROC));
    }
}
#pragma pop

/* tu file MuTransformPlay */
#pragma push
u8 UnitHasAnim(Unit802BB9C4 *UNIT, s32 ANIMATION);
void AutoCall(void *CALLBACK, sptr ARG);

#pragma force_active on
// plays the animation of the change where the model has one, else goes on with the light
void MuTransformPlay(MuTransformProc *PROC) {
  extern void MuTransformHurry(MuTransformProc *PROC);
  PROC->W.SPEED = 1;
  if (PROC->W.ANIMATE) {
    if (UnitHasAnim(PROC->W.UNIT, UNIT_ANIM_TRANSFORM)) {
      start_flags(PROC->W.UNIT, (uptr)PROC);
      blend_to(PROC->W.UNIT, UNIT_ANIM_TRANSFORM, 0x10, 0);
      AutoCall(MuTransformHurry, (sptr)PROC);
    } else {
      ProcGoto(PROC_OF(PROC), 0);
    }
  } else {
    ProcGoto(PROC_OF(PROC), 1);
  }
}
#pragma pop

/* tu file MuTransformLoad */
#pragma push
void MuEffectPreload(char *);
void UnitRequestModel(void *, s32);

#pragma force_active on
// loads the light, the animation and the new model
void MuTransformLoad(MuTransformProc *PROC) {
  if (PROC->W.ANIMATE != 0) {
    MuEffectPreload(POOL(EID_TRANS));
    if (UnitHasAnim(PROC->W.UNIT, UNIT_ANIM_TRANSFORM)) {
      UnitRequestAnim((sptr)PROC->W.UNIT, UNIT_ANIM_TRANSFORM);
    }
  }
  PROC->W.UNIT->B03 |= UNIT_MODEL_REPLACE;
  UnitRequestModel(PROC->W.UNIT, 0);
  PROC->W.UNIT->B03 &= ~UNIT_MODEL_REPLACE;
}
#pragma pop

/* tu file MuTransformHurry */
#pragma push
#pragma force_active on
// twice as fast while a is held
void MuTransformHurry(MuTransformProc *PROC) {
    s32 HELD;

    if ((u8) PROC->W.FAST != 0) {
        HELD = PLAYER_PAD->held;
        if ((s32) PROC->W.SPEED == 1) {
            if (HELD & PAD_KEY_A) {
                PROC->W.SPEED = 2;
                PROC->W.UNIT->SPR.SPEED = (f32) PROC->W.SPEED;
            }
        } else if (!(HELD & PAD_KEY_A)) {
            PROC->W.SPEED = 1;
            PROC->W.UNIT->SPR.SPEED = (f32) PROC->W.SPEED;
        }
    }
}
#pragma pop

/* tu file MuTransformLightUpdate */
#pragma push
#pragma force_active on
// the light keeps the speed of the change
s32 MuTransformLightUpdate(void *EFFECT) {
    MuEffectData *DATA = ((MuEffectProc *)EFFECT)->W.DATA;
    DATA->MODEL->SPEED = (f32)((MuTransformProc *)DATA->ARGS[0].POINTER)->W.SPEED;
    return 0;
}
#pragma pop

/* tu file MuTransformGetCry */
#pragma push
void ConsoleSetHidden(s32);
#ifdef PORT_GAME_SDK
s32 strcmp(const char *, const char *);
#endif

#pragma force_active on
// the cry a laguz gives when it changes, by the class it changes into
char *MuTransformGetCry(Unit802BB9C4 *UNIT) {
  const char *KEY;
  Unit802BB9C4Class *CLASS;
  const char *NAME;

  KEY = PORT_PTR(char, UNIT->CLASS->COUNTERPART);
  CLASS = KEY != NULL ? (Unit802BB9C4Class *)IdentFind(KEY) : NULL;
  if (CLASS == NULL) {
    return NULL;
  }
  NAME = (const char *)CLASS->ID;
  if (strcmp(POOL(JID_LION), NAME) == 0) return POOL(SFX_BMP_FUSION_LION1);
  if (strcmp(POOL(JID_TIGER), NAME) == 0) return POOL(SFX_BMP_FUSION_TIGER1);
  if (strcmp(POOL(JID_CAT), NAME) == 0) return POOL(SFX_BMP_FUSION_CAT1);
  if (strcmp(POOL(JID_CAT_F), NAME) == 0) return POOL(SFX_BMP_FUSION_CAT1);
  if (strcmp(POOL(JID_BLACKDRAGON), NAME) == 0) return POOL(SFX_BMP_FUSION_DRAGON1);
  if (strcmp(POOL(JID_BLACKDRAGON_F), NAME) == 0) return POOL(SFX_BMP_FUSION_DRAGON1);
  if (strcmp(POOL(JID_WHITEDRAGON), NAME) == 0) return POOL(SFX_BMP_FUSION_DRAGON1);
  if (strcmp(POOL(JID_WHITEDRAGON_F), NAME) == 0) return POOL(SFX_BMP_FUSION_DRAGON1);
  if (strcmp(POOL(JID_REDDRAGON), NAME) == 0) return POOL(SFX_BMP_FUSION_DRAGON1);
  if (strcmp(POOL(JID_REDDRAGON_F), NAME) == 0) return POOL(SFX_BMP_FUSION_DRAGON1);
  if (strcmp(POOL(JID_HAWK), NAME) == 0) return POOL(SFX_BMP_FUSION_HAWK1);
  if (strcmp(POOL(JID_HAWK_TIB), NAME) == 0) return POOL(SFX_BMP_FUSION_HAWK1);
  if (strcmp(POOL(JID_CROW), NAME) == 0) return POOL(SFX_BMP_FUSION_CROW1);
  if (strcmp(POOL(JID_CROW_NES), NAME) == 0) return POOL(SFX_BMP_FUSION_CROW1);
  if (strcmp(POOL(JID_HERON), NAME) == 0) return POOL(SFX_BMP_FUSION_HERON1);
  if (strcmp(POOL(JID_HERON_W), NAME) == 0) return POOL(SFX_BMP_FUSION_HERON1);
  if (strcmp(POOL(JID_HERON_W_F), NAME) == 0) return POOL(SFX_BMP_FUSION_HERON1);
  if (UnitTstSkill(CLASS->SKILL_BYTES, SID_LYCANTHROPE)) {
    ConsoleSetHidden(0);
  }
  return 0;
}
#pragma pop

/* tu file MuWarpAppear */
#pragma push
u8 ActorHasMark(void *, s32);

#pragma force_active on
// the unit comes out of the light at its new tile
void MuWarpAppear(MuWarpProc *PROC) {
  if (ActorHasMark(PROC->W.EFFECT->W.DATA->MODEL, 0)) {
    colour_to(PROC->W.UNIT, UNIT_TINT_NORMAL, 0x10, 0);
    ProcWake(PROC_OF(PROC));
  }
}
#pragma pop

/* tu file MuWarpMoveLight */
#pragma push
#pragma force_active on
// the light moves to the new tile and goes on
void MuWarpMoveLight(MuWarpProc *PROC) {
    s32 *MODEL_FLAGS;
    Unit802BB9C4 *UNIT;

    UNIT = PROC->W.UNIT;
    WARP_AT_80053838(PROC->W.EFFECT, UNIT, UNIT->MODEL_X, UNIT->MODEL_Y, UNIT->MODEL_Z);
    MODEL_FLAGS = (s32 *)PROC->W.EFFECT->W.DATA->MODEL;
    *MODEL_FLAGS &= 0xFFFFFFBF;
}
#pragma pop

/* tu file MuWarpMoveUnit */
#pragma push
void UnitSetModelPosition(void *, f32, f32);
void UnitPutCursorOn(void *UNIT, u8 CENTRE);

#pragma force_active on
// the unit moves to its new tile, or stays away for WARP_LEAVES
void MuWarpMoveUnit(MuWarpProc *PROC) {
  switch (PROC->W.FLAGS & WARP_ENDS) {
  case 0:
  case WARP_ARRIVES:
    UnitSetModelPosition(PROC->W.UNIT, 0.5f + PROC->W.X, 0.5f + PROC->W.Y);
    UnitSetAlpha((sptr)PROC->W.UNIT, 0);
    if (PROC->W.FLAGS & WARP_CURSOR) {
      UnitPutCursorOn(PROC->W.UNIT, 0);
    }
    break;
  case WARP_LEAVES:
    ProcGoto(PROC_OF(PROC), 2);
    break;
  }
}
#pragma pop

/* tu file MuWarpVanish */
#pragma push
#pragma force_active on
// the unit goes in the light, which waits then
void MuWarpVanish(MuWarpProc *PROC) {
  s32 *MODEL_FLAGS;

  MODEL_FLAGS = (s32 *)PROC->W.EFFECT->W.DATA->MODEL;
  if (ActorHasMark(MODEL_FLAGS, 0)) {
    colour_to(PROC->W.UNIT, UNIT_TINT_INVISIBLE, 0x10, 0);
  }
  if (ActorHasMark(MODEL_FLAGS, 8)) {
    *MODEL_FLAGS |= 0x40;
    ProcWake(PROC_OF(PROC));
  }
}
#pragma pop

/* tu file MuWarpStart */
#pragma push
s32 ActorFindMark(void *, s32);

#pragma force_active on
// where the warp starts: with WARP_ARRIVES at the second half of the light
void MuWarpStart(MuWarpProc *PROC) {
  void *LIGHT = PROC->W.EFFECT->W.DATA->MODEL;

  if (LIGHT != NULL) {
    switch (PROC->W.FLAGS & WARP_ENDS) {
    case WARP_ARRIVES:
      { s32 FRAME = ActorFindMark(LIGHT, 8); ActorSetFrame(LIGHT, FRAME); }
      ProcGoto(PROC_OF(PROC), 1);
      break;
    default:
      ProcGoto(PROC_OF(PROC), 0);
      break;
    }
    if (PROC->W.FLAGS & WARP_CURSOR) {
      UnitPutCursorOn(PROC->W.UNIT, 0);
    }
  }
}
#pragma pop

/* tu file MuWarpLight */
#pragma push
#pragma force_active on
// puts the light on the unit
void MuWarpLight(MuWarpProc *PROC) {
  f32 X;
  f32 Y;
  f32 Z;
  char *NAME;
  Unit802BB9C4 *UNIT;

  UNIT = PROC->W.UNIT;
  NAME = POOL(EID_WARP);
  X = UNIT->MODEL_X;
  Y = UNIT->MODEL_Y;
  Z = UNIT->MODEL_Z;
  if (PROC->W.FLAGS & WARP_RESCUE) {
    NAME = POOL(EID_RESCUE);
  }
  PROC->W.EFFECT = PROC_VIEW_OF(MuEffectProc, MuEffectStart(NAME, PROC));
  MuEffectSetPosition(PROC->W.EFFECT, X, Y, Z);
}
#pragma pop

/* tu file MuWarpLoad */
#pragma push
#pragma force_active on
// loads the light
void MuWarpLoad(MuWarpProc *PROC) {
  MuEffectPreload((PROC->W.FLAGS & WARP_RESCUE) ? POOL(EID_RESCUE) : POOL(EID_WARP));
}
#pragma pop

/* tu file MuDropOffStand */
#pragma push
#pragma force_active on
// the passenger is down and stands
void MuDropOffStand(MuDropOffProc *PROC) {
  blend_to(PROC->W.UNIT, UNIT_ANIM_WAIT, 0x10, (uptr)PROC);
}
#pragma pop

/* tu file MuDropOffUpdate */
#pragma push
f32 EaseOut(s32 POWER, f32 FROM, f32 TO, f32 DURATION, f32 TIME);
void ActorSetAlpha(void *SPRITE, u8 ALPHA);

#pragma force_active on
// the passenger comes out of its carrier and walks to its tile
void MuDropOffUpdate(MuDropOffProc *PROC) {
  u8 *SPRITE;
  s32 ALPHA;
  f32 X;
  f32 Y;

  PROC->W.TIME += (1.0f);
  SPRITE = (u8 *)&PROC->W.UNIT->SPR;
  ALPHA = EaseOut(2, (0.0f), (255.0f), (16.0f), PROC->W.TIME);
  X = EaseOut(2, PROC->W.X0, (0.5f) + PROC->W.X1, (16.0f), PROC->W.TIME);
  Y = EaseOut(2, PROC->W.Y0, (0.5f) + PROC->W.Y1, (16.0f), PROC->W.TIME);
  UnitSetModelPosition(PROC->W.UNIT, X, Y);
  ActorSetAlpha(SPRITE, ALPHA);
  if (F_EQ(PROC->W.TIME, (16.0f))) {
    ProcWake(PROC_OF(PROC));
  }
}
#pragma pop

/* tu file MuDropOffWalk */
#pragma push
#pragma force_active on
void MuDropOffWalk(MuDropOffProc *PROC) {
  blend_to(PROC->W.UNIT, UNIT_ANIM_MOVE, 4, 0);
}
#pragma pop

/* tu file MuDropOffInit */
#pragma push
#pragma force_active on
// a passenger is set down: it stands inside its carrier, and both turn to the tile
void MuDropOffInit(MuDropOffProc *PROC) {
  PROC->W.TIME = (0.0f);
  PROC->W.X0 = PROC->W.CARRIER->MODEL_X;
  PROC->W.Y0 = PROC->W.CARRIER->MODEL_Y;
  UnitSetModelPosition(PROC->W.UNIT, PROC->W.X0, PROC->W.Y0);
  turn_to_tile(PROC->W.CARRIER, PROC->W.X1, PROC->W.Y1, 0x10, (uptr)PROC);
  turn_to_tile(PROC->W.UNIT, PROC->W.X1, PROC->W.Y1, 0x10, (uptr)PROC);
}
#pragma pop

/* tu file MuRescueStand */
#pragma push
#pragma force_active on
// the passenger is inside its carrier
void MuRescueStand(MuRescueProc *PROC) {
  blend_to(PROC->W.UNIT, UNIT_ANIM_WAIT, 2, (uptr)PROC);
}
#pragma pop

/* tu file MuRescueUpdate */
#pragma push
#pragma force_active on
// the unit walks into its carrier and fades
void MuRescueUpdate(MuRescueProc *PROC) {
    void *SPRITE;
    s32 ALPHA;
    f32 X;
    f32 Y;

    PROC->W.TIME = (f32) (F_ADD(PROC->W.TIME, (1.0f)));
    SPRITE = (u8 *)&PROC->W.UNIT->SPR;
    ALPHA = (s32) EaseOut(2, (255.0f), (0.0f), (16.0f), PROC->W.TIME);
    X = EaseOut(2, PROC->W.X0, PROC->W.CARRIER->MODEL_X, (16.0f), PROC->W.TIME);
    Y = EaseOut(2, PROC->W.Y0, PROC->W.CARRIER->MODEL_Y, (16.0f), PROC->W.TIME);
    UnitSetModelPosition(PROC->W.UNIT, X, Y);
    ActorSetAlpha(SPRITE, (u8) ALPHA);
    if (F_EQ(PROC->W.TIME, (16.0f))) {
        ProcWake(PROC_OF(PROC));
    }
}
#pragma pop

/* tu file MuRescueWalk */
#pragma push
#pragma force_active on
void MuRescueWalk(MuRescueProc *PROC) {
  blend_to(PROC->W.UNIT, UNIT_ANIM_MOVE, 4, 0);
}
#pragma pop

/* tu file MuRescueInit */
#pragma push
#pragma force_active on
// a unit is picked up: the two turn to each other
void MuRescueInit(MuRescueProc *PROC) {
  PROC->W.TIME = (0.0f);
  PROC->W.X0 = PROC->W.UNIT->MODEL_X;
  PROC->W.Y0 = PROC->W.UNIT->MODEL_Y;
  turn_to_unit(PROC->W.CARRIER, PROC->W.UNIT, 0x10, (uptr)PROC);
  turn_to_unit(PROC->W.UNIT, PROC->W.CARRIER, 0x10, (uptr)PROC);
}
#pragma pop

/* tu file MuTackleKill */
#pragma push
#pragma force_active on
// the shove is over. what was cut short is done now: both stand, and the rammed tile is told
void MuTackleKill(MuTackleProc *PROC) {
    MuTackleCallback ON_HIT;
    void *TARGET;

    if ((u8) PROC->W.STARTED == 0) {
        UnitSetAnim(PROC->W.ACTOR, UNIT_ANIM_WAIT);
        TARGET = PROC->W.TARGET;
        if (TARGET != NULL) {
            UnitSetAnim(TARGET, UNIT_ANIM_WAIT);
        }
    }
    if ((u8) PROC->W.FINISHED == 0) {
        ON_HIT = PROC->W.COMPLETE;
        if (ON_HIT != NULL) {
            ON_HIT(PROC->W.ARG);
        }
    }
}
#pragma pop

/* tu file MuTackleStand */
#pragma push
#pragma force_active on
// both stand again
void MuTackleStand(MuTackleProc *PROC) {
  blend_to(PROC->W.ACTOR, UNIT_ANIM_WAIT, 0x10, (uptr)PROC);
  if (PROC->W.TARGET != NULL) {
    blend_to(PROC->W.TARGET, UNIT_ANIM_WAIT, 0x10, (uptr)PROC);
  }
  PROC->W.STARTED = 1;
}
#pragma pop

/* tu file MuTackleHit */
#pragma push
#pragma opt_dead_assignments off
#pragma use_lmw_stmw on

f32 AngleBetween(f32, f32, f32, f32);
#ifdef PORT_GAME_SDK
s32 abs(s32);
#endif

#pragma force_active on
// the blow lands at its frame of the animation: the target is thrown back, or the tile is told. a smite has a light of its
// own
void MuTackleHit(MuTackleProc *PROC) {
  f32 X;
  f32 Y;
  f32 Z;
  f32 ANGLE;
  s32 DISTANCE;
  MuEffectProc *EFFECT;

  if (ActorHasMark(&PROC->W.ACTOR->SPR, 0)) {
    if (PROC->W.TARGET != NULL) {
      X = PROC->W.TARGET->MODEL_X;
      Y = PROC->W.TARGET->MODEL_Y;
      Z = PROC->W.TARGET->MODEL_Z;
      ANGLE = UnitGetAngleToUnit(PROC->W.ACTOR, PROC->W.TARGET);
      blend_to(PROC->W.TARGET, UNIT_ANIM_DAMAGE, 2, (uptr)PROC);
      flash(PROC->W.TARGET, UNIT_TINT_HIT, 2, (uptr)PROC);
      ProcStart(lbl_8029FD60, PROC_OF(PROC));
    } else {
      X = 0.5f + PROC->W.X1;
      Y = 0.5f + PROC->W.Y1;
      Z = MapGetHeight(&lbl_802D49F8, X, Y);
      { f32 FROM_Y = PROC->W.ACTOR->MODEL_Y; ANGLE = AngleBetween(PROC->W.ACTOR->MODEL_X, FROM_Y, X, Y); }
    }
    DISTANCE = 0;
    DISTANCE += (abs)(PROC->W.X1 - PROC->W.X0);
    DISTANCE += (abs)(PROC->W.Y1 - PROC->W.Y0);
    EFFECT = PROC_VIEW_OF(MuEffectProc, MuEffectStart(DISTANCE >= 2 ? POOL(EID_BUCHIKAMASHI) : POOL(EID_TACKLE), PROC));
    MuEffectSetPosition(EFFECT, X, Y, Z);
    EFFECT->W.DATA->ROT[1] = ANGLE;
    if (PROC->W.COMPLETE != NULL) {
      PROC->W.COMPLETE(PROC->W.ARG);
      PROC->W.FINISHED = 1;
    }
    SFXPlayAt(POOL(SFX_BMP_DAMAGE_TACKLE1), 0x64, X, Y, Z);
    MapQuakeStart(0xF, 6, 2, 0, PROC);
    PadRumble((void *)PLAYER_PAD, 8);
    ProcWake(PROC_OF(PROC));
  } else if (UnitAnimIsOver(PROC->W.ACTOR)) {
    ConsoleSetHidden(0);
    ProcWake(PROC_OF(PROC));
  }
}
#pragma pop

/* tu file MuTacklePlay */
#pragma push
#pragma force_active on
// plays the shove
void MuTacklePlay(MuTackleProc *PROC) {
  blend_to(PROC->W.ACTOR, UNIT_ANIM_TACKLE, 8, 0);
}
#pragma pop

/* tu file MuTackleInit */
#pragma push
#pragma force_active on
// a shove starts: the two turn and everything it needs is loaded
void MuTackleInit(MuTackleProc *PROC) {
  s32 DISTANCE;
  char *LIGHT;

  PROC->W.TIME = (0.0f);
  UnitRequestAnim((sptr)PROC->W.ACTOR, UNIT_ANIM_TACKLE);
  if (PROC->W.TARGET != NULL) {
    turn_to_unit(PROC->W.ACTOR, PROC->W.TARGET, 0x10, (uptr)PROC);
    PROC->W.X0 = PROC->W.TARGET->MODEL_X;
    PROC->W.Y0 = PROC->W.TARGET->MODEL_Y;
    UnitRequestAnim((sptr)PROC->W.TARGET, UNIT_ANIM_DAMAGE);
  } else {
    turn_to_tile(PROC->W.ACTOR, PROC->W.X1, PROC->W.Y1, 0x10, (uptr)PROC);
    PROC->W.X0 = PROC->W.X1;
    PROC->W.Y0 = PROC->W.Y1;
  }
  DISTANCE = 0;
  DISTANCE += (abs)(PROC->W.X1 - PROC->W.X0);
  DISTANCE += (abs)(PROC->W.Y1 - PROC->W.Y0);
  LIGHT = POOL(EID_TACKLE);
  if (DISTANCE >= 2) {
    LIGHT = POOL(EID_BUCHIKAMASHI);
  }
  MuEffectPreload(LIGHT);
}
#pragma pop

/* tu file MuPushStand */
#pragma push
#pragma force_active on
// the unit that was shoved stands again
void MuPushStand(MuPushProc *PROC) {
  blend_to(PROC_VIEW_OF(MuTackleProc, PROC_OF(PROC)->PARENT)->W.TARGET, UNIT_ANIM_WAIT, 0x10, 0);
}
#pragma pop

/* tu file MuPushUpdate */
#pragma push
#pragma force_active on
// it slides to its tile within 8 ticks
void MuPushUpdate(MuPushProc *PROC) {
  f32 X;
  f32 Y;
  void *TACKLE;

  TACKLE = PROC_OF(PROC)->PARENT;
  PROC->W.TIME += 1;
  X = EaseOut(2, (0.5f) + (f32) ((MuTackleProc *)TACKLE)->W.X0, (0.5f) + (f32) ((MuTackleProc *)TACKLE)->W.X1, (8.0f), (f32) PROC->W.TIME);
  Y = EaseOut(2, (0.5f) + (f32) ((MuTackleProc *)TACKLE)->W.Y0, (0.5f) + (f32) ((MuTackleProc *)TACKLE)->W.Y1, (8.0f), (f32) PROC->W.TIME);
  UnitSetModelPosition(((MuTackleProc *)TACKLE)->W.TARGET, X, Y);
  if (PROC->W.TIME >= 8) {
    ProcWake(PROC_OF(PROC));
  }
}
#pragma pop

/* tu file MuPushInit */
#pragma push
#pragma force_active on
void MuPushInit(MuPushProc *PROC) {
  blend_to(PROC_VIEW_OF(MuTackleProc, PROC_OF(PROC)->PARENT)->W.TARGET, UNIT_ANIM_DAMAGE, 2, 0);
  PROC->W.TIME = 0;
}
#pragma pop

/* tu file UnitWalkSetHeights */
#pragma push
#pragma use_lmw_stmw on

// a straight slope over the tiles between two points
static inline void slope_between(UnitWalkProc *WALK, UnitWalkPoint *FROM, UnitWalkPoint *TO) {
  s32 i;
  for (i = FROM->INDEX + 1; i < TO->INDEX; i++) {
    UnitWalkPoint *POINT = &WALK->W.PTS[i];
    POINT->HEIGHT = EaseStraight(FROM->HEIGHT, TO->HEIGHT, TO->INDEX - FROM->INDEX, POINT->INDEX - FROM->INDEX);
  }
}

#pragma force_active on
// how high a flier is over each tile of its way. it climbs in time for high ground, stays up over a dip, and at the end
// comes down from the last tile that is higher than the one it lands on
void UnitWalkSetHeights(UnitWalkProc *WALK) {
  u8 *STEP;
  UnitWalkPoint *HERE;
  UnitWalkPoint *LAST;
  s32 X;
  s32 Y;
  s32 COUNT;
  f32 RISE;
  s32 i;
  UnitWalkPoint *POINT;
  s32 i2;
  UnitWalkPoint *POINT2;

  if (WALK->W.FLAGS & WALK_FLIES) {
    COUNT = 0;
    HERE = WALK->W.PTS;
    LAST = WALK->W.PTS;
    STEP = WALK->W.DIRS;
    X = WALK->W.UNIT->MODEL_X;
    Y = WALK->W.UNIT->MODEL_Y;
    while (COUNT < 0x80) {
      HERE->RAW_HEIGHT = MapGetHeight(&lbl_802D49F8, 0.5f + X, 0.5f + Y);
      HERE->INDEX = COUNT;
      HERE->HEIGHT = HERE->RAW_HEIGHT;
      RISE = HERE->HEIGHT - LAST->HEIGHT;
      // higher ground, a smaller z is higher up
      if (RISE < 0.0f) {
        for (i = LAST->INDEX + 1; i < HERE->INDEX; i++) {
          POINT = &WALK->W.PTS[i];
          POINT->HEIGHT = EaseStraight(LAST->HEIGHT, HERE->HEIGHT, HERE->INDEX - LAST->INDEX, POINT->INDEX - LAST->INDEX);
        }
        LAST = HERE;
      }
      // lower ground
      if (RISE > 0.0f) {
        if (*STEP == STEP_END) {
          s32 i3;
          for (i3 = HERE->INDEX; i3 >= LAST->INDEX; i3--) {
            UnitWalkPoint *HIGHER = &WALK->W.PTS[i3];
            if (HERE->RAW_HEIGHT > HIGHER->RAW_HEIGHT) {
              LAST = HIGHER;
              break;
            }
          }
          for (i2 = LAST->INDEX + 1; i2 < HERE->INDEX; i2++) {
            POINT2 = &WALK->W.PTS[i2];
            POINT2->HEIGHT = EaseStraight(LAST->HEIGHT, HERE->HEIGHT, HERE->INDEX - LAST->INDEX, POINT2->INDEX - LAST->INDEX);
          }
        } else {
          HERE->HEIGHT = LAST->HEIGHT;
        }
      }
      if (*STEP == STEP_END) {
        break;
      }
      switch (*STEP) {
      case STEP_UP:
        Y--;
        break;
      case STEP_DOWN:
        Y++;
        break;
      case STEP_LEFT:
        X--;
        break;
      case STEP_RIGHT:
        X++;
        break;
      }
      COUNT++;
      STEP++;
      HERE++;
    }
  }
}
#pragma pop

/* tu file UnitWalkStartWings */
#pragma push
#pragma opt_common_subs off
#pragma force_active on
// a flier starts the sound of its wings, which plays while it flies
void UnitWalkStartWings(UnitWalkProc *WALK) {
  Unit802BB9C4Class *CLASS;
  char *SOUND;

  SOUND = NULL;
  CLASS = WALK->W.UNIT->CLASS;
  if (CLASS->MOVE_TYPE != MOVE_TYPE_FLIER) {
    return;
  }
  if (strcmp((const char *)CLASS->ID, POOL(JID_PEGASUSKNIGHT_F)) == 0) {
    SOUND = POOL(SFX_BMP_MOVE_BIRD1_FLY2);
  }
  if (strcmp((const char *)CLASS->ID, POOL(JID_FALCONKNIGHT_F)) == 0) {
    SOUND = POOL(SFX_BMP_MOVE_BIRD1_FLY2);
  }
  if (strcmp((const char *)CLASS->ID, POOL(JID_FALCONKNIGHT_E_F)) == 0) {
    SOUND = POOL(SFX_BMP_MOVE_BIRD1_FLY2);
  }
  if (strcmp((const char *)CLASS->ID, POOL(JID_DRAGONKNIGHT)) == 0) {
    SOUND = POOL(SFX_BMP_MOVE_BIRD2_FLY2);
  }
  if (strcmp((const char *)CLASS->ID, POOL(JID_DRAGONKNIGHT_F)) == 0) {
    SOUND = POOL(SFX_BMP_MOVE_BIRD2_FLY2);
  }
  if (strcmp((const char *)CLASS->ID, POOL(JID_DRAGONMASTER)) == 0) {
    SOUND = POOL(SFX_BMP_MOVE_BIRD2_FLY2);
  }
  if (strcmp((const char *)CLASS->ID, POOL(JID_DRAGONMASTER_F)) == 0) {
    SOUND = POOL(SFX_BMP_MOVE_BIRD2_FLY2);
  }
  if (strcmp((const char *)CLASS->ID, POOL(JID_HERON)) == 0) {
    SOUND = POOL(SFX_BMP_MOVE_BIRD3_FLY2);
  }
  if (strcmp((const char *)CLASS->ID, POOL(JID_HERON_W)) == 0) {
    SOUND = POOL(SFX_BMP_MOVE_BIRD3_FLY2);
  }
  if (strcmp((const char *)CLASS->ID, POOL(JID_HERON_W_F)) == 0) {
    SOUND = POOL(SFX_BMP_MOVE_BIRD3_FLY2);
  }
  if (strcmp((const char *)CLASS->ID, POOL(JID_CROW)) == 0) {
    SOUND = POOL(SFX_BMP_MOVE_BIRD4_FLY2);
  }
  if (strcmp((const char *)CLASS->ID, POOL(JID_CROW_NES)) == 0) {
    SOUND = POOL(SFX_BMP_MOVE_BIRD4_FLY2);
  }
  if (strcmp((const char *)CLASS->ID, POOL(JID_HAWK)) == 0) {
    SOUND = POOL(SFX_BMP_MOVE_BIRD5_FLY2);
  }
  if (strcmp((const char *)CLASS->ID, POOL(JID_HAWK_TIB)) == 0) {
    SOUND = POOL(SFX_BMP_MOVE_BIRD5_FLY2);
  }
  if (strcmp((const char *)WALK->W.UNIT->PERSON->ID, POOL(PID_ASHNARD)) == 0) {
    SOUND = POOL(SFX_BMP_MOVE_BIRD6_FLY2);
  }
  if (SOUND != NULL) {
    Unit802BB9C4 *UNIT = WALK->W.UNIT;
    f32 X = UNIT->MODEL_X;
    f32 Y = UNIT->MODEL_Y;
    f32 Z = UNIT->MODEL_Z;
    DebugPrint(POOL(LOG_FLIGHT_START), SOUND);
    WALK->W.SOUND = SFXPlayAt(SOUND, 100, X, Y, Z);
  }
}
#pragma pop

/* tu file UnitWalkFinish */
#pragma push
#pragma opt_common_subs off
void SFXStop(s32 SOUND, s32 FADE);

#include "game/map/map_look.h"

#pragma force_active on
// ends a walk: one of an event script puts the unit on its tile, the sound of the wings goes and the route is freed
void UnitWalkFinish(UnitWalkProc *WALK) {
  s32 X;
  Unit802BB9C4 *UNIT;
  s8 RAW_X;
  s32 Y;
  u8 ALPHA;
  u8 FOG;
  u16 FLAGS;

  if (WALK->W.FLAGS & WALK_SCRIPT) {
    RAW_X = (s8)WALK->W.UNIT->UX;
    Y = WALK->W.UNIT->Y;
    UnitUpdatePlace(WALK->W.UNIT);
    UNIT = WALK->W.UNIT;
    turn_to(UNIT, step_angle(WALK->W.LAST), 0, 0);
    if (WALK->W.UNIT->B02 != 0) {
      UnitSetAnim(WALK->W.UNIT, UNIT_ANIM_WAIT);
    }
    X = RAW_X;
    FLAGS = WALK->W.FLAGS;
    ALPHA = 0xFF;
    if (FLAGS & WALK_APPEARS) {
      ALPHA = 0xFF;
    }
    if (FLAGS & WALK_VANISHES) {
      ALPHA = 0;
    }
    FOG = (lbl_80375529 == 1 || lbl_80375529 == 2);
    if (FOG && WALK->W.UNIT->GROUP->FACTION == FACTION_ENEMY && lbl_802D49F8.SIGHT[X + (Y << 6)] == 0) {
      ALPHA = 0;
    }
    UnitSetAlpha((sptr)WALK->W.UNIT, ALPHA);
  }
  if (WALK->W.SOUND != -1) {
    DebugPrint(POOL(LOG_FLIGHT_STOP), PORT_BPTR(char, SFX_SLOTS[(u8)WALK->W.SOUND].SOUND->NAME));
    SFXStop((u8)WALK->W.SOUND, 0xFA);
  }
  ArenaFree(WALK->W.DIRS);
  WALK->W.DIRS = NULL;
  ArenaFree((u8 *)WALK->W.PTS);
  WALK->W.PTS = NULL;
}
#pragma pop

/* tu file UnitWalkFace */
#pragma push
#pragma force_active on
// the unit turns the way the caller of the walk asked for
void UnitWalkFace(UnitWalkProc *WALK) {
  Unit802BB9C4 *UNIT;

  if (!(WALK->W.FLAGS & WALK_FACING)) {
    return;
  }
  UNIT = WALK->W.UNIT;
#ifdef __MWERKS__
  turn_to(UNIT, step_angle(WALK->W.LAST), 0x10, 0);
#else
  // the pace of the walk only matters for a unit that has to turn
  MuRotationProc *TURN = turn_to(UNIT, step_angle(WALK->W.LAST), 0x10, 0);
  if (TURN != NULL) {
    TURN->W.DURATION = PORT_WALK_TICKS(PROC_OF(WALK), 0x10);
  }
#endif
}
#pragma pop

/* tu file UnitWalkFadeUpdate */
#pragma push
#pragma force_active on
// fades a unit in or out that doesn't walk
void UnitWalkFadeUpdate(UnitWalkProc *WALK) {
  WALK->W.STEP_TIME += (1.0f);
  if (WALK->W.STEP_TIME >= WALK->W.STEP_DURATION) {
    WALK->W.STEP_TIME = WALK->W.STEP_DURATION;
    ProcWake(PROC_OF(WALK));
  }
  {
    void *SPRITE = &WALK->W.UNIT->SPR;
    ActorSetAlpha(SPRITE, (s32)EaseStraight(WALK->W.ALPHA0, WALK->W.ALPHA1, WALK->W.STEP_DURATION, WALK->W.STEP_TIME));
  }
}
#pragma pop

/* tu file UnitWalkFadeInit */
#pragma push
// whether the map has fog
static inline u8 in_fog(void) {
  return lbl_80375529 == 1 || lbl_80375529 == 2;
}

#pragma force_active on
// a route without a step: the unit only appears or vanishes. nothing shows of an enemy in the fog
void UnitWalkFadeInit(UnitWalkProc *WALK) {
  s8 X;
  s8 Y;
  WALK->W.STEP_DURATION = (16.0f);
  WALK->W.STEP_TIME = (0.0f);
  WALK->W.ALPHA0 = 0xFF;
  WALK->W.ALPHA1 = 0xFF;
  X = WALK->W.UNIT->MODEL_X;
  Y = WALK->W.UNIT->MODEL_Y;
  switch (WALK->W.FLAGS & (WALK_APPEARS | WALK_VANISHES)) {
  case WALK_APPEARS:
    WALK->W.ALPHA0 = 0;
    break;
  case WALK_VANISHES:
    WALK->W.ALPHA1 = 0;
    break;
  }
  if (in_fog() && WALK->W.UNIT->GROUP->FACTION == FACTION_ENEMY && lbl_802D49F8.SIGHT[X + (Y << 6)] == 0) {
    ProcGoto(PROC_OF(WALK), 0);
  }
}
#pragma pop

/* tu file UnitWalkKill */
#pragma push
#pragma opt_common_subs off

static inline u8 end_alpha(UnitWalkProc *WALK) {
  u16 FLAGS = WALK->W.FLAGS;
  u8 ALPHA = 0xFF;
  if (FLAGS & WALK_APPEARS) {
    ALPHA = 0xFF;
  }
  if (FLAGS & WALK_VANISHES) {
    ALPHA = 0;
  }
  return ALPHA;
}
#pragma force_active on
// the same when the process goes
void UnitWalkKill(UnitWalkProc *WALK) {
  s32 X;
  s32 Y;
  s8 RAW_X;
  Unit802BB9C4 *UNIT;
  u8 ALPHA;
  u8 FOG;

  if (WALK->W.FLAGS & WALK_SCRIPT) {
    RAW_X = (s8)WALK->W.UNIT->UX;
    Y = WALK->W.UNIT->Y;
    UnitUpdatePlace(WALK->W.UNIT);
    UNIT = WALK->W.UNIT;
    turn_to(UNIT, step_angle(WALK->W.LAST), 0, 0);
    if (WALK->W.UNIT->B02 != 0) {
      UnitSetAnim(WALK->W.UNIT, UNIT_ANIM_WAIT);
    }
    X = RAW_X;
    ALPHA = end_alpha(WALK);
    FOG = (lbl_80375529 == 1 || lbl_80375529 == 2);
    if (FOG && WALK->W.UNIT->GROUP->FACTION == FACTION_ENEMY && lbl_802D49F8.SIGHT[X + (Y << 6)] == 0) {
      ALPHA = 0;
    }
    UnitSetAlpha((sptr)WALK->W.UNIT, ALPHA);
  }
  if (WALK->W.SOUND != -1) {
    DebugPrint(POOL(LOG_FLIGHT_STOP), PORT_BPTR(char, SFX_SLOTS[(u8)WALK->W.SOUND].SOUND->NAME));
    SFXStop((u8)WALK->W.SOUND, 0xFA);
  }
  ArenaFree(WALK->W.DIRS);
  WALK->W.DIRS = NULL;
  ArenaFree((u8 *)WALK->W.PTS);
  WALK->W.PTS = NULL;
}
#pragma pop

/* tu file UnitWalkUpdate */
#pragma push
#define UNIT_WALK_SPEED(P) ((P)->W.SPRITE->SPEED)

// a tile takes 4 ticks with the option for fast units, and from the second playthrough on while a is held. a script keeps
// its own pace
static inline u8 hurries(UnitWalkProc *WALK) {
  register unsigned HELD = PLAYER_PAD->held;
  if (WALK->W.FLAGS & WALK_SCRIPT) {
    return 0;
  }
  if (lbl_8033A708.OPT.F.GAME_SPEED == 1) {
    return 1;
  }
  if (lbl_8033A708.PLAYTHROUGH >= 2 && ((int)HELD & PAD_KEY_A)) {
    return 1;
  }
  return 0;
}

#pragma opt_common_subs off
#pragma force_active on
// the unit goes on along its step, and the cursor and the sound of its wings with it. a flier needs longer to climb or come
// down
void UnitWalkUpdate(UnitWalkProc *WALK) {
  struct Slot80339F08 *SOUND;
  f64 AHEAD_Y;
  register f32 DISTANCE_X;
  register f32 TICKS;
  f32 SLOPE;
  f32 DURATION;
  f32 DISTANCE_Y;
  register f32 Z;
  f64 AHEAD_X;
  f32 X;
  f32 Y;

  DURATION = WALK->W.STEP_DURATION;
  if (hurries(WALK)) {
    TICKS = DURATION * QUARTER;
    if (TICKS < (1.0f)) {
      TICKS = (1.0f);
    }
    UNIT_WALK_SPEED(WALK) = (2.0f);
  } else {
    TICKS = (1.0f);
    UNIT_WALK_SPEED(WALK) = TICKS;
  }
  if (WALK->W.FLAGS & WALK_FLIES) {
    SLOPE = (1.5f) * (f32) __fabs(WALK->W.H1 - WALK->W.H0);
    if (SLOPE < (1.0f)) {
      SLOPE = (1.0f);
    }
    DURATION = (s32) (DURATION * SLOPE);
  }
  PORT_WALK_ANIM(WALK, UNIT_WALK_SPEED(WALK));
  WALK->W.STEP_TIME += PORT_WALK_STEP(WALK, TICKS, DURATION);
  if (WALK->W.STEP_TIME >= DURATION) {
    WALK->W.STEP_TIME = DURATION;
    (*(void (*)(UnitWalkProc *, s32))&(*(void (*)(UnitWalkProc *, s32))&ProcWake))(WALK, WALK->W.STEP++);
  }
  X = EaseStraight((0.5f) + WALK->W.X0, (0.5f) + WALK->W.X1, DURATION, WALK->W.STEP_TIME);
  Y = EaseStraight((0.5f) + WALK->W.Y0, (0.5f) + WALK->W.Y1, DURATION, WALK->W.STEP_TIME);
  Z = EaseStraight(WALK->W.H0, WALK->W.H1, DURATION, WALK->W.STEP_TIME);
  AHEAD_Y = __fabs(Y - WALK->W.UNIT->MODEL_Y);
  AHEAD_X = __fabs(X - WALK->W.UNIT->MODEL_X);
  DISTANCE_Y = AHEAD_Y;
  DISTANCE_X = AHEAD_X;
  WALK->W.DISTANCE += DISTANCE_X + DISTANCE_Y;
  WALK->W.UNIT->MODEL_X = X;
  WALK->W.UNIT->MODEL_Y = Y;
  WALK->W.UNIT->MODEL_Z = Z;
  if (WALK->W.FLAGS & WALK_CURSOR) {
    lbl_8033A708.GRID_X = X;
    lbl_8033A708.GRID_Y = Y;
    BMSetCursorPoint(&lbl_8033A708, X, Y);
    lbl_8033A708.CURSOR_X = X;
    lbl_8033A708.CURSOR_Y = Y;
  }
  UnitSetAlpha((sptr)WALK->W.UNIT, EaseStraight(WALK->W.ALPHA0, WALK->W.ALPHA1, DURATION, WALK->W.STEP_TIME));
  if (WALK->W.SOUND != -1) {
    SOUND = &SFX_SLOTS[(u8) WALK->W.SOUND];
    SOUND->POSITION.x = X;
    SOUND->POSITION.y = Y;
    SOUND->POSITION.z = Z;
    SOUND->FLAGS |= 2;
  }
}
#pragma pop

/* tu file UnitWalkNextStep */
#pragma push
#pragma use_lmw_stmw on

u8 UnitIsOffTile(Unit802BB9C4 *UNIT);

// a unit makes room for one that walks over its tile
static inline void step_aside(Unit802BB9C4 *OTHER, uptr PARENT, s32 STEP, s32 NEXT_STEP, u8 FAST) {
  UnitAwayProc *PROC;
  if (!(OTHER->FLAGS & UNIT_NOT_SHOWN)) {
    PROC = PROC_VIEW_OF(UnitAwayProc, ProcStartUnder(lbl_8029FCAC, PARENT));
    PROC->W.UNIT = OTHER;
    PROC->W.DIR1 = STEP;
    PROC->W.DIR2 = NEXT_STEP;
    PROC->W.FAST = FAST;
  }
}

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID) {
    return &lbl_802BB9C4[ID - 1];
  }
  return NULL;
}

static inline Unit802BB9C4 *unit_on(u8 ID) {
  return unit_by_id(ID);
}

// the walk is over and the unit stands. on the host the blend keeps the pace of a walk that is made faster
#ifdef __MWERKS__
#define STOP_WALKING(WALK) blend_to((WALK)->W.UNIT, UNIT_ANIM_WAIT, 0x10, 0)
#else
#define STOP_WALKING(WALK) at_walk_pace((WALK), blend_to((WALK)->W.UNIT, UNIT_ANIM_WAIT, 0x10, 0))
static inline void at_walk_pace(UnitWalkProc *WALK, MuBlendProc *BLEND) {
  if (BLEND != NULL) {
    BLEND->W.DURATION = PORT_WALK_TICKS(PROC_OF(WALK), BLEND->W.DURATION);
  }
}
#endif

#pragma force_active on
// the next step: where it goes, how high, who stands in the way, how much shows of the unit and which way it turns
void UnitWalkNextStep(UnitWalkProc *WALK) {
  Unit802BB9C4 *OTHER;
  s32 STEP;
  s32 X;
  s32 Y;
  s32 NEXT_X;
  s32 NEXT_Y;
  u8 NEXT_STEP;
  u8 FAST;
  s32 TICKS;
  Unit802BB9C4 *UNIT;

  WALK->W.STEP_TIME = 0.0f;
  STEP = WALK->W.DIRS[WALK->W.STEP];
  WALK->W.X0 = WALK->W.X1;
  WALK->W.Y0 = WALK->W.Y1;
  switch (STEP) {
  case STEP_END:
    WALK->W.UNIT->SPR.SPEED = (1.0f);
    if (hurries(WALK)) {
      STOP_WALKING(WALK);
    } else {
      STOP_WALKING(WALK);
    }
    {
      Unit802BB9C4 *UNIT = WALK->W.UNIT;
      UNIT->SHIFT_X = 0.0f;
      UNIT->SHIFT_Y = 0.0f;
      UNIT->SHIFT_Z = 0.0f;
    }
    ProcGoto(PROC_OF(WALK), 0);
    return;
  case STEP_LEFT:
    WALK->W.X1 = WALK->W.X0 - 1;
    WALK->W.Y1 = WALK->W.Y0;
    break;
  case STEP_RIGHT:
    WALK->W.X1 = WALK->W.X0 + 1;
    WALK->W.Y1 = WALK->W.Y0;
    break;
  case STEP_DOWN:
    WALK->W.X1 = WALK->W.X0;
    WALK->W.Y1 = WALK->W.Y0 + 1;
    break;
  case STEP_UP:
    WALK->W.X1 = WALK->W.X0;
    WALK->W.Y1 = WALK->W.Y0 - 1;
    break;
  }
  NEXT_X = WALK->W.X1;
  NEXT_Y = WALK->W.Y1;
  X = WALK->W.X0;
  Y = WALK->W.Y0;
  NEXT_STEP = *(WALK->W.DIRS + WALK->W.STEP + 1);
  OTHER = unit_on(lbl_802D49F8.units[NEXT_X + (NEXT_Y << 6)]);
  if (!(WALK->W.FLAGS & WALK_THROUGH) && OTHER && OTHER != WALK->W.UNIT && !UnitIsOffTile(OTHER)) {
    FAST = hurries(WALK);
    if (WALK->W.FLAGS & WALK_SCRIPT) {
      step_aside(OTHER, (uptr)(PROC_OF(WALK))->PARENT, STEP, NEXT_STEP, FAST);
    } else {
      step_aside(OTHER, 0, STEP, NEXT_STEP, FAST);
    }
  }
  if (WALK->W.FLAGS & WALK_FLIES) {
    WALK->W.H0 = WALK->W.PTS[WALK->W.STEP].HEIGHT;
    WALK->W.H1 = WALK->W.PTS[WALK->W.STEP + 1].HEIGHT;
  } else {
    WALK->W.H0 = WALK->W.UNIT->MODEL_Z;
    WALK->W.H1 = MapGetHeight(&lbl_802D49F8, 0.5f + NEXT_X, 0.5f + NEXT_Y);
    BuildPlayOnStep(NEXT_X, NEXT_Y, 0);
  }
  WALK->W.ALPHA0 = 0xFF;
  WALK->W.ALPHA1 = 0xFF;
  // the first step fades in, the last one fades out
  switch (WALK->W.FLAGS & (WALK_APPEARS | WALK_VANISHES)) {
  case WALK_APPEARS:
    if (WALK->W.STEP == 0) {
      WALK->W.ALPHA0 = 0;
    }
    break;
  case WALK_VANISHES:
    if (WALK->W.STEP == WALK->W.LEN - 1) {
      WALK->W.ALPHA1 = 0;
    }
    break;
  }
  // an enemy goes into the fog or comes out of it
  if (in_fog() && WALK->W.UNIT->GROUP->FACTION == FACTION_ENEMY) {
    if (lbl_802D49F8.SIGHT[X + (Y << 6)] == 0) {
      WALK->W.ALPHA0 = 0;
    }
    if (lbl_802D49F8.SIGHT[NEXT_X + (NEXT_Y << 6)] == 0) {
      WALK->W.ALPHA1 = 0;
    }
  }
  TICKS = WALK->W.STEP_DURATION;
  if (hurries(WALK)) {
    TICKS /= 2;
  }
  UNIT = WALK->W.UNIT;
  turn_to(UNIT, step_angle((s8)STEP), PORT_WALK_TICKS(PROC_OF(WALK), TICKS), 0);
}
#pragma pop

/* tu file UnitWalkStart */
#pragma push
#pragma use_lmw_stmw on
#pragma opt_propagation off
#pragma opt_common_subs off
#include "game/gfx/display_flags.h"

// a tick in milliseconds, 50 a second on pal and else 60. PACE_OUT is how long the unit needs for a tile, in 10
// milliseconds
static inline f32 tick_length(UnitWalkProc *WALK, u8 *LOOK, u8 *PACE_OUT) {
  Unit802BB9C4 *UNIT;
  s32 FLAGS;
  u8 PAL;

  PAL = 0;
  UNIT = WALK->W.UNIT;
  WALK->W.SPRITE = &UNIT->SPR;
  FLAGS = lbl_80376554;
  *PACE_OUT = ((Anim80375494 *)LOOK)->b[1];
  if ((FLAGS & 0x60000) && !(FLAGS & 0x40000)) {
    PAL = 1;
  }
  if (PAL) {
    return (20.0f);
  }
  return (16.666666f);
}

#pragma force_active on
// a walk starts: the ticks for a tile, at least 8, and the animation of the unit
void UnitWalkStart(UnitWalkProc *WALK) {
#ifdef __MWERKS__
  UnitKey38 KEY1;
  UnitKey38 KEY2;
  UnitKey38 KEY3;
  UnitKey38 KEY4;
  s32 TICKS1;
  u8 *UNIT1;
  Unit802BB9C4 *UNIT2;
  s32 TICKS2;
  s32 START2;
  Unit802BB9C4SprPt *NEXT2;
  s32 PACE_1;
  MuBlendProc *BLEND;
  Unit802BB9C4SprPt *CURRENT;
  Unit802BB9C4Spr *SPRITE;
  f32 FIRST;
#endif
  Unit802BB9C4 *UNIT;
  u8 *LOOK;
  u8 PACE;
  f32 LENGTH;

  WALK->W.STEP = 0;
  WALK->W.DISTANCE = (0.0f);
  if (*WALK->W.DIRS == STEP_END) {
    if (WALK->W.FLAGS & (WALK_APPEARS | WALK_VANISHES)) {
      ProcGoto(PROC_OF(WALK), 2);
      return;
    }
    ProcGoto(PROC_OF(WALK), 0);
    return;
  }
  LOOK = (u8 *)UnitGetModel(WALK->W.UNIT);
  LENGTH = tick_length(WALK, LOOK, &PACE);
  WALK->W.STEP_DURATION = (s32)((f32)(PACE * 0xA) / LENGTH);
  if (WALK->W.STEP_DURATION < (8.0f)) {
    WALK->W.STEP_DURATION = (8.0f);
  }
#ifdef __MWERKS__
  if (WALK->W.FLAGS & WALK_SLOW) {
    UNIT1 = (u8 *)WALK->W.UNIT;
    TICKS1 = 8;
    if (UnitHasModel((Unit802BB9C4 *)UNIT1)) {
      KEY1.UNIT = (Unit802BB9C4 *)UNIT1;
      ProcForEachOfScript2(lbl_8029FB28, MuEndIfUnit, MU_TARGET_KEY(KEY1));
      KEY2.UNIT = (Unit802BB9C4 *)UNIT1;
      ProcForEachOfScript2(lbl_8029FB48, MuEndIfUnit, MU_TARGET_KEY(KEY2));
      PACE_1 = (*(u8 *(*)(void *WALK))&(*(u8 *(*)(void *WALK))&UnitGetModel))(UNIT1)[PORT_OFFSET(Anim80375494, b) + 1];
      if (PACE_1 > 0x14) {
        if (PACE_1 > 0x28) {
          TICKS1 *= 2;
        } else {
          TICKS1 += EaseStraight(0.0f, (8.0f), (20.0f), PACE_1 - 0x14);
        }
      }
      if (TICKS1 == 0 || ActorCountAnimations(&((Unit802BB9C4 *)UNIT1)->SPR) >= 4) {
        UnitSetAnim((Unit802BB9C4 *)UNIT1, UNIT_ANIM_MOVE2);
      } else {
        BLEND = PROC_VIEW_OF(MuBlendProc, ProcStartUnder(lbl_8029FB28, 0));
        BLEND->W.UNIT = (Unit802BB9C4 *)UNIT1;
        BLEND->W.SPRITE = &((Unit802BB9C4 *)UNIT1)->SPR;
        BLEND->W.ANIMATION = UNIT_ANIM_MOVE2;
        BLEND->W.DURATION = TICKS1;
        BLEND->W.TIME = 0;
        UNIT1 = (u8 *)AnimLoad(UnitGetAnimPath(BLEND->W.UNIT, UNIT_ANIM_MOVE2));
        TICKS1 = 0;
        SPRITE = BLEND->W.SPRITE;
        CURRENT = SPRITE->ANIMATION;
        if (CURRENT != NULL) {
          FIRST = CURRENT->FIRST_FRAME;
          TICKS1 = EaseStraight(((Unit802BB9C4SprPt *)UNIT1)->FIRST_FRAME, ((Unit802BB9C4SprPt *)UNIT1)->LAST_FRAME, CURRENT->LAST_FRAME - FIRST, SPRITE->FRAME - FIRST);
        }
        GActorBlendCreate(BLEND->W.SPRITE, (Unit802BB9C4SprPt *)UNIT1, 1);
        ActorSetFrame(BLEND->W.SPRITE, TICKS1);
        UnitSetAnimId(BLEND->W.UNIT, BLEND->W.ANIMATION);
      }
    }
    WALK->W.STEP_DURATION = F_MUL(WALK->W.STEP_DURATION, (5.0f));
  } else {
    UNIT2 = WALK->W.UNIT;
    TICKS2 = 8;
    if (UnitHasModel(UNIT2)) {
      KEY3.UNIT = UNIT2;
      ProcForEachOfScript2(lbl_8029FB28, MuEndIfUnit, MU_TARGET_KEY(KEY3));
      KEY4.UNIT = UNIT2;
      ProcForEachOfScript2(lbl_8029FB48, MuEndIfUnit, MU_TARGET_KEY(KEY4));
      PACE_1 = (*(u8 *(*)(void *WALK))&(*(u8 *(*)(void *WALK))&UnitGetModel))(UNIT2)[PORT_OFFSET(Anim80375494, b) + 1];
      if (PACE_1 > 0x14) {
        if (PACE_1 > 0x28) {
          TICKS2 *= 2;
        } else {
          TICKS2 += EaseStraight(0.0f, (8.0f), (20.0f), PACE_1 - 0x14);
        }
      }
      if (TICKS2 == 0 || ActorCountAnimations(&UNIT2->SPR) >= 4) {
        UnitSetAnim(UNIT2, UNIT_ANIM_MOVE);
      } else {
        BLEND = PROC_VIEW_OF(MuBlendProc, ProcStartUnder(lbl_8029FB28, 0));
        BLEND->W.UNIT = UNIT2;
        BLEND->W.SPRITE = &UNIT2->SPR;
        BLEND->W.ANIMATION = UNIT_ANIM_MOVE;
        BLEND->W.DURATION = TICKS2;
        BLEND->W.TIME = 0;
        NEXT2 = AnimLoad(UnitGetAnimPath(BLEND->W.UNIT, UNIT_ANIM_MOVE));
        START2 = 0;
        SPRITE = BLEND->W.SPRITE;
        CURRENT = SPRITE->ANIMATION;
        if (CURRENT != NULL) {
          FIRST = CURRENT->FIRST_FRAME;
          START2 = EaseStraight(NEXT2->FIRST_FRAME, NEXT2->LAST_FRAME, CURRENT->LAST_FRAME - FIRST, SPRITE->FRAME - FIRST);
        }
        GActorBlendCreate(BLEND->W.SPRITE, (Unit802BB9C4SprPt *)NEXT2, 1);
        ActorSetFrame(BLEND->W.SPRITE, START2);
        UnitSetAnimId(BLEND->W.UNIT, BLEND->W.ANIMATION);
      }
    }
  }
#else
  if (WALK->W.FLAGS & WALK_SLOW) {
    MuBlendOpen(WALK->W.UNIT, UNIT_ANIM_MOVE2, PORT_WALK_TICKS(PROC_OF(WALK), 8), 0);
    WALK->W.STEP_DURATION *= 5.0f;
  } else {
    MuBlendOpen(WALK->W.UNIT, UNIT_ANIM_MOVE, PORT_WALK_TICKS(PROC_OF(WALK), 8), 0);
  }
#endif
  if (WALK->W.FLAGS & (WALK_APPEARS | WALK_VANISHES)) {
    UNIT = WALK->W.UNIT;
    turn_to(UNIT, step_angle(*WALK->W.DIRS), 0, 0);
  }
  WALK->W.UNIT->FLAGS &= ~UNIT_IN_FOG;
  UnitWalkStartWings((UnitWalkProc *)WALK);
}
#pragma pop

/* tu file UnitWalkInit */
#pragma push
#pragma force_active on
// before the walk: the cursor goes to the unit, and what follows its steps starts
void UnitWalkInit(UnitWalkProc *WALK) {
  UnitKey38 KEY1;
  UnitKey38 KEY2;
  void *UNIT1;
  uptr PARENT1;
  void *UNIT2;
  uptr PARENT2;

  if (WALK->W.FLAGS & WALK_CURSOR) {
    UnitPutCursorOn(WALK->W.UNIT, 0);
  }
  if (WALK->W.FLAGS & WALK_SLOW) {
    UnitRequestAnim((sptr)WALK->W.UNIT, UNIT_ANIM_MOVE2);
  }
  UNIT1 = WALK->W.UNIT;
  PARENT1 = (uptr)WALK;
  KEY1.UNIT = UNIT1;
  ProcForEachOfScript2(lbl_8029FB68, MuEndIfUnit, MU_TARGET_KEY(KEY1));
  if (WALK == NULL) {
    PARENT1 = 3;
  }
  PROC_VIEW_OF(MuTargetProc, ProcStart(lbl_8029FB68, (Proc802B0BB8 *)PARENT1))->W.UNIT = (Unit802BB9C4 *)UNIT1;
  PARENT2 = (uptr)WALK;
  UNIT2 = WALK->W.UNIT;
  KEY2.UNIT = UNIT2;
  ProcForEachOfScript2(lbl_8029FB88, MuEndIfUnit, MU_TARGET_KEY(KEY2));
  if (WALK == NULL) {
    PARENT2 = 3;
  }
  PROC_VIEW_OF(MuTargetProc, ProcStart(lbl_8029FB88, (Proc802B0BB8 *)PARENT2))->W.UNIT = (Unit802BB9C4 *)UNIT2;
}
#pragma pop

/* tu file UnitAwayKill */
#pragma push
#pragma force_active on
// back on its place
void UnitAwayKill(UnitAwayProc *PROC) {
  Unit802BB9C4 *UNIT = PROC->W.UNIT;
  f32 ZERO = (0.0f);
  UNIT->SHIFT_X = ZERO;
  UNIT->SHIFT_Y = ZERO;
  UNIT->SHIFT_Z = ZERO;
}
#pragma pop

/* tu file UnitAwayBack */
#pragma push
#pragma force_active on
// the way back
void UnitAwayBack(UnitAwayProc *PROC) {
    PROC->W.CUR = 0;
    PROC->W.START_X = (f32) PROC->W.TARGET_X;
    PROC->W.START_Y = (f32) PROC->W.TARGET_Y;
    PROC->W.TARGET_X = (f32) (0.0f);
    PROC->W.TARGET_Y = (f32) (0.0f);
}
#pragma pop

/* tu file UnitAwayUpdate */
#pragma push
#pragma force_active on
// a unit moves aside or back within 10 ticks, 5 for a fast walker
void UnitAwayUpdate(UnitAwayProc *PROC) {
    f32 Y;
    f32 X;
    Unit802BB9C4 *UNIT;

    if ((u8) PROC->W.FAST != 0) {
        PROC->W.CUR = (s32) (PROC->W.CUR + 1);
    }
    PROC->W.CUR = (s32) (PROC->W.CUR + 1);
    PORT_MOTION_AHEAD(PROC_OF(PROC), PROC->W.CUR);
    if ((s32) PROC->W.CUR >= 0xA) {
        PROC->W.CUR = 0xA;
        ProcWake(PROC_OF(PROC));
    }
    X = EaseOut(2, PROC->W.START_X, PROC->W.TARGET_X, (10.0f), (f32) PROC->W.CUR);
    Y = EaseOut(2, PROC->W.START_Y, PROC->W.TARGET_Y, (10.0f), (f32) PROC->W.CUR);
    UNIT = PROC->W.UNIT;
    UNIT->SHIFT_X = X;
    UNIT->SHIFT_Y = Y;
    UNIT->SHIFT_Z = (f32) (0.0f);
}
#pragma pop

/* tu file UnitAwayInit */
#pragma push
#include "game/mtx.h"
#include "game/vec3.h"
#include "game/quat.h"
#ifdef __MWERKS__
#include "game/menu/popup_places.h"

typedef struct {
  u8 pad0[0x8C];
  F4 ang;
  Vec axis;
  Vec dir;
} Tbl;
#else
#include "game/unit/unit_motion_tables.h"
typedef EffectAngles802828F0 F4;
#endif

#ifdef PORT_GAME_SDK
void C_QUATRotAxisRad(Quaternion *r, const Vec *axis, f32 rad);
void C_QUATSlerp(const Quaternion *p, const Quaternion *q, Quaternion *r, f32 t);
void PSMTXMultVec(const Mtx m, const Vec *src, Vec *dst);
void PSMTXQuat(Mtx m, const Quaternion *q);
#endif
#ifdef __MWERKS__
extern Tbl lbl_80282880;
#endif

static inline void turn_around(UnitAwayProc *PROC) {
  PROC->W.DX *= (-1.0f);
  PROC->W.DY *= (-1.0f);
}

#pragma force_active on
// which way a unit steps aside: across the way of the walker, away from the side it turns to. it takes the other side at
// the edge of the map, before another unit or where the ground is less even
void UnitAwayInit(UnitAwayProc *PROC) {
  Mtx ROTATION;
  F4 ANGLES;
  Quaternion FROM;
  Quaternion TO;
  Quaternion BETWEEN;
  Vec AXIS;
  Vec ASIDE;
  f32 ANGLE1;
  f32 ANGLE2;
  f32 X;
  f32 Y;
  Map802D49F8 *MAP;
  f32 DX;
  f32 POS_X;
  f32 DY;
  f32 POS_Y;
#ifdef __MWERKS__
  Tbl *DATA;

  DATA = &lbl_80282880;
#else
  EffectData802828F0 *DATA = &lbl_802828F0;
#endif
  PROC->W.POS.x = PROC->W.UNIT->MODEL_X;
  PROC->W.POS.y = PROC->W.UNIT->MODEL_Y;
  PROC->W.POS.z = PROC->W.UNIT->MODEL_Z;
  PROC->W.CUR = 0;
  ANGLES = DATA->ang;
  switch (PROC->W.DIR1) {
  case STEP_LEFT:
    ANGLE1 = ANGLES.v[0];
    break;
  case STEP_RIGHT:
    ANGLE1 = ANGLES.v[1];
    break;
  case STEP_UP:
    ANGLE1 = ANGLES.v[2];
    break;
  case STEP_DOWN:
    ANGLE1 = ANGLES.v[3];
    break;
  }
#ifdef __MWERKS__
#define NEXT_DIRECTION (PROC->W.DIR2)
#else
  const s32 NEXT_DIRECTION = PROC->W.DIR2 == STEP_END ? PROC->W.DIR1 : PROC->W.DIR2;
#endif
  switch (NEXT_DIRECTION) {
  case STEP_LEFT:
    ANGLE2 = ANGLES.v[0];
    break;
  case STEP_RIGHT:
    ANGLE2 = ANGLES.v[1];
    break;
  case STEP_UP:
    ANGLE2 = ANGLES.v[2];
    break;
  case STEP_DOWN:
    ANGLE2 = ANGLES.v[3];
    break;
  }
  if (PROC->W.DIR1 == NEXT_DIRECTION) {
    ANGLE2 += (180.0f);
  }
#ifdef __MWERKS__
#undef NEXT_DIRECTION
#endif
  AXIS = DATA->axis;
  C_QUATRotAxisRad(&FROM, &AXIS, (0.0174532924f) * ANGLE1);
  C_QUATRotAxisRad(&TO, &AXIS, (0.0174532924f) * ANGLE2);
  C_QUATSlerp(&FROM, &TO, &BETWEEN, (0.5f));
  PSMTXQuat(ROTATION, &BETWEEN);
  ASIDE = DATA->dir;
  PSMTXMultVec(ROTATION, &ASIDE, &ASIDE);
  PROC->W.DX = (-1.0f) * ASIDE.x;
  PROC->W.DY = (-1.0f) * ASIDE.y;
  POS_X = PROC->W.POS.x;
  DX = PROC->W.DX;
  X = POS_X - DX;
  if (X >= (0.0f)) {
    POS_Y = PROC->W.POS.y;
    DY = PROC->W.DY;
    Y = POS_Y - DY;
    if (Y >= (0.0f)) {
      MAP = &lbl_802D49F8;
      if (X < MAP->W && Y < MAP->H) {
        X = POS_X + DX;
        if (X < (0.0f) || (Y = POS_Y + DY) < (0.0f) || X >= MAP->W || Y >= MAP->H) {
          turn_around(PROC);
        } else {
          f32 RISE1;
          f32 RISE2;
          // somebody stands on that side
          if (unit_by_id(MAP->units[(s8)X + ((s8)Y << 6)])) {
            turn_around(PROC);
          }
          RISE1 = MapGetHeight(&lbl_802D49F8, PROC->W.POS.x + PROC->W.DX, PROC->W.POS.y + PROC->W.DY);
          RISE2 = MapGetHeight(&lbl_802D49F8, PROC->W.POS.x - PROC->W.DX, PROC->W.POS.y - PROC->W.DY);
          {
            f32 HERE = PROC->W.POS.z;
            RISE1 = HERE - RISE1;
            RISE2 = HERE - RISE2;
            RISE1 = RISE1 * RISE1;
            RISE2 = RISE2 * RISE2;
          }
          if (RISE1 > RISE2) {
            turn_around(PROC);
          }
        }
      }
    }
  }
  PROC->W.START_Y = PROC->W.START_X = (0.0f);
  PROC->W.TARGET_X = (0.300000012f) * PROC->W.DX;
  PROC->W.TARGET_Y = (0.300000012f) * PROC->W.DY;
}
#pragma pop

/* tu file MuTrajectUpdate */
#pragma push
void TrajectClose(void *TRAIL);
void *TrajectOpen(void *SPRITE, char *NODE1, char *NODE2, void *PARENT);
void TrajectSetColor(void *TRAIL, GXColor COLOUR);

#pragma force_active on
// the frames of an animation say when a weapon leaves its trail and which one: sword, lance, axe, bow, a shape of its own,
// claws or wings, and 0x19 ends it
void MuTrajectUpdate(MuTrajectProc *PROC) {
    void *SPRITE = &PROC->W.UNIT->SPR;
    if (ActorHasMark(SPRITE, 0x14)) {
        if (PROC->W.EFFECT != NULL) {
            TrajectClose(PROC->W.EFFECT);
        }
        PROC->W.EFFECT = (Proc802B0BB8 *)TrajectOpen(&PROC->W.UNIT->SPR, POOL(TRAIL_SW1), POOL(TRAIL_SW2), PROC);
        TrajectSetColor(PROC->W.EFFECT, PROC->W.COLOUR);
    }
    if (ActorHasMark(SPRITE, 0x15)) {
        if (PROC->W.EFFECT != NULL) {
            TrajectClose(PROC->W.EFFECT);
        }
        PROC->W.EFFECT = (Proc802B0BB8 *)TrajectOpen(&PROC->W.UNIT->SPR, POOL(TRAIL_SP1), POOL(TRAIL_SP2), PROC);
        TrajectSetColor(PROC->W.EFFECT, PROC->W.COLOUR);
    }
    if (ActorHasMark(SPRITE, 0x16)) {
        if (PROC->W.EFFECT != NULL) {
            TrajectClose(PROC->W.EFFECT);
        }
        PROC->W.EFFECT = (Proc802B0BB8 *)TrajectOpen(&PROC->W.UNIT->SPR, POOL(TRAIL_AX1), POOL(TRAIL_AX2), PROC);
        TrajectSetColor(PROC->W.EFFECT, PROC->W.COLOUR);
    }
    if (ActorHasMark(SPRITE, 0x17)) {
        if (PROC->W.EFFECT != NULL) {
            TrajectClose(PROC->W.EFFECT);
        }
        PROC->W.EFFECT = (Proc802B0BB8 *)TrajectOpen(&PROC->W.UNIT->SPR, POOL(TRAIL_BW1), POOL(TRAIL_BW2), PROC);
        TrajectSetColor(PROC->W.EFFECT, PROC->W.COLOUR);
    }
    if (ActorHasMark(SPRITE, 0x18)) {
        if (PROC->W.EFFECT != NULL) {
            TrajectClose(PROC->W.EFFECT);
        }
        PROC->W.EFFECT = (Proc802B0BB8 *)TrajectOpen(&PROC->W.UNIT->SPR, POOL(TRAIL_EX1), POOL(TRAIL_EX2), PROC);
        TrajectSetColor(PROC->W.EFFECT, PROC->W.COLOUR);
    }
    if (ActorHasMark(SPRITE, 0x1A)) {
        if (PROC->W.EFFECT != NULL) {
            TrajectClose(PROC->W.EFFECT);
        }
        PROC->W.EFFECT = (Proc802B0BB8 *)TrajectOpen(&PROC->W.UNIT->SPR, POOL(TRAIL_JA1), POOL(TRAIL_JA2), PROC);
        TrajectSetColor(PROC->W.EFFECT, PROC->W.COLOUR);
    }
    if (ActorHasMark(SPRITE, 0x1B)) {
        if (PROC->W.EFFECT != NULL) {
            TrajectClose(PROC->W.EFFECT);
        }
        PROC->W.EFFECT = (Proc802B0BB8 *)TrajectOpen(&PROC->W.UNIT->SPR, POOL(TRAIL_HA1), POOL(TRAIL_HA2), PROC);
        TrajectSetColor(PROC->W.EFFECT, PROC->W.COLOUR);
    }
    if (ActorHasMark(SPRITE, 0x19)) {
        if (PROC->W.EFFECT != NULL) {
            TrajectClose(PROC->W.EFFECT);
            PROC->W.EFFECT = NULL;
        }
    }
}
#pragma pop

/* tu file MuTrajectInit */
#pragma push
#pragma force_active on
void MuTrajectInit(MuTrajectProc *PROC) {
    PROC->W.EFFECT = NULL;
}
#pragma pop

/* tu file MuThrowKill */
#pragma push
inline void place(Unit802BB9C4 *UNIT, f32 X, f32 Y, f32 Z) {
  UNIT->MODEL_X = X;
  UNIT->MODEL_Y = Y;
  UNIT->MODEL_Z = Z;
}

#pragma force_active on
// the unit is on its new tile
void MuThrowKill(MuThrowProc *PROC) {
  UnitSetAlpha((sptr)PROC->W.UNIT, 0xff);
  place(PROC->W.UNIT, PROC->W.X1, PROC->W.Y1, PROC->W.H1);
}
#pragma pop

/* tu file MuThrowUpdate */
#pragma push
f32 EaseIn(s32 POWER, f32 FROM, f32 TO, f32 DURATION, f32 TIME);

#pragma force_active on
// the unit flies on along its arc, half a tile up at the middle
void MuThrowUpdate(MuThrowProc *PROC) {
  s32 ALPHA;
  f32 X;
  f32 Y;
  f32 Z;
  f32 HALF;
  Unit802BB9C4 *UNIT;

  PROC->W.CUR = PROC->W.CUR + 1;
  if (PROC->W.CUR >= PROC->W.MAX) {
    PROC->W.CUR = PROC->W.MAX;
    ProcWake(PROC_OF(PROC));
  }
  ALPHA = EaseIn(2, (0.0f), (255.0f), PROC->W.MAX, PROC->W.CUR);
  X = EaseStraight(PROC->W.X0, PROC->W.X1, PROC->W.MAX, PROC->W.CUR);
  Y = EaseStraight(PROC->W.Y0, PROC->W.Y1, PROC->W.MAX, PROC->W.CUR);
  Z = EaseStraight(PROC->W.H0, PROC->W.H1, PROC->W.MAX, PROC->W.CUR);
  HALF = (0.5f) * PROC->W.MAX;
  if (PROC->W.CUR < HALF) {
    Z += EaseOut(2, (0.0f), (-0.5f), HALF, PROC->W.CUR);
  } else {
    Z += EaseIn(2, (-0.5f), (0.0f), HALF, PROC->W.CUR - HALF);
  }
  (*(void (*)(Unit802BB9C4 *, s32))&(*(void (*)(Unit802BB9C4 *, s32))&UnitSetAlpha))(PROC->W.UNIT, ALPHA);
  UNIT = PROC->W.UNIT;
  UNIT->MODEL_X = X;
  UNIT->MODEL_Y = Y;
  UNIT->MODEL_Z = Z;
}
#pragma pop

/* tu file MuThrowInit */
#pragma push
#pragma force_active on
// 16 ticks, and it comes out of nothing
void MuThrowInit(MuThrowProc *PROC) {
    PROC->W.CUR = 0;
    PROC->W.MAX = 0x10;
    UnitSetAlpha((sptr)PROC->W.UNIT, 0);
}
#pragma pop

/* tu file MuBounceKill */
#pragma push
static inline void set_vec(Vec *OUT, f32 X, f32 Y, f32 Z) { OUT->x = X; OUT->y = Y; OUT->z = Z; }
#pragma force_active on
// the unit is back where it was
void MuBounceKill(MuBounceProc *PROC) {
  set_vec((Vec *)(&PROC->W.UNIT->MODEL_X), PROC->W.X, PROC->W.Y, PROC->W.HEIGHT);
}
#pragma pop

/* tu file MuBounceUpdate */
#pragma push
#pragma force_active on
// a unit bounces on its tile, lower each time
void MuBounceUpdate(MuBounceProc *PROC) {
  f32 Z;

  PROC->W.TIME += (1.0f);
  Z = PROC->W.UNIT->MODEL_Z - (PROC->W.VELOCITY - PROC->W.TIME * (PROC->W.GRAVITY * PROC->W.TIME));
  if (Z > PROC->W.HEIGHT) {
    PROC->W.VELOCITY = PROC->W.VELOCITY * PROC->W.BOUNCE;
    PROC->W.TIME = (0.0f);
    Z = PROC->W.HEIGHT;
  }
  PROC->W.UNIT->MODEL_Z = Z;
  if (PROC->W.VELOCITY < (0.00999999978f)) {
    ProcWake(PROC_OF(PROC));
  }
}
#pragma pop

/* tu file MuBounceInit */
#pragma push
#pragma force_active on
void MuBounceInit(MuBounceProc *PROC) {
  PROC->W.X = PROC->W.UNIT->MODEL_X;
  PROC->W.Y = PROC->W.UNIT->MODEL_Y;
  PROC->W.HEIGHT = PROC->W.UNIT->MODEL_Z;
  PROC->W.TIME = (0.0f);
}
#pragma pop

/* tu file MuColorChangeKill */
#pragma push
void ActorSetColor(GNode *SPRITE, s32 R, s32 G, s32 B);

#pragma force_active on
// the unit has its new tint
void MuColorChangeKill(MuColourProc *PROC) {
    sptr SPRITE;

    SPRITE = (sptr)&PROC->W.UNIT->SPR;
    ActorSetColor((struct GNode *)SPRITE, PROC->W.TO.r, PROC->W.TO.g, PROC->W.TO.b);
    ActorSetAlpha((void *)SPRITE, PROC->W.TO.a);
}
#pragma pop

/* tu file MuColorChangeUpdate */
#pragma push
#pragma force_active on
// a step of a change of tint
void MuColorChangeUpdate(MuColourProc *PROC) {
  GNode *SPRITE;
  Rgba8 COLOUR;

  PROC->W.TIME = PROC->W.TIME + 1;
  SPRITE = unit_sprite_node(PROC->W.UNIT);
  COLOUR = SPRITE->col;
  COLOUR.r = (s32)EaseStraight(PROC->W.FROM.r, PROC->W.TO.r, PROC->W.DURATION, PROC->W.TIME);
  COLOUR.g = (s32)EaseStraight(PROC->W.FROM.g, PROC->W.TO.g, PROC->W.DURATION, PROC->W.TIME);
  COLOUR.b = (s32)EaseStraight(PROC->W.FROM.b, PROC->W.TO.b, PROC->W.DURATION, PROC->W.TIME);
  COLOUR.a = (s32)EaseStraight(PROC->W.FROM.a, PROC->W.TO.a, PROC->W.DURATION, PROC->W.TIME);
  ActorSetColor(SPRITE, COLOUR.r, COLOUR.g, COLOUR.b);
  ActorSetAlpha(SPRITE, COLOUR.a);
  if (PROC->W.TIME >= PROC->W.DURATION) {
    ProcWake(PROC_OF(PROC));
  }
}
#pragma pop

/* tu file MuColorChangeInit */
#pragma push
#pragma force_active on
void MuColorChangeInit(MuColourProc *PROC) {
    PROC->W.TIME = 0;
}
#pragma pop

/* tu file MuFlashKill */
#pragma push
#pragma force_active on
// the flash is over: the tint is what it was
void MuFlashKill(MuFlashProc *PROC) {
    ActorSetColor((struct GNode *)(&PROC->W.UNIT->SPR), PROC->W.FROM.r, PROC->W.FROM.g, PROC->W.FROM.b);
}
#pragma pop

/* tu file MuFlashUpdate */
#pragma push
// the original loads the two floats first, which this order of the parameters gives. the registers are the same either way
#ifdef __MWERKS__
f32 EaseUpAndDown(f32, f32, s32, s32);
#else
PORT_C_ENTRY f32 EaseUpAndDown(s32, s32, f32, f32);
#endif

#pragma force_active on
// a step of a flash
void MuFlashUpdate(MuFlashProc *PROC) {
  void *SPRITE;
  f32 PART;
  s32 R;
  s32 G;

  SPRITE = &PROC->W.UNIT->SPR;
  PROC->W.TIME++;
  if (PROC->W.TIME >= PROC->W.DURATION) {
    PROC->W.TIME = PROC->W.DURATION;
    ProcWake(PROC_OF(PROC));
  }
#ifdef __MWERKS__
  PART = EaseUpAndDown(0.0f, (256.0f), PROC->W.DURATION, PROC->W.TIME);
#else
  PART = EaseUpAndDown(PROC->W.DURATION, PROC->W.TIME, 0.0f, 256.0f);
#endif
  R = EaseStraight(PROC->W.FROM.r, PROC->W.TO.r, (256.0f), PART);
  G = EaseStraight(PROC->W.FROM.g, PROC->W.TO.g, (256.0f), PART);
  (*(void (*)(void *, u8, u8, u8))&(*(void (*)(void *, u8, u8, u8))&ActorSetColor))(SPRITE, R, G, (s32)EaseStraight(PROC->W.FROM.b, PROC->W.TO.b, (256.0f), PART));
}
#pragma pop

/* tu file MuFlashInit */
#pragma push
#pragma force_active on
void MuFlashInit(MuFlashProc *PROC) {
  Unit802BB9C4 *UNIT = PROC->W.UNIT;

  PROC->W.FROM.r = unit_sprite_node(UNIT)->col.r;
  PROC->W.FROM.g = unit_sprite_node(UNIT)->col.g;
  PROC->W.FROM.b = unit_sprite_node(UNIT)->col.b;
  PROC->W.FROM.a = unit_sprite_node(UNIT)->col.a;
  PROC->W.TIME = 0;
}
#pragma pop

/* tu file MuQuakeKill */
#pragma push
#pragma force_active on
// the shake is over
void MuQuakeKill(MuQuakeProc *PROC) {
  Unit802BB9C4 *UNIT = PROC->W.UNIT;
  f32 ZERO = (0.0f);
  UNIT->SHIFT_X = ZERO;
  UNIT->SHIFT_Y = ZERO;
  UNIT->SHIFT_Z = ZERO;
}
#pragma pop

/* tu file MuQuakeUpdate */
#pragma push
#ifdef PORT_GAME_SDK
f64 sin(f64);
#endif

#pragma force_active on
// a unit shakes from side to side
void MuQuakeUpdate(MuQuakeProc *PROC) {
  Unit802BB9C4 *UNIT;
  f32 SWING;

  PROC->W.TIME++;
  PROC->W.PHASE += PROC->W.DELTA;
  SWING = sin(PROC->W.PHASE);
  UNIT = PROC->W.UNIT;
  UNIT->SHIFT_X = PROC->W.MAGNITUDE * SWING;
  UNIT->SHIFT_Y = (0.0f);
  UNIT->SHIFT_Z = (0.0f);
  if (PROC->W.TIME >= PROC->W.DURATION) {
    ProcWake(PROC_OF(PROC));
  }
}
#pragma pop

/* tu file MuQuakeInit */
#pragma push
#pragma force_active on
void MuQuakeInit(MuQuakeProc *PROC) {
  PROC->W.TIME = 0;
  PROC->W.PHASE = (0.0f);
}
#pragma pop

/* tu file MuRotationUpdate */
#pragma push
#pragma opt_common_subs off
#pragma force_active on
// a step of a turn
void MuRotationUpdate(MuRotationProc *PROC) {
  f32 ANGLE;
  PROC->W.TIME++;
  ANGLE = EaseOut(2, PROC->W.START_ANGLE, PROC->W.END_ANGLE, PROC->W.DURATION, PROC->W.TIME);
  PROC->W.UNIT->ANGLE = (50.0f) * (ANGLE - (360.0f) * (f32)(s32)(ANGLE / (360.0f)));
  if (PROC->W.TIME == PROC->W.DURATION) {
    PROC->W.UNIT->ANGLE = (50.0f) * PROC->W.ANGLE;
    ProcWake(PROC_OF(PROC));
  }
}
#pragma pop

/* tu file MuRotationInit */
#pragma push
#pragma force_active on
// a turn takes the shorter way round
void MuRotationInit(MuRotationProc *PROC) {
  f32 TO;
  f32 FROM;

  PROC->W.START_ANGLE = PROC->W.UNIT->ANGLE / (50.0f);
  PROC->W.END_ANGLE = PROC->W.ANGLE;
  FROM = PROC->W.START_ANGLE;
  TO = PROC->W.END_ANGLE;
  if ((f32)__fabs(FROM - TO) > (180.0f)) {
    if (FROM < TO) {
      PROC->W.START_ANGLE = F_ADD(FROM, (360.0f));
    } else if (FROM > TO) {
      PROC->W.END_ANGLE = F_ADD(TO, (360.0f));
    }
  }
  PROC->W.TIME = 0;
}
#pragma pop

/* tu file MuFootUpdate */
#pragma push
#pragma opt_propagation off
void UnitTraceAdd(s16 ANGLE, s8 RING, f32 X, f32 Y);
void ActorGetJointPosition(Obj__1_8005EB40 *p, s32 idx, Vec *out);

static inline u8 terrain_at(f32 Y, f32 X) {
  return lbl_802D49F8.terrain[(s8)X + ((s8)Y << 6)];
}

static inline void ripple(f32 Y, f32 X) { UnitTraceAdd(0, 1, X, Y); }
#pragma force_active on
// a foot leaves its trace in sand and snow, and a ring on water. fliers leave none
void MuFootUpdate(MuTargetProc *PROC) {
  s32 i;
  void *SPRITE;
  Vec POSITION;

  SPRITE = &PROC->W.UNIT->SPR;
  if (PROC->W.UNIT->CLASS->MOVE_TYPE == MOVE_TYPE_FLIER) {
    return;
  }
  if (!ActorHasMark(SPRITE, 0x32)) {
    return;
  }
  switch (TerrainSoftGround(terrain_at(PROC->W.UNIT->MODEL_Y, PROC->W.UNIT->MODEL_X))) {
  case TERRAIN_DESERT:
  case TERRAIN_SNOW:
    for (i = 0; i < 2; i++) {
      s32 FOOT = PROC->W.UNIT->A168[i];
      if (FOOT >= 0) {
        ActorGetJointPosition(SPRITE, FOOT, &POSITION);
        UnitTraceAdd((360.0f) - PROC->W.UNIT->ANGLE / (50.0f), 0, POSITION.x, POSITION.y);
      }
    }
    break;
  case TERRAIN_SEA:
    { Unit802BB9C4 *UNIT = PROC->W.UNIT; f32 Y = UNIT->MODEL_Y; UnitTraceAdd(0, 1, UNIT->MODEL_X, Y); }
    break;
  }
}
#pragma pop

/* tu file MuFlagUpdate */
#pragma push
#pragma use_lmw_stmw on
typedef struct { u32 v[7]; } Tbl__99;

#ifdef __MWERKS__
extern Tbl__99 lbl_802828F0;
#else
PORT_C_ENTRY u16 ActorMatchMark(GNode *, u16 *);
#endif
u8 ActorHasAnyMark(Unit802BB9C4Spr *);
#ifdef PORT_GAME_SDK
u32 strstr(const char *, const char *);
#endif
#include "game/unit/class_attribute.h"
#ifdef __MWERKS__
u16 ActorMatchMark(Unit802BB9C4Spr *, Tbl__99 *);
#endif

#pragma force_active on
static inline u8 terrain_under(f32 X, f32 Y) {
  return lbl_802D49F8.terrain[(s8)X + ((s8)Y << 6)];
}
// what the frames of an animation set off, every tick: 0x32 is a foot or a wing beat, whose sound goes by the ground and by
// the class. the others shake the camera, change a shake that goes on, or make the pad rumble
void MuFlagUpdate(MuTargetProc *PROC) {
  Unit802BB9C4Spr *SPRITE;
  f32 X;
  f32 Y;
  f32 Z;
  Unit802BB9C4 *UNIT;
  Unit802BB9C4Class *CLASS;
  s32 VOLUME;
  u8 HEAVY;
  char *LOG;
#ifdef __MWERKS__
  Tbl__99 EVENTS;
#endif

  SPRITE = &PROC->W.UNIT->SPR;
  if (!ActorHasAnyMark(SPRITE)) {
    return;
  }
  X = PROC->W.UNIT->MODEL_X;
  Y = PROC->W.UNIT->MODEL_Y;
  Z = PROC->W.UNIT->MODEL_Z;
  if (ActorHasMark(SPRITE, 0x32)) {
    UNIT = PROC->W.UNIT;
    VOLUME = 100;
    CLASS = UNIT->CLASS;
    if (CLASS->MOVE_TYPE != MOVE_TYPE_FLIER) {
      HEAVY = 0;
      if (CLASS->MOVE_TYPE == MOVE_TYPE_HORSE || CLASS->MOVE_TYPE == MOVE_TYPE_HORSE_PROMOTED) {
        HEAVY = 1;
      }
      if ((CLASS->KINDS & CLASS_IS_BEAST) && SkillSetFind((u32 *)UNIT->SKILLS, SID_LYCANTHROPE)) {
        HEAVY = 1;
      }
      // water, sand and snow sound on top of the step, which is quieter there
      switch (TerrainSoftGround(terrain_under(X, Y))) {
      case TERRAIN_SEA:
        if (!HEAVY) {
          SFXPlayAt(POOL(SFX_BMP_MOVE_WATER1), 100, X, Y, Z);
        } else {
          SFXPlayAt(POOL(SFX_BMP_MOVE_WATER2), 100, X, Y, Z);
        }
        VOLUME = 0x46;
        break;
      case TERRAIN_DESERT:
        if (!HEAVY) {
          SFXPlayAt(POOL(SFX_BMP_MOVE_SAND1), 100, X, Y, Z);
        } else {
          SFXPlayAt(POOL(SFX_BMP_MOVE_SAND2), 100, X, Y, Z);
        }
        VOLUME = 0x46;
        break;
      case TERRAIN_SNOW:
        if (!HEAVY) {
          SFXPlayAt(POOL(SFX_BMP_MOVE_SNOW1), 100, X, Y, Z);
        } else {
          SFXPlayAt(POOL(SFX_BMP_MOVE_SNOW2), 100, X, Y, Z);
        }
        VOLUME = 0x46;
        break;
      }
    }
    // the step itself, for a flier the beat of its wings
    switch (CLASS->MOVE_TYPE) {
    case MOVE_TYPE_HORSE:
      LOG = POOL(LOG_STEP_HORSE1);
      SFXPlayAt(POOL(SFX_BMP_MOVE_HORSE1), VOLUME, X, Y, Z);
      break;
    case MOVE_TYPE_HORSE_PROMOTED:
      if (strcmp((const char *)CLASS->ID, POOL(JID_VALKYRIE_F)) == 0) {
        LOG = POOL(LOG_STEP_HORSE1);
        SFXPlayAt(POOL(SFX_BMP_MOVE_HORSE1), VOLUME, X, Y, Z);
      } else {
        LOG = POOL(LOG_STEP_HORSE3);
        SFXPlayAt(POOL(SFX_BMP_MOVE_HORSE3), VOLUME, X, Y, Z);
      }
      break;
    case MOVE_TYPE_ARMOR:
    case MOVE_TYPE_ARMOR_PROMOTED:
      LOG = POOL(LOG_STEP_HUMAN2);
      SFXPlayAt(POOL(SFX_BMP_MOVE_HUMAN2), VOLUME, X, Y, Z);
      break;
    case MOVE_TYPE_FLIER:
      if (strcmp((const char *)PROC->W.UNIT->PERSON->ID, POOL(PID_ASHNARD)) == 0) {
        LOG = POOL(LOG_STEP_BIRD6_FLY1);
        SFXPlayAt(POOL(SFX_BMP_MOVE_BIRD6_FLY1), VOLUME, X, Y, Z);
      } else if ((s32)ClassGetAttribute(CLASS, 0).VALUE == 3 || (s32)ClassGetAttribute(CLASS, 1).VALUE == 3) {
        LOG = POOL(LOG_STEP_BIRD1_FLY1);
        SFXPlayAt(POOL(SFX_BMP_MOVE_BIRD1_FLY1), VOLUME, X, Y, Z);
      } else if ((s32)ClassGetAttribute(CLASS, 0).VALUE == 4 || (s32)ClassGetAttribute(CLASS, 1).VALUE == 4) {
        LOG = POOL(LOG_STEP_BIRD2_FLY1);
        SFXPlayAt(POOL(SFX_BMP_MOVE_BIRD2_FLY1), VOLUME, X, Y, Z);
      } else if (strcmp((const char *)CLASS->ID, POOL(JID_BIRD_HE)) == 0 || strcmp((const char *)CLASS->ID, POOL(JID_BIRD_HE_W)) == 0 ||
                 strcmp((const char *)CLASS->ID, POOL(JID_BIRD_HE_W_F)) == 0 || strcmp((const char *)CLASS->ID, POOL(JID_HERON)) == 0 ||
                 strcmp((const char *)CLASS->ID, POOL(JID_HERON_W)) == 0 || strcmp((const char *)CLASS->ID, POOL(JID_HERON_W_F)) == 0) {
        LOG = POOL(LOG_STEP_BIRD3_FLY1);
        SFXPlayAt(POOL(SFX_BMP_MOVE_BIRD3_FLY1), VOLUME, X, Y, Z);
      } else if (strcmp((const char *)CLASS->ID, POOL(JID_BIRD_HA)) == 0 || strcmp((const char *)CLASS->ID, POOL(JID_HAWK)) == 0) {
        LOG = POOL(LOG_STEP_BIRD5_FLY1);
        SFXPlayAt(POOL(SFX_BMP_MOVE_BIRD5_FLY1), VOLUME, X, Y, Z);
      } else {
        LOG = POOL(LOG_STEP_BIRD4_FLY1);
        SFXPlayAt(POOL(SFX_BMP_MOVE_BIRD4_FLY1), VOLUME, X, Y, Z);
      }
      break;
    default:
      if (CLASS->KINDS & CLASS_IS_BEAST) {
        if (strcmp((const char *)CLASS->ID, POOL(JID_CAT)) == 0 || strcmp((const char *)CLASS->ID, POOL(JID_CAT_F)) == 0) {
          LOG = POOL(LOG_STEP_BEAST2);
          SFXPlayAt(POOL(SFX_BMP_MOVE_BEAST2), VOLUME, X, Y, Z);
          break;
        }
        if (strcmp((const char *)CLASS->ID, POOL(JID_BEAST_L)) == 0) {
          LOG = POOL(LOG_STEP_HUMAN4);
          SFXPlayAt(POOL(SFX_BMP_MOVE_HUMAN4), VOLUME, X, Y, Z);
          break;
        }
        if (SkillSetFind((u32 *)PROC->W.UNIT->SKILLS, SID_LYCANTHROPE)) {
          LOG = POOL(LOG_STEP_BEAST1);
          SFXPlayAt(POOL(SFX_BMP_MOVE_BEAST1), VOLUME, X, Y, Z);
          break;
        }
      }
      if ((CLASS->KINDS & CLASS_IS_DRAGON) && SkillSetFind((u32 *)PROC->W.UNIT->SKILLS, SID_LYCANTHROPE)) {
        LOG = POOL(LOG_STEP_DRAGON1);
        SFXPlayAt(POOL(SFX_BMP_MOVE_DRAGON1), VOLUME, X, Y, Z);
      } else if (strcmp((const char *)PROC->W.UNIT->PERSON->ID, POOL(PID_BLACKKNIGHT)) == 0) {
        LOG = POOL(LOG_STEP_HUMAN2);
        SFXPlayAt(POOL(SFX_BMP_MOVE_HUMAN2), VOLUME, X, Y, Z);
      } else if (strcmp((const char *)CLASS->ID, POOL(JID_WARRIOR)) == 0 || strcmp((const char *)CLASS->ID, POOL(JID_BERSERKER)) == 0 ||
                 strcmp((const char *)CLASS->ID, POOL(JID_BANDIT)) == 0 || strcmp((const char *)CLASS->ID, POOL(JID_HERO_G)) == 0) {
        LOG = POOL(LOG_STEP_HUMAN4);
        SFXPlayAt(POOL(SFX_BMP_MOVE_HUMAN4), VOLUME, X, Y, Z);
      } else if (strstr((const char *)CLASS->ID, POOL(FEMALE_SUFFIX)) || strcmp((const char *)CLASS->ID, POOL(JID_CHILD)) == 0) {
        if (strcmp((const char *)CLASS->ID, POOL(JID_DRAGON_R_F)) == 0) {
          LOG = POOL(LOG_STEP_HUMAN1);
          SFXPlayAt(POOL(SFX_BMP_MOVE_HUMAN1), VOLUME, X, Y, Z);
        } else {
          LOG = POOL(LOG_STEP_HUMAN3);
          SFXPlayAt(POOL(SFX_BMP_MOVE_HUMAN3), VOLUME, X, Y, Z);
        }
      } else {
        LOG = POOL(LOG_STEP_HUMAN1);
        SFXPlayAt(POOL(SFX_BMP_MOVE_HUMAN1), VOLUME, X, Y, Z);
      }
      break;
    }
    if (LOG != NULL) {
      DebugPrint(POOL(LOG_STEP_FRAME), LOG, SPRITE->FRAME);
    }
  }
  AnimPlayNodeSounds((GNode *)SPRITE, X, Y, Z);
#ifdef __MWERKS__
  EVENTS = lbl_802828F0;
  switch (ActorMatchMark(SPRITE, &EVENTS)) {
#else
  switch (ActorMatchMark((GNode *)SPRITE, lbl_802828F0.ANIMATIONS)) {
#endif
  case 10:
    MapQuakeStart(0xF, 6, 2, 1, PROC);
    break;
  case 9:
    MapQuakeStart(0x1E, 6, 2, 1, PROC);
    break;
  case 11:
    MapQuakeStart(0x3C, 6, 2, 1, PROC);
    break;
  case 31:
    MapQuakeStart(0xF, 6, 0, 1, PROC);
    break;
  case 30:
    MapQuakeStart(0x1E, 6, 0, 1, PROC);
    break;
  case 32:
    MapQuakeStart(0x3C, 6, 0, 1, PROC);
    break;
  case 33:
    MapQuakeStop();
    break;
  case 34:
    MapQuakeChange(-15);
    break;
  case 35:
    MapQuakeChange(-7);
    break;
  case 36:
    MapQuakeChange(-30);
    break;
  case 37:
    MapQuakeChange(15);
    break;
  case 38:
    MapQuakeChange(7);
    break;
  case 39:
    MapQuakeChange(30);
    break;
  }
  if (ActorHasMark(SPRITE, 0x2F)) {
    PadRumble(PLAYER_PAD, 4);
  }
  if (ActorHasMark(SPRITE, 0x30)) {
    PadRumble(PLAYER_PAD, 0x10);
  }
}
#pragma pop

/* tu file MuFlagInit */
#pragma push
#pragma force_active on
void MuFlagInit(MuTargetProc *PROC) {
  DebugPrint(POOL(LOG_FLAGS_START), PersonGetName((PROC->W.UNIT)->PERSON));
}
#pragma pop

/* tu file MuTransferEnd */
#pragma push
#pragma force_active on
// the animation before is over: blends into the new one
void MuTransferEnd(MuBlendProc *PROC) {
  uptr PARENT = (uptr)(PROC_OF(PROC))->PARENT;
  if (PARENT == 3) {
    PARENT = 0;
  }
  blend_to(PROC->W.UNIT, PROC->W.ANIMATION, PROC->W.DURATION, PARENT);
}
#pragma pop

/* tu file MuTransferWait */
#pragma push
#pragma force_active on
// waits until the animation is over
void MuTransferWait(MuTargetProc *PROC) {
    if (UnitAnimIsOver(PROC->W.UNIT) != 0) {
        ProcWake(PROC_OF(PROC));
    }
}
#pragma pop

/* tu file MuBlendEnd */
#pragma push
s32 GActorBlendDelete(void *SPRITE, void *LAYERS);

#pragma force_active on
// the blend is over
void MuBlendEnd(MuBlendProc *PROC) {
    GActorBlendDelete((void *)PROC->W.SPRITE, (void *)(1));
}
#pragma pop

#define MU_BLEND_SPEED(P) ((P)->W.SPRITE->BLEND)

/* tu file MuBlendUpdate */
#pragma push
#pragma force_active on
// a step of a blend
void MuBlendUpdate(MuBlendProc *PROC) {
  PROC->W.TIME = PROC->W.TIME + 1;
  MU_BLEND_SPEED((MuBlendProc *)PROC) = EaseOut(2, (0.0f), (1.0f), PROC->W.DURATION, PROC->W.TIME);
  if (PROC->W.TIME >= PROC->W.DURATION) {
    ProcWake(PROC_OF(PROC));
  }
}
#pragma pop
