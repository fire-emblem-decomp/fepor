// the light and fog records returned by LightGet (light index) and FogGet (address-based names).
// the object code of MapLoadFiles and MapRestoreEvents fills them from the Obj colours
#ifndef GAME_LIGHT_FOG_H
#define GAME_LIGHT_FOG_H

#include "game/vec3.h"
#include "game/gxcolor.h"

typedef struct Rgb80067370 {
  u8 r, g, b;
} Rgb80067370;

typedef struct Light80067370 {
  // the hardware takes a colour with an alpha behind it
  union {
    Rgb80067370 AMBIENT;
    GXColor AMBIENT_RGBA;
  };
  union {
    Rgb80067370 DIFFUSE;
    GXColor DIFFUSE_RGBA;
  };
  // a point light has a place and a reach
  Vec POSITION;
  // where the others shine to, worked out from the two angles by LightsUpdateDirections
  Vec DIRECTION;
  f32 RADIUS;
  // where it comes from, in degrees
  f32 ANGLE_Y;
  f32 ANGLE_Z;
} Light80067370;

typedef struct Fog80067510 {
  u8 KIND;
  Rgb80067370 COLOUR;
  // nothing shows through any more at END
  f32 START;
  f32 END;
} Fog80067510;

PORT_LAYOUT(Light80067370SizeCheck,
  (sizeof(Light80067370) == 0x2C && PORT_OFFSET(Light80067370, ANGLE_Z) == 0x28 &&
  PORT_OFFSET(Light80067370, AMBIENT) == 0 && PORT_OFFSET(Light80067370, DIFFUSE) == 4 &&
  PORT_OFFSET(Light80067370, DIRECTION) == 0x14 && PORT_OFFSET(Light80067370, ANGLE_Y) == 0x24))
PORT_LAYOUT(Fog80067510Layout,
  sizeof(Fog80067510) == 0xC && PORT_OFFSET(Fog80067510, KIND) == 0 &&
  PORT_OFFSET(Fog80067510, COLOUR) == 1 && PORT_OFFSET(Fog80067510, START) == 4 && PORT_OFFSET(Fog80067510, END) == 8)

#endif
