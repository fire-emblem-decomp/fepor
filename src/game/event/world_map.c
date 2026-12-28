#include "m2c/m2c_prelude.h"
#include "game/system/cache_flags.h"
#include "game/system/ease_types.h"
#include "game/float_consts.h"
#include "game/gfx/texture_palette.h"
#include "game/event/gmap_routes.h"
#include "game/event/gmap_route_lists.h"
#include "game/event/gmap_work.h"
#include "game/system/proc_record.h"
#include "game/map/mu_effect_work.h"
#include "game/event/gmap_record.h"
#include "game/gfx/gfx2d_actions.h"
#include "game/gx_batch.h"
#include "game/gx_fifo.h"
#include "game/gxcolor.h"
#include "game/mtx.h"
#include "game/port_os_clock.h"
#include "game/port_wide.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/mu_effect.h"
#include "game/proto/gfx_tools.h"
#include "game/proto/file_cache.h"
#include "game/proto/texture_image.h"
#include "game/proto/place_name.h"
#include "game/proto/world_map.h"
#include "game/proto/weather_2d.h"
#ifndef __MWERKS__
#include "game/gfx/gfx2d_queue.h"
#endif
#pragma force_active off

// the world map of the narration, gmap_record.h has its record. the event scripts open it by its name and let countries, pens,
// rings and flags come and go (vm_GMap... in event_script_calls.c)

#ifdef PORT_GAME_SDK
int strcmp(const char *, const char *);
char *strcpy(char *, const char *);
s64 OSGetTime(void);
double atan(double);
void GXBegin(s32, s32, s32);
void GXLoadPosMtxImm(void *, s32);
void GXLoadTexObj(void *, s32);
void PSMTXConcat(void *, void *, void *);
void PSMTXTrans(void *, f32, f32, f32);
void PSMTXRotRad(void *m, s32 axis, f32 a);
#endif

// the strings are the original's data, the names of the maps and the script use them too
#ifdef __MWERKS__
extern char lbl_80287D60[];
#define STRING(TEXT, OFFSET) (lbl_80287D60 + (OFFSET))
#else
#define STRING(TEXT, OFFSET) TEXT
#endif
#define FILE_MARKS STRING("gmap/gmap.tpl", 0x13E)

// how deep it is drawn
#define MAP_DEPTH 950
#define FLAGS_DEPTH 925.0f
#define POINT_DEPTH 935.0f

void GMapWaitForFiles(GMapDispProc *PROC);
void GMapEnd(GMapDispProc *PROC);
void GMapTick(GMapDispProc *PROC);
void GMapInit(GMap *MAP, u8 INDEX, const GMapDefinition *DEFINITION);
void GMapDraw(GMap *MAP);
void GMapUpdate(GMap *MAP);

extern const GMapDefinition GMAP_DEFINITIONS[22];
extern ProcWord GMAP_SCRIPT[];

#pragma force_active on
// opens the map NAME in the first free place. it draws nothing until its two files are loaded
void GMapOpen(const char *NAME, Proc802B0BB8 *PARENT) {
  const GMapDefinition *DEFINITION = GMAP_DEFINITIONS;
  s32 i;

  for (;;) {
    if (strcmp(NAME, DEFINITION->NAME) == 0) {
      break;
    }
    DEFINITION++;
  }
  for (i = 0; i < GMAPS; i++) {
    if (!(GMAP_SLOTS[i].FLAGS & GMAP_USED)) {
      GMap *MAP = &GMAP_SLOTS[i];
      GMapInit(MAP, i, DEFINITION);
      CachePreload(FILE_MARKS);
      CachePreload(MAP->FILE_NAME);
      MAP->PROC = PROC_VIEW_OF(GMapDispProc, ProcStart(GMAP_SCRIPT, PARENT));
      MAP->PROC->W.INDEX = i;
      // the shadows of clouds over it, as deep as they are by default
      CloudsStart((uptr)MAP->PROC, -1.0f);
      return;
    }
  }
}

// the end function of E_GMapDisp
void GMapEnd(GMapDispProc *PROC) {
  GMap *MAP = &GMAP_SLOTS[PROC->W.INDEX];
  TexturesReleaseSlot(&MAP->MARKS);
  TexturesReleaseSlot(&MAP->PICTURES);
}

// every tick: moves and draws the map until it is closed
void GMapTick(GMapDispProc *PROC) {
  GMap *MAP = &GMAP_SLOTS[PROC->W.INDEX];
  if (!(MAP->FLAGS & GMAP_USED)) {
    ProcWake(PROC_OF(PROC));
    return;
  }
  GMapUpdate(MAP);
  GMapDraw(&GMAP_SLOTS[PROC->W.INDEX]);
}

static inline u8 take_pictures(GMap *MAP) {
  if (!(CacheGetFlags(FILE_MARKS) & CACHE_READY) || !(CacheGetFlags((char *)MAP->FILE_NAME) & CACHE_READY)) {
    return 0;
  }
  TexturesLoadSlot(&MAP->MARKS, FILE_MARKS);
  TexturesLoadSlot(&MAP->PICTURES, MAP->FILE_NAME);
  return 1;
}

#pragma push
#pragma opt_common_subs off
// waits for the two files
void GMapWaitForFiles(GMapDispProc *PROC) {
  GMap *MAP = &GMAP_SLOTS[PROC->W.INDEX];
  if (take_pictures(MAP)) {
    ProcWake(PROC_OF(PROC));
  }
}
#pragma pop

static inline void end_points(GMap *MAP) {
  s32 i;
  for (i = 0; i < GMAP_POINTS; i++) {
    MAP->POINTS[i].STATE = POINT_OFF;
    if (MAP->POINTS[i].EFFECT) {
      ProcEnd(PROC_OF(MAP->POINTS[i].EFFECT));
      MAP->POINTS[i].EFFECT = NULL;
    }
  }
}

// closes the map
void GMapClose(GMap *MAP) {
  MAP->FLAGS = 0;
  end_points(MAP);
  PlaceNameHideAll(1);
}

// clears a map and looks up its picture
void GMapInit(GMap *MAP, u8 INDEX, const GMapDefinition *DEFINITION) {
  u32 i;

  MAP->INDEX = INDEX;
  MAP->DEFINITION = DEFINITION;
  MAP->FLAGS = GMAP_USED;
  MAP->X = 0;
  MAP->Y = 0;
  MAP->SCALE = 1.0f;
  MAP->ALPHA = 0xFF;
  MAP->PENS_ALPHA = 0xFF;
  for (i = 0; i < GMAP_PENS; i++) {
    MAP->PEN_TICKS[i] = 0;
    MAP->PEN_BRIGHTNESS[i] = 100;
  }
  for (i = 0; i < GMAP_POINTS; i++) {
    MAP->POINTS[i].STATE = POINT_OFF;
  }
  for (i = 0; i < GMAP_REGIONS; i++) {
    MAP->REGIONS[i].STATE = REGION_OFF;
  }
  for (i = 0; i < GMAP_FLAGS; i++) {
    MAP->FLAG_MARKS[i].STATE = FLAG_OFF;
  }
  switch (MAP->DEFINITION->PICTURE) {
  case GMAP_WORLD:
    strcpy(MAP->FILE_NAME, STRING("gmap/gmap_zentai.cms", 0x14C));
    break;
  case GMAP_CRIMEA:
    strcpy(MAP->FILE_NAME, STRING("gmap/gmap_crimea.tpl", 0x161));
    break;
  case GMAP_CRIMEA_2:
    strcpy(MAP->FILE_NAME, STRING("gmap/gmap_crimea2.tpl", 0x176));
    break;
  case GMAP_GALLIA:
    strcpy(MAP->FILE_NAME, STRING("gmap/gmap_garia.tpl", 0x18C));
    break;
  case GMAP_DAEIN:
    strcpy(MAP->FILE_NAME, STRING("gmap/gmap_dayne.tpl", 0x1A0));
    break;
  case GMAP_DAEIN_2:
    strcpy(MAP->FILE_NAME, STRING("gmap/gmap_dayne2.tpl", 0x1B4));
    break;
  }
}

static inline void start_fade(GMap *MAP, u8 FROM, u8 TO, s32 TICKS) {
  MAP->FADE_FROM = FROM;
  MAP->FADE_TO = TO;
  MAP->FADE_TICK = 0;
  MAP->FADE_TICKS = TICKS;
  MAP->FLAGS |= GMAP_FADES;
}

// fades the whole map out
void GMapFadeOut(GMap *MAP, s32 TICKS) {
  if (TICKS <= 0) {
    TICKS = 1;
  }
  start_fade(MAP, 0xFF, 0, TICKS);
}

// fades the whole map in
void GMapFadeIn(GMap *MAP, s32 TICKS) {
  if (TICKS <= 0) {
    TICKS = 1;
  }
  start_fade(MAP, 0, 0xFF, TICKS);
}

// lets every flag fade out
void GMapFlagOffAll(GMap *MAP) {
  s32 i;
  for (i = 0; i < GMAP_FLAGS; i++) {
    if (MAP->FLAG_MARKS[i].STATE) MAP->FLAG_MARKS[i].STATE = FLAG_GOES;
  }
}

// lets a flag fade out
void GMapFlagOff(GMap *MAP, s32 INDEX) {
  GMapFlag *FLAG = &MAP->FLAG_MARKS[INDEX];
  if (FLAG->STATE) FLAG->STATE = FLAG_GOES;
}

// puts a flag on the map
void GMapFlagOn(GMap *MAP, s32 INDEX, s32 X, s32 Y, s32 PICTURE) {
  GMapFlag *FLAG = &MAP->FLAG_MARKS[INDEX];
  FLAG->STATE = FLAG_COMES;
  FLAG->X = X;
  FLAG->Y = Y;
  FLAG->PICTURE = PICTURE;
  FLAG->ALPHA = 0;
}

// lets a country flash until it is told to stop
void GMapRegionFlash(GMap *MAP, s32 INDEX, u8 ON) {
  GMapRegion *REGION = &MAP->REGIONS[INDEX];
  if (ON) {
    REGION->FLAGS |= REGION_FLASHES;
  } else {
    REGION->FLAGS &= ~REGION_FLASHES;
  }
}

// lets a country flash once
void GMapRegionFlashOnce(GMap *MAP, s32 INDEX) {
  GMapRegion *REGION = &MAP->REGIONS[INDEX];
  REGION->FLAGS |= REGION_FLASH_ONCE;
}

// lets every country fade out
void GMapRegionOffAll(GMap *MAP) {
  s32 i;
  for (i = 0; i < GMAP_REGIONS; i++) {
    if (MAP->REGIONS[i].STATE) MAP->REGIONS[i].STATE = REGION_GOES;
  }
}

// lets a country fade out
void GMapRegionOff(GMap *MAP, s32 INDEX) {
  GMapRegion *REGION = &MAP->REGIONS[INDEX];
  if (REGION->STATE) REGION->STATE = REGION_GOES;
}

// shows a country without lighting it up
void GMapRegionOnSkipFlash(GMap *MAP, s32 INDEX) {
  GMapRegionOn(MAP, INDEX);
  MAP->REGIONS[INDEX].STATE = REGION_SHOWN;
  MAP->REGIONS[INDEX].ALPHA = REGION_ALPHA;
}

// the route of RID_GMAP_30, lbl_80375198 points to it
PORT_SECTION(".data") RouteList802A3A00 GMAP_30_ROUTE = {{
  {0, {173, 289, 173, 289, 144, 314, 112, 334}, 40, 20, 1, 100},
  {ROUTE_KEEPS_HEAD, {173, 289, 144, 314, 112, 334, 112, 334}, 40, 20, 1, 100},
  {ROUTE_END}
}};

PORT_C_BEGIN
extern char lbl_80287E87[];
extern char lbl_80287D7D[];
extern char lbl_80287D8D[];
extern char lbl_80287D9D[];
extern char lbl_80287DAC[];
extern char lbl_80287DBB[];
extern char lbl_80287DC7[];
extern char lbl_80287DD3[];
extern char lbl_80287DDF[];
extern char lbl_80287DEB[];
extern char lbl_80287DF7[];
extern char lbl_80287E03[];
extern char lbl_80287E0F[];
extern char lbl_80287E1B[];
extern char lbl_80287E27[];
extern char lbl_80287E33[];
extern char lbl_80287E3F[];
extern char lbl_80287E4B[];
extern char lbl_80287E57[];
extern char lbl_80287E63[];
extern char lbl_80287E6F[];
extern char lbl_80287E7B[];
PORT_C_END
// the maps
const GMapDefinition GMAP_DEFINITIONS[22] = {
  { lbl_80287D7D, GMAP_WORLD, NULL, NULL },  // RID_GMAP_ZENTAI
  { lbl_80287D8D, GMAP_CRIMEA, NULL, NULL },  // RID_GMAP_CRIMEA
  { lbl_80287D9D, GMAP_GALLIA, NULL, NULL },  // RID_GMAP_GARIA
  { lbl_80287DAC, GMAP_DAEIN, NULL, NULL },  // RID_GMAP_DAYNE
  { lbl_80287DBB, GMAP_CRIMEA, NULL, NULL },  // RID_GMAP_05
  { lbl_80287DC7, GMAP_WORLD, lbl_802A2C08, NULL },  // RID_GMAP_07
  { lbl_80287DD3, GMAP_WORLD, lbl_802A30D0, NULL },  // RID_GMAP_11
  { lbl_80287DDF, GMAP_WORLD, lbl_802A35B0, NULL },  // RID_GMAP_13
  { lbl_80287DEB, GMAP_WORLD, NULL, NULL },  // RID_GMAP_15
  { lbl_80287DF7, GMAP_WORLD, lbl_80375150, NULL },  // RID_GMAP_19
  { lbl_80287E03, GMAP_DAEIN_2, lbl_80375158, NULL },  // RID_GMAP_20
  { lbl_80287E0F, GMAP_DAEIN_2, lbl_80375160, NULL },  // RID_GMAP_21
  { lbl_80287E1B, GMAP_DAEIN_2, lbl_80375168, NULL },  // RID_GMAP_22
  { lbl_80287E27, GMAP_DAEIN_2, lbl_80375170, NULL },  // RID_GMAP_23
  { lbl_80287E33, GMAP_DAEIN_2, lbl_80375178, NULL },  // RID_GMAP_24
  { lbl_80287E3F, GMAP_CRIMEA_2, lbl_80375180, NULL },  // RID_GMAP_25
  { lbl_80287E4B, GMAP_CRIMEA_2, lbl_80375188, NULL },  // RID_GMAP_26
  { lbl_80287E57, GMAP_CRIMEA_2, lbl_80375190, NULL },  // RID_GMAP_27
  { lbl_80287E63, GMAP_CRIMEA_2, NULL, NULL },  // RID_GMAP_28
  { lbl_80287E6F, GMAP_CRIMEA_2, lbl_80375198, NULL },  // RID_GMAP_30
  { lbl_80287E7B, GMAP_CRIMEA, NULL, NULL },  // RID_GMAP_31
  { NULL, GMAP_WORLD, NULL, NULL },
};

// the script of an open map, E_GMapDisp: waits for the files, then draws every tick
PORT_SECTION(".data") ProcWord GMAP_SCRIPT[10] = {
  0x00002003, (ProcWord)&lbl_80287E87, 0x0000100A, 0x0000201A, (ProcWord)&GMapWaitForFiles,
  0x00002004, (ProcWord)&GMapEnd, 0x0000201A, (ProcWord)&GMapTick, 0x00000000
};

static inline void set_color(GMapRegion *REGION, GXColor COLOR) {
  REGION->R = COLOR.r;
  REGION->G = COLOR.g;
  REGION->B = COLOR.b;
  REGION->A = COLOR.a;
}

// each country has a colour of its own
#define PLACE_REGION(REGION, NUMBER, LEFT, TOP, RED, GREEN, BLUE) { \
  (REGION)->PICTURE = NUMBER; \
  (REGION)->X = LEFT; \
  (REGION)->Y = TOP; \
  set_color(REGION, (GXColor){RED, GREEN, BLUE, 0xFF}); \
}

// lets a country light up. only the map of the whole world has them
void GMapRegionOn(GMap *MAP, s32 INDEX) {
  GMapRegion *REGION = &MAP->REGIONS[INDEX];
  REGION->FLAGS = 0;
  REGION->STATE = REGION_LIGHTS_UP;
  REGION->REGION = INDEX;
  REGION->ALPHA = 0;
  switch (MAP->DEFINITION->PICTURE) {
  case GMAP_WORLD:
    switch (REGION->REGION) {
    case 0:
      PLACE_REGION(REGION, 1, 51, 44, 0xC8, 0xA5, 0x37)
      break;
    case 1:
      PLACE_REGION(REGION, 2, 23, 156, 0x3C, 0x6E, 0x41)
      break;
    case 2:
      PLACE_REGION(REGION, 3, 292, 7, 0xB9, 0x4B, 0x5A)
      break;
    case 3:
      PLACE_REGION(REGION, 4, 176, 102, 0x5A, 0x69, 0x9B)
      break;
    case 4:
      PLACE_REGION(REGION, 5, 221, 166, 0x64, 0x8C, 0x1E)
      break;
    case 5:
      PLACE_REGION(REGION, 6, 250, 343, 0x64, 0x55, 0x50)
      break;
    case 6:
      PLACE_REGION(REGION, 7, 108, 315, 0xAF, 0x64, 0x23)
      break;
    case 7:
      PLACE_REGION(REGION, 8, 50, 220, 0xAA, 0x7D, 0xA0)
      break;
    case 8:
      PLACE_REGION(REGION, 9, 176, 102, 0x5A, 0x69, 0x9B)
      break;
    case 9:
      PLACE_REGION(REGION, 5, 221, 166, 0x5A, 0x69, 0x9B)
      break;
    }
    break;
  }
}

// lets every ring fade out
void GMapPointOffAll(GMap *MAP) {
  s32 i;
  for (i = 0; i < GMAP_POINTS; i++) {
    if (MAP->POINTS[i].STATE) MAP->POINTS[i].STATE = POINT_GOES;
  }
}

// lets a ring fade out
void GMapPointOff(GMap *MAP, s32 INDEX) {
  GMapPoint *POINT = &MAP->POINTS[INDEX];
  if (POINT->STATE) POINT->STATE = POINT_GOES;
}

static inline void set_effect_color(GXColor *TO, GXColor COLOR) {
  TO->r = COLOR.r;
  TO->g = COLOR.g;
  TO->b = COLOR.b;
  TO->a = COLOR.a;
}

// black without alpha
extern GXColor lbl_8037AA30;

static inline GXColor transparent(u8 RED, u8 GREEN, u8 BLUE) {
  GXColor COLOR = lbl_8037AA30;
  COLOR.r = RED;
  COLOR.g = GREEN;
  COLOR.b = BLUE;
  return COLOR;
}

// puts a ring on a place, the effect EID_POINT. it fades in
void GMapPointOn(GMap *MAP, s32 INDEX, s32 X, s32 Y, GXColor COLOR, f32 SCALE) {
  GMapPoint *POINT;
  MuEffectProc *EFFECT;

  POINT = &MAP->POINTS[INDEX];
  POINT->STATE = POINT_COMES;
  POINT->ALPHA = 0;
  EFFECT = PROC_VIEW_OF(MuEffectProc, MuEffectStartFlat(STRING("EID_POINT", 0x1C9), (sptr)MAP->PROC));
  POINT->EFFECT = EFFECT;
  MuEffectSetPosition(EFFECT, X, Y, POINT_DEPTH);
  EFFECT->W.DATA->SCALE = 0.2f * SCALE;
  set_effect_color(&EFFECT->W.DATA->COLOR, transparent(COLOR.r >> 1, COLOR.g >> 1, COLOR.b >> 1));
  EFFECT->W.DATA->FLAGS |= 0x1004;
}

// draws the route of a pen in half its brightness
void GMapPenDark(GMap *MAP, s32 PEN, u8 DARK) {
  if (DARK) {
    MAP->FLAGS |= (u32)GMAP_PEN_DARK << PEN;
  } else {
    MAP->FLAGS &= ~((u32)GMAP_PEN_DARK << PEN);
  }
}

// shows or hides the routes
void GMapPenShow(GMap *MAP, u8 SHOWN) {
  if (SHOWN) {
    MAP->FLAGS &= ~GMAP_PENS_HIDDEN;
  } else {
    MAP->FLAGS |= GMAP_PENS_HIDDEN;
  }
}

// takes a route away
void GMapPenReset(GMap *MAP, s32 PEN) {
  if (PEN < GMAP_PENS) {
    MAP->PEN_TICKS[PEN] = 0;
  }
}

// lets a pen draw, up to the next break of its route
void GMapPenDraw(GMap *MAP, s32 PEN) {
  if (PEN < GMAP_PENS) {
    MAP->FLAGS |= (u32)GMAP_PEN_DRAWS << PEN;
  }
}

// drawing the routes

// the clock of the colours, in milliseconds
#define PEN_CLOCK_LENGTH 3000
#define PEN_CLOCK_HALF (PEN_CLOCK_LENGTH / 2)

// the pictures in gmap/gmap.tpl
#define PICTURE_DOT 0
#define PICTURE_HEAD 1
#define FIRST_FLAG_PICTURE 2

#ifdef PORT_GAME_SDK
// what the original gets from the c library: 1 for no number, 2 for infinite, 3 for 0, 5 for a denormal, 4 for the others
static inline s32 float_class(f32 X) {
  switch ((*(s32 *)&X) & 0x7F800000) {
  case 0x7F800000:
    if ((*(s32 *)&X) & 0x7FFFFF) {
      return 1;
    } else {
      return 2;
    }
  case 0:
    if ((*(s32 *)&X) & 0x7FFFFF) {
      return 5;
    } else {
      return 3;
    }
  }
  return 4;
}

static inline f32 sqrtf(f32 X) {
  if (X > 0.0f) {
    f64 VALUE = (f64)X;
    f64 GUESS = __frsqrte(VALUE);
    GUESS = 0.5 * GUESS * (3.0 - GUESS * GUESS * VALUE);
    GUESS = 0.5 * GUESS * (3.0 - GUESS * GUESS * VALUE);
    GUESS = 0.5 * GUESS * (3.0 - GUESS * GUESS * VALUE);
    X = (f32)(VALUE * GUESS);
  } else if (X < 0.0) {
    X = *__float_nan;
  } else if (float_class(X) == 1) {
    X = *__float_nan;
  }
  return X;
}
#endif

static inline f32 remainder_of(f32 VALUE, f32 STEP) { return VALUE - STEP * (f32)(s32)(VALUE / STEP); }

// a square with the whole picture, HALF to each side of its middle
static inline void draw_square(f32 X, f32 Y, f32 HALF, u8 RED, u8 GREEN, u8 BLUE, u8 ALPHA) {
  f32 BOTTOM = Y + HALF;
  f32 RIGHT = X + HALF;
  f32 LEFT = X - HALF;
  f32 TOP = Y - HALF;
  f32 ZERO = 0.0f;
  f32 ONE = 1.0f;
  GXPosition3f32(LEFT, TOP, ZERO);
  GXColor4u8(RED, GREEN, BLUE, ALPHA);
  GXTexCoord2f32(ZERO, ZERO);
  GXPosition3f32(RIGHT, TOP, ZERO);
  GXColor4u8(RED, GREEN, BLUE, ALPHA);
  GXTexCoord2f32(ONE, ZERO);
  GXPosition3f32(LEFT, BOTTOM, ZERO);
  GXColor4u8(RED, GREEN, BLUE, ALPHA);
  GXTexCoord2f32(ZERO, ONE);
  GXPosition3f32(RIGHT, BOTTOM, ZERO);
  GXColor4u8(RED, GREEN, BLUE, ALPHA);
  GXTexCoord2f32(ONE, ONE);
}

// the colours of a pen, which goes from one to the other and back in three seconds
#define PEN_COLORS(RED1, GREEN1, BLUE1, RED2, GREEN2, BLUE2) { \
  GXColor START = {RED1, GREEN1, BLUE1, 0x7F}; \
  GXColor END = {RED2, GREEN2, BLUE2, 0x7F}; \
  RED_A = START.r; GREEN_A = START.g; BLUE_A = START.b; \
  RED_B = END.r; GREEN_B = END.g; BLUE_B = END.b; \
}

#pragma push
#pragma opt_dead_assignments off
#pragma use_lmw_stmw on
// draws the routes, each a row of dots along its segments with a head at the end
void GMapDrawRoutes(GMap *MAP) {
  Mtx MATRIX;
  Mtx TO_ORIGIN;
  Mtx TURN;
  Mtx BACK;
#ifdef PORT_AURORA
  GXTexObj TEXTURE;
#else
  u8 TEXTURE[0x20];
#endif
  // the two colours of the pen
  u8 RED_A, RED_B;
  u8 HEAD_ALPHA;
  u8 BLUE_B, GREEN_B, BLUE_A, GREEN_A;
  u8 ALPHA;
  RouteSegment802A29E0 *SEGMENT;
  // the colour now
  s32 GREEN, BLUE;
  s32 n, k;
  s32 RED;
  s32 i;
  s32 TICKS;
  s32 DOTS;
  u32 CLOCK;
  // a dot and the one before it
  f32 X, Y, OLD_X, OLD_Y;
  f32 TIME;
  f32 HALF;
  f32 DISTANCE;
  f32 BRIGHTNESS;
  f32 CENTER;
  f32 SIZE;
  u8 FULL;

  OLD_Y = OLD_X = Y = X = 0.0f;
  i = 0;
  while (1) {
    if (i >= GMAP_PENS) {
      break;
    }
    if (MAP->PEN_TICKS[i] <= 0) {
      i++;
      continue;
    }
    if (MAP->DEFINITION->ROUTES[i] == NULL) {
      return;
    }
    DISTANCE = 0.0f;
    n = 0;
    TICKS = 0;
    while (1) {
      SEGMENT = &MAP->DEFINITION->ROUTES[i][n];
      if (SEGMENT->FLAGS & ROUTE_END) {
        break;
      }
      if (SEGMENT->FLAGS & ROUTE_BREAK) {
        DISTANCE = 0.0f;
        n++;
        continue;
      }
      // how many dots the pen has made of the segment
      TICKS += SEGMENT->TICKS;
      if (MAP->PEN_TICKS[i] >= TICKS) {
        DOTS = SEGMENT->DOTS;
      } else {
        DOTS = (f32)SEGMENT->DOTS * (f32)(MAP->PEN_TICKS[i] - (TICKS - SEGMENT->TICKS)) / (f32)SEGMENT->TICKS;
      }
      if (DOTS <= 0) {
        break;
      }
      switch (SEGMENT->COLOR) {
      case 0:
        PEN_COLORS(0x60, 0x2E, 0x13, 0xA0, 0x41, 0x0D)
        break;
      case 1:
        PEN_COLORS(0x00, 0x76, 0xA3, 0x0E, 0xAF, 0xDB)
        break;
      case 2:
        PEN_COLORS(0x00, 0x34, 0x71, 0x00, 0x72, 0xBC)
        break;
      default:
        PEN_COLORS(0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF)
        break;
      }
      BRIGHTNESS = MAP->PEN_BRIGHTNESS[i] / 100.0f;
      CLOCK = MAP->PEN_CLOCK;
      if (CLOCK < PEN_CLOCK_HALF) {
        RED = (s32)(BRIGHTNESS * Ease(EASE_LINEAR, RED_A, RED_B, CLOCK, (f32)PEN_CLOCK_HALF));
        GREEN = (s32)(BRIGHTNESS * Ease(EASE_LINEAR, GREEN_A, GREEN_B, MAP->PEN_CLOCK, (f32)PEN_CLOCK_HALF));
        BLUE = (s32)(BRIGHTNESS * Ease(EASE_LINEAR, BLUE_A, BLUE_B, MAP->PEN_CLOCK, (f32)PEN_CLOCK_HALF));
        FULL = 0xFF;
      } else {
        RED = (s32)(BRIGHTNESS * Ease(EASE_LINEAR, RED_B, RED_A, CLOCK - PEN_CLOCK_HALF, (f32)PEN_CLOCK_HALF));
        GREEN = (s32)(BRIGHTNESS * Ease(EASE_LINEAR, GREEN_B, GREEN_A, MAP->PEN_CLOCK - PEN_CLOCK_HALF, (f32)PEN_CLOCK_HALF));
        BLUE = (s32)(BRIGHTNESS * Ease(EASE_LINEAR, BLUE_B, BLUE_A, MAP->PEN_CLOCK - PEN_CLOCK_HALF, (f32)PEN_CLOCK_HALF));
        FULL = 0xFF;
      }
      ALPHA = FULL * MAP->ALPHA * MAP->PENS_ALPHA / (0xFF * 0xFF);
      TexturesInitTexObj(MAP->MARKS, &TEXTURE, PICTURE_DOT);
      GXLoadTexObj(&TEXTURE, 0);
      PSMTXTrans(MATRIX, MAP->X, MAP->Y, 0.0f);
      GXCacheCurrentMtx(0);
      GXLoadPosMtxImm(MATRIX, 0);
      for (k = 0; k < DOTS; k++) {
        HALF = 0.5f * (4.0f * MAP->SCALE * SEGMENT->WIDTH / 100.0f);
        if (SEGMENT->FLAGS & ROUTE_EASED) {
          TIME = Ease(EASE_LINEAR, 0.0f, 1.0f, k, SEGMENT->DOTS);
        } else {
          TIME = (f32)k / (f32)SEGMENT->DOTS;
        }
        OLD_X = X;
        X = MAP->SCALE * SplineBetween(SEGMENT->PLACES[0], SEGMENT->PLACES[2], SEGMENT->PLACES[4], SEGMENT->PLACES[6], TIME);
        OLD_Y = Y;
        Y = MAP->SCALE * SplineBetween(SEGMENT->PLACES[1], SEGMENT->PLACES[3], SEGMENT->PLACES[5], SEGMENT->PLACES[7], TIME);
        if (k == 0) {
          OLD_X = X;
          OLD_Y = Y;
        }
        // seven pixels of line, then five of nothing
        if (SEGMENT->FLAGS & ROUTE_DASHED) {
          f32 STEP_X = X - OLD_X;
          f32 STEP_Y = Y - OLD_Y;
          DISTANCE += sqrtf(STEP_X * STEP_X + STEP_Y * STEP_Y);
          if (remainder_of(DISTANCE, 12.0f) >= 7.0f) {
            continue;
          }
        }
        GXBegin(0x98, 0, 4);
        draw_square(X, Y, HALF, RED, GREEN, BLUE, ALPHA);
        GX_BATCH_END();
      }
      // the head points where the last step went
      if ((SEGMENT->FLAGS & ROUTE_KEEPS_HEAD) || MAP->PEN_TICKS[i] <= TICKS) {
        HEAD_ALPHA = 0xFF * MAP->ALPHA * MAP->PENS_ALPHA / (0xFF * 0xFF);
        TexturesInitTexObj(MAP->MARKS, &TEXTURE, PICTURE_HEAD);
        GXLoadTexObj(&TEXTURE, 0);
        {
          f32 STEP_X = X - OLD_X;
          f32 STEP_Y = Y - OLD_Y;
          f32 ANGLE;
          // no division by 0
          if (0.0f == STEP_X) {
            STEP_X = 1e-9f;
          }
          ANGLE = atan(STEP_Y / STEP_X);
          // half a turn for a step to the left, and a quarter because the picture points up
          TIME = ANGLE;
          if (STEP_X < 0.0f) {
            TIME += 3.1415920f;
          }
          TIME += 1.5707960f;
        }
        PSMTXTrans(TO_ORIGIN, -X, -Y, 0.0f);
        PSMTXRotRad(TURN, 'z', TIME);
        PSMTXTrans(BACK, X + MAP->X, Y + MAP->Y, 0.0f);
        PSMTXConcat(TURN, TO_ORIGIN, MATRIX);
        PSMTXConcat(BACK, MATRIX, MATRIX);
        GXCacheCurrentMtx(0);
        GXLoadPosMtxImm(MATRIX, 0);
        GXBegin(0x98, 0, 4);
        CENTER = 0.5f;
        SIZE = 32.0f * MAP->SCALE;
        draw_square(X, Y, CENTER * SIZE, RED, GREEN, BLUE, HEAD_ALPHA);
        GX_BATCH_END();
      }
      n++;
    }
    i++;
  }
}
#pragma pop

// a line of a map, a filled rectangle. no map has any
typedef struct GMapLine {
  s16 X;
  s16 Y;
  s16 END_X;
  s16 END_Y;
} GMapLine;

typedef struct GMapLines {
  u16 PICTURE;
  // up to the one with X -1
  GMapLine *LINES;
} GMapLines;

#define PICTURE_HEADER(TEXTURES, INDEX) PORT_PTR(ResFixA, TexturesGet(TEXTURES, INDEX)->a)

#ifdef __MWERKS__
#define QUEUE_ROUTES(MAP) Gfx2DSetCall((sptr)(GMapDrawRoutes), MAP)
#else
void port_gfx2d_801D34A4(void *MAP) { GMapDrawRoutes((GMap *)MAP); }
#define QUEUE_ROUTES(MAP) port_gfx2d_draw_action(port_gfx2d_801D34A4, MAP)
#endif

#pragma push
#pragma use_lmw_stmw on
// draws the picture, the countries, the routes and the flags, each a step in front of the one before
void GMapDraw(GMap *MAP) {
  GMapLine *LINE;
  f32 WIDTH;
  ResFixA *PICTURE;
  GMapLines *LINES;
  f32 HEIGHT;
  ResFixPair *ENTRY;
  s32 i;
  GMapRegion *REGION;
  GMapFlag *FLAG;
  u16 INDEX;

  Gfx2DStateBegin();
  Gfx2DStateTransform(MAP->X, MAP->Y, MAP->INDEX * 10 + MAP_DEPTH, MAP->SCALE);
  Gfx2DStateAlpha(MAP->ALPHA);
  Gfx2DStateEnd();
  Gfx2DStateBegin();
  Gfx2DStatePicture(MAP->PICTURES, 0, 0x11);
  PORT_WIDE_PICTURE(&Gfx2DQueue->st.a, MAP->FILE_NAME);
  Gfx2DStateEnd();
  PICTURE = PICTURE_HEADER(MAP->PICTURES, 0);
  WIDTH = PICTURE->width;
  HEIGHT = PICTURE->height;
  // the map in a wide picture, see fepor_wide_gmap
  if (!PORT_WIDE_GMAP(MAP->PICTURES, MAP->FILE_NAME, MAP->X, MAP->Y, MAP->SCALE, WIDTH, HEIGHT)) {
    Gfx2DBeginDraw(1);
    Gfx2DSetCorner1(0.0f, 0.0f, 0.0f, 0.0f);
    Gfx2DSetCorner2(WIDTH, HEIGHT, WIDTH, HEIGHT);
    Gfx2DSetColor(0xFF, 0xFF, 0xFF, 0xFF);
    Gfx2DEndDraw();
  }
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(-1.0f);
  Gfx2DStateEnd();
  LINES = MAP->DEFINITION->LINES;
  if (LINES != NULL) {
    LINE = LINES->LINES;
    Gfx2DStateBegin();
    Gfx2DStatePicture(MAP->PICTURES, LINES->PICTURE, 0x11);
    Gfx2DStateEnd();
    while (LINE->X != -1) {
      Gfx2DBeginDraw(1);
      Gfx2DSetCorner1(LINE->X, LINE->Y, LINE->X, LINE->Y);
      Gfx2DSetCorner2(LINE->END_X, LINE->END_Y, LINE->END_X, LINE->END_Y);
      Gfx2DSetColor(0x17, 0x2E, 0x56, 0xFF);
      Gfx2DEndDraw();
      LINE++;
    }
  }
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(-1.0f);
  Gfx2DStateEnd();
  for (i = 0; i < GMAP_REGIONS; i++) {
    REGION = &MAP->REGIONS[i];
    if (REGION->STATE) {
      PICTURE = PICTURE_HEADER(MAP->PICTURES, REGION->PICTURE);
      WIDTH = PICTURE->width;
      HEIGHT = PICTURE->height;
      Gfx2DStateBegin();
      Gfx2DStatePicture(MAP->PICTURES, REGION->PICTURE, 0x10);
      Gfx2DStateEnd();
      Gfx2DBeginDraw(1);
      Gfx2DSetRect(REGION->X, REGION->Y, WIDTH, HEIGHT);
      Gfx2DSetColor(REGION->R, REGION->G, REGION->B, REGION->ALPHA * 0xFF / 0xFF);
      Gfx2DEndDraw();
    }
  }
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(-1.0f);
  Gfx2DStateEnd();
  if (MAP->DEFINITION->ROUTES != NULL) {
    Gfx2DStateBegin();
    Gfx2DStatePicture(MAP->MARKS, 0, 0x10);
    Gfx2DStateEnd();
    Gfx2DBeginDraw(0xB);
    QUEUE_ROUTES(&GMAP_SLOTS[MAP->INDEX]);
    Gfx2DEndDraw();
  }
  Gfx2DStateBegin();
  Gfx2DStateTransform(MAP->X, MAP->Y, FLAGS_DEPTH, MAP->SCALE);
  Gfx2DStateEnd();
  for (i = 0; i < GMAP_FLAGS; i++) {
    FLAG = &MAP->FLAG_MARKS[i];
    if (FLAG->STATE) {
      INDEX = FLAG->PICTURE + FIRST_FLAG_PICTURE;
      ENTRY = TexturesGet(MAP->MARKS, INDEX);
      WIDTH = PORT_PTR(ResFixA, ENTRY->a)->width;
      HEIGHT = PORT_PTR(ResFixA, ENTRY->a)->height;
      Gfx2DStateBegin();
      if (PORT_PTR(ResFixB, ENTRY->b) != NULL) {
        Gfx2DStatePalettePicture(MAP->MARKS, INDEX, 0, 0x10);
      } else {
        Gfx2DStatePicture(MAP->MARKS, INDEX, 0x10);
      }
      Gfx2DStateEnd();
      Gfx2DBeginDraw(1);
      Gfx2DSetRect(FLAG->X, FLAG->Y, WIDTH, HEIGHT);
      Gfx2DSetDrawAlpha(FLAG->ALPHA);
      Gfx2DEndDraw();
    }
  }
  Gfx2DStateBegin();
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateEnd();
}
#pragma pop

// black without alpha, one for each place that starts from it
extern const GXColor lbl_8037AA28;
extern const GXColor lbl_8037AA2C;

static inline void set_effect_rgba(MuEffectData *EFFECT, u8 RED, u8 GREEN, u8 BLUE, u8 ALPHA, const GXColor *START) {
  GXColor COLOR = *START;
  COLOR.r = RED;
  COLOR.g = GREEN;
  COLOR.b = BLUE;
  COLOR.a = ALPHA;
  set_effect_color(&EFFECT->COLOR, COLOR);
}

// fades a ring in or out through the alpha of its effect
static inline void move_point(GMapPoint *POINT) {
  MuEffectProc *EFFECT;
  u8 BLUE;
  u8 GREEN;
  u8 RED;
  s32 ALPHA;
  EFFECT = POINT->EFFECT;
  if (EFFECT != NULL) {
    GXColor COLOR = EFFECT->W.DATA->COLOR;
    RED = COLOR.r;
    GREEN = COLOR.g;
    BLUE = COLOR.b;
  }
  switch (POINT->STATE) {
  case POINT_COMES:
    ALPHA = POINT->ALPHA + 5;
    if ((s16)ALPHA >= 0xFF) {
      POINT->STATE = POINT_SHOWN;
      ALPHA = 0xFF;
    }
    POINT->ALPHA = ALPHA;
    if (EFFECT != NULL) {
      set_effect_rgba(EFFECT->W.DATA, RED, GREEN, BLUE, POINT->ALPHA, &lbl_8037AA28);
    }
    break;
  case POINT_OFF:
  case POINT_SHOWN:
    break;
  default:
    break;
  case POINT_GOES:
    ALPHA = (s16)POINT->ALPHA - 5;
    if ((s16)ALPHA <= 0) {
      POINT->STATE = POINT_OFF;
      if (EFFECT != NULL) {
        ProcEnd(PROC_OF(POINT->EFFECT));
        POINT->EFFECT = NULL;
      }
    } else {
      POINT->ALPHA = ALPHA;
      if (EFFECT != NULL) {
        set_effect_rgba(EFFECT->W.DATA, RED, GREEN, BLUE, POINT->ALPHA, &lbl_8037AA2C);
      }
    }
    break;
  }
}

// one tick of a country
static inline void move_region(GMapRegion *REGION) {
  s32 ALPHA;
  switch (REGION->STATE) {
  case REGION_LIGHTS_UP:
    ALPHA = REGION->ALPHA;
    ALPHA += 2;
    if (ALPHA >= 0xFF) {
      REGION->STATE = REGION_SETTLES;
      ALPHA = 0xFF;
    }
    REGION->ALPHA = ALPHA;
    break;
  case REGION_SETTLES:
    ALPHA = REGION->ALPHA;
    ALPHA -= 2;
    if (ALPHA <= REGION_ALPHA) {
      REGION->STATE = REGION_SHOWN;
      ALPHA = REGION_ALPHA;
    }
    REGION->ALPHA = ALPHA;
    break;
  case REGION_SHOWN:
    if (REGION->FLAGS & REGION_FLASH_ONCE) {
      REGION->STATE = REGION_FLASHES_UP;
    }
    if (REGION->FLAGS & REGION_FLASHES) {
      REGION->STATE = REGION_FLASHES_UP;
    }
    break;
  case REGION_FLASHES_UP:
    ALPHA = REGION->ALPHA;
    ALPHA += 2;
    if (ALPHA >= 0xFF) {
      REGION->STATE = REGION_FLASHES_DOWN;
      ALPHA = 0xFF;
    }
    REGION->ALPHA = ALPHA;
    break;
  case REGION_FLASHES_DOWN:
    ALPHA = REGION->ALPHA;
    ALPHA -= 2;
    if (ALPHA <= REGION_ALPHA) {
      ALPHA = REGION_ALPHA;
      if (REGION->FLAGS & REGION_FLASH_ONCE) {
        REGION->FLAGS &= ~(REGION_FLASH_ONCE | REGION_FLASHES);
        REGION->STATE = REGION_SHOWN;
      } else if (REGION->FLAGS & REGION_FLASHES) {
        REGION->FLAGS &= ~REGION_FLASH_ONCE;
        REGION->STATE = REGION_FLASHES_UP;
      } else {
        REGION->STATE = REGION_SHOWN;
      }
    }
    REGION->ALPHA = ALPHA;
    break;
  case REGION_OFF:
    break;
  case REGION_GOES:
    ALPHA = REGION->ALPHA;
    ALPHA -= 2;
    if (ALPHA <= 0) {
      ALPHA = 0;
      REGION->STATE = REGION_OFF;
    }
    REGION->ALPHA = ALPHA;
    break;
  }
}

#pragma push
#pragma use_lmw_stmw on
// moves everything on the map by a tick: the fade, the countries, the rings, the flags, the brightness of the pens and the pens
void GMapUpdate(GMap *MAP) {
  s32 i;
  s32 ALPHA;
  RouteSegment802A29E0 *SEGMENT;
  GMapFlag *FLAG;
  s32 n;
  RouteSegment802A29E0 **ROUTES;
  s32 TICKS;
  s32 DRAWS;

  MAP->PEN_CLOCK = (OSGetTime() / (GAME_OS_BUS_CLOCK / 4 / 1000)) % PEN_CLOCK_LENGTH;
  if (MAP->FLAGS & GMAP_FADES) {
    MAP->FADE_TICK++;
    MAP->ALPHA = Ease(EASE_LINEAR, MAP->FADE_FROM, MAP->FADE_TO, MAP->FADE_TICK, MAP->FADE_TICKS);
    if (MAP->FADE_TICK >= MAP->FADE_TICKS) {
      MAP->FLAGS &= ~GMAP_FADES;
    }
  }
  for (i = 0; i < GMAP_REGIONS; i++) {
    move_region(&MAP->REGIONS[i]);
  }
  for (i = 0; i < GMAP_POINTS; i++) {
    move_point(&MAP->POINTS[i]);
  }
  for (i = 0; i < GMAP_FLAGS; i++) {
    FLAG = &MAP->FLAG_MARKS[i];
    switch (FLAG->STATE) {
    case FLAG_OFF:
    case FLAG_SHOWN:
      break;
    case FLAG_COMES:
      ALPHA = FLAG->ALPHA;
      ALPHA += 10;
      if (ALPHA > 0xFF) {
        FLAG->STATE = FLAG_SHOWN;
        ALPHA = 0xFF;
      }
      FLAG->ALPHA = ALPHA;
      break;
    case FLAG_GOES:
      ALPHA = FLAG->ALPHA;
      ALPHA -= 10;
      if (ALPHA < 0) {
        ALPHA = 0;
        FLAG->STATE = FLAG_OFF;
      }
      FLAG->ALPHA = ALPHA;
      break;
    }

  }
  ALPHA = MAP->PENS_ALPHA;
  if (MAP->FLAGS & GMAP_PENS_HIDDEN) {
    ALPHA -= 10;
    if (ALPHA < 0) {
      ALPHA = 0;
    }
  } else {
    ALPHA += 10;
    if (ALPHA > 0xFF) {
      ALPHA = 0xFF;
    }
  }
  MAP->PENS_ALPHA = ALPHA;
  for (i = 0; i < GMAP_PENS; i++) {
    ALPHA = MAP->PEN_BRIGHTNESS[i];
    if (MAP->FLAGS & (GMAP_PEN_DARK << i)) {
      ALPHA -= 2;
      if (ALPHA < 50) {
        ALPHA = 50;
      }
    } else {
      ALPHA += 2;
      if (ALPHA > 100) {
        ALPHA = 100;
      }
    }
    MAP->PEN_BRIGHTNESS[i] = ALPHA;
  }
  if (MAP->DEFINITION->ROUTES != NULL) {
    i = 0;
    while (1) {
      DRAWS = GMAP_PEN_DRAWS << i;
      if (i >= GMAP_PENS) {
        break;
      }
      if (MAP->DEFINITION->ROUTES[i] == NULL) {
        break;
      }
      TICKS = 0;
      if (MAP->FLAGS & DRAWS) {
        MAP->PEN_TICKS[i]++;
        ROUTES = MAP->DEFINITION->ROUTES;
        for (n = 0;; n++) {
          SEGMENT = &ROUTES[i][n];
          if (SEGMENT->FLAGS & ROUTE_END) {
            MAP->FLAGS &= ~DRAWS;
            break;
          }
          TICKS += SEGMENT->TICKS;
          if (MAP->PEN_TICKS[i] < TICKS) {
            break;
          }
          if (MAP->PEN_TICKS[i] == TICKS && (ROUTES[i][n + 1].FLAGS & ROUTE_BREAK)) {
            MAP->FLAGS &= ~DRAWS;
            break;
          }
        }
      }
      i++;
    }
  }
}
#pragma pop
