// the world map of the narration (world_map.c): a picture on which countries light up, pens draw routes, and rings and flags mark
// places. there is room for two, the event scripts know them by name (RID_GMAP_...)
#ifndef GAME_GMAP_RECORD_H
#define GAME_GMAP_RECORD_H
struct GMapDispProc;
struct GMapLines;
struct MuEffectProc;
struct ResFixHdr;
struct RouteSegment802A29E0;

#define GMAPS 2
#define GMAP_PENS 3
#define GMAP_POINTS 7
#define GMAP_REGIONS 10
#define GMAP_FLAGS 8

// the flags of a map. the last two are for the first pen, the others follow
#define GMAP_USED 1
#define GMAP_FADES 2
#define GMAP_PENS_HIDDEN 4
#define GMAP_PEN_DRAWS 0x100
#define GMAP_PEN_DARK 0x800

// the picture of a map, and which countries it knows
typedef enum GMapPicture {
  GMAP_WORLD, GMAP_CRIMEA, GMAP_CRIMEA_2, GMAP_GALLIA, GMAP_DAEIN, GMAP_DAEIN_2,
} GMapPicture;

// what a name stands for
typedef struct GMapDefinition {
  const char *NAME;
  u16 PICTURE;
  // the route of each pen, a list of segments. NULL for none
  struct RouteSegment802A29E0 **ROUTES;
  struct GMapLines *LINES;
} GMapDefinition;

// a ring on a place, an effect of its own
typedef enum GMapPointState {
  POINT_OFF = 0, POINT_COMES = 1, POINT_SHOWN = 3, POINT_GOES = 5,
} GMapPointState;

typedef struct GMapPoint {
  s8 STATE;
  u8 ALPHA;
  struct MuEffectProc *EFFECT;
} GMapPoint;

// a country. it lights up, goes back to REGION_ALPHA and stays that way. a flash is the same again
typedef enum GMapRegionState {
  REGION_OFF = 0, REGION_LIGHTS_UP = 1, REGION_SETTLES = 2, REGION_SHOWN = 3, REGION_FLASHES_UP = 4, REGION_FLASHES_DOWN = 5,
  REGION_GOES = 0x63,
} GMapRegionState;

#define REGION_ALPHA 0x96

// one flash, or one after the other
#define REGION_FLASH_ONCE 1
#define REGION_FLASHES 2

typedef struct GMapRegion {
  u8 FLAGS;
  s8 STATE;
  s8 REGION;
  u8 ALPHA;
  s16 X;
  s16 Y;
  u16 PICTURE;
  u8 R;
  u8 G;
  u8 B;
  // written, but the drawing takes ALPHA
  u8 A;
} GMapRegion;

// the emblem of a country, picture FIRST_FLAG_PICTURE and on in gmap/gmap.tpl
typedef enum GMapFlagState {
  FLAG_OFF = 0, FLAG_COMES = 1, FLAG_SHOWN = 2, FLAG_GOES = 3,
} GMapFlagState;

typedef struct GMapFlag {
  s8 STATE;
  s16 X;
  s16 Y;
  s8 PICTURE;
  u8 ALPHA;
} GMapFlag;

typedef struct GMap {
  // gmap/gmap.tpl with the pens and the flags, and the picture of the map with its countries
  struct ResFixHdr *MARKS;
  struct ResFixHdr *PICTURES;
  u32 FLAGS;
  u8 INDEX;
  // how far each pen is, in ticks, and how bright, in percent
  s16 PEN_TICKS[GMAP_PENS];
  u8 PEN_BRIGHTNESS[GMAP_PENS];
  s16 X;
  s16 Y;
  f32 SCALE;
  u8 ALPHA;
  u8 PENS_ALPHA;
  const GMapDefinition *DEFINITION;
  GMapPoint POINTS[GMAP_POINTS];
  GMapRegion REGIONS[GMAP_REGIONS];
  GMapFlag FLAG_MARKS[GMAP_FLAGS];
  // the file of PICTURES
  char FILE_NAME[0x20];
  // the clock of the pens' colour, 0 to 2999 milliseconds
  u32 PEN_CLOCK;
  struct GMapDispProc *PROC;
  // the fade of the whole map
  u16 FADE_TICK;
  u16 FADE_TICKS;
  u8 FADE_FROM;
  u8 FADE_TO;
} GMap;

PORT_LAYOUT(GMapClockLayout, PORT_OFFSET(GMap, PEN_CLOCK) == 0x14C)

PORT_LAYOUT(GMapLayout, sizeof(GMap) == 0x15C &&
  PORT_OFFSET(GMap, FLAGS) == 8 && PORT_OFFSET(GMap, FILE_NAME) == 0x12C &&
  PORT_OFFSET(GMap, PROC) == 0x150)

PORT_C_BEGIN
extern GMap GMAP_SLOTS[GMAPS];
PORT_C_END
#endif
