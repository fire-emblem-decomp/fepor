#include "m2c/m2c_prelude.h"
#include "game/battle/battle_ids.h"
#include "game/model/node.h"
#include "game/map/map_record_names.h"
#include "game/map/map_record.h"
#include "game/map/game_state.h"
#include "game/map/map_effect_scripts.h"
#include "game/map/mu_effect_work.h"
#include "game/map/staff_pose_script.h"
#include "game/map/staff_pose_work.h"
#include "game/map/map_effect_work.h"
#include "game/map/onager_stone_work.h"
#include "game/system/proc_record.h"
#include "game/unit/unit_record.h"
#include "game/system/pad_record.h"
#include "game/map/target_list.h"
#include "game/map/mind_record.h"
#include "game/gxcolor.h"
#include "game/map/map_grids.h"
#include "game/model/motion_keys.h"
#include "game/map/map_camera_record.h"
#include "game/battle/battle_scene_entry.h"
#include "game/rgba8.h"
#include "game/unit/unit_animation_ids.h"
#include "game/unit/unit_ids.h"
#include "game/vec3.h"
#include "game/proto/debug_functions.h"
#include "game/proto/system_functions.h"
#include "game/proto/map_functions.h"
#include "game/proto/map_functions_apart.h"
#include "game/proto/proc.h"
#include "game/proto/map_camera.h"
#include "game/proto/map_route.h"
#include "game/proto/kouho_selector.h"
#include "game/proto/map_buildings.h"
#include "game/proto/gfx_tools.h"
#include "game/proto/map_battle_log.h"
#include "game/proto/map_sight.h"
#include "game/proto/sound_manager.h"
#include "game/proto/map_battle_windows.h"
#include "game/proto/map_light_quake.h"
#include "game/proto/map_effects.h"
#pragma force_active off

// what is shown on the map when something happens there without a fight: a siege weapon shoots, a unit uses a staff or an item, a heron
// sings, poison or healing at the start of a phase. a function that opens one names the script and the effect, the rest is in
// MapEffectWork

#ifdef __MWERKS__
extern char lbl_80284618[];
#define STRING(OFFSET) (lbl_80284618 + (OFFSET))
#else
PORT_C_BEGIN
extern char lbl_802846DA[];
PORT_C_END
#define STRING(OFFSET) (lbl_802846DA + ((OFFSET) - 0xC2))
#endif
#define EID_SMOKE STRING(0xCA)
#define EID_ONAGER STRING(0xD4)
#define EID_SHOOTER STRING(0x15A)
#define EID_BADSTATUSCANCEL STRING(0x166)
#define EID_ATTACK STRING(0x17A)
#define EID_POISON_HIT STRING(0x185)
#define EID_RESTORATION STRING(0x194)
#define EID_RECOVERY STRING(0x1A4)
#define EID_CURSESONG STRING(0x1C6)
#define EID_REST STRING(0x1D4)
#define EID_SKYBLS STRING(0x1DD)
#define EID_EARTHBLS STRING(0x1E8)
#define EID_SONG STRING(0x1F5)
#define SFX_ROCK_BREAK STRING(0xDF)
#define SFX_MISS STRING(0xF3)
#define SFX_NO_DAMAGE STRING(0x101)
#define SFX_FINISH STRING(0x114)
#define SFX_THRUST STRING(0x12B)
#define SFX_SPECIAL STRING(0x142)
#define SFX_DAMAGE STRING(0x1B1)

// the label at the end of each script
#define LABEL_END 0x63
// the flags of a building that shoots
#define BUILDING_SIEGE_WEAPON 0x8000
#define DRAWN_WITH_COLOR 0x800
// the camera follows the target more slowly than usual
#define SLOW_CAMERA 3.0f

// the marks of an effect: here it hits, and here it starts to fly
#define EFFECT_HITS 0
#define EFFECT_FLIES 0x12

static const Rgba8 BOLT_START_COLOR = {0x80, 0x80, 0x80, 0x40};
static const GXColor BOLT_COLOR = {0x80, 0x80, 0x80, 0x00};
static const Rgba8 STONE_START_COLOR = {0x80, 0x80, 0x80, 0x40};
static const GXColor STONE_COLOR = {0x80, 0x80, 0x80, 0x00};
// zeros
extern const Vec lbl_802845E8;
extern const Vec lbl_802845F4;
extern const Vec lbl_80284600;
extern const Vec lbl_8028460C;

u8 ActorHasMark(void *ACTOR, s32 MARK);
s32 ActorFindMark(void *ACTOR, s32 MARK);
u8 FighterDies(void *FIGHTER);
void FighterMoveCursor(void *FIGHTER);
Proc802B0BB8 *MuFlashOpen(sptr UNIT, s32 TINT, s32 TICKS, uptr PARENT);
void *MuBlendOpen(void *UNIT, s32 ANIMATION, s32 TICKS, sptr PARENT);
void MuDeadOpen(sptr UNIT, sptr PARENT);
void MuFlagOpen(void *UNIT, void *PARENT);
u8 *MuRotationOpen(void *UNIT, s32 TICKS, sptr PARENT, f32 ANGLE);
void *MuRotationToTile(void *UNIT, s32 X, s32 Y, s32 TICKS, uptr PARENT);
void *MuRotationToUnit(void *UNIT, void *OTHER, s32 TICKS, void *PARENT);
void MuTransferOpen(void *UNIT, s32 ANIMATION, s32 TICKS, uptr PARENT);
void MuWarpOpen(void *UNIT, u16 FLAGS, s32 X, s32 Y, void *PARENT);
f32 UnitGetAngleToPoint(void *UNIT, f32 X, f32 Y);
void UnitPutCursorOn(void *UNIT, u8 CENTRE);
u8 UnitAnimIsOver(Unit802BB9C4 *UNIT);
void UnitRequestAnim(void *UNIT, s32 ANIMATION);
void UnitSetLight(sptr UNIT, s32 FROM, s32 FRAMES);
void MuEffectFly(void *EFFECT);
void MuEffectPlaceAtUnits(void *EFFECT);
void MuEffectSetPointer(void *EFFECT, s32 INDEX, void *ARGUMENT);
void MuEffectPlaceAtModel(u8 *EFFECT, void *UNIT);
void MuEffectSetPosition(MuEffectProc *EFFECT, f32 X, f32 Y, f32 Z);
void MuEffectSetAttacker(void *EFFECT, sptr FROM);
void MuEffectSetDefender(void *EFFECT, void *TO);
void MuEffectsEnd(void);
u8 MuEffectsAreRunning(void *PROC);
MuEffectProc *MuEffectStart(char *ID, sptr PARENT);
void MuEffectRunMarks(void *EFFECT);
char *MuEffectNameForItem(void *SIDE, s32 WHICH);
void MuEffectPreload(char *ID);
#ifdef __MWERKS__
void BMSetCursor(void *STATE, f32 X, f32 Y);
#endif
#ifdef PORT_GAME_SDK
void PSMTXMultVec(f32 (*MATRIX)[4], Vec *FROM, Vec *TO);
void PSMTXRotRad(f32 (*MATRIX)[4], s32 AXIS, f32 ANGLE);
f32 PSVECMag(const Vec *VECTOR);
char *strcpy(char *TO, const char *FROM);
#endif

static inline void *unit_of(Battle8033AEACSide **SIDE) {
  return *SIDE != NULL ? (*SIDE)->original : NULL;
}

static inline void *unit_of_entry(BattleSceneEntry *ENTRY) {
  return ENTRY->SIDE != NULL ? ENTRY->SIDE->original : NULL;
}

static inline void set_color(MuEffectData *DATA, GXColor COLOR) {
  DATA->COLOR.r = COLOR.r;
  DATA->COLOR.g = COLOR.g;
  DATA->COLOR.b = COLOR.b;
  DATA->COLOR.a = COLOR.a;
}

#pragma use_lmw_stmw on
#pragma force_active on
// the stone of an onager, the script E_Stone, backwards from here. it ends in a cloud of smoke
void OnagerStoneLand(BuildStoneProc *PROC) {
  MuEffectProc *SMOKE;
  if (PROC->W.TICK >= PROC->W.DURATION - 4) {
    SMOKE = MuEffectStart(EID_SMOKE, 0);
    MuEffectSetPosition(SMOKE, 0.5f + PROC->W.TO_X, 0.5f + PROC->W.TO_Y, PROC->W.TO_Z);
    SMOKE->W.DATA->SCALE = 0.5f;
    SMOKE->W.DATA->ROT[1] = 45.0f;
    ProcWake(PROC_OF(PROC));
  }
}

// lets the stone fly, eight ticks for each tile
void OnagerStoneThrow(BuildStoneProc *PROC) {
  extern s32 OnagerStoneFly(void *EFFECT);
  extern s32 OnagerStoneSetColor(void *EFFECT);
  Vec WAY;
  f32 ANGLE;
  void *STONE;

  WAY = lbl_8028460C;
  WAY.x = PROC->W.TO_X - PROC->W.FROM_X;
  WAY.y = PROC->W.TO_Y - PROC->W.FROM_Y;
  PROC->W.DISTANCE = PSVECMag(&WAY);
  PROC->W.DURATION = 8.0f * PROC->W.DISTANCE;
  if (PROC->W.DURATION <= 0) {
    PROC->W.DURATION = 1;
  }
  PROC->W.TICK = 0;
  ANGLE = AngleBetween(PROC->W.FROM_X, PROC->W.FROM_Y, PROC->W.TO_X, PROC->W.TO_Y);
  STONE = MuEffectStart(EID_ONAGER, (sptr)PROC);
  ((MuEffectProc *)STONE)->W.DATA->ON_START = OnagerStoneSetColor;
  ((MuEffectProc *)STONE)->W.DATA->ON_UPDATE = OnagerStoneFly;
  MuEffectSetPointer(STONE, 0, PROC);
  ((MuEffectProc *)STONE)->W.DATA->FLAGS |= DRAWN_WITH_COLOR | 1;
  ((MuEffectProc *)STONE)->W.DATA->SCALE = 1.5f;
  ((MuEffectProc *)STONE)->W.DATA->ROT[1] = ANGLE;
  BMSetCursor(&lbl_8033A708, PROC->W.TO_X, PROC->W.TO_Y);
}

// waits until the arm of the onager lets go
void OnagerStoneWaitArm(void *PROC) {
  GNode *ONAGER;

  ONAGER = (GNode *)((BuildStoneProc *)PROC)->W.ENTRY->f14;
  if (ActorHasMark(ONAGER, EFFECT_FLIES)) {
    ProcWake(PROC);
  } else if (ONAGER->flags & NODE_ENDED) {
    ProcWake(PROC);
  }
}

// the onager shoots
void OnagerStoneShoot(void *PROC) {
  BuildAnimToStart((void *)((BuildStoneProc *)PROC)->W.ENTRY);
  BuildAnimOpen(((BuildStoneProc *)PROC)->W.ENTRY, 0, BUILDING_PLAY);
}

// the onager turns to the target, and the unit to the onager
void OnagerStoneAim(BuildStoneProc *PROC) {
  PROC->W.DIRECTION = AngleBetween(0.5f + PROC->W.FROM_X, 0.5f + PROC->W.FROM_Y, 0.5f + PROC->W.TO_X, 0.5f + PROC->W.TO_Y);
  BuildRotationOpen(PROC->W.ENTRY, PROC, 20, PROC->W.DIRECTION);
  MuRotationToTile(PROC->W.UNIT, PROC->W.FROM_X, PROC->W.FROM_Y, 24, 0);
}

// the first step: finds the onager at the unit's tile
void OnagerStoneInit(BuildStoneProc *PROC) {
  PROC->W.CURSOR_X = lbl_802F99A8.X;
  PROC->W.CURSOR_Y = lbl_802F99A8.Y;
  PROC->W.ENTRY = (Ent8037554C *)MapFindBuildingNear(MapGetCurrent(), PROC->W.CURSOR_X, PROC->W.CURSOR_Y, BUILDING_SIEGE_WEAPON, 0);
  if (PROC->W.ENTRY == NULL) {
    ConsoleSetHidden(0);
    ProcGoto(PROC_OF(PROC), LABEL_END);
    return;
  }
  PROC->W.FROM_X = PROC->W.ENTRY->X;
  PROC->W.FROM_Y = PROC->W.ENTRY->Z;
  PROC->W.TO_X = lbl_802F99A8.STARGET_X;
  PROC->W.TO_Y = lbl_802F99A8.STARGET_Y;
  PROC->W.FROM_Z = MapGetCursorHeight(&lbl_802D49F8, PROC->W.FROM_X, PROC->W.FROM_Y);
  PROC->W.TO_Z = MapGetCursorHeight(&lbl_802D49F8, PROC->W.TO_X, PROC->W.TO_Y);
  MuEffectPreload(EID_ONAGER);
  MuEffectPreload(EID_SMOKE);
  PROC->W.UNIT = lbl_802F99A8.UNIT;
}

static inline GXColor stone_color(u8 ALPHA) {
  GXColor COLOR = STONE_COLOR;
  COLOR.a = ALPHA;
  return COLOR;
}

// the stone in the air, a flat curve that starts at an angle of 60 degrees. it fades in on its way up, turns, and shakes the map
// where it lands
s32 OnagerStoneFly(void *EFFECT) {
  BuildStoneProc *PROC;
  f32 Z;
  f32 FROM_Z;
  f32 TO_X;
  f32 TO_Y;
  f32 TO_Z;
  f32 X;
  f32 Y;
  f32 TURN;
  f32 HALF;
  f32 FROM_Y;
  f32 RISE;
  u8 ALPHA;
  Vec UP;
  f32 STEEP[3][4];

  PROC = (BuildStoneProc *)((MuEffectProc *)EFFECT)->W.DATA->ARGS[0].POINTER;
  if (PROC->W.TICK >= PROC->W.DURATION) {
    return 0;
  }
  PROC->W.TICK++;
  FROM_Y = 0.5f + PROC->W.FROM_Y;
  TO_X = 0.5f + PROC->W.TO_X;
  FROM_Z = PROC->W.FROM_Z;
  TO_Z = PROC->W.TO_Z;
  TO_Y = 0.5f + PROC->W.TO_Y;
  X = EaseStraight(0.5f + PROC->W.FROM_X, TO_X, PROC->W.DURATION, PROC->W.TICK);
  Y = EaseStraight(FROM_Y, TO_Y, PROC->W.DURATION, PROC->W.TICK);
  Z = EaseStraight(FROM_Z, TO_Z, PROC->W.DURATION, PROC->W.TICK);
  ALPHA = 0xFF;
  UP = lbl_80284600;
  UP.y = PROC->W.DISTANCE;
  PSMTXRotRad(STEEP, 'X', 1.04719758f);
  PSMTXMultVec(STEEP, &UP, &UP);
  RISE = 0.75f * UP.z;
  TURN = 0.0f;
  HALF = PROC->W.DURATION / 2.0f;
  if (PROC->W.TICK < HALF) {
    Z += EaseOut(2, -0.25f, -RISE, HALF, PROC->W.TICK);
    ALPHA = EaseOut(2, 0.0f, 255.0f, HALF, PROC->W.TICK);
  } else {
    Z += EaseIn(2, -RISE, TURN, HALF, PROC->W.TICK - HALF);
  }
  TURN += 4.0f;
  if (PROC->W.TICK >= PROC->W.DURATION) {
    PadRumble(PLAYER_PAD, 16);
    MapQuakeStart(30, 6, 2, 0, PROC);
    SFXPlayAt(SFX_ROCK_BREAK, 100, TO_X, TO_Y, TO_Z);
    TURN = 0.0f;
    ((MuEffectProc *)EFFECT)->W.DATA->FLAGS &= ~DRAWN_WITH_COLOR;
  }
  MuEffectSetPosition((MuEffectProc *)EFFECT, X, Y, Z);
  set_color((((MuEffectProc *)EFFECT)->W.DATA), stone_color(ALPHA));
  ((MuEffectProc *)EFFECT)->W.DATA->ROT[0] = TURN;
  return 0;
}

s32 OnagerStoneSetColor(void *EFFECT) {
  Rgba8 COLOR = STONE_START_COLOR;
  GNode *MODEL = ((MuEffectProc *)EFFECT)->W.DATA->MODEL;
  MODEL->base.r = COLOR.r;
  MODEL->base.g = COLOR.g;
  MODEL->base.b = COLOR.b;
  MODEL->base.a = COLOR.a;
  return 1;
}

// the shot of a ballista on the map, the script E_Shooter, backwards from here
void BallistaShotOpen(sptr PARENT) {
  MapEffectInit(PROC_VIEW_OF(MapEffectProc, ProcStartBlocking(BallistaShotScript, (void *)PARENT)), 0, 0);
}

// the shot arrives: the target dodges it, or its hp go down with a sound, a quake and a flash that say how hard it was
void BallistaShotHit(MapEffectProc *PROC) {
  BattleSceneEntry *TARGET;
  s32 FLAGS;
  s32 RESULT;
  s32 CHANGE;
  char *ID;

  TARGET = BattleGetTarget();
  FLAGS = StrikeGetFlags(PROC->W.LOG_INDEX);
  RESULT = StrikeGetResult(PROC->W.LOG_INDEX);
  if (RESULT == EV_MISS) {
    MuBlendOpen(unit_of_entry(TARGET), UNIT_ANIM_ESCAPE, 2, 0);
    MuTransferOpen((void *)(unit_of_entry(TARGET)), UNIT_ANIM_READY, 24, 0);
    MissIconOpen((sptr)TARGET, (sptr)PROC);
    SFXPlayAtVec(SFX_MISS, FighterGetPlace(TARGET), 100);
    return;
  }
  CHANGE = TARGET->HP_CHANGE;
  if (CHANGE == 0) {
    NoDamageIconOpen((sptr)TARGET, (sptr)PROC);
    SFXPlayAtVec(SFX_NO_DAMAGE, FighterGetPlace(TARGET), 100);
    PadRumble(PLAYER_PAD, 4);
  } else {
    if (BattleTargetIsDown()) {
      SFXPlayAtVec(SFX_FINISH, FighterGetPlace(TARGET), 100);
    } else {
      SFXPlayAtVec(SFX_THRUST, FighterGetPlace(TARGET), 100);
    }
    MuBlendOpen(unit_of_entry(TARGET), UNIT_ANIM_DAMAGE, 2, 0);
    MuTransferOpen((void *)(unit_of_entry(TARGET)), UNIT_ANIM_READY, 24, 0);
    if (RESULT == EV_CRITICAL) {
      MapQuakeStart(60, 6, 2, 0, PROC);
      PadRumble(PLAYER_PAD, 16);
      OnBtWindowBounce();
      SFXPlayAtVec(SFX_SPECIAL, FighterGetPlace(TARGET), 100);
    } else {
      MapQuakeStart(15, 6, 2, 0, PROC);
      PadRumble(PLAYER_PAD, 8);
    }
    (*(void (*)(void *, s32, void *))&OnBtGainOpen)(TARGET, CHANGE, PROC);
    DamageIconOpen(TARGET, CHANGE, PROC);
  }
  MuFlashOpen((sptr)unit_of_entry(TARGET), UNIT_TINT_HIT, 4, (uptr)PROC);
  ID = StrikeGetEffect(NULL, RESULT, FLAGS);
  if (ID != NULL) {
    Vec PLACE = FighterGetPlace(TARGET);
    MuEffectSetPosition(MuEffectStart(ID, (sptr)PROC), PLACE.x, PLACE.y, PLACE.z);
  }
}

// the ballista goes on with its animation
void BallistaShotRelax(void *PROC) {
  BuildAnimOpen(((MapEffectProc *)PROC)->W.TAIL.ENTRY, 0, BUILDING_PLAY_ON);
}

// waits until the bolt is nearly there
void BallistaShotWaitBolt(void *PROC) {
  if ((s16)((MapEffectProc *)PROC)->W.TICK >= (s32)(((MapEffectProc *)PROC)->W.DURATION - 4)) {
    ProcWake(PROC);
  }
}

// lets the bolt fly, two ticks for each tile
void BallistaShotShoot(MapEffectProc *PROC) {
  extern s32 BallistaBoltFly(void *EFFECT);
  extern s32 BallistaBoltSetColor(void *EFFECT);
  Vec WAY;
  f32 ANGLE;
  void *BOLT;

  WAY = lbl_802845F4;
  WAY.x = PROC->W.TO_X - PROC->W.FROM_X;
  WAY.y = PROC->W.TO_Y - PROC->W.FROM_Y;
  PROC->W.DISTANCE = PSVECMag(&WAY);
  PROC->W.DURATION = 2.0f * PROC->W.DISTANCE;
  if (PROC->W.DURATION <= 0) {
    PROC->W.DURATION = 1;
  }
  PROC->W.TICK = 0;
  ANGLE = AngleBetween(PROC->W.FROM_X, PROC->W.FROM_Y, PROC->W.TO_X, PROC->W.TO_Y);
  BOLT = MuEffectStart(EID_SHOOTER, (sptr)PROC);
  ((MuEffectProc *)BOLT)->W.DATA->ON_START = BallistaBoltSetColor;
  ((MuEffectProc *)BOLT)->W.DATA->ON_UPDATE = BallistaBoltFly;
  MuEffectSetPointer(BOLT, 0, PROC);
  ((MuEffectProc *)BOLT)->W.DATA->FLAGS |= DRAWN_WITH_COLOR | 1;
  ((MuEffectProc *)BOLT)->W.DATA->SCALE = 1.5f;
  ((MuEffectProc *)BOLT)->W.DATA->ROT[1] = ANGLE;
}

static inline GXColor bolt_color(u8 ALPHA) {
  GXColor COLOR = BOLT_COLOR;
  COLOR.a = ALPHA;
  return COLOR;
}

// the bolt in the air, as the stone above but at an angle of 10 degrees. it points up first and down in the second half
s32 BallistaBoltFly(void *EFFECT) {
  MapEffectProc *PROC;
  f32 Z;
  f32 FROM_Z;
  f32 FROM_X;
  f32 FROM_Y;
  f32 TO_X;
  f32 X;
  f32 Y;
  f32 TO_Y;
  f32 TILT;
  f32 HALF;
  f32 TO_Z;
  f32 RISE;
  f32 HEIGHT;
  u8 ALPHA;
  Vec UP;
  f32 STEEP[3][4];

  PROC = (MapEffectProc *)((MuEffectProc *)EFFECT)->W.DATA->ARGS[0].POINTER;
  if (PROC->W.TICK >= PROC->W.DURATION) {
    return 0;
  }
  PROC->W.TICK++;
  FROM_X = 0.5f + PROC->W.FROM_X;
  FROM_Y = 0.5f + PROC->W.FROM_Y;
  FROM_Z = MapGetCursorHeight(&lbl_802D49F8, FROM_X, FROM_Y);
  TO_X = 0.5f + PROC->W.TO_X;
  TO_Y = 0.5f + PROC->W.TO_Y;
  TO_Z = MapGetCursorHeight(&lbl_802D49F8, TO_X, TO_Y);
  X = EaseStraight(FROM_X, TO_X, PROC->W.DURATION, PROC->W.TICK);
  Y = EaseStraight(FROM_Y, TO_Y, PROC->W.DURATION, PROC->W.TICK);
  Z = EaseStraight(FROM_Z, TO_Z, PROC->W.DURATION, PROC->W.TICK);
  ALPHA = 0xFF;
  UP = lbl_802845E8;
  UP.y = PROC->W.DISTANCE;
  PSMTXRotRad(STEEP, 'X', 0.17453292f);
  PSMTXMultVec(STEEP, &UP, &UP);
  RISE = 0.75f * UP.z;
  HALF = 0.5f * PROC->W.DURATION;
  if (PROC->W.TICK < HALF) {
    HEIGHT = Z + EaseOut(2, -0.25f, -RISE, HALF, PROC->W.TICK);
    TILT = EaseOut(2, -10.0f, 0.0f, HALF, PROC->W.TICK);
    ALPHA = EaseOut(2, 0.0f, 255.0f, HALF, PROC->W.TICK);
  } else {
    HEIGHT = Z + EaseIn(2, -RISE, 0.0f, HALF, PROC->W.TICK - HALF);
    TILT = EaseIn(2, 0.0f, 10.0f, HALF, PROC->W.TICK - HALF);
  }
  MuEffectSetPosition((MuEffectProc *)EFFECT, X, Y, HEIGHT);
  set_color((((MuEffectProc *)EFFECT)->W.DATA), bolt_color(ALPHA));
  ((MuEffectProc *)EFFECT)->W.DATA->ROT[0] = TILT;
  if (PROC->W.TICK >= PROC->W.DURATION) {
    ((MuEffectProc *)EFFECT)->W.DATA->FLAGS &= ~DRAWN_WITH_COLOR;
  }
  return 0;
}

s32 BallistaBoltSetColor(void *EFFECT) {
  Rgba8 COLOR = BOLT_START_COLOR;
  GNode *MODEL = ((MuEffectProc *)EFFECT)->W.DATA->MODEL;
  MODEL->base.r = COLOR.r;
  MODEL->base.g = COLOR.g;
  MODEL->base.b = COLOR.b;
  MODEL->base.a = COLOR.a;
  return 1;
}

// waits until the string of the ballista lets go
void BallistaShotWaitString(void *PROC) {
  u32 *BALLISTA = (u32 *)(((MapEffectProc *)PROC)->W.TAIL.ENTRY->f14);
  if (ActorHasMark(BALLISTA, EFFECT_FLIES) || (*BALLISTA & NODE_ENDED)) {
    ProcWake(PROC);
  }
}

// the ballista shoots, and the cursor goes to the target
void BallistaShotRelease(MapEffectProc *PROC) {
  BuildAnimToStart(PROC->W.TAIL.ENTRY);
  BuildAnimOpen(PROC->W.TAIL.ENTRY, 0, BUILDING_PLAY);
  BMSetCursor(&lbl_8033A708, PROC->W.TO_X, PROC->W.TO_Y);
}

// the ballista turns to the target, and both units to the ballista
void BallistaShotAim(MapEffectProc *PROC) {
  PROC->W.DIRECTION = AngleBetween(0.5f + PROC->W.FROM_X, 0.5f + PROC->W.FROM_Y, 0.5f + PROC->W.TO_X, 0.5f + PROC->W.TO_Y);
  BuildRotationOpen(PROC->W.TAIL.ENTRY, PROC, 20, PROC->W.DIRECTION);
  MuBlendOpen(unit_of(PROC->W.DEFENDER), UNIT_ANIM_READY, 16, 0);
  MuRotationToTile(unit_of(PROC->W.DEFENDER), PROC->W.FROM_X, PROC->W.FROM_Y, 24, 0);
  MuRotationToTile(unit_of(PROC->W.ATTACKER), PROC->W.FROM_X, PROC->W.FROM_Y, 24, 0);
}

// the first step: finds the ballista at the unit's tile and loads the effects and the animations of the target
void BallistaShotInit(MapEffectProc *PROC) {
  s32 FLAGS;
  s32 RESULT;
  char *ID;

  PROC->W.CURSOR_X = lbl_802F99A8.X;
  PROC->W.CURSOR_Y = lbl_802F99A8.Y;
  FLAGS = StrikeGetFlags(PROC->W.LOG_INDEX);
  RESULT = StrikeGetResult(PROC->W.LOG_INDEX);
  PROC->W.TAIL.ENTRY = (Ent8037554C *)MapFindBuildingNear(MapGetCurrent(), PROC->W.CURSOR_X, PROC->W.CURSOR_Y, BUILDING_SIEGE_WEAPON, 0);
  if (PROC->W.TAIL.ENTRY == NULL) {
    ConsoleSetHidden(0);
    ProcGoto(PROC_OF(PROC), LABEL_END);
    return;
  }
  PROC->W.FROM_X = PROC->W.TAIL.ENTRY->X;
  PROC->W.FROM_Y = PROC->W.TAIL.ENTRY->Z;
  PROC->W.TO_X = lbl_802F99A8.STARGET_X;
  PROC->W.TO_Y = lbl_802F99A8.STARGET_Y;
  MuEffectPreload(EID_SHOOTER);
  ID = StrikeGetEffect(NULL, RESULT, FLAGS);
  if (ID != NULL) {
    MuEffectPreload(ID);
  }
  UnitRequestAnim(unit_of(PROC->W.DEFENDER), UNIT_ANIM_READY);
  switch (RESULT) {
  case EV_HIT:
  case EV_CRITICAL:
    UnitRequestAnim(unit_of(PROC->W.DEFENDER), UNIT_ANIM_DAMAGE);
    break;
  case EV_MISS:
    UnitRequestAnim(unit_of(PROC->W.DEFENDER), UNIT_ANIM_ESCAPE);
    break;
  }
}

// what E_RoundFX shows, its VARIANT
enum {
  // damage from a stone or from something on the tile
  ROUND_DAMAGE,
  ROUND_POISON,
  ROUND_HEALING_TILE,
  ROUND_RENEWAL
};

// a bad state that wears off at the start of a phase. CALLBACK takes it away
void StateEndsEffectOpen(void *PARENT, void *CALLBACK) {
  MapEffectInit(PROC_VIEW_OF(MapEffectProc, ProcStartBlocking(ItemFlashScript, PARENT)), (sptr)CALLBACK, (const char *)EID_BADSTATUSCANCEL);
}

// damage without a fight
void DamageEffectOpen(void *PARENT, s32 CALLBACK) {
  void *PROC;
  Battle8033AEACSide *SIDE;
  void *UNIT;

  PROC = ProcStartBlocking(RoundEffectScript, (void *)PARENT);
  MapEffectInit(PROC, CALLBACK, (const char *)EID_ATTACK);
  ((MapEffectProc *)PROC)->W.TAIL.OPTIONS.VARIANT = ROUND_DAMAGE;
  SIDE = *((MapEffectProc *)PROC)->W.DEFENDER;
  UNIT = SIDE != NULL ? SIDE->original : NULL;
  if (UNIT != NULL) {
    UnitRequestAnim(UNIT, UNIT_ANIM_READY);
    UnitRequestAnim(UNIT, UNIT_ANIM_DAMAGE);
  }
}

inline void *unit_of_side(Battle8033AEACSide *SIDE) {
  if (SIDE != NULL) {
    return SIDE->original;
  }
  return NULL;
}

void PoisonEffectOpen(Proc802B0BB8 *PARENT, s32 CALLBACK) {
  MapEffectProc *PROC = PROC_VIEW_OF(MapEffectProc, ProcStartBlocking(RoundEffectScript, PARENT));
  void *UNIT;
  MapEffectInit((MapEffectProc *)PROC, CALLBACK, EID_POISON_HIT);
  PROC->W.TAIL.OPTIONS.VARIANT = ROUND_POISON;
  UNIT = unit_of_side(*PROC->W.DEFENDER);
  if (UNIT != NULL) {
    UnitRequestAnim(UNIT, UNIT_ANIM_READY);
    UnitRequestAnim(UNIT, UNIT_ANIM_DAMAGE);
  }
}

// hp from the skill renewal
void RenewalEffectOpen(Proc802B0BB8 *PARENT, s32 CALLBACK) {
  void *PROC;

  PROC = ProcStartBlocking(RoundEffectScript, PARENT);
  MapEffectInit(PROC, CALLBACK, EID_RESTORATION);
  ((MapEffectProc *)PROC)->W.TAIL.OPTIONS.VARIANT = ROUND_RENEWAL;
}

// hp from the tile
void HealingTileEffectOpen(Proc802B0BB8 *PARENT, s32 CALLBACK) {
  void *PROC;

  PROC = ProcStartBlocking(RoundEffectScript, PARENT);
  MapEffectInit(PROC, CALLBACK, EID_RECOVERY);
  ((MapEffectProc *)PROC)->W.TAIL.OPTIONS.VARIANT = ROUND_HEALING_TILE;
}

// a step of E_RoundFX: starts the effect at the unit, which flinches when it is hurt
void RoundEffectShow(u8 *PROC) {
  extern s32 RoundEffectUpdate(void *EFFECT);
  u8 *EFFECT;
  Unit802BB9C4 *UNIT;
  Battle8033AEACSide *SIDE;

  EFFECT = (u8 *)MuEffectStart(((MapEffectProc *)PROC)->W.NAME, (sptr)PROC);
  MuEffectSetDefender(EFFECT, *((MapEffectProc *)PROC)->W.DEFENDER);
  MuEffectPlaceAtUnits(EFFECT);
  ((MuEffectProc *)EFFECT)->W.DATA->ON_UPDATE = RoundEffectUpdate;
  MuEffectSetPointer(EFFECT, 0, PROC);
  SIDE = *((MapEffectProc *)PROC)->W.DEFENDER;
  if (SIDE != NULL) {
    UNIT = (Unit802BB9C4 *)SIDE->original;
  } else {
    UNIT = NULL;
  }
  if (UNIT != NULL && !(UNIT->FLAGS & UNIT_NOT_SHOWN)) {
    switch (((MapEffectProc *)PROC)->W.TAIL.OPTIONS.VARIANT) {
    case ROUND_DAMAGE:
    case ROUND_POISON:
      MuBlendOpen(UNIT, UNIT_ANIM_DAMAGE, 16, 0);
      MuTransferOpen((void *)(UNIT), UNIT_ANIM_READY, 16, 0);
      break;
    }
  }
}

static inline void go_to_target(MapEffectProc *PROC) {
  V8028E0F4 *CAMERA = MapCameraGet();
  CAMERA->WEIGHT = SLOW_CAMERA;
  FighterMoveCursor(PROC->W.DEFENDER);
}

// the effect of E_RoundFX on every tick. where it hits the hp change
s32 RoundEffectUpdate(void *EFFECT) {
  void *MODEL;
  MapEffectProc *PROC;
  s32 CHANGE;
  Battle8033AEACSide *SIDE;
  u8 FLAGS;

  PROC = (MapEffectProc *)((MuEffectProc *)EFFECT)->W.DATA->ARGS[0].POINTER;
  MODEL = (void *)((MuEffectProc *)EFFECT)->W.DATA->MODEL;
  if (!(PROC->W.FLAGS & MAP_EFFECT_AT_TARGET)) {
    if (ActorFindMark(MODEL, EFFECT_FLIES) < 0) {
      go_to_target(PROC);
    }
    PROC->W.FLAGS |= MAP_EFFECT_AT_TARGET;
  }
  if (ActorHasMark(MODEL, EFFECT_HITS)) {
    Vec PLACE = FighterGetPlace(PROC->W.DEFENDER_ENTRY);
    CHANGE = (s32)PROC->W.DEFENDER_ENTRY->HP_CHANGE;
    OnBtGainOpen(PROC->W.DEFENDER_ENTRY, CHANGE, PROC);
    DamageIconOpen(PROC->W.DEFENDER_ENTRY, CHANGE, PROC);
    switch (PROC->W.TAIL.OPTIONS.VARIANT) {
    case ROUND_DAMAGE:
    case ROUND_POISON:
      MapQuakeStart(15, 6, 2, 0, PROC);
      if (FighterDies(PROC->W.DEFENDER)) {
        SFXPlayAtVec(SFX_FINISH, PLACE, 100);
      } else {
        SFXPlayAtVec(SFX_DAMAGE, PLACE, 100);
      }
      SIDE = *PROC->W.DEFENDER;
      MuFlashOpen((sptr)(SIDE != NULL ? SIDE->original : NULL), UNIT_TINT_HIT, 4, (uptr)PROC);
      break;
    case ROUND_HEALING_TILE:
    case ROUND_RENEWAL:
      SIDE = *PROC->W.DEFENDER;
      MuFlashOpen((sptr)(SIDE != NULL ? SIDE->original : NULL), UNIT_TINT_HIT, 32, (uptr)PROC);
      break;
    }
    if (PROC->W.CALLBACK != NULL) {
      FLAGS = PROC->W.FLAGS;
      if (!(FLAGS & MAP_EFFECT_APPLIED)) {
        PROC->W.FLAGS = FLAGS | MAP_EFFECT_APPLIED;
        PROC->W.CALLBACK(PROC);
      }
    }
  }
  if (ActorHasMark(MODEL, EFFECT_FLIES)) {
    MuEffectFly(EFFECT);
    FighterMoveCursor(PROC->W.DEFENDER);
  }
  MuEffectRunMarks(EFFECT);
  return 0;
}

// the staff rescue: the target comes to the tile X, Y
void RescueEffectOpen(s32 X, s32 Y, sptr PARENT) {
  MapEffectProc *PROC = PROC_VIEW_OF(MapEffectProc, ProcStartBlocking(WarpScript, (Proc802B0BB8 *)PARENT));
  MapEffectInit((MapEffectProc *)PROC, 0, 0);
  PROC->W.TAIL.OPTIONS.X = X;
  PROC->W.TAIL.OPTIONS.Y = Y;
  PROC->W.TAIL.OPTIONS.VARIANT = 1;
}

// the staff warp: the target goes there
void WarpEffectOpen(s32 X, s32 Y, sptr PARENT) {
  MapEffectProc *PROC = PROC_VIEW_OF(MapEffectProc, ProcStartBlocking(WarpScript, (Proc802B0BB8 *)PARENT));
  MapEffectInit((MapEffectProc *)PROC, 0, 0);
  PROC->W.TAIL.OPTIONS.X = X;
  PROC->W.TAIL.OPTIONS.Y = Y;
  PROC->W.TAIL.OPTIONS.VARIANT = 0;
}

// a step of E_WarpFX
void WarpEffectShow(u8 *PROC) {
  void *TARGET = BattleGetTargetUnit(PROC);
  u16 FLAGS = 0x10;

  if (((MapEffectProc *)PROC)->W.TAIL.OPTIONS.VARIANT != 0) {
    FLAGS |= 0x20;
  }
  MuWarpOpen(TARGET, FLAGS, ((MapEffectProc *)PROC)->W.TAIL.OPTIONS.X, ((MapEffectProc *)PROC)->W.TAIL.OPTIONS.Y, PROC);
}

// the command roar, E_SnarlFX
void RoarEffectOpen(Proc802B0BB8 *PARENT, sptr CALLBACK) {
  MapEffectInit(PROC_VIEW_OF(MapEffectProc, ProcStartBlocking(RoarScript, PARENT)), CALLBACK, 0);
}

void RoarEffectShow(void *PROC) {
  Battle8033AEACSide *SIDE;
  if (((MapEffectProc *)PROC)->W.CALLBACK != NULL && !(((MapEffectProc *)PROC)->W.FLAGS & MAP_EFFECT_APPLIED)) {
    ((MapEffectProc *)PROC)->W.FLAGS |= MAP_EFFECT_APPLIED;
    ((MapEffectProc *)PROC)->W.CALLBACK(PROC);
  }
  SIDE = *((MapEffectProc *)PROC)->W.DEFENDER;
  MuFlashOpen((sptr)(SIDE != NULL ? SIDE->original : NULL), UNIT_TINT_HIT, 32, (uptr)PROC);
}

// what a chant does to the units of the list, E_RoundChantFX: an effect at each of them
void ChantTargetsEffectOpen(void *PARENT, void *CALLBACK) {
  MapEffectInit(PROC_VIEW_OF(MapEffectProc, ProcStartBlocking(ChantTargetsScript, PARENT)), (sptr)CALLBACK, (const char *)EID_CURSESONG);
}

#pragma push
#pragma opt_loop_invariants off
void ChantTargetsEffectShow(u8 *PROC) {
  extern s32 ChantTargetsEffectUpdate(void *EFFECT);
  s32 i;

  for (i = 0; i < lbl_802F99C0.count; i++) {
    void *UNIT = KouhoGetUnit(KouhoListGet(&lbl_802F99C0, i));
    u8 *EFFECT = (*(u8 *(*)(void *, void *))&(*(u8 *(*)(void *, void *))&MuEffectStart))(((MapEffectProc *)PROC)->W.NAME, PROC);
    if (EFFECT != NULL) {
      MuEffectPlaceAtModel(EFFECT, UNIT);
      ((MuEffectProc *)EFFECT)->W.DATA->ON_UPDATE = ChantTargetsEffectUpdate;
      MuEffectSetPointer(EFFECT, 0, PROC);
      MuEffectSetPointer(EFFECT, 1, UNIT);
      ((MuEffectProc *)EFFECT)->W.DATA->FLAGS |= 0x400;
    }
  }
}
#pragma pop

s32 ChantTargetsEffectUpdate(void *EFFECT) {
  MuEffectData *DATA = ((MuEffectProc *)EFFECT)->W.DATA;
  MapEffectProc *PROC = (MapEffectProc *)DATA->ARGS[0].POINTER;
  void *UNIT = DATA->ARGS[1].POINTER;

  if (DATA->MODEL != NULL && ActorHasMark(DATA->MODEL, EFFECT_HITS)) {
    MuFlashOpen((sptr)UNIT, UNIT_TINT_HIT, 32, (uptr)PROC);
    if (PROC->W.CALLBACK != NULL && !(PROC->W.FLAGS & MAP_EFFECT_APPLIED)) {
      PROC->W.FLAGS |= MAP_EFFECT_APPLIED;
      PROC->W.CALLBACK(PROC);
    }
  }
  MuEffectRunMarks((MuEffectProc *)EFFECT);
  return 0;
}

// the commands of the herons. this one is for each friend that gets hp from a blessing
void BlessingTargetEffectOpen(void *PARENT, s32 CALLBACK) {
  void *PROC;

  PROC = ProcStartBlocking(RoundEffectScript, (Proc802B0BB8 *)PARENT);
  MapEffectInit(PROC, CALLBACK, EID_RECOVERY);
  ((MapEffectProc *)PROC)->W.TAIL.OPTIONS.VARIANT = ROUND_HEALING_TILE;
}

// for each friend that loses its bad states to a boon
void BoonTargetEffectOpen(void *PARENT, void *CALLBACK) {
  MapEffectInit(PROC_VIEW_OF(MapEffectProc, ProcStartBlocking(ItemFlashScript, PARENT)), (sptr)CALLBACK, (const char *)EID_REST);
}

// the blessing itself, before the friends get their hp
void BlessingEffectOpen(void *PARENT, void *CALLBACK) {
  MapEffectInit(PROC_VIEW_OF(MapEffectProc, ProcStartBlocking(SongScript, PARENT)), (sptr)CALLBACK, (const char *)EID_SKYBLS);
}

// the boon itself
void BoonEffectOpen(void *PARENT, void *CALLBACK) {
  MapEffectInit(PROC_VIEW_OF(MapEffectProc, ProcStartBlocking(SongScript, PARENT)), (sptr)CALLBACK, (const char *)EID_EARTHBLS);
}

// a chant, which lets others act again
void ChantEffectOpen(void *PARENT, void *CALLBACK) {
  MapEffectInit(PROC_VIEW_OF(MapEffectProc, ProcStartBlocking(SongScript, PARENT)), (sptr)CALLBACK, (const char *)EID_SONG);
}

// the steps of E_SongFX, backwards
void SongEffectApply(void *PROC) {
  u8 FLAGS;

  if (((MapEffectProc *)PROC)->W.CALLBACK != NULL) {
    FLAGS = ((MapEffectProc *)PROC)->W.FLAGS;
    if (!(FLAGS & MAP_EFFECT_APPLIED)) {
      ((MapEffectProc *)PROC)->W.FLAGS = (u8)(FLAGS | MAP_EFFECT_APPLIED);
      ((MapEffectProc *)PROC)->W.CALLBACK(PROC);
    }
  }
}

void SongEffectShow(void *PROC) {
  sptr EFFECT;

  EFFECT = (sptr)MuEffectStart(((MapEffectProc *)PROC)->W.NAME, (sptr)PROC);
  MuEffectSetDefender((void *)EFFECT, (void *)*((MapEffectProc *)PROC)->W.ATTACKER);
  MuEffectPlaceAtUnits((void *)EFFECT);
}

// the singer turns to the middle of all who hear it
void SongEffectInit(MapEffectProc *PROC) {
  f32 X;
  f32 Y;
  s32 i;
  Unit802BB9C4 *UNIT;

  Y = X = 0.0f;
  for (i = 0; i < lbl_802F99C0.count; i++) {
    UNIT = KouhoGetUnit(KouhoListGet(&lbl_802F99C0, i));
    X += UNIT->X;
    Y += UNIT->Y;
  }
  X /= lbl_802F99C0.count;
  Y /= lbl_802F99C0.count;
  MuRotationOpen(PROC->W.ATTACKER_UNIT, 16, (sptr)PROC, UnitGetAngleToPoint(PROC->W.ATTACKER_UNIT, 0.5f + X, 0.5f + Y));
  MuEffectPreload((char *)&PROC->W.NAME[0]);
}

// the staves that don't change the hp, E_RodFlashFX: ward, hammerne, sleep, silence and restore
void WardEffectOpen(sptr PARENT, s32 CALLBACK) {
  MapEffectInit(PROC_VIEW_OF(MapEffectProc, ProcStartBlocking(StaffFlashScript, (void *)PARENT)), CALLBACK, 0);
}

void HammerneEffectOpen(sptr PARENT, s32 CALLBACK) {
  MapEffectInit(PROC_VIEW_OF(MapEffectProc, ProcStartBlocking(StaffFlashScript, (void *)PARENT)), CALLBACK, 0);
}

void SleepEffectOpen(sptr PARENT, s32 CALLBACK) {
  MapEffectInit(PROC_VIEW_OF(MapEffectProc, ProcStartBlocking(StaffFlashScript, (void *)PARENT)), CALLBACK, 0);
}

void SilenceEffectOpen(sptr PARENT, s32 CALLBACK) {
  MapEffectInit(PROC_VIEW_OF(MapEffectProc, ProcStartBlocking(StaffFlashScript, (void *)PARENT)), CALLBACK, 0);
}

void RestoreEffectOpen(sptr PARENT, sptr CALLBACK) {
  MapEffectInit(PROC_VIEW_OF(MapEffectProc, ProcStartBlocking(StaffFlashScript, (void *)PARENT)), CALLBACK, 0);
}

// the staves for all units near the user, E_ReserveFX: fortify and ashera staff
void FortifyEffectOpen(sptr PARENT, sptr CALLBACK) {
  MapEffectInit(PROC_VIEW_OF(MapEffectProc, ProcStartBlocking(FortifyScript, (void *)PARENT)), CALLBACK, 0);
}

// starts the effect between the two units
#define SHOW_EFFECT(PROC, EFFECT, UPDATE) \
  EFFECT = MuEffectStart(((MapEffectProc *)PROC)->W.NAME, (sptr)PROC); \
  if (EFFECT != NULL) { \
    if (((MapEffectProc *)PROC)->W.ATTACKER != NULL) { \
      MuEffectSetAttacker(EFFECT, (sptr)*((MapEffectProc *)PROC)->W.ATTACKER); \
    } \
    if (((MapEffectProc *)PROC)->W.DEFENDER != NULL) { \
      MuEffectSetDefender(EFFECT, (void *)*((MapEffectProc *)PROC)->W.DEFENDER); \
    } \
    MuEffectPlaceAtUnits(EFFECT); \
    ((MuEffectProc *)EFFECT)->W.DATA->ON_UPDATE = UPDATE; \
    MuEffectSetPointer(EFFECT, 0, PROC); \
    ((MuEffectProc *)EFFECT)->W.DATA->FLAGS |= 0x400; \
  }

void FortifyEffectShow(u8 *PROC) {
  extern s32 FortifyEffectUpdate(void *EFFECT);
  void *EFFECT;

  SHOW_EFFECT(PROC, EFFECT, FortifyEffectUpdate)
}

// the staves that heal, E_RodRecoverFX: physic, recover, mend and heal
void PhysicEffectOpen(sptr PARENT, s32 CALLBACK) {
  MapEffectInit(PROC_VIEW_OF(MapEffectProc, ProcStartBlocking(StaffHealScript, (void *)PARENT)), CALLBACK, 0);
}

void RecoverEffectOpen(sptr PARENT, s32 CALLBACK) {
  MapEffectInit(PROC_VIEW_OF(MapEffectProc, ProcStartBlocking(StaffHealScript, (void *)PARENT)), CALLBACK, 0);
}

void MendEffectOpen(sptr PARENT, s32 CALLBACK) {
  MapEffectInit(PROC_VIEW_OF(MapEffectProc, ProcStartBlocking(StaffHealScript, (void *)PARENT)), CALLBACK, 0);
}

void HealEffectOpen(sptr PARENT, s32 CALLBACK) {
  MapEffectInit(PROC_VIEW_OF(MapEffectProc, ProcStartBlocking(StaffHealScript, (void *)PARENT)), CALLBACK, 0);
}

void StaffFlashEffectShow(u8 *PROC) {
  extern s32 FlashEffectUpdate(void *EFFECT);
  void *EFFECT;

  SHOW_EFFECT(PROC, EFFECT, FlashEffectUpdate)
}

void StaffHealEffectShow(u8 *PROC) {
  extern s32 HealEffectUpdate(void *EFFECT);
  void *EFFECT;

  SHOW_EFFECT(PROC, EFFECT, HealEffectUpdate)
}

// the staff torch
void TorchStaffEffectOpen(void *PARENT, s32 CALLBACK) {
  MapEffectInit(PROC_VIEW_OF(MapEffectProc, ProcStartBlocking(TorchStaffScript, (void *)PARENT)), CALLBACK, 0);
}

// the item torch
void TorchEffectOpen(sptr PARENT, s32 CALLBACK) {
  MapEffectInit(PROC_VIEW_OF(MapEffectProc, ProcStartBlocking(TorchScript, (void *)PARENT)), CALLBACK, 0);
}

void TorchEffectShow(void *PROC) {
  extern s32 TorchEffectUpdate(void *EFFECT);
  void *EFFECT;

  SHOW_EFFECT(PROC, EFFECT, TorchEffectUpdate)
}

// the elixir and the vulnerary, E_ItemRecoverFX
void ElixirEffectOpen(void *PARENT, s32 CALLBACK) {
  MapEffectInit(PROC_VIEW_OF(MapEffectProc, ProcStartBlocking(ItemHealScript, (void *)PARENT)), CALLBACK, 0);
}

void VulneraryEffectOpen(void *PARENT, s32 CALLBACK) {
  MapEffectInit(PROC_VIEW_OF(MapEffectProc, ProcStartBlocking(ItemHealScript, (void *)PARENT)), CALLBACK, 0);
}

// pure water and the antitoxin, E_ItemFlashFX
void PureWaterEffectOpen(sptr PARENT, s32 CALLBACK) {
  MapEffectInit(PROC_VIEW_OF(MapEffectProc, ProcStartBlocking(ItemFlashScript, (void *)PARENT)), CALLBACK, 0);
}

void AntitoxinEffectOpen(void *PARENT, s32 CALLBACK) {
  MapEffectInit(PROC_VIEW_OF(MapEffectProc, ProcStartBlocking(ItemFlashScript, (void *)PARENT)), CALLBACK, 0);
}

void ItemHealEffectShow(void *PROC) {
  extern s32 HealEffectUpdate(void *EFFECT);
  void *EFFECT;

  SHOW_EFFECT(PROC, EFFECT, HealEffectUpdate)
}

void ItemFlashEffectShow(void *PROC) {
  extern s32 FlashEffectUpdate(void *EFFECT);
  void *EFFECT;

  SHOW_EFFECT(PROC, EFFECT, FlashEffectUpdate)
}

// what the effects do on every tick. this one is for E_ReserveFX, which shows nothing else
s32 FortifyEffectUpdate(void *EFFECT) {
  MuEffectData *DATA = ((MuEffectProc *)EFFECT)->W.DATA;
  void *MODEL = DATA->MODEL;
  MapEffectProc *PROC = (MapEffectProc *)DATA->ARGS[0].POINTER;
  if (MODEL != NULL && ActorHasMark(MODEL, EFFECT_HITS) && PROC->W.CALLBACK != NULL && !(PROC->W.FLAGS & MAP_EFFECT_APPLIED)) {
    PROC->W.FLAGS |= MAP_EFFECT_APPLIED;
    PROC->W.CALLBACK(PROC);
  }
  return 0;
}

// a torch: the user sees further from now on
s32 TorchEffectUpdate(void *EFFECT) {
  u8 FLAGS;
  void *PROC;
  void *MODEL;
  void *DATA;
  Unit802BB9C4 *UNIT;

  DATA = ((MuEffectProc *)EFFECT)->W.DATA;
  MODEL = ((MuEffectData *)DATA)->MODEL;
  PROC = ((MuEffectData *)DATA)->ARGS[0].POINTER;
  if ((MODEL != NULL) && (ActorHasMark(MODEL, EFFECT_HITS) != 0)) {
    UNIT = ((MapEffectProc *)PROC)->W.ATTACKER_UNIT;
    if (UNIT != NULL) {
      UNIT->ST.TORCH = 4;
      MapUpdateUnits(&lbl_802D49F8);
      MapSightChange((Proc802B0BB8 *)PROC);
    }
    if (((MapEffectProc *)PROC)->W.CALLBACK != NULL) {
      FLAGS = ((MapEffectProc *)PROC)->W.FLAGS;
      if (!(FLAGS & MAP_EFFECT_APPLIED)) {
        ((MapEffectProc *)PROC)->W.FLAGS = (u8)(FLAGS | MAP_EFFECT_APPLIED);
        ((MapEffectProc *)PROC)->W.CALLBACK(PROC);
      }
    }
  }
  MuEffectRunMarks(EFFECT);
  return 0;
}

// a staff or an item that doesn't change the hp. a staff can miss
s32 FlashEffectUpdate(void *EFFECT) {
  void *MODEL;
  MapEffectProc *PROC;
  Battle8033AEACSide *SIDE;
  u8 FLAGS;

  PROC = (MapEffectProc *)((MuEffectProc *)EFFECT)->W.DATA->ARGS[0].POINTER;
  MODEL = (void *)((MuEffectProc *)EFFECT)->W.DATA->MODEL;
  if (!(PROC->W.FLAGS & MAP_EFFECT_AT_TARGET)) {
    if (ActorFindMark(MODEL, EFFECT_FLIES) < 0) {
      go_to_target(PROC);
    }
    PROC->W.FLAGS |= MAP_EFFECT_AT_TARGET;
  }
  if (MODEL != NULL && ActorHasMark(MODEL, EFFECT_HITS)) {
    if ((u8)BattleHasMiss()) {
      MissIconOpen((sptr)PROC->W.DEFENDER, (sptr)PROC);
      SFXPlayAtVec(SFX_MISS, FighterGetPlace(PROC->W.DEFENDER_ENTRY), 100);
    } else {
      SIDE = *PROC->W.DEFENDER;
      MuFlashOpen((sptr)(SIDE != NULL ? SIDE->original : NULL), UNIT_TINT_HIT, 32, (uptr)PROC);
    }
    if (PROC->W.CALLBACK != NULL) {
      FLAGS = PROC->W.FLAGS;
      if (!(FLAGS & MAP_EFFECT_APPLIED)) {
        PROC->W.FLAGS = FLAGS | MAP_EFFECT_APPLIED;
        PROC->W.CALLBACK(PROC);
      }
    }
  }
  if (ActorHasMark(MODEL, EFFECT_FLIES)) {
    MuEffectFly(EFFECT);
    go_to_target(PROC);
  }
  MuEffectRunMarks(EFFECT);
  return 0;
}

// a staff or an item that heals
s32 HealEffectUpdate(void *EFFECT) {
  void *MODEL;
  s32 CHANGE;
  Battle8033AEACSide *SIDE;
  MapEffectProc *PROC;
  u8 FLAGS;

  PROC = (MapEffectProc *)((MuEffectProc *)EFFECT)->W.DATA->ARGS[0].POINTER;
  MODEL = (void *)((MuEffectProc *)EFFECT)->W.DATA->MODEL;
  if (!(PROC->W.FLAGS & MAP_EFFECT_AT_TARGET)) {
    if (ActorFindMark(MODEL, EFFECT_FLIES) < 0) {
      go_to_target(PROC);
    }
    PROC->W.FLAGS |= MAP_EFFECT_AT_TARGET;
  }
  if (ActorHasMark(MODEL, EFFECT_HITS)) {
    CHANGE = (s32)PROC->W.DEFENDER_ENTRY->HP_CHANGE;
    OnBtGainOpen(PROC->W.DEFENDER_ENTRY, CHANGE, PROC);
    DamageIconOpen(PROC->W.DEFENDER_ENTRY, CHANGE, PROC);
    SIDE = PROC->W.DEFENDER_ENTRY->SIDE;
    MuFlashOpen((sptr)(SIDE != NULL ? SIDE->original : NULL), UNIT_TINT_HIT, 32, (uptr)PROC);
    if (PROC->W.CALLBACK != NULL) {
      FLAGS = PROC->W.FLAGS;
      if (!(FLAGS & MAP_EFFECT_APPLIED)) {
        PROC->W.FLAGS = FLAGS | MAP_EFFECT_APPLIED;
        PROC->W.CALLBACK(PROC);
      }
    }
  }
  if (ActorHasMark(MODEL, EFFECT_FLIES)) {
    MuEffectFly(EFFECT);
    go_to_target(PROC);
  }
  MuEffectRunMarks(EFFECT);
  return 0;
}

// steps that several scripts share, from here on. the window with the hp of the target
void MapEffectOpenHpWindow(void *PROC) {
  OnBtWindowOpen((sptr)((MapEffectProc *)PROC)->W.DEFENDER, 0, PROC, 3);
}

// the two units turn to each other
void MapEffectTurnUnits(void *PROC) {
  void *USER = FighterGetUnit(0);
  void *TARGET = FighterGetUnit(1);
  if (USER && TARGET) {
    MuRotationToUnit((void *)USER, (void *)TARGET, 16, (void *)(PROC));
    MuRotationToUnit((void *)TARGET, (void *)USER, 16, (void *)(PROC));
  }
}

#pragma push
#pragma opt_common_subs off
// loads the effect, without a name the one of the item
void MapEffectLoad(u8 *PROC) {
  char *ID;
  if ((s8)((MapEffectProc *)PROC)->W.NAME[0] == 0) {
    ID = MuEffectNameForItem(*((MapEffectProc *)PROC)->W.ATTACKER, 0);
    strcpy(((MapEffectProc *)PROC)->W.NAME, ID);
  }
  MuEffectPreload(((MapEffectProc *)PROC)->W.NAME);
}
#pragma pop

// the target dies or stands up again
void MapEffectEndTarget(void *PROC) {
  sptr DYING;
  sptr ALIVE;
  Battle8033AEACSide *SIDE;
  Battle8033AEACSide *OTHER;

  if (FighterDies(((MapEffectProc *)PROC)->W.DEFENDER) != 0) {
    SIDE = *((MapEffectProc *)PROC)->W.DEFENDER;
    if (SIDE != NULL) {
      DYING = (sptr)SIDE->original;
    } else {
      DYING = 0;
    }
    MuDeadOpen(DYING, (sptr)PROC);
    return;
  }
  OTHER = *((MapEffectProc *)PROC)->W.DEFENDER;
  if (OTHER != NULL) {
    ALIVE = (sptr)OTHER->original;
  } else {
    ALIVE = 0;
  }
  MuBlendOpen((void *)ALIVE, UNIT_ANIM_WAIT, 24, 0);
}

// the end of each script. CALLBACK runs here when the script ends before the effect hits
void MapEffectKill(MapEffectProc *PROC) {
  if (PROC->W.ATTACKER_UNIT) UnitSetLight((sptr)PROC->W.ATTACKER_UNIT, 0, 0);
  if (PROC->W.DEFENDER_UNIT) UnitSetLight((sptr)PROC->W.DEFENDER_UNIT, 0, 0);
  MuEffectsEnd();
  if (PROC->W.CALLBACK && !(PROC->W.FLAGS & MAP_EFFECT_APPLIED)) {
    PROC->W.FLAGS |= MAP_EFFECT_APPLIED;
    PROC->W.CALLBACK(PROC);
  }
}

// the unit that uses a staff, the script E_MuRod. this asks whether it still does, and ends it when no effect is left
s32 StaffPoseEndWhenDone(void) {
  void *ROD = ProcFind(StaffPoseScript);
  if (ROD != NULL && !MuEffectsAreRunning(ROD)) {
    ProcEnd(ROD);
    return 0;
  }
  return 1;
}

// whether the staff works already
u8 StaffPoseIsReady(void) {
  void *ROD = ProcFind(StaffPoseScript);
  if (ROD != NULL) {
    return ((MuRodProc *)ROD)->W.STATE;
  }
  return 1;
}

// a step of the scripts for staves and songs
void StaffPoseOpen(void *PROC) {
  void *ROD;
  Battle8033AEACSide *SIDE;

  ROD = ProcStart(StaffPoseScript, PROC);
  SIDE = *((MapEffectProc *)PROC)->W.ATTACKER;
  ((MuRodProc *)ROD)->W.UNIT = SIDE != NULL ? (Unit802BB9C4 *)SIDE->original : NULL;
  ((MuRodProc *)ROD)->W.STATE = 0;
  ((MuRodProc *)ROD)->W.FLAG_CLEARED = 0;
}

// the steps of E_MuRod, backwards. the unit's animation doesn't pause or go round any more
void StaffPoseRelease(void *PROC) {
  Unit802BB9C4 *UNIT;

  if ((u8)((MuRodProc *)PROC)->W.FLAG_CLEARED == 0) {
    UNIT = ((MuRodProc *)PROC)->W.UNIT;
    UNIT->SPR.FLAGS = (s32)(UNIT->SPR.FLAGS & ~(NODE_PAUSED | NODE_REPEATS_PART));
    ((MuRodProc *)PROC)->W.FLAG_CLEARED = 1U;
  }
}

// holds the unit's pose from the moment the staff works
void StaffPoseHold(MuRodProc *PROC) {
  u32 *FLAGS = &PROC->W.UNIT->SPR.FLAGS;
  if (PROC->W.STATE == 0) {
    if (ActorHasMark(FLAGS, MOTION_KEY_RELEASE)) {
      *FLAGS |= NODE_REPEATS_PART;
      PROC->W.STATE = 1;
    }
    if (UnitAnimIsOver(PROC->W.UNIT)) {
      ConsoleSetHidden(0);
      PROC->W.STATE = 1;
    }
  } else if (UnitAnimIsOver(PROC->W.UNIT)) {
    ProcWake(PROC_OF(PROC));
  }
  if (PROC->W.STATE == 1 && ActorHasMark(FLAGS, 8)) {
    *FLAGS |= NODE_PAUSED;
  }
}

void StaffPoseBegin(void *PROC) {
  MuBlendOpen((void *)((MuRodProc *)PROC)->W.UNIT, UNIT_ANIM_STAFF, 16, 0);
  MuTransferOpen((void *)((MuRodProc *)PROC)->W.UNIT, UNIT_ANIM_WAIT, 16, 0);
  MuFlagOpen(((MuRodProc *)PROC)->W.UNIT, PROC);
}

void StaffPoseShowUser(void *PROC) {
  V8028E0F4 *CAMERA = MapCameraGet();
  CAMERA->WEIGHT = SLOW_CAMERA;
  UnitPutCursorOn(((MuRodProc *)PROC)->W.UNIT, 0);
}
