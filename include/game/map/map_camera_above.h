#ifndef GAME_MAP_CAMERA_ABOVE_H
#define GAME_MAP_CAMERA_ABOVE_H

#include "game/vec3.h"

// a camera that looks straight down, for pictures that are laid over the map from above (map_shader.c)
typedef struct CameraParams8027BEC0 {
  char *str[7];
  Vec pos;
  Vec target;
  Vec up;
  Vec FLOW_1; // how fast the two layers of water flow without an animation
  Vec FLOW_2;
  Vec UPWARDS;
} CameraParams8027BEC0;

PORT_C_BEGIN
extern CameraParams8027BEC0 MapCameraAbove;
PORT_C_END

#endif
