#ifndef GAME_PROTO_SCENE_ACTOR_FUNCTIONS_H
#define GAME_PROTO_SCENE_ACTOR_FUNCTIONS_H

#ifndef __MWERKS__
#include "game/widget/scene_widget_record.h"

struct Actor800E68A4;
struct Widget800E9CB0;
struct Weapon8019B8E4;
struct Actor8011848C;

#ifdef __cplusplus
struct Vec_800E56C8 {
  f32 x, y, z;
  Vec_800E56C8() {}
  Vec_800E56C8(f32 X, f32 Y, f32 Z) : x(X), y(Y), z(Z) {}
};
extern "C" Vec_800E56C8 ActorWidgetGetJointPlace(void *OBJECT, void *JOINT);
#endif

PORT_C_BEGIN
void ActorWidgetLetGo(struct Actor800E68A4 *OBJECT);
void ActorWidgetStartMotion(struct Actor800E68A4 *ACTOR, const char *NAME, u8 LOOP, u8 KEEP, u8 BLEND, s32 TICKS, f32 SPEED);
void SceneCameraSetTarget(struct Widget800E9CB0 *CAMERA, const SceneVec3 *POINT, s32 UNUSED);
void BattleActorDie(struct Actor8011848C *ACTOR);
void BattleActorDodge(struct Actor8011848C *ACTOR, s32 FOLLOWS);
void BattleWeaponThrow(struct Weapon8019B8E4 *WEAPON, SceneVec3 *TARGET, s32 STRIKE);
PORT_C_END
#endif

#endif
