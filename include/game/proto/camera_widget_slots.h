#ifndef GAME_PROTO_CAMERA_WIDGET_SLOTS_H
#define GAME_PROTO_CAMERA_WIDGET_SLOTS_H

#include "game/vec3.h"
struct Widget800E9CB0;

PORT_C_BEGIN
void SceneCameraShakeUpdate(void *CAMERA);
void SceneCameraMoveOn(struct Widget800E9CB0 *WIDGET);
void SceneCameraMoveTargetTo(struct Widget800E9CB0 *CAMERA, const Vec *POINT, f32 SPEED);
PORT_C_END

#endif
