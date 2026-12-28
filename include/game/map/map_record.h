// the map that is loaded: its files, its buildings and its look. a battle has a second one for the ground it is fought on
#ifndef GAME_MAP_RECORD_H
#define GAME_MAP_RECORD_H

// the records of a map file. every field is one byte, so the layout is the file's and the same on every host
typedef struct MapExtraData {
  u8 EXTRA[8];
  u8 FLAGS[4];
} MapExtraData;

typedef struct MapRgbData {
  s8 R;
  s8 G;
  s8 B;
} MapRgbData;

// "maplight": where the sun stands, in degrees, and the colours of the light
typedef struct MapLightData {
  s8 ON;
  s8 ANGLE_Y;
  s8 ANGLE_Z;
  MapRgbData AMBIENT;
  MapRgbData DIFFUSE;
} MapLightData;

// "mapfog": where it starts and where nothing shows through any more
typedef struct MapFogData {
  u8 ON;
  u8 KIND;
  s8 NEAR_TILES;
  s8 FAR_TILES;
  MapRgbData COLOUR;
} MapFogData;

// "mapgrid"
typedef struct MapGridData {
  u8 ALPHA;
  u8 R;
  u8 G;
  u8 B;
} MapGridData;
PORT_LAYOUT(MapDataLayout,
  sizeof(MapExtraData) == 12 && sizeof(MapLightData) == 9 && sizeof(MapFogData) == 7 &&
  sizeof(MapGridData) == 4 && PORT_OFFSET(MapExtraData, FLAGS) == 8 &&
  PORT_OFFSET(MapLightData, DIFFUSE) == 6 && PORT_OFFSET(MapFogData, COLOUR) == 4)

#include "game/model/node_record.h"
#include "game/system/proc_record.h"
#include "game/gxcolor.h"

// the MODE of a map
typedef enum MapMode {
  // a chapter's map, seen at a slant
  MAP_FIELD,
  // the ground a battle or a base stands on, whose middle is at 0
  MAP_BATTLE
} MapMode;

// the FLAGS of a map. bits 18 and 19 of the file are its sight (MapReadFlags), 20 to 24 its weather
#define MAP_GRID_CHANGED 0x1
// what E_MapShader does on it: shadows from a picture, roofs and trees that show the units behind them, and water
#define MAP_SHADER_SHADOWS 0x4
#define MAP_SHADER_SEE_THROUGH 0x10
#define MAP_SHADER_WATER 0x20
#define MAP_SIGHT_BITS 0xC0000
#define MAP_WEATHER_BITS 0x1F00000
// it has roofs and doors that change the ground below them
#define MAP_HAS_ROOFS 0x10000000
#define MAP_SORTED 0x20000000
#define MAP_LOADED 0x40000000
#define MAP_HIDDEN 0x80000000

// the FLAGS of a kind of building, the first and the fourth are worked out here and the others come from the file
// drawn after everything else, for what can be seen through
#define BUILDING_DRAWN_LAST 0x1
// the cursor lies on its roof too, not only the units
#define BUILDING_ROOF_HOLDS_CURSOR 0x2
// three tiles or more in one direction
#define BUILDING_LARGE 0x8
// the ground itself, which no search for a building finds
#define BUILDING_GROUND 0x10
#define BUILDING_TRANSLUCENT 0x20
// the sky: no light, no fog and always drawn
#define BUILDING_SKY 0x40
// goes up and down with the waves
#define BUILDING_FLOATS 0x80
#define BUILDING_ANIMATED 0x200
// its animation plays all the time
#define BUILDING_LOOPS 0x400
// can be opened for a unit below it. a covered pitfall is one too
#define BUILDING_ROOF 0x800
#define BUILDING_DOOR 0x1000
// it rolls, with a round shadow
#define BUILDING_ROCK 0x10000
// what stands there after BuildDestruction, hidden before
#define BUILDING_RUIN 0x20000
#define BUILDING_UNLIT 0x40000
// event scripts take it away and put it back (BuildInstHide, BuildInstShow)
#define BUILDING_SCRIPTED 0x80000
// a roof that is the ground for whoever stands on it, nothing is below
#define BUILDING_ROOF_IS_FLOOR 0x100000
// a part of a larger roof, the parts beside it open with it (MapAddRoofParts)
#define BUILDING_JOINED 0x200000

// the FLAGS of a building on the map
#define BUILDING_IS_HIDDEN 0x1
// a roof or a door that is open
#define BUILDING_IS_OPEN 0x2
// outside the picture in this frame
#define BUILDING_IS_CULLED 0x80

// what BuildAnimOpen does with the animation of a building. the first three take a process, E_BuildAnim
typedef enum BuildingMotion {
  BUILDING_PLAY,
  BUILDING_PLAY_BACK,
  // on from where it is
  BUILDING_PLAY_ON,
  BUILDING_TO_START,
  BUILDING_TO_END
} BuildingMotion;

// a kind of building, from "mapbuilddesc". everything that stands on a map is one, the ground too
typedef struct Info8037554C {
  char *NAME;
  GNode MDL;
  // the corners of the box around the model
  f32 BOUNDS[6];
  // the BUILDING_ bits
  u32 FLAGS;
} Info8037554C;
PORT_LAYOUT(MapArea32Layout, sizeof(Info8037554C) == 0xC0 &&
  PORT_OFFSET(Info8037554C, MDL) == 4 && PORT_OFFSET(Info8037554C, FLAGS) == 0xBC)

// a building on the map, from "mapbuildinst"
typedef struct Ent8037554C {
  s8 X;
  s8 Z;
  // the BUILDING_IS_ bits
  u8 FLAGS;
  u8 PAD3;
  // the tiles it covers
  s8 X0;
  s8 Y0;
  s8 X1;
  s8 Y1;
  // degrees
  f32 ANGLE;
  f32 HEIGHT;
  Info8037554C *INFO;
  union {
    GNode MODEL;
    u8 f14[sizeof(GNode)];
    struct {
      u8 PAD_MATRIX[PORT_OFFSET(GNode, m10)];
      f32 MTX[3][4];
    };
  };
} Ent8037554C;

// a map with its files, or the ground a battle is fought on
typedef struct Obj8037554C {
  // tiles
  s16 W;
  s16 H;
  s16 KIND_COUNT;
  s16 COUNT;
  // map.cmp or bf.cmp, and map.bin in it
  void *ARCHIVE;
  void *MAP_FILE;
  Info8037554C *KINDS;
  Ent8037554C *BUILDINGS;
  // dispos.cmp and the four files in it that place the units: for every difficulty, normal, hard and maniac
  void *DISPOS_ARCHIVE;
  void *DISPOS_COMMON;
  void *DISPOS_NORMAL;
  void *DISPOS_HARD;
  void *DISPOS_MANIAC;
  // the processes E_MapShader and E_MapWeather
  void *SHADER;
  Proc802B0BB8 *WEATHER;
  GNode *BACKGROUND;
  // zmap/common.tpl, its first picture is the round shadow of a rock
  struct ResFixHdr *TEXTURES;
  char NAME[0x20];
  // the first eight bytes of "mapextra". only the border is used, the tiles at each edge the cursor can't reach
  union {
    u8 EXTRA[8];
    struct { u8 PAD5C[5]; u8 BORDER; };
  };
  // the MAP_ bits
  u32 FLAGS;
  // a MapMode
  u8 MODE;
  f32 SCALE;
  f32 MTX[3][4];
  // the grid between the tiles, a display list
  GXColor GRID_COLOUR;
  void *GRID;
  u32 GRID_SIZE;
  // the sounds of the map that play all the time
  s8 CHANNELS[8];
} Obj8037554C;

PORT_LAYOUT(MapEntity32Layout, sizeof(Ent8037554C) == 0xB4 && PORT_OFFSET(Ent8037554C, MODEL) == 0x14)
#if !defined(__MWERKS__) || !defined(__cplusplus)
// mwcc's c++ mode has no members of an unnamed struct
PORT_LAYOUT(MapEntityMatrixLayout, PORT_OFFSET(Ent8037554C, MTX) == 0x24)
#endif
PORT_LAYOUT(Map32Layout, sizeof(Obj8037554C) == 0xB4 &&
  PORT_OFFSET(Obj8037554C, BUILDINGS) == 0x14 && PORT_OFFSET(Obj8037554C, BACKGROUND) == 0x34 &&
  PORT_OFFSET(Obj8037554C, FLAGS) == 0x64 && PORT_OFFSET(Obj8037554C, CHANNELS) == 0xAC)

// names other files still use for the record
typedef Obj8037554C Map_800416DC;
typedef Obj8037554C Obj_80040A70;
typedef Obj8037554C Obj_80040F6C;
typedef Obj8037554C Obj_8004141C;

PORT_C_BEGIN
extern Obj_80040A70 lbl_802FA340;
extern Obj_80040A70 lbl_802FA3F4;
PORT_C_END

#endif
