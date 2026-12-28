#ifndef GAME_BATTLE_ACTOR_RECORD_H
#define GAME_BATTLE_ACTOR_RECORD_H

#include "game/widget/actor_record.h"
#ifndef __MWERKS__
#include "game/battle/battle_weapon_record.h"
#else
struct Weapon8019B8E4;
#endif
#include "game/battle/string_tree.h"

// the strikes BattleActorAttack can play, after the words in the motion names. the ones from MOTION_THROW are the same four
// with a weapon that leaves the hand (BattleActorThrow). a motion the model lacks falls back to a plainer one. BattleActorDamage
// takes the first four for the blow that lands, or MOTION_NONE
typedef enum BattleMotion {
  MOTION_ATTACK,
  MOTION_CRITICAL,
  // the second critical motion, for a blow that kills
  MOTION_FATAL_CRITICAL,
  MOTION_MASTERY,
  MOTION_THROW,
  MOTION_CRITICAL_THROW,
  MOTION_FATAL_CRITICAL_THROW,
  MOTION_MASTERY_THROW,
  MOTION_NONE = 99
} BattleMotion;

// the japanese words the motion names are made of
#define WORD_ATTACK "\215U\214\202"
#define WORD_CRITICAL "\225K\216E"
#define WORD_DAMAGE "\203_\203\201\201[\203W"
#define WORD_DEATH "\216\200\226S"
#define WORD_DODGE "\211\361\224\360"
// the stance between its other motions
#define WORD_GUARD "\215\134\202\246"
#define WORD_MASTERY "\211\234\213`"
#define WORD_RUN "\221\226\202\350"
#define WORD_SIDE_STEP "\220\240\221\253"
#define WORD_THROW "\223\212\202\260"
#define WORD_WAIT "\221\322\213@"

#include "game/model/motion_keys.h"

// GROUND and FOOTSTEPS, the footEffect and footSound of the battle terrain. 1 is sand in the sound, 0 is plain ground
typedef enum BattleGround {
  GROUND_DUST = 1,
  GROUND_WATER,
  GROUND_SNOW
} BattleGround;

// the members the class adds to the actor, its partner and its weapon. the words in quotes are the japanese keys of the
// model's own settings, zu/MODEL_prm.dbx (BattleActorReadParam)
#define ACTOR8011848C_OWN \
  struct Weapon8019B8E4 *ARROW; /* the arrow of a bow */ \
  f32 MOVE_SPEED;           /* "movement speed", for the run to its partner */ \
  f32 REACH;                /* "distance", how far from its partner it stands to strike */ \
  s32 JUMPS_ATTACK1;        /* "jump attack". these five are the strikes that jump at the target by themselves */ \
  s32 JUMPS_ATTACK2;        /* "jump attack 2", there is no run before them */ \
  s32 JUMPS_CRITICAL;       /* "jump critical" */ \
  s32 JUMPS_FATAL;          /* "jump finish" */ \
  s32 JUMPS_MASTERY;        /* "jump mastery" */ \
  s32 NEXT_ATTACK;          /* 0 or 1, the two attack motions take turns */ \
  s32 STRIKE;               /* the BattleMotion of its last strike */ \
  s32 HURT_BY;              /* the BattleMotion of the blow it took */ \
  s32 HURT_WAIT;            /* ticks to the effect of that blow, -1 for none */ \
  f32 KNOCKBACK;            /* "damage retreat", how far a blow pushes it back */ \
  StrRaw MOTION_PREFIX;     /* the weapon in its motion names, "sw_" */ \
  StrRaw LAST_ACTION;       /* what it did last, without what came before that */ \
  StrRaw NEXT_ACTION;       /* follows when the motion ends, empty to stay as it is */ \
  StrRaw ACTION;            /* the motion without its prefix, one action or "action_last action" */ \
  u8 BLENDS;                /* starts a motion from the pose of the last one */ \
  u8 PAD185[3]; \
  s32 BLEND_TIME;           /* "blend speed" */ \
  s32 BLEND_TIME_RUN;       /* "movement blend speed" */ \
  s32 BLEND_TIME_STAND;     /* "wait blend speed" */ \
  u8 LEAPT;                 /* set by a jump, nothing reads it */ \
  u8 RUNNING;               /* on its way to its partner */ \
  s32 RUN_CYCLES;           /* "run count", how many times the run motion plays on the way */ \
  s32 FLIES;                /* "flying", a rider in the air */ \
  u8 AIRBORNE;              /* set when a flier attacks, nothing reads it */ \
  u8 FLIES_OFF;             /* "finish fly away", it is gone after a blow that kills */ \
  u8 MIRROR;                /* faces left, for the camera animations of its motions */ \
  u8 MIRROR2;               /* the same, never turned around for a large partner */ \
  u8 ARRIVED;               /* close enough to strike, it does not run any more */ \
  u8 STAYS;                 /* fights from a distance and never moves up */ \
  u8 DEAD; \
  u8 OWN_CAMERA;            /* the motion has a camera animation of its own */ \
  u8 KEEPS_CLEAR;           /* is moved back when it comes too close to its partner */ \
  s32 SIDE;                 /* 0 attacker, 1 defender, 2 the one who supports */ \
  f32 STEP;                 /* the length of its side step */ \
  u8 HOLDS_POSE;            /* its motion came to MOTION_KEY_HOLD, the scene has to end it */ \
  u8 LEAVING;               /* it flies off when the motion ends */ \
  u8 LARGE;                 /* "large" */ \
  s32 DISTANCE;             /* tiles between the two */ \
  StrTree800D6218 TEXTURES; /* texture file by person or army */ \
  s32 GROUND;               /* dust, water or snow under its feet, see BattleGround */ \
  s32 FOOTSTEPS;            /* the sound of them, a BattleGround too */ \
  u8 F1D4[4];

#if !defined(__MWERKS__) && defined(__cplusplus)
PORT_CPP_BEGIN
struct Actor8011848C : ActorAttachment80110B38 {
  Actor8011848C(ResIface *SOURCE, const StrRaw &LABEL, const StrRaw &MODEL, s32 SIDE_INDEX, s32 FACES_LEFT);
  virtual ~Actor8011848C();
  virtual void v0();
  virtual void v3(void *CONTEXT);
  virtual SceneVec3 v12(u8 FULL);
  virtual SceneVec3 v13();
  virtual void v14(const SceneVec3 *TARGET, f32 SPEED, f32 ACCELERATION);
#else
typedef struct Actor8011848C {
  union { Actor800E68A4 BASE; struct { ACTOR800E68A4_ALL }; };
  struct Actor8011848C *PARTNER;
  struct Weapon8019B8E4 *WEAPON;
#endif
  ACTOR8011848C_OWN
#if !defined(__MWERKS__) && defined(__cplusplus)
};
PORT_CPP_END
#else
} Actor8011848C;
#endif

#ifdef __MWERKS__
#ifndef __cplusplus
// the flat names reach the members in c mode, an anonymous struct has no names in c++ mode
PORT_LAYOUT(Actor8011848CFlatMembers,
  PORT_OFFSET(Actor8011848C, POSITION) == 0x48 && PORT_OFFSET(Actor8011848C, NODE) == 0xE0 &&
  PORT_OFFSET(Actor8011848C, MODEL_NAME) == 0xB0 && PORT_OFFSET(Actor8011848C, FADE_STEP) == 0x104)
#endif
PORT_LAYOUT(Actor8011848CMembers,
  sizeof(Actor8011848C) == 0x1D8 && PORT_OFFSET(Actor8011848C, PARTNER) == 0x118 &&
  PORT_OFFSET(Actor8011848C, WEAPON) == 0x11C && PORT_OFFSET(Actor8011848C, ARROW) == 0x120 &&
  PORT_OFFSET(Actor8011848C, MOTION_PREFIX) == 0x154 && PORT_OFFSET(Actor8011848C, ACTION) == 0x178 &&
  PORT_OFFSET(Actor8011848C, BLENDS) == 0x184 && PORT_OFFSET(Actor8011848C, OWN_CAMERA) == 0x1A7)
#endif

#ifndef __MWERKS__
PORT_C_BEGIN
void BattleActorFootEffect(Actor8011848C *ACTOR, const StrRaw *NAME, u8 FOGGED);
void BattleActorDrawDebugText(Actor8011848C *ACTOR, s32 X, s32 Y);
void BattleActorReadParam(Actor8011848C *ACTOR, const StrRaw *CONFIG);
void BattleActorCheckReach(Actor8011848C *ACTOR);
void BattleActorSetColors(Actor8011848C *ACTOR, u32 ARMY, const StrRaw *PERSON, const StrRaw *MODEL);
Actor8011848C *BattleActorDestroy(Actor8011848C *ACTOR, s16 FLAGS);
Actor8011848C *BattleActorConstruct(Actor8011848C *ACTOR, struct ResIface *LAYOUT, const StrRaw *LABEL, const StrRaw *MODEL, s32 SIDE_INDEX, s32 FACES_LEFT);
PORT_C_END
#endif
#endif

#if defined(__MWERKS__) && defined(__cplusplus) && !defined(GAME_R8011848C_FIGHTER_CLASS)
#define GAME_R8011848C_FIGHTER_CLASS
// the same object with its virtual calls. V3 is the vector class of the caller and TARGET_T how it hands over the
// target of a move, how both are copied shows in the code
template <class V3, class TARGET_T = V3> struct FighterClass {
  u8 WIDGET[0x40];
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7(f32 X, f32 Y, f32 Z);
  virtual void v8();
  virtual void v9(f32 X, f32 Y, f32 Z);
  virtual void v10();
  virtual void v11();
  virtual V3 v12(u8 FULL);
  virtual V3 v13();
  virtual void v14(TARGET_T TARGET, f32 SPEED, f32 ACCELERATION);
  virtual void v15();
  virtual s32 v16();
  SCENEWIDGET800DC430_OWN
  ACTOR800E68A4_OWN
  FighterClass *PARTNER;
  Weapon8019B8E4 *WEAPON;
  ACTOR8011848C_OWN
};
#endif
