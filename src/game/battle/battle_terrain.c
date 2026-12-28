#include "m2c/m2c_prelude.h"
#ifndef __MWERKS__
#ifdef PORT_AURORA
#include <new>
#else
inline void *operator new(PORT_SIZE_T, void *STORAGE) { return STORAGE; }
#endif
#endif

#include "game/window_and_item_vtbl.h"
#include "game/game_new.h"
#include "game/proto/battle_terrain.h"
#include "game/proto/tex_db.h"
#include "game/proto/map_unload.h"
#ifndef __MWERKS__
#include "game/widget/texdb.h"
PORT_C_ENTRY void TerrainDraw(void);
#include "game/str_lifecycle.h"
#endif
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_lbl_80281050(const char **P) {
  P[0] = "TEXT";
  P[1] = "param.dbx";
  P[2] = "roomFlag";
  P[3] = "footEffect";
  P[4] = "footSound";
  P[5] = "terrain";
  P[6] = "BattleTerrain";
  P[7] = "default";
  P[8] = "string constructor: n > max_size\012";
  P[9] = "basic_string::length error.  Resizing out of range\012";
  P[10] = "Memory allocation failure";
}

/* tu file TerrainNewFromConfig */
#pragma push
#include "game/strraw.h"

PORT_C_BEGIN
void *MapGetCurrent(void);
PORT_C_END
#ifdef __MWERKS__
void MapLoadFiles(void *MAP, char *NAME);
#else
#include "game/map/map_record.h"
PORT_C_ENTRY void MapLoadFiles(Map_800416DC *MAP, char *NAME);
#endif
#ifdef __MWERKS__
void __dt__3StrFv(StrRaw *STRING, s32 DELETES);
StrRaw *__ct__3StrFPCcRC5Alloc(StrRaw *STRING, char *TEXT, void *ALLOCATOR);
void *WidgetCreateFromConfig(void *STORAGE, void *SOURCE, void *CONFIG);
#else
#include "game/widget/widget_record.h"
struct ResIface;
PORT_C_ENTRY Widget800DFFEC *WidgetCreateFromConfig(Widget800DFFEC *, ResIface *, void *);
#endif
#ifdef PORT_GAME_SDK
u32 strlen(const char *);
#endif
PORT_C_BEGIN
extern u8 lbl_80376390;
PORT_C_END

static inline StrRaw *assign(StrRaw *STRING, const char *TEXT) {
  return (StrRaw *)StrAssignChars(STRING, (sptr) TEXT, strlen(TEXT));
}

#pragma force_active on
#include "game/battle/battle_terrain_record.h"
#ifdef __MWERKS__
// the terrain of a battle from the parameters of a layout, the key "terrain" names its map
void *TerrainNewFromConfig(void *STORAGE, void *SOURCE, void *CONFIG) {
  StrRaw NAME;
  StrRaw KEY;
  u8 ALLOCATOR;
  char *MAP_NAME;

  Terrain80167050 *TERRAIN = (Terrain80167050 *)STORAGE;
  WidgetCreateFromConfig(&TERRAIN->BASE, SOURCE, CONFIG);
  TERRAIN->BASE.VT = VTABLE_ADDRESS_8028E1BC(lbl_8029DDD0);
  NAME.cap = 0;
  NAME.size = 0;
  NAME.data = 0;
  NAME.cap = 0;
  __ct__3StrFPCcRC5Alloc(&KEY, "terrain", &ALLOCATOR);
  assign(&NAME, TexDbFind((Rec800C9A50 *)CONFIG, (u32 *)&KEY).s);
  __dt__3StrFv(&KEY, -1);
  MAP_NAME = StrChars(&NAME);
  MapLoadFiles(MapGetCurrent(), MAP_NAME);
  lbl_80376390 = 1;
  __dt__3StrFv(&NAME, -1);
  return STORAGE;
}
#else
Terrain80167050::Terrain80167050(ResIface *SOURCE, Rec800C9A50 *CONFIG)
  : Widget800DFFEC(SOURCE, CONFIG), ROOMFLAG(0), FOOTEFFECT(0), FOOTSOUND(0) {
  CfgVal NAME = port_texdb_value(CONFIG, "terrain");
  MapLoadFiles(static_cast<Map_800416DC *>(MapGetCurrent()), NAME.s);
  lbl_80376390 = 1;
}

void *TerrainNewFromConfig(void *STORAGE, void *SOURCE, void *CONFIG) {
  return ::new (STORAGE) Terrain80167050(static_cast<ResIface *>(SOURCE), static_cast<Rec800C9A50 *>(CONFIG));
}
#endif
#pragma pop

/* tu file TerrainNew */
#pragma push
#pragma cplusplus on
#include "game/proto/battle_terrain.h"
#pragma use_lmw_stmw on
#include "game/str.h"
#include "game/str_class_views.h"
#include "game/battle/battle_terrain_record.h"

// a value of a parameter file, as a number
struct Res {
  s32 VALUE;
  u8 PAD[0x1C];
};

// an open parameter file
struct Cfg {
  u8 BYTES[0x60];
};

extern "C" {
#ifdef __MWERKS__
void WidgetCreate(Terrain80167050 *TERRAIN, s32 SOURCE, Str KIND, s32 LABEL, Str LAYER);
#endif
Cfg *__ct__6TTexDbFRC3StrRC3Str(Cfg *STORAGE, const Str &PATH, const Str &TYPE);
#ifdef __MWERKS__
void *__nw__FUl(u32 SIZE);
#endif
}

#ifdef __MWERKS__
inline void *operator new(PORT_SIZE_T SIZE) { return __nw__FUl(SIZE); }

static inline Cfg *open_parameters(Str *FOLDER) {
  Cfg *DATABASE;
  DATABASE = (DATABASE = (Cfg *)__nw__FUl(sizeof(Cfg))) ? __ct__6TTexDbFRC3StrRC3Str(DATABASE, StrConcatChars(*FOLDER, "param.dbx"), Str("TEXT")) : DATABASE;
  return DATABASE;
}

static inline void load_parameters(Terrain80167050 *TERRAIN, Str *FOLDER) {
  Cfg *DATABASE;

  DATABASE = open_parameters(FOLDER);
  TERRAIN->ROOMFLAG = (*(Res (*)(Cfg *DATABASE, Str KEY))&TexDbFind)(DATABASE, Str("roomFlag")).VALUE;
  TERRAIN->FOOTEFFECT = (*(Res (*)(Cfg *DATABASE, Str KEY))&TexDbFind)(DATABASE, Str("footEffect")).VALUE;
  TERRAIN->FOOTSOUND = (*(Res (*)(Cfg *DATABASE, Str KEY))&TexDbFind)(DATABASE, Str("footSound")).VALUE;
  TexDbDestroy((Rec800C9A50 *)DATABASE, 1);
}
#else
static inline void load_parameters(Terrain80167050 *TERRAIN, Str *FOLDER) {
  TTexDb DATABASE(StrConcatChars(*FOLDER, "param.dbx"), Str("TEXT"));
  TERRAIN->ROOMFLAG = port_texdb_value(&DATABASE, "roomFlag").i;
  TERRAIN->FOOTEFFECT = port_texdb_value(&DATABASE, "footEffect").i;
  TERRAIN->FOOTSOUND = port_texdb_value(&DATABASE, "footSound").i;
  TexDbDestroy(&DATABASE, -1);
}
#endif

#pragma force_active on
// the terrain of a battle from its folder: the map in it, and in param.dbx whether it is a room and what steps on it are like
#ifdef __MWERKS__
extern "C" Terrain80167050 *TerrainNew(Terrain80167050 *TERRAIN, s32 SOURCE, s32 LABEL, Str *FOLDER) {
  WidgetCreate(TERRAIN, SOURCE, Str("BattleTerrain"), LABEL, Str("default"));
  TERRAIN->BASE.VT = VTABLE_ADDRESS_8028E1BC(lbl_8029DDD0);
  MapLoadFiles(MapGetCurrent(), StrChars(FOLDER));
  lbl_80376390 = 1;
  load_parameters(TERRAIN, FOLDER);
  return TERRAIN;
}
#else
static StrRaw terrain_string(const char *TEXT, u32 LENGTH) {
  const StrRaw STRING = {LENGTH, LENGTH, const_cast<char *>(TEXT)};
  return STRING;
}

Terrain80167050::Terrain80167050(ResIface *SOURCE, const StrRaw &LABEL)
  : Widget800DFFEC(SOURCE, terrain_string("BattleTerrain", 13), LABEL, terrain_string("default", 7)),
    ROOMFLAG(0), FOOTEFFECT(0), FOOTSOUND(0) {}

extern "C" Terrain80167050 *TerrainNew(Terrain80167050 *STORAGE, ResIface *SOURCE, const StrRaw *LABEL, Str *FOLDER) {
  Terrain80167050 *TERRAIN = ::new (STORAGE) Terrain80167050(SOURCE, *LABEL);
  MapLoadFiles(static_cast<Map_800416DC *>(MapGetCurrent()), FOLDER->p);
  lbl_80376390 = 1;
  load_parameters(TERRAIN, FOLDER);
  return TERRAIN;
}

Terrain80167050::~Terrain80167050() {
  MapUnload(static_cast<Obj_8004141C *>(MapGetCurrent()));
}

void Terrain80167050::v3(void *) {
  TerrainDraw();
}
#endif
#pragma pop
