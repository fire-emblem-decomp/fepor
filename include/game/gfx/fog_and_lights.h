// the fog and the eight lights of the picture. 0 and 1 shine on everything from one direction (the sun and what belongs to it),
// 2 and 3 make the highlights on shiny parts, 4 to 7 are lamps with a place
#ifndef GAME_FOG_AND_LIGHTS_H
#define GAME_FOG_AND_LIGHTS_H

#include "game/gfx/light_fog.h"

#define LIGHTS 8

// what FogApply takes beside the KIND of a fog
typedef enum FogSwitch {
  FOG_NONE,
  // off, and FOG_AS_BEFORE leaves it off
  FOG_OFF = 6,
  // the fog of the map, unless it was turned off
  FOG_AS_BEFORE,
  FOG_ON
} FogSwitch;

PORT_C_BEGIN
extern Fog80067510 *lbl_80375074;
extern Light80067370 *lbl_8037507C;
// what the two point at until somebody brings a fog or lights of his own
#ifndef __MWERKS__
extern Fog80067510 lbl_8031BFD8;
// LIGHTS, the generator of the port's data only reads a number here
extern Light80067370 lbl_8031BFE4[8];
#endif
PORT_C_END

#endif
