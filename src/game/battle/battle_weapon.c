#include "m2c/m2c_prelude.h"
#include "game/proto/list_box_and_window_slots.h"
#include "game/proto/mu_effect.h"
#ifndef __MWERKS__
#ifdef PORT_AURORA
#include <new>
#else
inline void *operator new(PORT_SIZE_T, void *STORAGE) { return STORAGE; }
#endif
#endif

#include "game/proto/scene_actor_functions.h"
#include "game/game_new.h"
#include "game/battle/battle_weapon_record.h"
#include "game/battle/battle_actor_record.h"
#ifndef __MWERKS__
#include "game/widget/tex_db_record.h"
#endif
#include "game/proto/model_functions.h"
#include "game/proto/tex_db.h"
#include "game/proto/sound_manager.h"
#include "game/proto/battle_effect.h"
#include "game/proto/battle_weapon_held.h"
#include "game/battle/battle_params.h"
#include "game/proto/item.h"
#pragma force_active off
extern void * lbl_802A08D8[];
extern void * lbl_802A0908[];
extern void * lbl_802A0938[];
static const f32 lbl_80379250 = 0.0f;
static const f32 lbl_80379254 = -1.0f;
static const f32 lbl_80379258 = -360.0f;
static const f32 lbl_8037925C = 720.0f;
static const f32 lbl_80379260 = 360.0f;
extern const u32 lbl_80379264__raw;
extern const u32 lbl_80379268__raw;
extern const u32 lbl_8037926C__raw;
extern const u32 lbl_80379270__raw;
extern const u32 lbl_80379274__raw;
void BattleWeaponUpdate(void *OBJECT, s32 CONTEXT);
void BattleWeaponPlaceHeld(void *OBJECT);
void BattleWeaponDraw(void *OBJECT);
#ifdef __MWERKS__
u8 *BattleWeaponDestroy(u8 *OBJECT, s16 FLAGS);
#else
PORT_C_ENTRY u8 *BattleWeaponDestroy(u8 *OBJECT, s16 FLAGS);
#endif

/* tu file BattleWeaponAimEffect */
#pragma push
// points the effect of the weapon at its target
void BattleWeaponAimEffect(void *OBJECT) {
  Weapon8019B8E4 *WEAPON = (Weapon8019B8E4 *)OBJECT;
  if (WEAPON->EFFECT != NULL) {
    BattleEffectAim(WEAPON->EFFECT);
  }
}
#pragma pop

/* tu file BattleWeaponSetItem */
#pragma push
// the item the weapon stands for
void BattleWeaponSetItem(void *WEAPON, sptr SLOT) {
  ((Weapon8019B8E4 *)WEAPON)->ITEM = (struct ItemSlot *)SLOT;
}
#pragma pop

/* tu file BattleWeaponKeepInHand */
#pragma push
// next to the target a weapon that can be thrown is used in the hand
void BattleWeaponKeepInHand(void *OBJECT, s32 DISTANCE) {
    Weapon8019B8E4 *WEAPON = (Weapon8019B8E4 *)OBJECT;
    s32 TYPE;

    if (DISTANCE == 1) {
        TYPE = WEAPON->TYPE;
        if (TYPE == WEAPON_TYPE_JAVELIN) {
            WEAPON->TYPE = WEAPON_TYPE_LANCE;
            return;
        }
        if (TYPE == WEAPON_TYPE_HAND_AXE) {
            WEAPON->TYPE = WEAPON_TYPE_AXE;
            return;
        }
        if (TYPE == WEAPON_TYPE_MAGIC_SWORD) {
            WEAPON->TYPE = WEAPON_TYPE_SWORD;
        }
    }
}
#pragma pop

/* tu file BattleWeaponGetStandPoint */
#pragma push
#pragma cplusplus on
#include "game/vec3.h"
#ifdef __MWERKS__
#include "game/battle/battle_actor_record.h"
extern "C" {
void BattleWeaponGetStandPoint(Vec *RESULT, Weapon8019B8E4 *WEAPON);
}
#endif
#pragma pop

/* tu file BattleWeaponHasLanded */
#pragma push
#pragma cplusplus on

struct Vec_8019A994 {
  f32 X, Y, Z;
  Vec_8019A994() {}
  Vec_8019A994(f32 A, f32 B, f32 C) {
    X = A;
    Y = B;
    Z = C;
  }
  void operator=(const Vec_8019A994 &O) {
    X = O.X;
    Y = O.Y;
    Z = O.Z;
  }
};

extern "C" {
#ifdef PORT_GAME_SDK
f32 PSVECDistance(const Vec_8019A994 *, const Vec_8019A994 *);
#endif
}
#ifdef __MWERKS__
extern "C" {
Vec_8019A994 SceneWidgetGetPosition(Weapon8019B8E4 *WEAPON);
}
#else
extern "C" {
void SceneWidgetGetPosition(Vec *out, u8 *p);
}
#endif

#ifdef __MWERKS__
inline f32 way_left(Weapon8019B8E4 *WEAPON) {
  Vec_8019A994 HIT(WEAPON->ACTOR.SCENE.MOVE_TARGET.x, lbl_80379250, lbl_80379250);
  Vec_8019A994 HERE(WEAPON->ACTOR.SCENE.POSITION.x, lbl_80379250, lbl_80379250);
  return PSVECDistance(&HIT, &HERE);
}
extern "C" {
#pragma push
#pragma force_active on
// whether a thrown weapon or an arrow has come close enough to its target to hit it
s32 BattleWeaponHasLanded(Weapon8019B8E4 *WEAPON) {
  if (way_left(WEAPON) < lbl_80376528->SHOOT_DAMAGE_DISTANCE) {
    WEAPON->LANDED = 1;
    *(Vec_8019A994 *)&WEAPON->HIT_AT = SceneWidgetGetPosition(WEAPON);
    return 1;
  }
  return 0;
}
#pragma pop
}
#else
// whether a thrown weapon or an arrow has come close enough to its target to hit it
extern "C" {
PORT_C_ENTRY s32 BattleWeaponHasLanded(Weapon8019B8E4 *WEAPON) {
#ifdef PORT_AURORA
  const Vec TARGET_X = {WEAPON->MOVE_TARGET.x, lbl_80379250, lbl_80379250};
  const Vec HERE_X = {WEAPON->POSITION.x, lbl_80379250, lbl_80379250};
#else
  const Vec_8019A994 TARGET_X(WEAPON->MOVE_TARGET.x, lbl_80379250, lbl_80379250);
  const Vec_8019A994 HERE_X(WEAPON->POSITION.x, lbl_80379250, lbl_80379250);
#endif
  Vec HIT;
  if (PSVECDistance(&TARGET_X, &HERE_X) < lbl_80376528->SHOOT_DAMAGE_DISTANCE) {
    WEAPON->LANDED = 1;
    SceneWidgetGetPosition(&HIT, reinterpret_cast<u8 *>(WEAPON));
    WEAPON->HIT_AT = {HIT.x, HIT.y, HIT.z};
    return 1;
  }
  return 0;
}
}
#endif
#pragma pop

/* tu file BattleWeaponFly */
#pragma push
#include "game/vec3.h"
PORT_C_BEGIN
void SceneWidgetShift(void *SCENE, f32 X, f32 Y, f32 Z);
void WidgetHide(void *WIDGET);
void ActorWidgetFade(void *ACTOR, f32 STEP);
PORT_C_END

#ifdef PORT_GAME_SDK
f64 sin(f64);
#endif
extern char lbl_80284438[];
// the strings of the unit, all in one block
#define WEAPON_SOUND_AXE (lbl_80284438 + 0x54)  // "SFX_BTL_HANDAXE_MOVE1"
#define JOINT_BOW1 (lbl_80284438 + 0x38)        // "ar1"
#define JOINT_BOW2 (lbl_80284438 + 0x4C)        // "ar2"
#define BONE_BOW7 (lbl_80284438 + 0x6A)         // "BW007"
#define BONE_BOW4 (lbl_80284438 + 0x70)         // "BW004"
#define EMPTY_TEXT (lbl_80284438 + 0x7A)
#define KEY_KIND (lbl_80284438 + 0x7B)          // "kind"
#define KEY_MISSILE (lbl_80284438 + 0x80)       // "missile"
#define KEY_EFFECT (lbl_80284438 + 0x88)        // "effectId"
#define KEY_DAMAGE_EFFECT (lbl_80284438 + 0x91) // "damageEffId"

// back in the hand, or gone
static inline void stop_flight(Weapon8019B8E4 *WEAPON) {
  WEAPON->POSITION.x = WEAPON->POSITION.y = WEAPON->POSITION.z = 0.0f;
  WEAPON->ROTATION.x = WEAPON->ROTATION.y = WEAPON->ROTATION.z = 0.0f;
  WEAPON->FLYING = 0;
}

#pragma force_active on
PORT_C_BEGIN
#include "game/widget/scene_widget_slots.h"
PORT_C_ENTRY void SceneWidgetSetPosition(void *SCENE, f32 X, f32 Y, f32 Z);
PORT_C_ENTRY void SceneWidgetSetPositionVector(void *SCENE, void *POSITION);
PORT_C_ENTRY void SceneWidgetSetRotation(void *SCENE, f32 X, f32 Y, f32 Z);
PORT_C_ENTRY void SceneWidgetSetDirection(void *SCENE, f32 X, f32 Y, f32 Z);
PORT_C_ENTRY void SceneWidgetSetScale(void *SCENE, f32 X, f32 Y, f32 Z);
PORT_C_ENTRY void SceneWidgetGetGroundPosition(Vec *RESULT, u8 *OBJECT);
#ifdef __MWERKS__
extern char SceneWidgetMoveTo[];
#else

#endif
extern char SceneWidgetMoveInTicks[];
PORT_C_ENTRY s32 SceneWidgetIsMoving(SceneWidget800DC430 *SCENE);
s32 SceneWidgetGetMoveTicks(void *SCENE);
PORT_C_END
// by BattleWeaponType: the letters of the motion names, and the two joints the trail runs between, "sw1" and "sw2" for
// a sword
PORT_SECTION(".data") void * lbl_802A08D8[12] = {(void *)(lbl_80284438 + 0x8), (void *)(lbl_80284438 + 0xB), (void *)(lbl_80284438 + 0xE), (void *)(lbl_80284438 + 0x11), (void *)(lbl_80284438 + 0x14), (void *)(lbl_80284438 + 0x17), (void *)(lbl_80284438 + 0x1A), (void *)(lbl_80284438 + 0x1D), (void *)(lbl_80284438 + 0x20), (void *)(lbl_80284438 + 0x23), (void *)(lbl_80284438 + 0x26), (void *)(lbl_80284438 + 0x29)};
PORT_SECTION(".data") void * lbl_802A0908[12] = {(void *)(lbl_80284438 + 0x2C), (void *)(lbl_80284438 + 0x30), (void *)(lbl_80284438 + 0x34), (void *)(lbl_80284438 + 0x38), (void *)0x00000000, (void *)(lbl_80284438 + 0x2C), (void *)(lbl_80284438 + 0x30), (void *)(lbl_80284438 + 0x34), (void *)(lbl_80284438 + 0x2C), (void *)(lbl_80284438 + 0x3C), (void *)0x00000000, (void *)0x00000000};
PORT_SECTION(".data") void * lbl_802A0938[12] = {(void *)(lbl_80284438 + 0x40), (void *)(lbl_80284438 + 0x44), (void *)(lbl_80284438 + 0x48), (void *)(lbl_80284438 + 0x4C), (void *)0x00000000, (void *)(lbl_80284438 + 0x40), (void *)(lbl_80284438 + 0x44), (void *)(lbl_80284438 + 0x48), (void *)(lbl_80284438 + 0x40), (void *)(lbl_80284438 + 0x50), (void *)0x00000000, (void *)0x00000000};
#ifdef __MWERKS__
PORT_SECTION(".data") void * lbl_802A0968[21] = {(void *)0x00000000, (void *)0x00000000, (void *)&BattleWeaponUpdate, (void *)&ActorWidgetPlace, (void *)&BattleWeaponPlaceHeld, (void *)&BattleWeaponDraw, (void *)&BattleWeaponDestroy, (void *)&WidgetDrawIfShown, (void *)&SceneWidgetMoveOn, (void *)&SceneWidgetSetPosition, (void *)&SceneWidgetSetPositionVector, (void *)&SceneWidgetSetRotation, (void *)&SceneWidgetSetDirection, (void *)&SceneWidgetSetScale, (void *)&BattleWeaponGetStandPoint, (void *)&SceneWidgetGetGroundPosition, (void *)&SceneWidgetMoveTo, (void *)&SceneWidgetMoveInTicks, (void *)&SceneWidgetIsMoving, (void *)&SceneWidgetGetMoveTicks, (void *)&ActorWidgetAdvance};
#endif
// one tick of its flight
PORT_C_ENTRY void BattleWeaponFly(Weapon8019B8E4 *WEAPON) {
  Vec HERE;
  Vec FROM;

  SceneWidgetShift(WEAPON, WEAPON->VELOCITY.x, WEAPON->VELOCITY.y, WEAPON->VELOCITY.z);
  WEAPON->VELOCITY.x += WEAPON->ACCELERATION.x;
  WEAPON->VELOCITY.y += WEAPON->ACCELERATION.y;
  WEAPON->VELOCITY.z += WEAPON->ACCELERATION.z;
  switch (WEAPON->TYPE) {
  case WEAPON_TYPE_LANCE:
  case WEAPON_TYPE_JAVELIN:
    WEAPON->ROTATION.x += lbl_80376528->SPEAR_ANGLE_SPEED;
    if (WEAPON->POSITION.y < 0.0f) {
      stop_flight(WEAPON);
      WidgetHide(WEAPON);
      ActorWidgetFade(WEAPON, -1.0f);
    }
    break;
  // turns around itself, out and back into the hand
  case WEAPON_TYPE_AXE:
  case WEAPON_TYPE_HAND_AXE:
    WEAPON->POSITION.y = WEAPON->WAVE_HEIGHT * (f32)sin(WEAPON->WAVE.y) + WEAPON->THROWN_FROM.y;
    WEAPON->WAVE.y += WEAPON->WAVE_STEP.y;
    if (WEAPON->WAVE.y < 0.0f) {
      WEAPON->WAVE.y = 0.0f;
    }
    WEAPON->ROTATION.y -= lbl_80376528->AXE_ROTATION_SPEED;
    if (WEAPON->ROTATION.y < -360.0f) {
      WEAPON->ROTATION.y += 720.0f;
      SFXPlayAt(WEAPON_SOUND_AXE, 0x64, WEAPON->POSITION.x, WEAPON->POSITION.y, WEAPON->POSITION.z);
    }
    if (WEAPON->ROTATION.y > 360.0f) {
      WEAPON->ROTATION.y -= 360.0f;
    }
    FROM.x = WEAPON->THROWN_FROM.x;
    FROM.y = 0.0f;
    FROM.z = 0.0f;
    HERE.x = WEAPON->POSITION.x;
    HERE.y = 0.0f;
    HERE.z = 0.0f;
#ifdef PORT_AURORA
    if (PSVECDistance(&FROM, &HERE) < lbl_80376528->AXE_HAND_DISTANCE) {
#else
    if ((*(f32 (*)(Vec *, Vec *))&PSVECDistance)(&FROM, &HERE) < lbl_80376528->AXE_HAND_DISTANCE) {
#endif
      stop_flight(WEAPON);
    }
    break;
  case WEAPON_TYPE_ARROW:
    if (WEAPON->POSITION.y < 0.0f) {
      stop_flight(WEAPON);
      WidgetHide(WEAPON);
    }
    break;
  }
}
#pragma pop

#pragma push
#pragma force_active on
#pragma pop

#pragma push
#pragma force_active on
#pragma pop

#pragma push
#pragma force_active on
#pragma pop

/* tu file BattleWeaponThrow */
#pragma push
#pragma opt_common_subs off
#ifdef __MWERKS__
extern void * lbl_802A0968[];
#endif

#pragma push
#pragma force_active on
#pragma pop

#pragma push
#pragma force_active on
#pragma pop

/* tu file BattleWeaponThrow */
#pragma push
#include "game/mtx.h"
PORT_C_BEGIN
void ActorWidgetLetGo(Actor800E68A4 *OBJECT);
PORT_C_END
#ifdef PORT_GAME_SDK
void PSMTXRotRad(Mtx m, s32 axis, f32 ang);
#endif
PORT_C_ENTRY s32 ActorWidgetFindMark(void *ACTOR, s32 KEY, s32 FROM);
#ifdef PORT_GAME_SDK
void PSMTXMultVec(const Mtx m, const Vec *src, Vec *dst);
#endif

PORT_SECTION(".sdata2") const u32 lbl_80379264__raw = 0x42200000;
PORT_SECTION(".sdata2") const u32 lbl_80379268__raw = 0x3F800000;
PORT_SECTION(".sdata2") const u32 lbl_8037926C__raw = 0x3C8EFA35;
PORT_SECTION(".sdata2") const u32 lbl_80379270__raw = 0x40C00000;
PORT_SECTION(".sdata2") const u32 lbl_80379274__raw = 0xC019999A;
static const u32 lbl_80379278 = 0x3D800000;
static const u32 lbl_8037927C = 0x42B40000;
static const u32 lbl_80379280 = 0x40000000;
static const u32 lbl_80379284 = 0x40C90FDB;
static const u32 lbl_80379288 = 0x42600000;
// the numbers of the flight, the unit keeps them in this order
#define ARROW_DIVE (*(const f32 *)&lbl_80379264__raw)        // 40 degrees
#define ONE (*(const f32 *)&lbl_80379268__raw)
#define DEGREES (*(const f32 *)&lbl_8037926C__raw)           // pi / 180
#define SPEAR_AIM_ABOVE (*(const f32 *)&lbl_80379270__raw)   // 6
#define SPEAR_DROP_MAX (*(const f32 *)&lbl_80379274__raw)    // -2.4
#define SPEAR_DROP_SHARE (*(const f32 *)&lbl_80379278)       // 1 / 16
#define AXE_LYING (*(const f32 *)&lbl_8037927C)              // 90 degrees
#define TWO (*(const f32 *)&lbl_80379280)
#define FULL_WAVE (*(const f32 *)&lbl_80379284)              // 2 pi
#define WAVE_LENGTH (*(const f32 *)&lbl_80379288)            // 56

#pragma force_active on
// leaves the hand for TARGET, along the way the weapon points: F84 is its speed and F90 what each tick adds to it. for
// the mastery of a sniper the arrow points down
PORT_C_ENTRY void BattleWeaponThrow(Weapon8019B8E4 *WEAPON, SceneVec3 *TARGET, s32 STRIKE) {
  Mtx TILT;
  Mtx TURN;
  Vec WAY;
  f32 RISE;
  s32 RELEASE;
  s32 TICKS;

  WEAPON->SAVED_PARENT = WEAPON->HOLDER;
  WEAPON->SAVED_JOINT = WEAPON->HOLDER_JOINT;
  ActorWidgetLetGo((Actor800E68A4 *)WEAPON);
  WEAPON->LANDED = 0;
  WEAPON->MOVE_TARGET.x = TARGET->x;
  WEAPON->MOVE_TARGET.y = TARGET->y;
  WEAPON->MOVE_TARGET.z = TARGET->z;
  if (WEAPON->TYPE == WEAPON_TYPE_ARROW && STRIKE == MOTION_MASTERY) {
    WEAPON->ROTATION.x = ARROW_DIVE;
  }
  WAY.x = lbl_80379250;
  WAY.y = lbl_80379250;
  WAY.z = ONE;
  PSMTXRotRad(TILT, 'X', DEGREES * WEAPON->ROTATION.x);
  PSMTXMultVec(TILT, &WAY, &WAY);
  PSMTXRotRad(TURN, 'Y', DEGREES * WEAPON->ROTATION.y);
  PSMTXMultVec(TURN, &WAY, &WAY);
  WEAPON->VELOCITY.x = WAY.x;
  WEAPON->VELOCITY.y = WAY.y;
  WEAPON->VELOCITY.z = WAY.z;
  WEAPON->ACCELERATION.x = lbl_80379250;
  WEAPON->ACCELERATION.y = lbl_80379250;
  WEAPON->ACCELERATION.z = lbl_80379250;
  switch (WEAPON->TYPE) {
  case WEAPON_TYPE_SWORD:
  case WEAPON_TYPE_KNIFE:
    WEAPON->VELOCITY.x *= lbl_80376528->KNIFE_SPEED;
    WEAPON->VELOCITY.z *= lbl_80376528->KNIFE_SPEED;
    break;
  // falls a little, faster when the target is lower
  case WEAPON_TYPE_LANCE:
  case WEAPON_TYPE_JAVELIN:
    WEAPON->ROTATION.x = lbl_80376528->SPEAR_ANGLE;
    WEAPON->VELOCITY.y = lbl_80376528->SPEAR_FALL_SPEED;
    WEAPON->VELOCITY.x *= lbl_80376528->SPEAR_SPEED;
    WEAPON->VELOCITY.z *= lbl_80376528->SPEAR_SPEED;
    RISE = SPEAR_AIM_ABOVE;
    RISE += WEAPON->MOVE_TARGET.y - WEAPON->POSITION.y;
    if (RISE > lbl_80379250) {
      RISE = lbl_80379250;
    }
    if (RISE < SPEAR_DROP_MAX) {
      RISE = SPEAR_DROP_MAX;
    }
    WEAPON->ACCELERATION.x = lbl_80379250;
    WEAPON->ACCELERATION.y = RISE * SPEAR_DROP_SHARE + lbl_80376528->SPEAR_FALL_ACCELERATION;
    WEAPON->ACCELERATION.z = lbl_80379250;
    break;
  // slows down so that it turns around at the target and is back when the motion catches it
  case WEAPON_TYPE_AXE:
  case WEAPON_TYPE_HAND_AXE:
    RELEASE = ActorWidgetFindMark(WEAPON->SAVED_PARENT, MOTION_KEY_RELEASE, 0);
    TICKS = ActorWidgetFindMark(WEAPON->SAVED_PARENT, MOTION_KEY_TAKE_WEAPON, 0) - RELEASE - 1;
    WEAPON->THROWN_FROM.x = WEAPON->POSITION.x;
    WEAPON->THROWN_FROM.y = WEAPON->POSITION.y;
    WEAPON->THROWN_FROM.z = WEAPON->POSITION.z;
    WEAPON->ROTATION.y = lbl_80379250;
    WEAPON->ROTATION.z = AXE_LYING;
    WEAPON->VELOCITY.x *= lbl_80376528->AXE_SPEED;
    WEAPON->VELOCITY.z *= lbl_80376528->AXE_SPEED;
    WAY.x = lbl_80379250;
    WAY.y = lbl_80379250;
    WAY.z = -(TWO * lbl_80376528->AXE_SPEED / (f32)TICKS);
    PSMTXMultVec(TURN, &WAY, &WAY);
    WEAPON->ACCELERATION.x = WAY.x;
    WEAPON->ACCELERATION.y = WAY.y;
    WEAPON->ACCELERATION.z = lbl_80379250;
    WEAPON->WAVE.x = lbl_80379250;
    WEAPON->WAVE.y = FULL_WAVE;
    WEAPON->WAVE.z = lbl_80379250;
    WEAPON->WAVE_STEP.x = lbl_80379250;
    WEAPON->WAVE_STEP.y = lbl_80376528->AXE_WAVE_SPEED * (WAVE_LENGTH / (f32)TICKS);
    WEAPON->WAVE_STEP.z = lbl_80379250;
    WEAPON->WAVE_HEIGHT = lbl_80379254 * (WEAPON->MOVE_TARGET.y - WEAPON->THROWN_FROM.y);
    break;
  case WEAPON_TYPE_ARROW:
    WEAPON->VELOCITY.x *= lbl_80376528->ARROW_SPEED;
    WEAPON->VELOCITY.y *= lbl_80376528->ARROW_SPEED;
    WEAPON->VELOCITY.z *= lbl_80376528->ARROW_SPEED;
    break;
  }
  WEAPON->FLYING = 1;
}
#pragma pop
#pragma pop

/* tu file BattleWeaponBendBow */
#pragma push
#include "game/model/node.h"

PORT_C_BEGIN
void ActorUpdateMatrices(GNode *NODE);
struct GNode *ActorWidgetGetNode(void *ACTOR);
f32 (*JointUndoOrientation(SkeletonJoint *JOINT, Mtx OUT))[4];
GInfo *ActorGetSkeleton(GNode *NODE);
s32 ActorFindJoint(u8 *NODE, sptr JOINT);
void ShadowFlatten(GNode *SHADOW, GNode *MODEL);
PORT_C_END
#ifdef PORT_GAME_SDK
void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);
void PSMTXCopy(const Mtx src, Mtx dst);
s32 strcmp(const char *, const char *);
#endif

// the number of a bone of the bow, "BW004", or -1
static inline s32 bow_bone(const char *NAME) {
  if (NAME == NULL) {
    return -1;
  }
  if (NAME[0] != 'B') {
    return -1;
  }
  if (NAME[1] != 'W') {
    return -1;
  }
  if (NAME[2] != '0') {
    return -1;
  }
  if (NAME[3] != '0') {
    return -1;
  }
  return NAME[4] - '0';
}

#pragma use_lmw_stmw on
#pragma opt_loop_invariants off
#pragma force_active on
// bends a bow. the model that holds it has bones for it, their matrices go to the bones of the same number in the bow.
// the two ends of its trail hang on two of them
void BattleWeaponBendBow(Weapon8019B8E4 *WEAPON) {
  Mtx PLACE;
  Mtx AT_BONE7;
  Mtx AT_BONE4;
  GNode *BOW;
  s32 COUNT;
  s32 j;
  GNode *HOLDER;
  s32 BOW_COUNT;
  s32 i;
  s32 NUMBER;
  SkeletonJoint *JOINT;
  SkeletonJoint *BOW_JOINT;
  s32 END;

  ActorUpdateMatrices(WEAPON->NODE);
  HOLDER = ActorWidgetGetNode(WEAPON->HOLDER);
  COUNT = HOLDER->SKELETON->COUNT;
  BOW_COUNT = WEAPON->NODE->SKELETON->COUNT;
  JointUndoOrientation(&PORT_PTR(SkeletonJoint, ActorGetSkeleton(HOLDER)->JOINTS)[WEAPON->HOLDER_JOINT], PLACE);
  PSMTXConcat(HOLDER->m10, PLACE, PLACE);
  PSMTXCopy(PLACE, WEAPON->NODE->m10);
  PSMTXCopy(PLACE, WEAPON->SHADOW->m10);
  JOINT = PORT_PTR(SkeletonJoint, HOLDER->SKELETON->JOINTS);
  for (i = 0; i < COUNT; i++, JOINT++) {
    NUMBER = bow_bone(PORT_PTR(char, JOINT->NAME));
    if (NUMBER >= 0) {
      BOW = WEAPON->NODE;
      BOW_JOINT = PORT_PTR(SkeletonJoint, BOW->SKELETON->JOINTS);
      for (j = 0; j < BOW_COUNT; j++, BOW_JOINT++) {
        s32 BOW_NUMBER = bow_bone(PORT_PTR(char, BOW_JOINT->NAME));
        if (BOW_NUMBER >= 0 && BOW_NUMBER == NUMBER) {
          PSMTXConcat(HOLDER->MATRICES[i], BOW_JOINT->INVERSE_BIND, BOW->SKIN_MATRICES[j]);
          if (strcmp(PORT_PTR(char, JOINT->NAME), BONE_BOW7) == 0) {
            END = ActorFindJoint((u8 *)WEAPON->NODE, (sptr)JOINT_BOW1);
            if (END >= 0) {
              PSMTXConcat(HOLDER->MATRICES[i], BOW_JOINT->INVERSE_BIND, AT_BONE7);
              PSMTXConcat(AT_BONE7, WEAPON->NODE->MATRICES[END], WEAPON->NODE->MATRICES[END]);
            }
          }
          if (strcmp(PORT_PTR(char, JOINT->NAME), BONE_BOW4) == 0) {
            END = ActorFindJoint((u8 *)WEAPON->NODE, (sptr)JOINT_BOW2);
            if (END >= 0) {
              PSMTXConcat(HOLDER->MATRICES[i], BOW_JOINT->INVERSE_BIND, AT_BONE4);
              PSMTXConcat(AT_BONE4, WEAPON->NODE->MATRICES[END], WEAPON->NODE->MATRICES[END]);
            }
          }
          break;
        }
      }
    }
  }
  SkinUpdate(WEAPON->NODE);
  ShadowFlatten(WEAPON->SHADOW, WEAPON->NODE);
}
#pragma pop

/* tu file BattleWeaponGetDamageEffect */
#pragma push
#pragma force_active on
// the name of the effect of its blow
#ifdef __MWERKS__
void BattleWeaponGetDamageEffect(StrBytes *RESULT, Weapon8019B8E4 *WEAPON) {
  StrCopy(RESULT, (const StrBytes *)&WEAPON->EFFECT2);
}
#else
PORT_C_ENTRY void BattleWeaponGetDamageEffect(StrRaw *RESULT, const Weapon8019B8E4 *WEAPON) {
  *RESULT = {};
  StrAppend(RESULT, &WEAPON->EFFECT2, 0, -1);
}
#endif
#pragma pop

/* tu file BattleWeaponStartTrail */
#pragma push
PORT_C_BEGIN
void *ActorWidgetStartTrail(void *ACTOR, void *FROM_JOINT, void *TO_JOINT, u8 FADES);
PORT_C_END
#ifdef __MWERKS__
void TrajectSetColor(void *TRAIL, s32 *COLOR);
#else
#include "game/gfx/trail_names.h"
#include "game/gxcolor.h"
PORT_C_ENTRY void TrajectSetColor(Obj__45_80055E14 *, GXColor);
#endif
#pragma force_active on
// starts the trail behind the weapon, in the colour of the item
#ifdef __MWERKS__
PORT_C_ENTRY void BattleWeaponStartTrail(void *OBJECT) {
  Weapon8019B8E4 *WEAPON = (Weapon8019B8E4 *)OBJECT;
  void *TRAIL = ActorWidgetStartTrail(WEAPON, (*(void *(*)[])&lbl_802A0908)[WEAPON->TYPE], (*(void *(*)[])&lbl_802A0938)[WEAPON->TYPE], 1);
  if (WEAPON->ITEM != NULL) {
    s32 COLOR = ItemGetTrailColor(WEAPON->ITEM);
    TrajectSetColor(TRAIL, &COLOR);
  }
}
#else
PORT_C_ENTRY void BattleWeaponStartTrail(void *OBJECT) {
  Weapon8019B8E4 *WEAPON = static_cast<Weapon8019B8E4 *>(OBJECT);
  const s32 TYPE = WEAPON->TYPE;
  void *TRAIL = ActorWidgetStartTrail(WEAPON, lbl_802A0908[TYPE], lbl_802A0938[TYPE], 1);
  if (WEAPON->ITEM != NULL) {
    const s32 COLOR = ItemGetTrailColor(WEAPON->ITEM);
    TrajectSetColor(static_cast<Obj__45_80055E14 *>(TRAIL), port_gxcolor_from_word(COLOR));
  }
}
#endif
#pragma pop

/* tu file BattleWeaponCasterIsFree */
#pragma push
#pragma force_active on
// whether its magic has come to where the caster can move again
PORT_C_ENTRY s32 BattleWeaponCasterIsFree(void *OBJECT) {
  Weapon8019B8E4 *WEAPON = (Weapon8019B8E4 *)OBJECT;
  if (WEAPON->EFFECT != NULL && (u8)BattleEffectPassedMark(WEAPON->EFFECT, EFFECT_KEY_CASTER_FREE)) {
    return 1;
  }
  return 0;
}
#pragma pop

/* tu file BattleWeaponDrainHasEnded */
#pragma push
#pragma force_active on
// whether the drained hp have come to the caster
PORT_C_ENTRY s32 BattleWeaponDrainHasEnded(Weapon8019B8E4 *WEAPON) {
  if (WEAPON->EFFECT != NULL) {
    return BattleEffectPassedMark(WEAPON->EFFECT, EFFECT_KEY_DRAIN_END);
  }
  return 0;
}
#pragma pop

/* tu file BattleWeaponMagicIsDodged */
#pragma push
#pragma force_active on
// whether its magic has come to where the target dodges
PORT_C_ENTRY s32 BattleWeaponMagicIsDodged(Weapon8019B8E4 *WEAPON) {
  if (WEAPON->EFFECT != NULL) {
    return BattleEffectPassedMark(WEAPON->EFFECT, EFFECT_KEY_DODGE);
  }
  return 0;
}
#pragma pop

/* tu file BattleWeaponMagicHits */
#pragma push
#pragma force_active on
// whether its magic has come to where it hits
PORT_C_ENTRY s32 BattleWeaponMagicHits(Weapon8019B8E4 *WEAPON) {
  if (WEAPON->EFFECT != NULL) {
    return BattleEffectPassedMark(WEAPON->EFFECT, EFFECT_KEY_HIT);
  }
  return 0;
}
#pragma pop

/* tu file BattleWeaponGetDrainStart */
#pragma push
#pragma force_active on
// the frame the drained hp leave the target, -1 for a spell that drains none
PORT_C_ENTRY s32 BattleWeaponGetDrainStart(Weapon8019B8E4 *WEAPON) {
  if (WEAPON->EFFECT != NULL) {
    return BattleEffectFindMark(WEAPON->EFFECT, EFFECT_KEY_DRAIN_START);
  }
  return -1;
}
#pragma pop

/* tu file BattleWeaponStartMagic */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on
#include "game/str.h"

#include "game/battle/effect_unit_classes.h"

// sends out its magic, its wave or its breath from POSITION
#ifdef __MWERKS__
#pragma push
#pragma force_active on
extern "C" void BattleWeaponStartMagic(Weapon8019B8E4 *WEAPON, Vec *POSITION, Vec *ROTATION, void *TARGET) {
  WEAPON->EFFECT = (EffectUnit8015295C *)new Unit((Mgr *)WEAPON->ACTOR.FAC, Str((*(char (*)[])&lbl_80284438) + 0x76), *(Str *)&WEAPON->EFFECT1, *POSITION, *ROTATION, 1);
  ((Mgr *)WEAPON->ACTOR.FAC)->v5((Unit *)WEAPON->EFFECT);
  BattleEffectSetTarget(WEAPON->EFFECT, TARGET);
}
#endif
#include "game/proto/str_chars.h"
#ifndef __MWERKS__
#include "game/battle/battle_effect_record.h"
#include "game/widget/res_iface.h"

PORT_C_ENTRY void BattleWeaponStartMagic(Weapon8019B8E4 *WEAPON, const Vec *POSITION, const Vec *ROTATION, Vec *TARGET) {
  ResIface *SOURCE = WEAPON->FAC;
  EffectUnit8015295C *EFFECT = new EffectUnit8015295C(SOURCE, Str((*(char (*)[])&lbl_80284438) + 0x76),
    Str(port_str_data(WEAPON->EFFECT1.data)), *POSITION, *ROTATION, 1);
  if (WEAPON->EFFECT != NULL) WEAPON->EFFECT->WEAPON = NULL;
  WEAPON->EFFECT = EFFECT;
  if (EFFECT != NULL) {
    EFFECT->WEAPON = WEAPON;
    BattleEffectSetTarget(EFFECT, TARGET);
  }
  SOURCE->v5(EFFECT);
}
#endif
#pragma pop
#pragma pop

/* tu file BattleWeaponPreloadEffects */
#pragma push
#pragma opt_common_subs off

#pragma pool_strings on
#include "game/strraw.h"
#ifdef PORT_GAME_SDK
u32 strlen(const char *s);
#endif

/* the pool (lbl_80284438) is shared with the other functions of this file */

static inline s32 cmp(StrRaw *STRING, const char *WORD) { u32 L = strlen(WORD); return StrCompare(STRING, 0, STRING->size, WORD, L); }

#pragma force_active on
// loads its two effects
PORT_C_ENTRY void BattleWeaponPreloadEffects(Weapon8019B8E4 *WEAPON) {
  if (cmp(&WEAPON->EFFECT1, EMPTY_TEXT) != 0) {
    MuEffectPreload(StrChars(&WEAPON->EFFECT1));
  }
  if (cmp(&WEAPON->EFFECT2, EMPTY_TEXT) != 0) {
    MuEffectPreload(StrChars(&WEAPON->EFFECT2));
  }
}
#pragma pop

/* tu file BattleWeaponGetStyle */
#pragma push
#pragma force_active on
s32 BattleWeaponGetStyle(void *WEAPON) {
  return ((Weapon8019B8E4 *)WEAPON)->STYLE;
}
#pragma pop

/* tu file BattleWeaponGetMotionName */
#pragma push
#pragma force_active on
// the two letters its motion names start with, "sw"
#ifdef __MWERKS__
s32 BattleWeaponGetMotionName(void *WEAPON) {
  return (*(s32 (*)[])&lbl_802A08D8)[((Weapon8019B8E4 *)WEAPON)->TYPE];
}
#else
PORT_C_ENTRY char *BattleWeaponGetMotionName(const Weapon8019B8E4 *WEAPON) {
  const s32 TYPE = WEAPON != NULL ? WEAPON->TYPE : 0;
  return (char *)lbl_802A08D8[(u32)TYPE < 12 ? TYPE : 0];
}
#endif
#pragma pop

/* tu file BattleWeaponGetType */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 BattleWeaponGetType(void *WEAPON) {
  return ((Weapon8019B8E4 *)WEAPON)->TYPE;
}
#pragma pop

/* tu file BattleWeaponGetName */
#pragma push
#pragma force_active on
#ifdef __MWERKS__
void BattleWeaponGetName(StrBytes *RESULT, Weapon8019B8E4 *WEAPON) {
  StrCopy(RESULT, (const StrBytes *)&WEAPON->NAME);
}
#else
PORT_C_ENTRY void BattleWeaponGetName(StrRaw *NAME, const Weapon8019B8E4 *WEAPON) {
  const char *TEXT = WEAPON != NULL ? WEAPON->NAME.data : NULL;
  port_str_init(NAME, TEXT != NULL ? TEXT : "");
}
#endif
#pragma pop

#pragma push
#pragma cplusplus on

extern "C" {
#pragma push
#pragma force_active on
#ifdef __MWERKS__
// the slot for the place it stands on: where it hit, where it flies, or where its holder stands
void BattleWeaponGetStandPoint(Vec *RESULT, Weapon8019B8E4 *WEAPON) {
  f32 X;
  f32 Z;

  if (WEAPON->LANDED) {
    X = WEAPON->HIT_AT.x;
    Z = WEAPON->HIT_AT.z;
  } else if (WEAPON->FLYING) {
    X = WEAPON->ACTOR.SCENE.POSITION.x;
    Z = WEAPON->ACTOR.SCENE.POSITION.z;
  } else if (WEAPON->ACTOR.HOLDER != NULL) {
    const Vec &FEET = ((FighterClass<Vec> *)WEAPON->ACTOR.HOLDER)->v12(0);
    X = FEET.x;
    Z = FEET.z;
  } else {
    X = WEAPON->ACTOR.SCENE.POSITION.x;
    Z = WEAPON->ACTOR.SCENE.POSITION.z;
  }
  RESULT->x = X;
  RESULT->y = lbl_80379250;
  RESULT->z = Z;
}
#else
void BattleWeaponGetStandPoint(Vec *RESULT, Weapon8019B8E4 *WEAPON) {
  const SceneVec3 POSITION = WEAPON->v12(0);
  *RESULT = {POSITION.x, POSITION.y, POSITION.z};
}
#endif
#pragma pop
}
#pragma pop

/* tu file BattleWeaponDraw */
#pragma push
#ifdef __MWERKS__
u8 ShadowGetDarkness(void *NODE);
#else
PORT_C_ENTRY u8 ShadowGetDarkness(void);
#endif
#ifdef __MWERKS__
void ActorSetAlpha(void *NODE, u8 ALPHA);
#else
PORT_C_ENTRY void ActorSetAlpha(GNode *NODE, u8 ALPHA);
#endif
PORT_C_BEGIN
void ActorWidgetDraw(u8 *OBJECT);
PORT_C_END

#pragma force_active on
// the draw slot. a bow has its bones from BattleWeaponBendBow, so it is only drawn, with a shadow that fades with it
#ifdef __MWERKS__
void BattleWeaponDraw(void *OBJECT) {
  Weapon8019B8E4 *WEAPON = (Weapon8019B8E4 *)OBJECT;
  Actor800E68A4 *ACTOR = &WEAPON->ACTOR;
#else
void Weapon8019B8E4::v3(void *CONTEXT) {
  Weapon8019B8E4 *WEAPON = this;
  Actor800E68A4 *ACTOR = this;
#endif
  if (WEAPON->TYPE == WEAPON_TYPE_BOW) {
    if (ACTOR->NODE != NULL) ActorAddDraw(ACTOR->NODE);
    if (ACTOR->SHADOW != NULL) {
      u8 ALPHA = ACTOR->NODE->col.a;
#ifdef __MWERKS__
      ActorSetAlpha(ACTOR->SHADOW, ALPHA * ShadowGetDarkness(ACTOR->NODE) / 255);
#else
      ActorSetAlpha(ACTOR->SHADOW, ALPHA * ShadowGetDarkness() / 255);
#endif
      ActorAddDraw(ACTOR->SHADOW);
    }
  } else {
#ifdef __MWERKS__
    ActorWidgetDraw((u8 *)WEAPON);
#else
    Actor800E68A4::v3(CONTEXT);
#endif
  }
}

#ifndef __MWERKS__
void BattleWeaponDraw(void *OBJECT) {
  static_cast<Weapon8019B8E4 *>(OBJECT)->Weapon8019B8E4::v3(NULL);
}
#endif
#pragma pop

/* tu file BattleWeaponPlaceHeld */
#pragma push
#pragma force_active on
// the slot after the update, brings the model to the hand
void BattleWeaponPlaceHeld(void *OBJECT) {
    if ((s32) ((Weapon8019B8E4 *)OBJECT)->TYPE == WEAPON_TYPE_BOW) {
        BattleWeaponBendBow((Weapon8019B8E4 *)OBJECT);
        return;
    }
    ActorWidgetPlaceHeld((Obj__5916 *)OBJECT);
}
#ifndef __MWERKS__
void Weapon8019B8E4::v2() {
  BattleWeaponPlaceHeld(this);
}
#endif
#pragma pop

/* tu file BattleWeaponUpdate */
#pragma push
#ifdef __MWERKS__
M2C_UNK ActorWidgetUpdate(void *OBJECT, s32 CONTEXT);
#else
PORT_C_ENTRY void ActorWidgetUpdate(void *OBJECT);
#endif

#pragma force_active on
// the update slot, moves a weapon that flies
#ifdef __MWERKS__
void BattleWeaponUpdate(void *OBJECT, s32 CONTEXT) {
    if (((Weapon8019B8E4 *)OBJECT)->FLYING != 0) {
        BattleWeaponFly((Weapon8019B8E4 *)OBJECT);
    }
    ActorWidgetUpdate(OBJECT, CONTEXT);
}
#else
void Weapon8019B8E4::v0() {
  if (FLYING != 0) {
    BattleWeaponFly(this);
  }
  Actor800E68A4::v0();
}

void BattleWeaponUpdate(void *OBJECT, s32) {
  static_cast<Weapon8019B8E4 *>(OBJECT)->Weapon8019B8E4::v0();
}
#endif
#pragma pop

/* tu file BattleWeaponDestroy */
#pragma push
void __dt__3StrFv(void *STRING, s32 FLAGS);
PORT_C_BEGIN
u8 *ActorWidgetDestroy(u8 *ACTOR, s32 FLAGS);
PORT_C_END
#ifdef __MWERKS__
void __dl__FPv(void *BLOCK);
#endif

#pragma force_active on
#ifdef __MWERKS__
u8 *BattleWeaponDestroy(u8 *OBJECT, s16 FLAGS) {
  if (OBJECT != NULL) {
    Weapon8019B8E4 *WEAPON = (Weapon8019B8E4 *)OBJECT;
    WEAPON->ACTOR.SCENE.WIDGET.VT = (*(u8 (*)[])&lbl_802A0968);
    __dt__3StrFv(&WEAPON->EFFECT2, -1);
    __dt__3StrFv(&WEAPON->EFFECT1, -1);
    __dt__3StrFv(&WEAPON->NAME, -1);
    ActorWidgetDestroy(OBJECT, 0);
    if (FLAGS > 0) {
      __dl__FPv(OBJECT);
    }
  }
  return OBJECT;
}
#else
PORT_C_ENTRY u8 *BattleWeaponDestroy(u8 *OBJECT, s16 FLAGS) {
  Weapon8019B8E4 *WEAPON = static_cast<Weapon8019B8E4 *>(static_cast<void *>(OBJECT));
  if (FLAGS > 0) {
    delete WEAPON;
  } else if (WEAPON != NULL) {
    WEAPON->~Weapon8019B8E4();
  }
  return OBJECT;
}

SceneVec3 Weapon8019B8E4::v12(u8) {
  SceneVec3 RESULT = POSITION;
  if (LANDED) {
    RESULT = HIT_AT;
  } else if (!FLYING && HOLDER != NULL) {
    RESULT = HOLDER->v12(0);
  }
  RESULT.y = 0.0f;
  return RESULT;
}

Weapon8019B8E4::~Weapon8019B8E4() {
  if (EFFECT != NULL) EFFECT->WEAPON = NULL;
  port_str_destroy(&EFFECT2, -1);
  port_str_destroy(&EFFECT1, -1);
  port_str_destroy(&NAME, -1);
}
#endif
#pragma pop

/* tu file BattleWeaponConstruct */
#pragma push
/* tu file BattleWeaponConstruct */
#pragma push
// the inline copies the RS pointer after strlen, opt_propagation off keeps that copy

#pragma pool_strings on

#ifndef __MWERKS__
#define Str Str_8019A994
#endif
typedef struct { u8 b[0xC]; } Str;
void *ActorWidgetCreate(void *ACTOR, void *LAYOUT, void *DB);
Str *__ct__3StrFPCcRC5Alloc(Str *STRING, const char *TEXT, void *ALLOCATOR);

static inline void assignC(StrRaw *STRING, const char *WORD) { StrAssignChars(STRING, (sptr)WORD, strlen(WORD)); }
static inline s32 cmp__23(StrRaw *TEXT, const char *WORD) { u32 L = strlen(WORD); StrRaw *STRING = TEXT; return StrCompare(STRING, 0, STRING->size, WORD, L); }

#define STR_INIT(s) \
  (s).size = 0; \
  (s).cap = 0; \
  (s).data = 0; \
  (s).cap = 0;

#pragma opt_common_subs off
#pragma opt_propagation off
#pragma force_active on
// the constructor. CONFIG is the "Weapon" row of the weapon's own file
#ifdef __MWERKS__
#define DESTROY_KEY(KEY) (*(void (*)(void *, s32))&__dt__3StrFv)(&(KEY), -1)
Weapon8019B8E4 *BattleWeaponConstruct(Weapon8019B8E4 *OBJECT, void *LAYOUT, void *CONFIG) {
  void *DB;
  Weapon8019B8E4 *WEAPON;
  Str KIND;
  Str MISSILE;
  Str EFFECT;
  Str DAMAGE_EFFECT;
  u8 ALLOCATOR1[4];
  u8 ALLOCATOR2[4];
  u8 ALLOCATOR3[4];
  u8 ALLOCATOR4[4];
  DB = CONFIG;
  WEAPON = OBJECT;
  ActorWidgetCreate(OBJECT, LAYOUT, CONFIG);
  WEAPON->WIDGET.VT = (*(void *(*)[])&lbl_802A0968);
  STR_INIT(WEAPON->NAME)
  STR_INIT(WEAPON->EFFECT1)
  STR_INIT(WEAPON->EFFECT2)
  WEAPON->THROWN_FROM.x = WEAPON->THROWN_FROM.y = WEAPON->THROWN_FROM.z = lbl_80379250;
  WEAPON->HIT_AT.x = WEAPON->HIT_AT.y = WEAPON->HIT_AT.z = lbl_80379250;
  WEAPON->WAVE.x = WEAPON->WAVE.y = WEAPON->WAVE.z = lbl_80379250;
  WEAPON->WAVE_STEP.x = WEAPON->WAVE_STEP.y = WEAPON->WAVE_STEP.z = lbl_80379250;
  StrAssign((StrBytes *)&WEAPON->NAME, (const StrBytes *)&WEAPON->WIDGET.NAME, 0, -1);
  __ct__3StrFPCcRC5Alloc(&KIND, KEY_KIND, ALLOCATOR1);
  WEAPON->TYPE = *(s32 *)TexDbFind((Rec800C9A50 *)DB, (u32 *)&KIND).s;
  DESTROY_KEY(KIND);
  __ct__3StrFPCcRC5Alloc(&MISSILE, KEY_MISSILE, ALLOCATOR2);
  WEAPON->STYLE = *(s32 *)TexDbFind((Rec800C9A50 *)DB, (u32 *)&MISSILE).s;
  DESTROY_KEY(MISSILE);
  __ct__3StrFPCcRC5Alloc(&EFFECT, KEY_EFFECT, ALLOCATOR3);
  assignC(&WEAPON->EFFECT1, TexDbFind((Rec800C9A50 *)DB, (u32 *)&EFFECT).s);
  DESTROY_KEY(EFFECT);
  __ct__3StrFPCcRC5Alloc(&DAMAGE_EFFECT, KEY_DAMAGE_EFFECT, ALLOCATOR4);
  assignC(&WEAPON->EFFECT2, TexDbFind((Rec800C9A50 *)DB, (u32 *)&DAMAGE_EFFECT).s);
  DESTROY_KEY(DAMAGE_EFFECT);
  WEAPON->EFFECT = 0;
  WEAPON->FLYING = 0;
  WEAPON->LANDED = 0;
  WEAPON->ITEM = 0;
  if (cmp__23(&WEAPON->EFFECT1, EMPTY_TEXT) != 0) {
    MuEffectPreload(StrChars(&WEAPON->EFFECT1));
  }
  if (cmp__23(&WEAPON->EFFECT2, EMPTY_TEXT) != 0) {
    MuEffectPreload(StrChars(&WEAPON->EFFECT2));
  }
  return WEAPON;
}
#undef DESTROY_KEY
#else
Weapon8019B8E4::Weapon8019B8E4(ResIface *SOURCE, Rec800C9A50 *DB)
  : Actor800E68A4(SOURCE, DB), NAME(), TYPE(0), STYLE(0), EFFECT1(), EFFECT2(), EFFECT(NULL),
    ITEM(NULL), FLYING(0), LANDED(0), THROWN_FROM(), HIT_AT(), WAVE(), WAVE_STEP(), WAVE_HEIGHT(0.0f), SAVED_PARENT(NULL), SAVED_JOINT(-1) {
  const StrRaw &WIDGET_NAME = Widget800DFFEC::NAME;
  port_str_init(&NAME, WIDGET_NAME.data != NULL ? WIDGET_NAME.data : "");
  TYPE = port_texdb_value(DB, KEY_KIND).i;
  STYLE = port_texdb_value(DB, KEY_MISSILE).i;
  port_str_init(&EFFECT1, port_texdb_value(DB, KEY_EFFECT).s);
  port_str_init(&EFFECT2, port_texdb_value(DB, KEY_DAMAGE_EFFECT).s);
  BattleWeaponPreloadEffects(this);
}

PORT_C_ENTRY Weapon8019B8E4 *BattleWeaponConstruct(Weapon8019B8E4 *WEAPON, ResIface *SOURCE, void *CONFIG) {
  return ::new (WEAPON) Weapon8019B8E4(SOURCE, static_cast<Rec800C9A50 *>(CONFIG));
}
#endif
#pragma pop
#pragma pop

PORT_SECTION(".rodata") char lbl_80284438[432] = {0x2D, 0x00, 0x43, 0x00, 0x42, 0x00, 0x41, 0x00, 0x73, 0x77, 0x00, 0x73, 0x70, 0x00, 0x61, 0x78, 0x00, 0x61, 0x72, 0x00, 0x6D, 0x67, 0x00, 0x6B, 0x6E, 0x00, 0x6A, 0x61, 0x00, 0x68, 0x61, 0x00, 0x6D, 0x73, 0x00, 0x61, 0x77, 0x00, 0x63, 0x72, 0x00, 0x62, 0x72, 0x00, 0x73, 0x77, 0x31, 0x00, 0x73, 0x70, 0x31, 0x00, 0x61, 0x78, 0x31, 0x00, 0x61, 0x72, 0x31, 0x00, 0x65, 0x78, 0x31, 0x00, 0x73, 0x77, 0x32, 0x00, 0x73, 0x70, 0x32, 0x00, 0x61, 0x78, 0x32, 0x00, 0x61, 0x72, 0x32, 0x00, 0x65, 0x78, 0x32, 0x00, 0x53, 0x46, 0x58, 0x5F, 0x42, 0x54, 0x4C, 0x5F, 0x48, 0x41, 0x4E, 0x44, 0x41, 0x58, 0x45, 0x5F, 0x4D, 0x4F, 0x56, 0x45, 0x31, 0x00, 0x42, 0x57, 0x30, 0x30, 0x37, 0x00, 0x42, 0x57, 0x30, 0x30, 0x34, 0x00, 0x65, 0x66, 0x66, 0x00, 0x00, 0x6B, 0x69, 0x6E, 0x64, 0x00, 0x6D, 0x69, 0x73, 0x73, 0x69, 0x6C, 0x65, 0x00, 0x65, 0x66, 0x66, 0x65, 0x63, 0x74, 0x49, 0x64, 0x00, 0x64, 0x61, 0x6D, 0x61, 0x67, 0x65, 0x45, 0x66, 0x66, 0x49, 0x64, 0x00, 0x57, 0x65, 0x61, 0x70, 0x6F, 0x6E, 0x00, 0x77, 0x65, 0x61, 0x70, 0x6F, 0x6E, 0x30, 0x00, 0x64, 0x65, 0x66, 0x61, 0x75, 0x6C, 0x74, 0x00, 0x73, 0x74, 0x72, 0x69, 0x6E, 0x67, 0x20, 0x63, 0x6F, 0x6D, 0x70, 0x61, 0x72, 0x65, 0x3A, 0x20, 0x70, 0x6F, 0x73, 0x20, 0x3E, 0x20, 0x6C, 0x65, 0x6E, 0x0A, 0x00, 0x62, 0x61, 0x73, 0x69, 0x63, 0x5F, 0x73, 0x74, 0x72, 0x69, 0x6E, 0x67, 0x3A, 0x3A, 0x61, 0x73, 0x73, 0x69, 0x67, 0x6E, 0x20, 0x70, 0x6F, 0x73, 0x20, 0x6F, 0x75, 0x74, 0x20, 0x6F, 0x66, 0x20, 0x72, 0x61, 0x6E, 0x67, 0x65, 0x00, 0x73, 0x74, 0x72, 0x69, 0x6E, 0x67, 0x20, 0x63, 0x6F, 0x6E, 0x73, 0x74, 0x72, 0x75, 0x63, 0x74, 0x6F, 0x72, 0x3A, 0x20, 0x6E, 0x20, 0x3E, 0x20, 0x6D, 0x61, 0x78, 0x5F, 0x73, 0x69, 0x7A, 0x65, 0x0A, 0x00, 0x62, 0x61, 0x73, 0x69, 0x63, 0x5F, 0x73, 0x74, 0x72, 0x69, 0x6E, 0x67, 0x3A, 0x3A, 0x6C, 0x65, 0x6E, 0x67, 0x74, 0x68, 0x20, 0x65, 0x72, 0x72, 0x6F, 0x72, 0x2E, 0x20, 0x20, 0x52, 0x65, 0x73, 0x69, 0x7A, 0x69, 0x6E, 0x67, 0x20, 0x6F, 0x75, 0x74, 0x20, 0x6F, 0x66, 0x20, 0x72, 0x61, 0x6E, 0x67, 0x65, 0x0A, 0x00, 0x4D, 0x65, 0x6D, 0x6F, 0x72, 0x79, 0x20, 0x61, 0x6C, 0x6C, 0x6F, 0x63, 0x61, 0x74, 0x69, 0x6F, 0x6E, 0x20, 0x66, 0x61, 0x69, 0x6C, 0x75, 0x72, 0x65, 0x00, 0x62, 0x61, 0x73, 0x69, 0x63, 0x5F, 0x73, 0x74, 0x72, 0x69, 0x6E, 0x67, 0x3A, 0x3A, 0x72, 0x65, 0x70, 0x6C, 0x61, 0x63, 0x65, 0x20, 0x70, 0x6F, 0x73, 0x20, 0x6F, 0x75, 0x74, 0x20, 0x6F, 0x66, 0x20, 0x72, 0x61, 0x6E, 0x67, 0x65, 0x0A, 0x00, 0x62, 0x61, 0x73, 0x69, 0x63, 0x5F, 0x73, 0x74, 0x72, 0x69, 0x6E, 0x67, 0x3A, 0x3A, 0x6C, 0x65, 0x6E, 0x67, 0x74, 0x68, 0x20, 0x65, 0x72, 0x72, 0x6F, 0x72, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
