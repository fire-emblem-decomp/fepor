#ifndef GAME_BATTLE_WEAPON_RECORD_H
#define GAME_BATTLE_WEAPON_RECORD_H

#include "game/widget/actor_record.h"
struct EffectUnit8015295C;
struct ItemSlot;

#define WEAPON8019B8E4_ACTIVE_T struct EffectUnit8015295C *
// TYPE, the kind of weapon as the battle scene animates it. lbl_802A08D8 has two letters for each, the start of its
// motion names and the end of the motion files of a model (zu/sni1/sni1_ar.pak). javelin, hand axe and magic sword
// become lance, axe and sword when the target is on the next tile (BattleWeaponKeepInHand)
typedef enum BattleWeaponType {
  WEAPON_TYPE_SWORD,
  WEAPON_TYPE_LANCE,
  WEAPON_TYPE_AXE,
  WEAPON_TYPE_BOW,
  WEAPON_TYPE_MAGIC,
  WEAPON_TYPE_KNIFE,
  WEAPON_TYPE_JAVELIN,
  WEAPON_TYPE_HAND_AXE,
  WEAPON_TYPE_MAGIC_SWORD,
  // the arrow of a bow is a weapon of its own
  WEAPON_TYPE_ARROW,
  // the beast tribe has it
  WEAPON_TYPE_CLAW,
  WEAPON_TYPE_BREATH
} BattleWeaponType;

// STYLE, what the weapon does to a target two tiles away: it is thrown, or it sends out magic. 0 for all others
#define WEAPON_STYLE_THROW 1
#define WEAPON_STYLE_MAGIC 2

// marks on the frames of a spell's effect, asked for with BattleEffectPassedMark
typedef enum EffectKey {
  EFFECT_KEY_HIT = 0,
  EFFECT_KEY_DODGE = 1,
  // the cameras shake, for a second, or from the ON marks until QUAKE_OFF
  EFFECT_KEY_QUAKE = 9,
  EFFECT_KEY_QUAKE_WEAK = 10,
  EFFECT_KEY_QUAKE_HARD = 11,
  EFFECT_KEY_QUAKE_ON = 30,
  EFFECT_KEY_QUAKE_WEAK_ON = 31,
  EFFECT_KEY_QUAKE_HARD_ON = 32,
  EFFECT_KEY_QUAKE_OFF = 33,
  // the hp a spell drains leave the target and arrive at the caster. other effects have neither
  EFFECT_KEY_DRAIN_START = 17,
  EFFECT_KEY_DRAIN_END = 18,
  // from DRAIN_END to here the effect flies back
  EFFECT_KEY_DRAIN_ARRIVES = 19,
  // the caster may leave its pose
  EFFECT_KEY_CASTER_FREE = 55
} EffectKey;

// the members the class adds to the actor, one list for the host class and the struct. the words in quotes are the keys
// of its settings
#define WEAPON8019B8E4_OWN \
  StrRaw NAME; \
  s32 TYPE;                       /* "kind" */ \
  s32 STYLE;                      /* "missile" */ \
  StrRaw EFFECT1;                 /* "effectId", the magic or the wave it sends out */ \
  StrRaw EFFECT2;                 /* "damageEffId", on the target that was hit */ \
  WEAPON8019B8E4_ACTIVE_T EFFECT; /* the effect that is playing */ \
  struct ItemSlot *ITEM;     /* the item it stands for, for the colour of its trail */ \
  u8 FLYING;                      /* it has left the hand */ \
  u8 LANDED;                      /* it came to the target, HIT_AT is where */ \
  SceneVec3 THROWN_FROM; \
  SceneVec3 HIT_AT; \
  SceneVec3 WAVE;                 /* a hand axe goes up and down on its way, y is where in the wave it is */ \
  SceneVec3 WAVE_STEP;            /* and what each tick adds */ \
  f32 WAVE_HEIGHT; \
  Actor800E68A4 *SAVED_PARENT;    /* the hand it was thrown from */ \
  s32 SAVED_JOINT;

#if !defined(__MWERKS__) && defined(__cplusplus)
PORT_CPP_BEGIN
struct Weapon8019B8E4 : Actor800E68A4 {
  Weapon8019B8E4(ResIface *SOURCE, Rec800C9A50 *CONFIG);
  virtual ~Weapon8019B8E4();
  virtual void v0();
  virtual void v2();
  virtual void v3(void *CONTEXT);
  virtual SceneVec3 v12(u8 FULL);
  WEAPON8019B8E4_OWN
};
PORT_CPP_END
#else
typedef struct Weapon8019B8E4 {
  union { Actor800E68A4 ACTOR; struct { ACTOR800E68A4_ALL }; };
  WEAPON8019B8E4_OWN
} Weapon8019B8E4;
#endif

#if !defined(__MWERKS__) && defined(__cplusplus)
PORT_CPP_BEGIN
struct Actor8011848C;
struct ActorAttachment80110B38 : Actor800E68A4 {
  using Actor800E68A4::Actor800E68A4;
  Actor8011848C *PARTNER = NULL;
  Weapon8019B8E4 *WEAPON = NULL;
};
PORT_CPP_END
#else
typedef struct ActorAttachment80110B38 {
  union { Actor800E68A4 BASE; struct { ACTOR800E68A4_ALL }; };
  struct Actor8011848C *PARTNER;
  Weapon8019B8E4 *WEAPON;
} ActorAttachment80110B38;
#endif

#ifdef __MWERKS__
#ifndef __cplusplus
// the flat names reach the members in c mode, an anonymous struct has no names in c++ mode
PORT_LAYOUT(Weapon8019B8E4FlatMembers,
  PORT_OFFSET(Weapon8019B8E4, POSITION) == 0x48 && PORT_OFFSET(Weapon8019B8E4, ROTATION) == 0x54 &&
  PORT_OFFSET(Weapon8019B8E4, MOVE_TARGET) == 0x78 && PORT_OFFSET(Weapon8019B8E4, VELOCITY) == 0x84 &&
  PORT_OFFSET(Weapon8019B8E4, ACCELERATION) == 0x90 && PORT_OFFSET(Weapon8019B8E4, NODE) == 0xE0 &&
  PORT_OFFSET(Weapon8019B8E4, HOLDER) == 0xEC && PORT_OFFSET(Weapon8019B8E4, HOLDER_JOINT) == 0xF0 &&
  PORT_OFFSET(ActorAttachment80110B38, NODE) == 0xE0 && PORT_OFFSET(ActorAttachment80110B38, WEAPON) == 0x11C)
#endif
PORT_LAYOUT(Weapon8019B8E4Members,
  PORT_OFFSET(Weapon8019B8E4, NAME) == 0x118 && PORT_OFFSET(Weapon8019B8E4, TYPE) == 0x124 &&
  PORT_OFFSET(Weapon8019B8E4, EFFECT) == 0x144 && PORT_OFFSET(Weapon8019B8E4, ITEM) == 0x148 &&
  PORT_OFFSET(Weapon8019B8E4, THROWN_FROM) == 0x150 && PORT_OFFSET(Weapon8019B8E4, SAVED_PARENT) == 0x184 &&
  PORT_OFFSET(Weapon8019B8E4, SAVED_JOINT) == 0x188 && sizeof(Weapon8019B8E4) == 0x18C)
#endif

PORT_C_BEGIN
s32 BattleWeaponDrainHasEnded(Weapon8019B8E4 *WEAPON);
s32 BattleWeaponMagicIsDodged(Weapon8019B8E4 *WEAPON);
s32 BattleWeaponMagicHits(Weapon8019B8E4 *WEAPON);
s32 BattleWeaponGetDrainStart(Weapon8019B8E4 *WEAPON);
PORT_C_END

#ifndef __MWERKS__
PORT_C_BEGIN
char *BattleWeaponGetMotionName(const Weapon8019B8E4 *WEAPON);
Weapon8019B8E4 *BattleWeaponConstruct(Weapon8019B8E4 *WEAPON, struct ResIface *LAYOUT, void *CONFIG);
void BattleWeaponGetDamageEffect(StrRaw *RESULT, const Weapon8019B8E4 *WEAPON);
void BattleWeaponGetName(StrRaw *RESULT, const Weapon8019B8E4 *WEAPON);
void BattleWeaponPreloadEffects(Weapon8019B8E4 *WEAPON);
Weapon8019B8E4 *BattleActorGetWeapon(ActorAttachment80110B38 *ACTOR);
u8 BattleActorDrainArrives(ActorAttachment80110B38 *ACTOR);
s32 BattleActorMagicIsDodged(ActorAttachment80110B38 *ACTOR);
s32 BattleActorMagicHits(ActorAttachment80110B38 *ACTOR);
PORT_C_END
#endif

#endif
