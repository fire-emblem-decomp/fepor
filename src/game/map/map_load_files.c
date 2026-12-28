#include "m2c/m2c_prelude.h"
#include "game/map/map_look_literals.h"
#include "game/sound/ambience_reach.h"
#include "game/map/joined_path.h"
#include "game/map/map_look.h"
#include "game/map/map_literals.h"
#include "game/port_os_clock.h"

#include "game/map/map_strings.h"
#include "game/proto/debug_functions.h"
#include "game/proto/system_functions.h"
#include "game/proto/system_functions_apart.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/map_functions.h"
#include "game/proto/ident_base.h"
#include "game/proto/file_cache.h"
#include "game/proto/skeleton.h"
#include "game/proto/GCamera.h"
#include "game/proto/model_file.h"
#include "game/proto/map_sight.h"
#include "game/proto/arena.h"
#include "game/proto/map_shader.h"
#include "game/proto/map_weather.h"
#include "game/proto/sound_manager.h"
#include "game/mtx.h"
#include "game/map/map_record_names.h"
#include "game/map/map_record.h"
#include "game/map/map_grids.h"
#include "game/gfx/light_fog.h"
#include "game/proto/GActor.h"
#include "game/proto/map_unload.h"
#pragma force_active off
#pragma use_lmw_stmw on
#pragma pool_strings on
#pragma readonly_strings on

typedef s64 OSTime;

#ifdef __MWERKS__
#define MAP_MODEL_PREPARE(NODE) ActorPrepare((Obj__34_8005EB40 *)(NODE))
#else
#define MAP_MODEL_PREPARE(NODE) port_gnode_prepare(NODE)
#endif

#ifdef PORT_GAME_SDK
u32 strlen(const char *);
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
OSTime OSGetTime(void);

void PSMTXRotRad(f32 (*)[4], s32, f32);
void PSMTXCopy(f32 (*)[4], f32 (*)[4]);
void PSMTXIdentity(f32 (*)[4]);
#endif

s64 __div2i(s64, s64);

#include "game/sound/script_volumes.h"
#include "game/map/map_light.h"

extern const f32 lbl_80377228;
extern const f32 lbl_8037722C;
extern const f32 lbl_80377230;
extern const f32 lbl_80377234;
extern const f32 lbl_80377238;

#define BUS_CLOCK (GAME_OS_BUS_CLOCK)

static inline char *getName(Map_800416DC *m) {
  return m->NAME;
}

// puts the path of a file of the map together in lbl_802FA300
#define MAP_PATH(NAME) (strcpy(lbl_802FA300, FOLDER), strcat(lbl_802FA300, NAME))
#define MAP_PATH_WITH(NAME, SUFFIX) (MAP_PATH(NAME), strcat(lbl_802FA300, SUFFIX))

static inline s16 take_s16(u8 **CURSOR) {
  PORT_BE16(s16) *VALUE = (PORT_BE16(s16) *)*CURSOR;
  *CURSOR = (u8 *)(VALUE + 1);
  return PORT_RD16(s16, *VALUE);
}

static inline u8 inRange(u8 SIGHT) {
  u8 R = 1;
  if (!((u8)(SIGHT - 1) <= 1U)) {
    R = 0;
  }
  return R;
}

static inline void last_part_of_path(char *NAME, char *PATH) {
  char *SOURCE;
  char LETTER;
  SOURCE = PATH;
  SOURCE += strlen(PATH) - 1;
  while (SOURCE != PATH) {
    LETTER = *--SOURCE;
    if (LETTER == '/' || LETTER == '\\') {
      SOURCE++;
      break;
    }
  }
  while (*SOURCE != 0) {
    if (*SOURCE == '/' || *SOURCE == '\\') {
      break;
    }
    *NAME++ = *SOURCE++;
  }
  *NAME = 0;
}

static inline u8 sel(s32 t, s32 v) {
  return (u8)v & -(t != 0);
}

extern volatile char lbl_80273420[];

static inline void take_light(MapLightData *DATA) {
  if (DATA->ON != 0) {
    lbl_80375534 = DATA->ANGLE_Y;
    lbl_80375535 = DATA->ANGLE_Z;
    lbl_8037553C.r = DATA->AMBIENT.R;
    lbl_8037553C.g = DATA->AMBIENT.G;
    lbl_8037553C.b = DATA->AMBIENT.B;
    lbl_80375538.r = DATA->DIFFUSE.R;
    lbl_80375538.g = DATA->DIFFUSE.G;
    lbl_80375538.b = DATA->DIFFUSE.B;
  }
}

static inline void take_default_light(void) {
  lbl_80375534 = -30;
  lbl_80375535 = -30;
  lbl_8037553C.r = 0x80;
  lbl_8037553C.g = 0x80;
  lbl_8037553C.b = 0x80;
  lbl_80375538.r = 0xFF;
  lbl_80375538.g = 0xFF;
  lbl_80375538.b = 0xFF;
}

static inline void take_extra(Obj8037554C *MAP, MapExtraData *DATA) {
  MAP->EXTRA[0] = DATA->EXTRA[0];
  MAP->EXTRA[1] = DATA->EXTRA[1];
  MAP->EXTRA[2] = DATA->EXTRA[2];
  MAP->EXTRA[3] = DATA->EXTRA[3];
  MAP->EXTRA[4] = DATA->EXTRA[4];
  MAP->EXTRA[5] = DATA->EXTRA[5];
  MAP->EXTRA[6] = DATA->EXTRA[6];
  MAP->EXTRA[7] = DATA->EXTRA[7];
  MAP->FLAGS = PORT_GET_BE32(DATA->FLAGS);
}

static inline void take_default_extra(Obj8037554C *MAP) {
  MAP->EXTRA[0] = 0x18;
  MAP->EXTRA[1] = 0x18;
  MAP->EXTRA[2] = 0x20;
  MAP->EXTRA[3] = 0x20;
  MAP->EXTRA[4] = 0x40;
  MAP->EXTRA[5] = 0;
  MAP->FLAGS = 0;
}

// the skeleton, the model, the textures and the animation of a kind of building
static inline void load_model(Info8037554C *KIND, char *NAME, GNode *NODE, char *FOLDER) {
  ActorInit(NODE);
  MAP_PATH_WITH(NAME, MAP_STRING(SKELETON_SUFFIX));
  NODE->SKELETON = SkeletonLoad(lbl_802FA300);
  MAP_PATH_WITH(NAME, MAP_STRING(MODEL_SUFFIX));
  NODE->MODEL = ModelLoad(lbl_802FA300);
  MAP_PATH_WITH(MAP_STRING(TEXPACK), MAP_STRING(TEXTURE_SUFFIX));
  if (CacheHas(lbl_802FA300)) {
    MAP_PATH_WITH(MAP_STRING(TEXPACK), MAP_STRING(TEXTURE_SUFFIX));
    NODE->TEXTURES = TexturesLoad(lbl_802FA300);
  }
  if (KIND->FLAGS & BUILDING_ANIMATED) {
    MAP_PATH_WITH(NAME, MAP_STRING(ANIMATION_SUFFIX));
    ActorSetAnimation(NODE, lbl_802FA300);
  }
  MAP_MODEL_PREPARE(NODE);
}

static inline void take_bounds(Info8037554C *KIND, u8 **CURSOR) {
  KIND->BOUNDS[0] = DataReadFloat(CURSOR);
  KIND->BOUNDS[1] = DataReadFloat(CURSOR);
  KIND->BOUNDS[2] = DataReadFloat(CURSOR);
  KIND->BOUNDS[3] = DataReadFloat(CURSOR);
  KIND->BOUNDS[4] = DataReadFloat(CURSOR);
  KIND->BOUNDS[5] = DataReadFloat(CURSOR);
}

static inline void take_size(Obj8037554C *MAP, u8 **CURSOR) {
  MAP->W = take_s16(CURSOR);
  MAP->H = take_s16(CURSOR);
  MAP->KIND_COUNT = take_s16(CURSOR);
  MAP->COUNT = take_s16(CURSOR);
}

#pragma opt_loop_invariants off
// loads a map from its folder: the files, the kinds of buildings and the buildings themselves, the light, the mist and the
// sounds. the ground of a battle has the same files under other names
void MapLoadFiles(Obj8037554C *MAP, char *FOLDER) {
  f32 VIEW[3][4];
  u8 *CAPACITY;
  u8 *DESC;
  u8 *CAPACITY_B;
  u8 *DESC_B;
  OSTime STARTED;

  MapUnload(MAP);
  last_part_of_path(MAP->NAME, FOLDER);
  STARTED = OSGetTime();
  switch (MAP->MODE) {
  case MAP_FIELD: {
    f32 HEIGHT_SCALE;
    s32 i;
    Info8037554C *KIND;
    register char *PATH;
    register s32 HIGH;

    MAP_PATH(MAP_STRING(MAP_CMP));
    MAP->ARCHIVE = CacheLoad(lbl_802FA300);
    MAP_PATH(MAP_STRING(MAP_BIN));
    MAP->MAP_FILE = ModuleLoad(lbl_802FA300);
    // the map lies on its back
    PSMTXRotRad(VIEW, 'X', lbl_80377228);
    MAP->SCALE = lbl_8037722C;
    PSMTXCopy(VIEW, MAP->MTX);
    // only the files the chapter has
    MAP_PATH(MAP_STRING(DISPOS_CMP));
#ifdef __MWERKS__
    asm { lis HIGH, lbl_802FA300@ha }
    asm { addi PATH, HIGH, lbl_802FA300@l }
#else
    PATH = lbl_802FA300;
#endif
    if ((u16)CacheGetFlagsOrDisc(PATH) != 0x8000) {
      MAP->DISPOS_ARCHIVE = ModuleLoadWithFlags(PATH, 8);
    }
    MAP_PATH(MAP_STRING(DISPOS_C));
#ifdef __MWERKS__
    asm { lis HIGH, lbl_802FA300@ha }
    asm { addi PATH, HIGH, lbl_802FA300@l }
#else
    PATH = lbl_802FA300;
#endif
    if ((u16)CacheGetFlagsOrDisc(PATH) != 0x8000) {
      MAP->DISPOS_COMMON = ModuleLoad(PATH);
    }
    MAP_PATH(MAP_STRING(DISPOS_N));
#ifdef __MWERKS__
    asm { lis HIGH, lbl_802FA300@ha }
    asm { addi PATH, HIGH, lbl_802FA300@l }
#else
    PATH = lbl_802FA300;
#endif
    if ((u16)CacheGetFlagsOrDisc(PATH) != 0x8000) {
      MAP->DISPOS_NORMAL = ModuleLoad(PATH);
    }
    MAP_PATH(MAP_STRING(DISPOS_H));
#ifdef __MWERKS__
    asm { lis HIGH, lbl_802FA300@ha }
    asm { addi PATH, HIGH, lbl_802FA300@l }
#else
    PATH = lbl_802FA300;
#endif
    if ((u16)CacheGetFlagsOrDisc(PATH) != 0x8000) {
      MAP->DISPOS_HARD = ModuleLoad(PATH);
    }
    MAP_PATH(MAP_STRING(DISPOS_M));
#ifdef __MWERKS__
    asm { lis HIGH, lbl_802FA300@ha }
    asm { addi PATH, HIGH, lbl_802FA300@l }
#else
    PATH = lbl_802FA300;
#endif
    if ((u16)CacheGetFlagsOrDisc(PATH) != 0x8000) {
      MAP->DISPOS_MANIAC = ModuleLoad(PATH);
    }
    // a map file counts heights in parts of a tile, mapcapacity ends with how many
    HEIGHT_SCALE = lbl_80377220;
    if (IdentFind(MAP_STRING(MAPCAPACITY))) {
      CAPACITY = IdentFind2(MAP_STRING(MAPCAPACITY));
      take_size(MAP, &CAPACITY);
      HEIGHT_SCALE = lbl_80377220 / DataReadFloat(&CAPACITY);
    }
    lbl_802D49F8.TAIL.SCALE = HEIGHT_SCALE;
    if (IdentFind(MAP_STRING(MAPEXTRA))) {
      MapExtraData *DATA = (MapExtraData *)IdentFind2(MAP_STRING(MAPEXTRA));
      take_extra(MAP, DATA);
    } else {
      take_default_extra(MAP);
    }
    MapReadFlags(MAP);
    DESC = IdentFind2(MAP_STRING(MAPBUILDDESC));
    MAP->KINDS = ArenaAllocPlain(MAP->KIND_COUNT * sizeof(*MAP->KINDS));
    for (i = 0, KIND = MAP->KINDS; i < MAP->KIND_COUNT; i++, KIND++) {
      char *NAME;
      GNode *NODE;
      take_bounds(KIND, &DESC);
      KIND->FLAGS = DataReadCount(&DESC);
      NAME = PORT_GADDR(char *, DataReadWord(&DESC));
      NODE = &KIND->MDL;
      KIND->NAME = NAME;
      load_model(KIND, NAME, NODE, FOLDER);
    }
    MapReadBuildings(MAP, MAP_STRING(MAPBUILDINST));
    MapUpdateHeights(MAP, 1);
    MapSightInit();
    if (IdentFind(MAP_STRING(MAPLIGHT))) {
      MapLightData *DATA = (MapLightData *)IdentFind2(MAP_STRING(MAPLIGHT));
      take_light(DATA);
    } else {
      take_default_light();
    }
    if (IdentFind(MAP_STRING(MAPFOG))) {
      register MapFogData *DATA = (MapFogData *)IdentFind2(MAP_STRING(MAPFOG));
      // the kind goes up by one when there is mist and is 0 without it, worked out without a branch
      register u8 RESULT;
      register s32 ADJUSTED, WORK, MASK, ENABLED, LEVEL;
#ifdef __MWERKS__
      asm { lbz MASK, 0(DATA) }
      asm { lbz WORK, 1(DATA) }
      asm { extsb ENABLED, MASK }
      asm { neg MASK, ENABLED }
      asm { extsb LEVEL, WORK }
      asm { or WORK, MASK, ENABLED }
      asm { srwi ENABLED, WORK, 31 }
      asm { addi ADJUSTED, LEVEL, 1 }
      asm { neg MASK, ENABLED }
      asm { or MASK, MASK, ENABLED }
      asm { clrlwi ADJUSTED, ADJUSTED, 24 }
#else
      MASK = DATA->ON;
      WORK = DATA->KIND;
      ENABLED = (s8)MASK;
      MASK = -ENABLED;
      LEVEL = (s8)WORK;
      WORK = MASK | ENABLED;
      ENABLED = (u32)WORK >> 31;
      ADJUSTED = LEVEL + 1;
      MASK = -ENABLED;
      MASK = MASK | ENABLED;
      ADJUSTED = ADJUSTED & 0xFF;
#endif
      MASK >>= 31;
#ifdef __MWERKS__
      asm { and RESULT, ADJUSTED, MASK }
#else
      RESULT = ADJUSTED & MASK;
#endif
      lbl_8037552C = RESULT;
      lbl_8037552D = DATA->NEAR_TILES;
      lbl_8037552E = DATA->FAR_TILES;
      lbl_80375530.r = DATA->COLOUR.R;
      lbl_80375530.g = DATA->COLOUR.G;
      lbl_80375530.b = DATA->COLOUR.B;
    } else {
      lbl_8037552C = 0;
    }
    if (IdentFind(MAP_STRING(MAPGRID))) {
      MapGridData *DATA = (MapGridData *)IdentFind2(MAP_STRING(MAPGRID));
      MAP->GRID_COLOUR.a = DATA->ALPHA;
      MAP->GRID_COLOUR.r = DATA->R;
      MAP->GRID_COLOUR.g = DATA->G;
      MAP->GRID_COLOUR.b = DATA->B;
    } else {
      MAP->GRID_COLOUR.a = 0x20;
      MAP->GRID_COLOUR.r = 0xFF;
      MAP->GRID_COLOUR.g = 0xFF;
      MAP->GRID_COLOUR.b = 0xFF;
    }
    {
    char *MAP_NAME = MAP->NAME;
    if (MAP_NAME == NULL) {
      MAP_REVERB = 0;
    } else {
      Rec80146E90 *ROW = SoundGetMapReverb(MAP_NAME);
      if (ROW != NULL) {
        MAP_REVERB = ROW->REVERB;
      } else {
        MAP_REVERB = 0;
      }
    }
    }
    lbl_80375130 = 1;
    CameraSetDepth(lbl_80377220, lbl_80377224);
    break;
  }
  case MAP_BATTLE: {
    GNode *NODE;
    s32 i;
    Info8037554C *KIND;
    char *NAME;

    MAP_PATH(MAP_STRING(BF_CMP));
    MAP->ARCHIVE = CacheLoad(lbl_802FA300);
    MAP_PATH(MAP_STRING(MAP_BIN));
    MAP->MAP_FILE = ModuleLoad(lbl_802FA300);
    PSMTXIdentity(VIEW);
    MAP->SCALE = lbl_80377230;
    PSMTXCopy(VIEW, MAP->MTX);
    if (IdentFind(MAP_STRING(MAPCAPACITY_B))) {
      CAPACITY_B = IdentFind2(MAP_STRING(MAPCAPACITY_B));
      take_size(MAP, &CAPACITY_B);
      DataReadFloat(&CAPACITY_B);
    }
    if (IdentFind(MAP_STRING(MAPEXTRA_B))) {
      MapExtraData *DATA = (MapExtraData *)IdentFind2(MAP_STRING(MAPEXTRA_B));
      take_extra(MAP, DATA);
    } else {
      take_default_extra(MAP);
    }
    MapReadFlags(MAP);
    DESC_B = IdentFind2(MAP_STRING(MAPBUILDDESC_B));
    MAP->KINDS = ArenaAllocPlain(MAP->KIND_COUNT * sizeof(*MAP->KINDS));
    for (i = 0, KIND = MAP->KINDS; i < MAP->KIND_COUNT; i++, KIND++) {
      take_bounds(KIND, &DESC_B);
      KIND->FLAGS = DataReadCount(&DESC_B);
      NAME = PORT_GADDR(char *, DataReadWord(&DESC_B));
      NODE = &KIND->MDL;
      KIND->NAME = NAME;
      load_model(KIND, NAME, NODE, FOLDER);
    }
    MapReadBuildings(MAP, MAP_STRING(MAPBUILDINST_B));
    if (IdentFind(MAP_STRING(MAPLIGHT_B))) {
      MapLightData *DATA = (MapLightData *)IdentFind2(MAP_STRING(MAPLIGHT_B));
      take_light(DATA);
    } else {
      take_default_light();
    }
    if (IdentFind(MAP_STRING(MAPFOG_B))) {
      register MapFogData *DATA = (MapFogData *)IdentFind2(MAP_STRING(MAPFOG_B));
      register u8 RESULT;
      register s32 ADJUSTED, WORK, MASK, ENABLED, LEVEL;
#ifdef __MWERKS__
      asm { lbz MASK, 0(DATA) }
      asm { lbz WORK, 1(DATA) }
      asm { extsb ENABLED, MASK }
      asm { neg MASK, ENABLED }
      asm { extsb LEVEL, WORK }
      asm { or WORK, MASK, ENABLED }
      asm { srwi ENABLED, WORK, 31 }
      asm { addi ADJUSTED, LEVEL, 1 }
      asm { neg MASK, ENABLED }
      asm { or MASK, MASK, ENABLED }
      asm { clrlwi ADJUSTED, ADJUSTED, 24 }
#else
      MASK = DATA->ON;
      WORK = DATA->KIND;
      ENABLED = (s8)MASK;
      MASK = -ENABLED;
      LEVEL = (s8)WORK;
      WORK = MASK | ENABLED;
      ENABLED = (u32)WORK >> 31;
      ADJUSTED = LEVEL + 1;
      MASK = -ENABLED;
      MASK = MASK | ENABLED;
      ADJUSTED = ADJUSTED & 0xFF;
#endif
      MASK >>= 31;
#ifdef __MWERKS__
      asm { and RESULT, ADJUSTED, MASK }
#else
      RESULT = ADJUSTED & MASK;
#endif
      lbl_8037552C = RESULT;
      lbl_8037552D = DATA->NEAR_TILES;
      lbl_8037552E = DATA->FAR_TILES;
      lbl_80375530.r = DATA->COLOUR.R;
      lbl_80375530.g = DATA->COLOUR.G;
      lbl_80375530.b = DATA->COLOUR.B;
    } else {
      lbl_8037552C = 0;
    }
    lbl_80375130 = 0xF;
    CameraSetDepth(lbl_80377234, lbl_80377238);
    break;
  }
  }
  CacheLoad(MAP_STRING(COMMON_CMP));
  MAP->TEXTURES = TexturesLoad(MAP_STRING(COMMON_TPL));
  MAP->SHADER = MapShaderStart();
  MAP->WEATHER = MapWeatherStart();
  MAP->FLAGS |= MAP_LOADED;
  MapWeatherRefresh(MAP->WEATHER);
  switch (MAP->MODE) {
  case 0:
    MapSightUpdate();
    MapSightApply();
    if (has_fog_of_war()) {
      SoundSetFog(1);
    } else {
      SoundSetFog(0);
    }
    break;
  }
  set_map_light(MAP);
  set_map_mist(MAP);
  MapPlaySounds(MAP, MAP->NAME);
#ifdef PORT_AURORA
  DebugPrint(MAP_STRING(LOG_LOAD_TIME), OSTicksToMilliseconds(OSGetTime() - STARTED));
#else
  DebugPrint(MAP_STRING(LOG_LOAD_TIME), (OSGetTime() - STARTED) / ((BUS_CLOCK / 4) / 1000));
#endif
}
