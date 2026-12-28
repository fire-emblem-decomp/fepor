#include "game/byte_pointer_vtbl.h"
#include "game/battle/battle_effect_count.h"
#include "m2c/m2c_prelude.h"
#include "game/widget_and_panel_vtbl.h"
#include "game/game_new.h"
#include "game/model/anim_file.h"
#ifndef __MWERKS__
#include "game/battle/battle_effect_record.h"
#include "game/widget/layout_record.h"
#include "game/battle/battle_weapon_record.h"
#endif
#include "game/system/proc_commands.h"
#include "game/proto/battle_functions.h"
#include "game/proto/tex_db.h"
#include "game/model/node_names.h"
#include "game/battle/battle_params.h"
#include "game/proto/layout.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_lbl_80280CA0(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "Effect";
  P[5] = "effect";
  P[6] = "string constructor: n > max_size\012";
  P[7] = "Memory allocation failure";
}

// the parts of an effect that its scene widget has, and the layout both belong to
#ifdef __MWERKS__
#define EFFECT_SCENE(UNIT) (&(UNIT)->SCENE)
#define EFFECT_LAYOUT(UNIT) ((UNIT)->SCENE.WIDGET.RES)
#else
#define EFFECT_SCENE(UNIT) (UNIT)
#define EFFECT_LAYOUT(UNIT) ((UNIT)->RES)
#endif

PORT_C_BEGIN
void MuEffectFadeOut(void *PROC);
void *MuEffectFind(u16 ID);
PORT_C_END

/* tu file BattleEffectUpdate */
#pragma push
#pragma cplusplus on
#include "game/proto/layout.h"
// parsed as c++ from here on, so that a place is copied as three floats
#include "game/vec3.h"
#include "game/model/node.h"
#include "game/map/mu_effect_work.h"
#include "game/battle/battle_effect_record.h"
#include "game/battle/battle_weapon_record.h"
#include "game/proto/battle_effect.h"

#ifdef __MWERKS__
// the virtual functions of the scene widget that an effect uses
struct EffectWidget {
  u8 pad[0x40];
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
  virtual void v4(); virtual void v5();
  virtual void move_on(void *DATA);
  virtual void set_position(f32 X, f32 Y, f32 Z);
  virtual void v8();
  virtual void set_rotation(f32 X, f32 Y, f32 Z);
  virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
  virtual void move_to(const SceneVec3 *TARGET, s32 TICKS);
};
#define WIDGET_MOVE_ON(UNIT, DATA) ((EffectWidget *)(UNIT))->move_on(DATA)
#define WIDGET_MOVE_TO(UNIT, TARGET, TICKS) ((EffectWidget *)(UNIT))->move_to(TARGET, TICKS)
#define WIDGET_SET_POSITION(UNIT, X, Y, Z) ((EffectWidget *)(UNIT))->set_position(X, Y, Z)
#define WIDGET_SET_ROTATION(UNIT, X, Y, Z) ((EffectWidget *)(UNIT))->set_rotation(X, Y, Z)
#else
#define WIDGET_MOVE_ON(UNIT, DATA) (UNIT)->v6(DATA)
#define WIDGET_MOVE_TO(UNIT, TARGET, TICKS) (UNIT)->v15(TARGET, TICKS)
#define WIDGET_SET_POSITION(UNIT, X, Y, Z) (UNIT)->v7(X, Y, Z)
#define WIDGET_SET_ROTATION(UNIT, X, Y, Z) (UNIT)->v9(X, Y, Z)
#endif

static inline void move_to(EffectUnit8015295C *UNIT, SceneVec3 TARGET, s32 TICKS) {
  WIDGET_MOVE_TO(UNIT, &TARGET, TICKS);
}

extern "C" {
u8 ActorHasMark(GNode *NODE, u16 MARK);
s32 ActorFindMark(GNode *NODE, s32 MARK);
s32 ActorFindMarkAfter(u8 *NODE, s32 AFTER, u16 MARK);
void MuEffectSetPosition(void *PROC, f32 X, f32 Y, f32 Z);

// a spell that drains hp jumps from the target to its other place, the caster, and flies back from there
static inline void update_effect(MuEffectProc *EFFECT, MuEffectData *DATA) {
  SceneVec3 PLACE;
  EffectUnit8015295C *UNIT;
  GNode *MODEL;
  s32 ARRIVES;

  PLACE.z = (0.0f);
  PLACE.y = (0.0f);
  PLACE.x = (0.0f);
  UNIT = (EffectUnit8015295C *)DATA->ARGS[0].POINTER;
  MODEL = DATA->MODEL;
#ifndef __MWERKS__
  if (UNIT == NULL) return;
#endif
  WIDGET_MOVE_ON(UNIT, DATA);
  if (MODEL != NULL && ActorHasMark(MODEL, EFFECT_KEY_DRAIN_START)) {
    PLACE = EFFECT_SCENE(UNIT)->POSITION;
    EFFECT_SCENE(UNIT)->POSITION.x = UNIT->SAVED_POSITION.x;
    EFFECT_SCENE(UNIT)->POSITION.y = (0.0f);
    EFFECT_SCENE(UNIT)->POSITION.z = UNIT->SAVED_POSITION.z;
    UNIT->SAVED_POSITION = PLACE;
  }
  if (MODEL != NULL && ActorHasMark(MODEL, EFFECT_KEY_DRAIN_END)) {
    ARRIVES = ActorFindMarkAfter((u8 *)MODEL, MODEL->FRAME, EFFECT_KEY_DRAIN_ARRIVES);
    if (ARRIVES > 0) {
      s32 TICKS = (f32)ARRIVES - MODEL->FRAME;
      PLACE.x = UNIT->SAVED_POSITION.x;
      PLACE.y = (0.0f);
      PLACE.z = UNIT->SAVED_POSITION.z;
      move_to(UNIT, PLACE, TICKS);
    }
  }
  MuEffectSetPosition(EFFECT, EFFECT_SCENE(UNIT)->POSITION.x, EFFECT_SCENE(UNIT)->POSITION.y, EFFECT_SCENE(UNIT)->POSITION.z);
  EFFECT->W.DATA->SCALE = EFFECT_SCENE(UNIT)->SCALE.x;
  EFFECT->W.DATA->ROT[0] = EFFECT_SCENE(UNIT)->ROTATION.x;
  EFFECT->W.DATA->ROT[1] = EFFECT_SCENE(UNIT)->ROTATION.y;
}
}

#pragma force_active off
extern "C" {
#pragma push
#pragma force_active on
// a tick of an effect in a battle: its widget moves on, and the effect gets its place, size and angles
s32 BattleEffectUpdate(void *PROC) {
  MuEffectProc *EFFECT = (MuEffectProc *)PROC;
  MuEffectData *DATA = EFFECT->W.DATA;
  update_effect(EFFECT, DATA);
  return 0;
}
#pragma pop
}
#pragma pop

/* tu file BattleEffectHasStarted */
#pragma push
#pragma force_active on
// whether its files are there and it has begun
u8 BattleEffectHasStarted(void *UNIT) {
  return ((EffectUnit8015295C *)(UNIT))->STARTED;
}
#pragma pop

/* tu file BattleEffectFadeOut */
#pragma push
#pragma force_active on
// lets it fade out, with its sounds
void BattleEffectFadeOut(void *UNIT) {
  MuEffectProc *EFFECT = ((EffectUnit8015295C *)(UNIT))->EFFECT;
  if (EFFECT != NULL) MuEffectFadeOut(EFFECT);
}
#pragma pop

/* tu file BattleEffectAim */
#pragma push
#ifdef PORT_GAME_SDK
void PSVECNormalize(Vec *, Vec *);
f32 PSVECDotProduct(Vec *, Vec *);
f64 acos(f64);
#endif

// the angle between two directions in degrees
static inline f32 angle_between(Vec *ONE, Vec *OTHER) {
  PSVECNormalize(ONE, ONE);
  PSVECNormalize(OTHER, OTHER);
  return 57.2957802f * (f32)acos(PSVECDotProduct(ONE, OTHER));
}

#pragma force_active on
// tilts it, so that it points from its place to the other one
void BattleEffectAim(EffectUnit8015295C *UNIT) {
  Vec LEVEL, AIM;
  LEVEL.x = UNIT->SAVED_POSITION.x - EFFECT_SCENE(UNIT)->POSITION.x;
  LEVEL.z = LEVEL.y = 0.0f;
  AIM.x = LEVEL.x;
  AIM.y = UNIT->SAVED_POSITION.y - EFFECT_SCENE(UNIT)->POSITION.y;
  AIM.z = UNIT->SAVED_POSITION.z - EFFECT_SCENE(UNIT)->POSITION.z;
  EFFECT_SCENE(UNIT)->ROTATION.x = angle_between(&LEVEL, &AIM);
}
#pragma pop

/* tu file BattleEffectTakesMist */
#pragma push
#pragma force_active on
// the mist of the scene reaches it like everything else
void BattleEffectTakesMist(void *UNIT) {
  MuEffectProc *EFFECT = ((EffectUnit8015295C *)(UNIT))->EFFECT;
  if (EFFECT != NULL) EFFECT->W.DATA->FLAGS |= 2;
}
#pragma pop

/* tu file BattleEffectSetTarget */
#pragma push
#pragma force_active on
// sets its other place, where it aims at
void BattleEffectSetTarget(void *OBJECT, void *PLACE) {
    ((EffectUnit8015295C *)OBJECT)->SAVED_POSITION.x = (f32) ((SceneVec3 *)PLACE)->x;
    ((EffectUnit8015295C *)OBJECT)->SAVED_POSITION.y = (f32) ((SceneVec3 *)PLACE)->y;
    ((EffectUnit8015295C *)OBJECT)->SAVED_POSITION.z = (f32) ((SceneVec3 *)PLACE)->z;
}
#pragma pop

/* tu file BattleEffectPassedMark */
#pragma push
#ifdef __MWERKS__
#define HAS_MARK(MODEL, MARK) (*(s32 (*)(void *, s32))&(*(s32 (*)(void *, s32))&ActorHasMark))(MODEL, MARK)
#else
#define HAS_MARK(MODEL, MARK) ActorHasMark(MODEL, MARK)
#endif

// whether its animation has passed a mark (EffectKey) in this tick. the effect is looked up each time, it may be over
static inline s32 passed_mark(EffectUnit8015295C *UNIT, s32 MARK) {
    MuEffectProc *EFFECT;
    GNode *MODEL;

    UNIT->EFFECT = (MuEffectProc *)MuEffectFind((u16) UNIT->ID);
    EFFECT = UNIT->EFFECT;
    if (EFFECT != NULL) {
        MODEL = EFFECT->W.DATA->MODEL;
        if (MODEL != NULL) {
            return HAS_MARK(MODEL, MARK);
        }
        return 0;
    }
    return 0;
}

#pragma force_active on
s32 BattleEffectPassedMark(void *UNIT, s32 MARK) {
    return passed_mark((EffectUnit8015295C *)UNIT, MARK);
}
#pragma pop

/* tu file BattleEffectFindMark */
#pragma push
#pragma force_active on
// the frame of a mark, -1 for none
s32 BattleEffectFindMark(void *OBJECT, s32 MARK) {
  EffectUnit8015295C *UNIT = (EffectUnit8015295C *)OBJECT;
  GNode *MODEL;
  UNIT->EFFECT = (MuEffectProc *)MuEffectFind(UNIT->ID);
  if (UNIT->EFFECT != NULL) {
    MODEL = UNIT->EFFECT->W.DATA->MODEL;
    if (MODEL != NULL) {
      return ActorFindMark(MODEL, MARK);
    }
    return -1;
  }
  return -1;
}
#pragma pop

/* tu file BattleEffectGetLength */
#pragma push
#pragma force_active on
// how long it is, in ticks
s32 BattleEffectGetLength(void *UNIT) {
  GNode *MODEL;
  Anim8006387C *ANIMATION;
  s32 LENGTH = 0;

#ifndef __MWERKS__
  if (((EffectUnit8015295C *)UNIT)->EFFECT == NULL) return 0;
#endif
  MODEL = ((EffectUnit8015295C *)UNIT)->EFFECT->W.DATA->MODEL;
  if (MODEL != NULL) {
    ANIMATION = (Anim8006387C *)MODEL->ANIMATION;
    if (ANIMATION != NULL) {
      LENGTH = ANIMATION->LAST_FRAME;
    }
  }
  return LENGTH;
}
#pragma pop

/* tu file BattleEffectTick */
#pragma push
#ifdef __MWERKS__
void LayoutShake(void *LAYOUT, s32 AXIS, s32 TICKS, f32 POWER);
#else
PORT_C_ENTRY void LayoutShake(Layout800E8D50 *LAYOUT, s32 AXIS, s32 TICKS, f32 POWER);
#endif
#define QUAKE_TICKS 60
#define QUAKE_GOES_ON (-1)

#pragma force_active on
// a tick of the widget: the marks that shake the cameras
PORT_C_ENTRY void BattleEffectTick(void *UNIT) {
    struct Layout800E8D50 *LAYOUT;

    LAYOUT = (struct Layout800E8D50 *)EFFECT_LAYOUT((EffectUnit8015295C *)UNIT);
    if ((u8) passed_mark((EffectUnit8015295C *)UNIT, EFFECT_KEY_QUAKE) != 0) {
        LayoutShake(LAYOUT, 0, QUAKE_TICKS, lbl_80376528->QUAKE);
    }
    if ((u8) passed_mark((EffectUnit8015295C *)UNIT, EFFECT_KEY_QUAKE_WEAK) != 0) {
        LayoutShake(LAYOUT, 0, QUAKE_TICKS, lbl_80376528->QUAKE_WEAK);
    }
    if ((u8) passed_mark((EffectUnit8015295C *)UNIT, EFFECT_KEY_QUAKE_HARD) != 0) {
        LayoutShake(LAYOUT, 0, QUAKE_TICKS, lbl_80376528->QUAKE_HARD);
    }
    if ((u8) passed_mark((EffectUnit8015295C *)UNIT, EFFECT_KEY_QUAKE_ON) != 0) {
        LayoutShake(LAYOUT, 0, QUAKE_GOES_ON, lbl_80376528->QUAKE);
    }
    if ((u8) passed_mark((EffectUnit8015295C *)UNIT, EFFECT_KEY_QUAKE_WEAK_ON) != 0) {
        LayoutShake(LAYOUT, 0, QUAKE_GOES_ON, lbl_80376528->QUAKE_WEAK);
    }
    if ((u8) passed_mark((EffectUnit8015295C *)UNIT, EFFECT_KEY_QUAKE_HARD_ON) != 0) {
        LayoutShake(LAYOUT, 0, QUAKE_GOES_ON, lbl_80376528->QUAKE_HARD);
    }
    if ((u8) passed_mark((EffectUnit8015295C *)UNIT, EFFECT_KEY_QUAKE_OFF) != 0) {
        LayoutEndShake(LAYOUT, lbl_80376528->QUAKE);
    }
    ((EffectUnit8015295C *)UNIT)->AGE = (s32) (((EffectUnit8015295C *)UNIT)->AGE + 1);
}
#pragma pop

/* tu file BattleEffectDestroy */
#pragma push
PORT_C_BEGIN
#ifdef __MWERKS__
extern u8 lbl_8029DBA8[];
#endif
void *WidgetDestroy(void *UNIT, s16 DELETES);
PORT_C_END
#ifdef __MWERKS__
void __dl__FPv(void *);
#endif

#pragma force_active on
#ifdef __MWERKS__
// the destructor
PORT_C_ENTRY void *BattleEffectDestroy(u8 *UNIT, s16 DELETES) {
  if (UNIT) {
    ((EffectUnit8015295C *)UNIT)->SCENE.WIDGET.VT = VTABLE_ADDRESS8028EBB8(lbl_8029DBA8);
    if (UNIT) {
      ((EffectUnit8015295C *)UNIT)->SCENE.WIDGET.VT = STATIC_VTABLE(SCENE_WIDGET_VTABLE);
      WidgetDestroy(UNIT, 0);
    }
    if (DELETES > 0) {
      __dl__FPv(UNIT);
    }
  }
  return UNIT;
}
#else
PORT_C_ENTRY void *BattleEffectDestroy(u8 *OBJECT, s16 DELETES) {
  EffectUnit8015295C *UNIT = static_cast<EffectUnit8015295C *>(static_cast<void *>(OBJECT));
  if (DELETES > 0) {
    delete UNIT;
  } else if (UNIT != NULL) {
    UNIT->~EffectUnit8015295C();
  }
  return OBJECT;
}
#endif
#pragma pop

/* tu file __ct__4UnitFP3MgrRC3StrRC3Str3Vec3Vecl */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on
#ifdef __MWERKS__
extern "C" {
StrRaw *__ct__3StrFPCcRC5Alloc(StrRaw *TEXT, const char *FROM, void *ALLOCATOR);
void *SceneWidgetCreate(void *WIDGET, sptr LAYOUT, sptr KIND, sptr LABEL, sptr LAYER_LABEL);
void __dt__3StrFv(StrRaw *TEXT, s16 DELETES);
MuEffectProc *MuEffectStart(void *NAME, uptr PRIORITY);
void MuEffectSetPointer(MuEffectProc *EFFECT, s32 INDEX, EffectUnit8015295C *ARGUMENT);

#pragma push
#pragma force_active on
// makes an effect of a battle and the widget that carries it, by the id of the effect (EID_). its place and its angles follow.
// ID is -1 when there is no such effect
EffectUnit8015295C *__ct__4UnitFP3MgrRC3StrRC3Str3Vec3Vecl(EffectUnit8015295C *UNIT, s32 LAYOUT, s32 LABEL, const StrRaw *EFFECT_NAME,
    const Vec *POSITION, const Vec *ROTATION) {
    StrRaw KIND;
    StrRaw LAYER_LABEL;
    u8 ALLOCATOR_1[4];
    u8 ALLOCATOR_2[4];
    MuEffectProc *EFFECT;

    __ct__3StrFPCcRC5Alloc(&KIND, "Effect", ALLOCATOR_1);
    __ct__3StrFPCcRC5Alloc(&LAYER_LABEL, "effect", ALLOCATOR_2);
    SceneWidgetCreate(UNIT, LAYOUT, (sptr)&KIND, LABEL, (sptr)&LAYER_LABEL);
    __dt__3StrFv(&LAYER_LABEL, -1);
    __dt__3StrFv(&KIND, -1);
    UNIT->SCENE.WIDGET.VT = VTABLE_ADDRESS8028EBB8(lbl_8029DBA8);
    UNIT->SAVED_POSITION.z = (0.0f);
    UNIT->SAVED_POSITION.y = (0.0f);
    UNIT->SAVED_POSITION.x = (0.0f);
    UNIT->STARTED = 0;
    EFFECT = MuEffectStart(StrChars(EFFECT_NAME), PROC_PRIORITY_LOW);
    if (EFFECT != NULL) {
        UNIT->ID = ++lbl_80375E58;
        EFFECT->W.DATA->ON_UPDATE = BattleEffectUpdate;
        EFFECT->W.DATA->ON_START = BattleEffectStarted;
        EFFECT->W.DATA->ON_CLOSE = (void (*)(void *))BattleEffectClosed;
        MuEffectSetPointer(EFFECT, 0, UNIT);
        EFFECT->W.DATA->ID = UNIT->ID;
    } else {
        UNIT->ID = -1;
    }
    UNIT->EFFECT = EFFECT;
    UNIT->AGE = 0;
    WIDGET_SET_POSITION(UNIT, POSITION->x, POSITION->y, POSITION->z);
    WIDGET_SET_ROTATION(UNIT, ROTATION->x, ROTATION->y, ROTATION->z);
    return UNIT;
}
#pragma pop
#pragma force_active off
}
#else
PORT_C_BEGIN
Proc802B0BB8 *MuEffectStart(char *NAME, uptr PRIORITY);
PORT_C_END

static void close_effect(void *PROC) {
  BattleEffectClosed(PROC);
}

static StrRaw effect_text(const char *TEXT, u32 SIZE) {
  const StrRaw STRING = {SIZE, SIZE, const_cast<char *>(TEXT)};
  return STRING;
}

EffectUnit8015295C::EffectUnit8015295C(ResIface *SOURCE, const Str &LABEL, const Str &EFFECT_NAME,
    Vec START_POSITION, Vec START_ROTATION, s32)
  : SceneWidget800DC430(SOURCE, effect_text("Effect", 6), effect_text(LABEL.p, LABEL.a), effect_text("effect", 6)),
    ID(-1), EFFECT(NULL), SAVED_POSITION(), AGE(0), STARTED(0), WEAPON(NULL) {
  EFFECT = static_cast<MuEffectProc *>(static_cast<void *>(MuEffectStart(EFFECT_NAME.p, PROC_PRIORITY_LOW)));
  if (EFFECT != NULL) {
    ID = ++lbl_80375E58;
    MuEffectData *DATA = EFFECT->W.DATA;
    DATA->ID = ID;
    DATA->ARGS[0].POINTER = this;
    DATA->ON_UPDATE = BattleEffectUpdate;
    DATA->ON_START = BattleEffectStarted;
    DATA->ON_CLOSE = close_effect;
  }
  v7(START_POSITION.x, START_POSITION.y, START_POSITION.z);
  v9(START_ROTATION.x, START_ROTATION.y, START_ROTATION.z);
}

EffectUnit8015295C::~EffectUnit8015295C() {
  if (WEAPON != NULL) WEAPON->EFFECT = NULL;
  if (EFFECT != NULL && EFFECT->W.DATA->ARGS[0].POINTER == this) {
    MuEffectData *DATA = EFFECT->W.DATA;
    DATA->ON_START = NULL;
    DATA->ON_UPDATE = NULL;
    DATA->ON_CLOSE = NULL;
    DATA->ARGS[0].POINTER = NULL;
  }
}

void EffectUnit8015295C::v0() {
  BattleEffectTick(this);
}
#endif
#pragma pop

#include "game/proto/battle_effect_slots.h"
