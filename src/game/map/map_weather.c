#include "m2c/m2c_prelude.h"
#include "game/gx_fifo.h"
#include "game/gx_ids.h"
#include "game/port_wide.h"
#include "game/gx_batch.h"
#include "game/gx_texobj.h"
#include "game/gxcolor.h"
#include "game/mtx.h"
#include "game/vec3.h"
#include "game/port_interp.h"
#include "game/gfx/gfx2d_actions.h"
#include "game/game_new.h"
#include "game/pool.h"
#include "game/map/map_grids.h"
#include "game/map/map_record.h"
#include "game/map/map_look.h"
#include "game/gfx/camera_record.h"
#include "game/map/weather_tables.h"
#include "game/map/weather_strings.h"
#include "game/system/proc_record.h"
#include "game/map/map_weather_script.h"
#include "game/map/map_weather_work.h"
#include "game/map/map_cloud_work.h"
#include "game/map/water_wave_work.h"
#include "game/map/map_sand_storm_work.h"
#include "game/map/map_snow_work.h"
#include "game/map/map_rain_work.h"
#include "game/map/snowflake.h"
#include "game/system/proc_commands.h"
#include "game/proto/system_functions.h"
#include "game/proto/map_functions.h"
#include "game/proto/map_functions_apart.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/map_route.h"
#include "game/proto/gfx_tools.h"
#include "game/proto/GCamera.h"
#include "game/proto/GMaterial.h"
#include "game/proto/GShape.h"
#include "game/proto/gx_cache.h"
#include "game/proto/texture_image.h"
#include "game/proto/arena.h"
#include "game/proto/map_weather.h"
#include "game/proto/sound_manager.h"

// the weather of a map: rain, snow, a blizzard, a sandstorm, the shadows of clouds and the waves that lift a ship

#ifdef PORT_GAME_SDK
f64 sin(f64);
void DCFlushRange(void *, u32);
f32 PSVECMag(Vec *);
void PSVECScale(Vec *, Vec *, f32);
void PSMTXScale(Mtx m, f32 x, f32 y, f32 z);
void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
void PSMTXConcat(Mtx a, Mtx b, Mtx ab);
void PSMTXRotRad(Mtx m, s32 axis, f32 rad);
void C_MTXLightOrtho(Mtx m, f32 t, f32 b, f32 l, f32 r, f32 scaleS, f32 scaleT, f32 transS, f32 transT);
void C_MTXLookAt(Mtx m, Vec *camPos, Vec *camUp, Vec *target);
void GXBegin(s32, s32, u16);
void GXClearVtxDesc(void);
void GXSetVtxDesc(s32, s32);
void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
void GXSetArray(s32, void *, s32);
void GXSetLineWidth(s32, s32);
void GXSetPointSize(s32, s32);
void GXEnableTexOffsets(s32, s32, s32);
void GXLoadPosMtxImm(Mtx m, s32 id);
void GXLoadTexMtxImm(Mtx m, s32 id, s32 type);
void GXLoadTexObj(GXTexObj *obj, s32 id);
#endif
#ifdef __MWERKS__
void *__nw__FUl(u32 SIZE);
void __dl__FPv(void *OBJECT);
#endif

// pictures of zmap/common.tpl
enum {
  PICTURE_CLOUDS = 5,
  PICTURE_SAND,
  PICTURE_SNOWFLAKE,
  PICTURE_SPLASH
};

#define SOUND_FADE 250
#define SOUND_LEVEL 50
// places in the rain are 256ths of a tile
#define RAIN_UNIT 0.00390625f
// rain and splashes also fall 8 tiles outside of the map
#define RAIN_MARGIN 8
#define RAIN_HEIGHT 40

void MapCloudFadeIn(WeatherTextureProc *PROC);
void MapCloudUpdate(WeatherTextureProc *PROC);
void MapCloudFadeOut(WeatherTextureProc *PROC);
void MapCloudInit(WeatherTextureProc *PROC);
void WaterWaveUpdate(WeatherPulseProc *PROC);
void WaterWaveInit(WeatherPulseProc *PROC);
void MapSandStormKill(WeatherHazeProc *PROC);
void MapSandStormUpdate(WeatherHazeProc *PROC);
void MapSandStormInit(WeatherHazeProc *PROC);
void MapSandStormDraw(WeatherHazeProc *PROC);
void MapSnowKill(WeatherParticlesProc *PROC);
void MapSnowUpdate(WeatherParticlesProc *PROC);
void MapSnowAddFlake(WeatherParticlesProc *PROC, Vec FROM, Vec TO);
void MapSnowInit(WeatherParticlesProc *PROC);
void MapSnowDraw(WeatherParticlesProc *PROC);
void KanekoRainUpdate(WeatherRainProc *PROC);
void KanekoRainKill(WeatherRainProc *PROC);
void KanekoRainInit(WeatherRainProc *PROC);
void KanekoRainDraw(WeatherRainProc *PROC);
void KanekoRainMove(WeatherRainProc *PROC);
void KanekoRainSetup(WeatherRainProc *PROC);
void MapWeatherUpdate(void);
void MapWeatherKill(MapWeatherProc *PROC);

ProcWord MAP_CLOUD_SCRIPT[] = {
  0x00001007,
  0x00002003, (ProcWord)STR_E_MAP_CLOUD,
  0x0000100A,
  0x00002004, (ProcWord)MapCloudKill,
  0x0000200F, (ProcWord)MapCloudInit,
  0x0000201A, (ProcWord)MapCloudFadeIn,
  0x0000201A, (ProcWord)MapCloudUpdate,
  0x0000201A, (ProcWord)MapCloudFadeOut,
  0x00000000
};

PORT_STATIC ProcWord WAVES_SCRIPT[] = {
  0x00001007,
  0x00002003, (ProcWord)STR_E_WATER_WAVE,
  0x0000100A,
  0x0000200F, (ProcWord)WaterWaveInit,
  0x0000201A, (ProcWord)WaterWaveUpdate,
  0x00000000
};

ProcWord MAP_SAND_STORM_SCRIPT[] = {
  0x00001007,
  0x00002003, (ProcWord)STR_E_MAP_SAND_STORM,
  0x0000100A,
  0x00002004, (ProcWord)MapSandStormKill,
  0x0000200F, (ProcWord)MapSandStormInit,
  0x0000201A, (ProcWord)MapSandStormUpdate,
  0x00000000
};

// the script has no end of its own, but its last command never ends
PORT_STATIC ProcWord SNOW_SCRIPT[] = {
  0x00001007,
  0x00002003, (ProcWord)STR_E_MAP_SNOW,
  0x0000100A,
  0x00002004, (ProcWord)MapSnowKill,
  0x0000200F, (ProcWord)MapSnowInit,
  0x0000201A, (ProcWord)MapSnowUpdate,
};

PORT_STATIC ProcWord RAIN_SCRIPT[] = {
  0x00002003, (ProcWord)STR_E_KANEKO_RAIN,
  0x00001007,
  0x0000100A,
  0x00002004, (ProcWord)KanekoRainKill,
  0x0000200F, (ProcWord)KanekoRainInit,
  0x0000201A, (ProcWord)KanekoRainUpdate,
  0x00000000
};

ProcWord MAP_WEATHER_SCRIPT[7] = {
  0x00002003, (ProcWord)STR_E_MAP_WEATHER,
  0x00002004, (ProcWord)MapWeatherKill,
  0x0000201A, (ProcWord)MapWeatherUpdate,
  0x00000000
};

PORT_STATIC ProcWord BRIDGE_SCRIPT[] = {
  0x00002003, (ProcWord)STR_E_MAP_WEATHER_BRIDGE,
  0x0000100B,
  0x00000000
};

static const GXColor DROP_COLOR = {255, 255, 255, 0};
static const GXColor DROP_AMBIENT = {255, 255, 255, 0};

static inline Obj8037554C *current_map(void) {
  return (Obj8037554C *)MapGetCurrent();
}

// nothing hides the map: a battle or a menu over it stops the weather
static inline u8 map_is_shown(void) {
  return MapViewIsShown();
}

// starts what the weather of the map puts on it. a battle has no shadows of clouds and no waves
void MapWeatherSetEffect(MapWeatherProc *PROC) {
  Vec POS;
  s32 KIND;
  Proc802B0BB8 *EFFECT;

  PROC->W.KIND = -1;
  POS = lbl_8027E340;
  PROC->W.POS.x = POS.x;
  PROC->W.POS.y = POS.y;
  PROC->W.POS.z = POS.z;
  PROC->W.F44 = 1.0f;
  PROC->W.WAVE_HEIGHT = 0.0f;
  PROC->W.BRIDGE = ProcStart(BRIDGE_SCRIPT, PROC_OF(PROC));
  PROC->W.KIND = MAP_WEATHER;
  if (current_map()->MODE == MAP_BATTLE) {
    KIND = PROC->W.KIND;
    switch (KIND) {
    case WEATHER_RAIN:
      EFFECT = ProcStart(RAIN_SCRIPT, PROC->W.BRIDGE);
      PROC_VIEW_OF(WeatherRainProc, EFFECT)->W.STRENGTH = 60;
      break;
    case WEATHER_LIGHT_RAIN:
      EFFECT = ProcStart(RAIN_SCRIPT, PROC->W.BRIDGE);
      PROC_VIEW_OF(WeatherRainProc, EFFECT)->W.STRENGTH = 30;
      break;
    case WEATHER_HEAVY_RAIN:
      EFFECT = ProcStart(RAIN_SCRIPT, PROC->W.BRIDGE);
      PROC_VIEW_OF(WeatherRainProc, EFFECT)->W.STRENGTH = 100;
      break;
    case WEATHER_SNOW:
    case WEATHER_LIGHT_SNOW:
    case WEATHER_BLIZZARD:
      EFFECT = ProcStart(SNOW_SCRIPT, PROC->W.BRIDGE);
      PROC_VIEW_OF(WeatherParticlesProc, EFFECT)->W.KIND = KIND;
      break;
    case WEATHER_SANDSTORM:
      EFFECT = ProcStart(MAP_SAND_STORM_SCRIPT, PROC->W.BRIDGE);
      PROC_VIEW_OF(WeatherHazeProc, EFFECT)->W.IN_BLIZZARD = 0;
      break;
    }
  } else {
    KIND = PROC->W.KIND;
    switch (KIND) {
    case WEATHER_CLOUDS:
      ProcStart(MAP_CLOUD_SCRIPT, PROC->W.BRIDGE);
      break;
    case WEATHER_CLOUD_SHADOWS:
      ProcStart(MAP_CLOUD_SCRIPT, PROC->W.BRIDGE);
      break;
    case WEATHER_RAIN:
      EFFECT = ProcStart(RAIN_SCRIPT, PROC->W.BRIDGE);
      PROC_VIEW_OF(WeatherRainProc, EFFECT)->W.STRENGTH = 60;
      break;
    case WEATHER_LIGHT_RAIN:
      EFFECT = ProcStart(RAIN_SCRIPT, PROC->W.BRIDGE);
      PROC_VIEW_OF(WeatherRainProc, EFFECT)->W.STRENGTH = 30;
      break;
    case WEATHER_HEAVY_RAIN:
      EFFECT = ProcStart(RAIN_SCRIPT, PROC->W.BRIDGE);
      PROC_VIEW_OF(WeatherRainProc, EFFECT)->W.STRENGTH = 100;
      break;
    case WEATHER_SNOW:
    case WEATHER_LIGHT_SNOW:
    case WEATHER_BLIZZARD:
      EFFECT = ProcStart(SNOW_SCRIPT, PROC->W.BRIDGE);
      PROC_VIEW_OF(WeatherParticlesProc, EFFECT)->W.KIND = KIND;
      break;
    case WEATHER_SANDSTORM:
      EFFECT = ProcStart(MAP_SAND_STORM_SCRIPT, PROC->W.BRIDGE);
      PROC_VIEW_OF(WeatherHazeProc, EFFECT)->W.IN_BLIZZARD = 0;
      break;
    case WEATHER_WAVES:
      ProcStart(WAVES_SCRIPT, PROC->W.BRIDGE);
      break;
    }
  }
}

// starts the process for the weather of a map
Proc802B0BB8 *MapWeatherStart(void) {
  Proc802B0BB8 *PROCESS = ProcStart(MAP_WEATHER_SCRIPT, (Proc802B0BB8 *)PROC_PRIORITY_LOW);
  MapWeatherSetEffect(PROC_VIEW_OF(MapWeatherProc, PROCESS));
  return PROCESS;
}

void MapWeatherUpdate(void) {

}

void MapWeatherKill(MapWeatherProc *PROC) {
  Proc802B0BB8 *BRIDGE = PROC->W.BRIDGE;
  if (BRIDGE != NULL) {
    ProcEnd(BRIDGE);
  }
  PROC->W.BRIDGE = NULL;
}

void KanekoRainUpdate(WeatherRainProc *PROC) {
  if (PROC->W.IN_BATTLE) {
    CameraAddDraw(PASS_TRANSLUCENT, KanekoRainDraw, PROC);
  } else {
    if (!map_is_shown()) return;
    CameraAddDraw(PASS_TRANSLUCENT, KanekoRainDraw, PROC);
  }
  KanekoRainMove(PROC);
}

void KanekoRainKill(WeatherRainProc *PROC) {
  ArenaFreeTagged(PROC->W.LAYERS);
  ArenaFreeTagged(PROC->W.DROPS);
  ArenaFreeTagged(PROC->W.SPLASHES);
  TexturesRelease(PROC->W.TEXTURE);
  ENVStop(STR_SFX_WEATHER_RAIN1, SOUND_FADE);
}

void KanekoRainInit(WeatherRainProc *PROC) {
  KanekoRainSetup(PROC);
}

static inline void splash_corner(const s16 X, const s16 HEIGHT, const s16 Y, const u8 ALPHA, const u8 U, const u8 V) {
  GXPosition3s16(X, HEIGHT, Y);
  GXColor4u8(255, 255, 255, ALPHA);
  GXTexCoord2u8(U, V);
}

static inline GXColor with_alpha(u8 ALPHA, GXColor COLOR) {
  COLOR.a = ALPHA;
  return COLOR;
}

// draws the splashes of the last 8 ticks, which grow and fade, and then the drops, one layer after the other. a layer also falls
// a tile here
#pragma push
#pragma use_lmw_stmw on
#pragma opt_loop_invariants off
#pragma opt_common_subs off
void KanekoRainDraw(WeatherRainProc *PROC) {
  Mtx MAP_MATRIX;
  Mtx MATRIX;
  Mtx SCALE;
  Mtx MOVE;
  Mtx TURN;
  Mtx TO_MIDDLE;
  Mtx TO_CORNER;
  GXTexObj TEXTURE;
  s32 ROW;
  u16 SPLASHES;
  s32 DROPS;
  u8 LAYERS;
  s32 STRENGTH;
  s32 SIZE;
  s32 FADED;
  u8 ALPHA;
  s32 j;
  RainSplash *SPLASH;
  s32 k;
  RainLayer *LAYER;
  f32 ZERO;
  s32 DROP_ALPHA;
  RainLayer *FIRST;
  s32 LAST;
  s32 POINTS;
  s32 i;

  TexturesInitTexObj(PROC->W.TEXTURE, &TEXTURE, PICTURE_SPLASH);
  ROW = GameGetTicks() & (SPLASH_TICKS - 1);
  STRENGTH = PROC->W.STRENGTH;
  SPLASHES = PROC->W.SPLASH_COUNT;
  DROPS = PROC->W.DROP_COUNT;
  LAYERS = PROC->W.LAYER_COUNT;
  PSMTXScale(MAP_MATRIX, PROC->W.SCALE, PROC->W.SCALE, PROC->W.SCALE);
  PSMTXConcat(current_map()->MTX, MAP_MATRIX, MAP_MATRIX);
  PSMTXConcat(*CameraGetView(), MAP_MATRIX, MAP_MATRIX);
  // just above the ground
  PSMTXScale(SCALE, RAIN_UNIT, -RAIN_UNIT, RAIN_UNIT);
  PSMTXTrans(MOVE, 0.0f, -1.01f, 0.0f);
  PSMTXConcat(SCALE, MOVE, MATRIX);
  PSMTXConcat(MAP_MATRIX, MATRIX, MATRIX);
  GXLoadPosMtxImm(MATRIX, GX_PNMTX0);
  GXCacheCurrentMtx(GX_PNMTX0);
  GXClearVtxDesc();
  GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
  GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
  GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
  GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
  GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
  GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U8, 0);
  GXCacheNumTexGens(1);
  GXCacheTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
  GXLoadTexObj(&TEXTURE, GX_TEXMAP0);
  GXCacheNumChans(1);
  GXCacheChanCtrl(GX_COLOR0A0, 0, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
  GXCacheNumTevStages(1);
  GXCacheTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
  GXCacheTevOp(GX_TEVSTAGE0, GX_MODULATE);
  GXCacheBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
  GXCacheZMode(1, GX_LEQUAL, 0);
  GXCacheCullMode(GX_CULL_NONE);
  GXBegin(GX_QUADS, GX_VTXFMT0, SPLASHES * 4 * SPLASH_TICKS);
  // the row of this tick is the oldest one, it gets new splashes after the drawing
  for (k = SPLASH_TICKS - 1, FADED = 217; k >= 0; k--, FADED -= 31) {
    j = SPLASHES - 1;
    ALPHA = ((255 - FADED) & 0xFF) * STRENGTH / 100;
    SIZE = (s16)((k + 1) * 4);
    SPLASH = PROC->W.SPLASHES + SPLASHES * ROW;
    for (; j >= 0; j--) {
      splash_corner(SPLASH->X - SIZE, SPLASH->HEIGHT, SPLASH->Y - SIZE, ALPHA, 0, 0);
      splash_corner(SPLASH->X + SIZE, SPLASH->HEIGHT, SPLASH->Y - SIZE, ALPHA, 1, 0);
      splash_corner(SPLASH->X + SIZE, SPLASH->HEIGHT, SPLASH->Y + SIZE, ALPHA, 1, 1);
      splash_corner(SPLASH->X - SIZE, SPLASH->HEIGHT, SPLASH->Y + SIZE, ALPHA, 0, 1);
      SPLASH++;
    }
    ROW = (ROW + 1) & (SPLASH_TICKS - 1);
  }
  GX_BATCH_END();
  GXClearVtxDesc();
  GXSetVtxDesc(GX_VA_POS, GX_INDEX16);
  GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
#ifdef PORT_AURORA
  GXSETARRAY(GX_VA_POS, PROC->W.DROPS, PROC->W.DROP_COUNT * sizeof(RainDrop), sizeof(RainPoint), true);
#else
  GXSetArray(GX_VA_POS, PROC->W.DROPS, sizeof(RainPoint));
#endif
  GXCacheNumChans(1);
  GXCacheMatColor(GX_COLOR0A0, with_alpha(DROP_ALPHA = STRENGTH * 32 / 100, DROP_COLOR));
  GXCacheAmbColor(GX_COLOR0A0, with_alpha(DROP_ALPHA, DROP_AMBIENT));
  GXCacheChanCtrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_NONE, GX_AF_NONE);
  GXCacheNumTexGens(0);
  GXCacheNumTevStages(1);
  GXCacheTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP_NULL, GX_COLOR0A0);
  GXCacheTevOp(GX_TEVSTAGE0, GX_PASSCLR);
  FIRST = PROC->W.LAYERS;
  PSMTXTrans(TO_MIDDLE, PROC->W.MAP_WIDTH / 2, 0.0f, PROC->W.MAP_HEIGHT / 2);
  PSMTXTrans(TO_CORNER, -PROC->W.MAP_WIDTH / 2, 0.0f, -PROC->W.MAP_HEIGHT / 2);
  PSMTXScale(SCALE, RAIN_UNIT, -RAIN_UNIT, RAIN_UNIT);
  GXSetLineWidth(6, GX_TO_ZERO);
  POINTS = DROPS * 2;
  ZERO = 0.0f;
  LAYER = FIRST;
  LAST = POINTS - 1;
  PORT_INTERP_GROUP(PROC, FIRST, 0, 0.0f, 1);
  for (i = 0; i < LAYERS; LAYER++, i++) {
    if (!(LAYER->HEIGHT < ZERO)) {
      s32 POINT;
      PSMTXTrans(MOVE, ZERO, LAYER->HEIGHT, ZERO);
      PSMTXRotRad(TURN, 'Y', 0.017453292f * LAYER->ANGLE);
      PSMTXConcat(MOVE, SCALE, MATRIX);
      PSMTXConcat(TO_CORNER, MATRIX, MATRIX);
      PSMTXConcat(TURN, MATRIX, MATRIX);
      PSMTXConcat(TO_MIDDLE, MATRIX, MATRIX);
      PSMTXConcat(MAP_MATRIX, MATRIX, MATRIX);
      GXLoadPosMtxImm(MATRIX, GX_PNMTX0);
      GXCacheCurrentMtx(GX_PNMTX0);
      PORT_INTERP_MEMBER(i, -LAYER->HEIGHT);
      GXBegin(GX_LINES, GX_VTXFMT0, POINTS);
      for (POINT = LAST; POINT >= 0; POINT--) {
#ifdef PORT_AURORA
        GXPosition1x16((u16)POINT);
#else
        GXWGFifo.s16 = POINT;
#endif
      }
      GX_BATCH_END();
      LAYER->HEIGHT -= 1.0f;
    }
  }
}
#pragma pop

static inline RainSplash *splash_row(WeatherRainProc *PROC, s32 ROW) {
  return PROC->W.SPLASHES + PROC->W.SPLASH_COUNT * ROW;
}

// new splashes in place of the oldest ones, and a new layer of drops from the top on every fourth tick. the first time all layers
// get a height, so the rain is already falling
#pragma push
#pragma use_lmw_stmw on
void KanekoRainMove(WeatherRainProc *PROC) {
  u32 WIDTH;
  u32 HEIGHT;
  RainSplash *SPLASH;
  s32 i;
  f32 UNIT;

  WIDTH = (PROC->W.MAP_WIDTH + 2 * RAIN_MARGIN) << 8;
  HEIGHT = (PROC->W.MAP_HEIGHT + 2 * RAIN_MARGIN) << 8;
  SPLASH = splash_row(PROC, GameGetTicks() & (SPLASH_TICKS - 1));
  if (PROC->W.IN_BATTLE) {
    for (i = 0; i < PROC->W.SPLASH_COUNT; i++) {
      SPLASH->X = GetVisualRnd() % WIDTH - (RAIN_MARGIN << 8);
      SPLASH->Y = GetVisualRnd() % HEIGHT - (RAIN_MARGIN << 8);
      SPLASH->HEIGHT = 0;
      SPLASH++;
    }
  } else {
    UNIT = 256.0f;
    for (i = 0; i < PROC->W.SPLASH_COUNT; i++) {
      SPLASH->X = GetVisualRnd() % WIDTH - (RAIN_MARGIN << 8);
      SPLASH->Y = GetVisualRnd() % HEIGHT - (RAIN_MARGIN << 8);
      SPLASH->HEIGHT = UNIT * MapGetCornerHeight(&lbl_802D49F8, (s8)(SPLASH->X >> 8), (s8)(SPLASH->Y >> 8), 0);
      SPLASH++;
    }
  }
  if (PROC->W.FIRST_TICK) {
    for (i = 0; i < PROC->W.LAYER_COUNT; i++) {
      if (!(PROC->W.LAYERS[i].HEIGHT >= 0.0f)) {
        PROC->W.LAYERS[i].HEIGHT = (i * RAIN_HEIGHT) / PROC->W.LAYER_COUNT;
        PROC->W.LAYERS[i].ANGLE = GetVisualRnd() % 360;
      }
    }
    PROC->W.FIRST_TICK = 0;
  } else if ((GameGetTicks() & 3) == 0) {
    for (i = 0; i < PROC->W.LAYER_COUNT; i++) {
      if (!(PROC->W.LAYERS[i].HEIGHT >= 0.0f)) {
        PROC->W.LAYERS[i].HEIGHT = (f32)RAIN_HEIGHT;
        PROC->W.LAYERS[i].ANGLE = GetVisualRnd() % 360;
        break;
      }
    }
  }
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
void KanekoRainSetup(WeatherRainProc *PROC) {
  RainDrop *DROP;
  u32 WIDTH;
  u32 HEIGHT;
  s32 i;
  s32 j;

  PROC->W.FIRST_TICK = 1;
  PROC->W.DROP_COUNT = 256;
  PROC->W.SPLASH_COUNT = 256;
  PROC->W.LAYER_COUNT = 16;
  if (current_map()->MODE == MAP_BATTLE) {
    PROC->W.IN_BATTLE = 1;
    PROC->W.MAP_WIDTH = 32;
    PROC->W.MAP_HEIGHT = 24;
    PROC->W.SCALE = 5;
  } else {
    PROC->W.IN_BATTLE = 0;
    PROC->W.MAP_WIDTH = lbl_802D49F8.W;
    PROC->W.MAP_HEIGHT = lbl_802D49F8.H;
    PROC->W.SCALE = 1;
  }
  PROC->W.TEXTURE = TexturesLoad(STR_ZMAP_COMMON_TPL);
  PROC->W.SPLASHES = ArenaAllocPlain(PROC->W.SPLASH_COUNT * SPLASH_TICKS * sizeof(RainSplash));
  PROC->W.DROPS = ArenaAllocPlain(PROC->W.DROP_COUNT * 2 * sizeof(RainPoint));
  DROP = PROC->W.DROPS;
  WIDTH = (PROC->W.MAP_WIDTH + 2 * RAIN_MARGIN) << 8;
  HEIGHT = (PROC->W.MAP_HEIGHT + 2 * RAIN_MARGIN) << 8;
  for (i = 0; i < PROC->W.DROP_COUNT * 2; i += 2) {
    DROP->TOP.X = DROP->BOTTOM.X = GetVisualRnd() % WIDTH - (RAIN_MARGIN << 8);
    DROP->TOP.Y = DROP->BOTTOM.Y = GetVisualRnd() % HEIGHT - (RAIN_MARGIN << 8);
    DROP->TOP.HEIGHT = GetVisualRnd() % 768;
    DROP->BOTTOM.HEIGHT = DROP->TOP.HEIGHT + 256;
    DROP++;
  }
  DCFlushRange(PROC->W.DROPS, PROC->W.DROP_COUNT * sizeof(RainDrop));
  PROC->W.LAYERS = ArenaAllocPlain(PROC->W.LAYER_COUNT * sizeof(RainLayer));
  for (j = 0; j < PROC->W.LAYER_COUNT; j++) {
    PROC->W.LAYERS[j].HEIGHT = -1.0f;
  }
  ENVPlay(STR_SFX_WEATHER_RAIN1, SOUND_LEVEL, 1);
}
#pragma pop

static inline void free_array(void *ELEMENTS) {
  // rule: bytes the array allocation cookie sits 0x10 below the elements
  if (ELEMENTS) ArenaFreeTagged((u8 *)ELEMENTS - 0x10);
}

void MapSnowKill(WeatherParticlesProc *PROC) {
  PartPool *POOL = PROC->W.POOL;
  if (POOL != NULL) {
#ifdef __MWERKS__
    if (POOL->arr != NULL) {
      free_array(POOL->arr);
      POOL->arr = NULL;
    }
    if (POOL->ptrs != NULL) {
      ArenaFreeTagged(POOL->ptrs);
      POOL->ptrs = NULL;
    }
#else
    if (POOL->arr != NULL) {
      ArenaFreeTagged(POOL->arr);
    }
    if (POOL->ptrs != NULL) {
      ArenaFreeTagged(POOL->ptrs);
    }
#endif
    __dl__FPv(POOL);
  }
  ENVStop(STR_SFX_WEATHER_SNOW1, SOUND_FADE);
  TexturesRelease(PROC->W.TEXTURE);
}

// the chip that turns halfwords into floats and back takes their format from a register: here whole numbers
static inline void start_fast_cast(void) {
#ifdef __MWERKS__
  asm {
    li r3, 4
    oris r3, r3, 4
    mtspr 0x392, r3
    li r3, 5
    oris r3, r3, 5
    mtspr 0x393, r3
    li r3, 6
    oris r3, r3, 6
    mtspr 0x394, r3
    li r3, 7
    oris r3, r3, 7
    mtspr 0x395, r3
  }
#else
  port_gqr[2] = 0x00040004;
  port_gqr[3] = 0x00050005;
  port_gqr[4] = 0x00060006;
  port_gqr[5] = 0x00070007;
#endif
}

#define WHOLE_NUMBERS 0x00070007
// 256ths, as a flake has its drift
#define FRACTIONS 0x08070807

static inline void set_halfword_format(register u32 FORMAT) {
#ifdef __MWERKS__
  asm { mtspr 0x395, FORMAT }
#else
  port_gqr[5] = FORMAT;
#endif
}

// both have to be register variables
#ifdef __MWERKS__
#define FROM_HALFWORD(VALUE, IN) asm { psq_l VALUE, 0(IN), 1, 5 }
#else
#define FROM_HALFWORD(VALUE, IN) VALUE = port_psq_l1(IN, 5)
#endif

static inline void from_halfword(register s16 *IN, register f32 *OUT) {
  register f32 VALUE;
#ifdef __MWERKS__
  asm {
    psq_l VALUE, 0(IN), 1, 5
    stfs VALUE, 0(OUT)
  }
#else
  VALUE = port_psq_l1(IN, 5);
  *OUT = VALUE;
#endif
}

static inline f32 clamp(f32 VALUE, f32 LOWEST, f32 HIGHEST) {
  if (VALUE <= LOWEST) {
    VALUE = LOWEST;
  }
  if (VALUE >= HIGHEST) {
    VALUE = HIGHEST;
  }
  return VALUE;
}

// a tick of a flake. it fades in during the first fifth of its life and out after that. returns 0 when its life is over
static inline u8 move_flake(WeatherParticlesProc *PROC, Snowflake *FLAKE) {
  u8 OPACITY = PROC->W.OPACITY;
  Vec STEP;
  s32 FADE_IN;
  u32 FORMAT = FRACTIONS;
  set_halfword_format(FORMAT);
  from_halfword(&FLAKE->DRIFT[0], &STEP.x);
  from_halfword(&FLAKE->DRIFT[1], &STEP.y);
  from_halfword(&FLAKE->DRIFT[2], &STEP.z);
  STEP.x = STEP.x + PROC->W.WIND.x;
  STEP.y = STEP.y + PROC->W.WIND.y;
  STEP.z = STEP.z + PROC->W.WIND.z;
  FLAKE->AGE++;
  if (FLAKE->AGE >= FLAKE->LIFE) {
    return 0;
  }
  FADE_IN = FLAKE->LIFE / 5;
  if (FLAKE->AGE < FADE_IN) {
    FLAKE->ALPHA = EaseStraight(0.0f, OPACITY, FADE_IN, FLAKE->AGE);
  } else {
    FLAKE->ALPHA = EaseStraight(OPACITY, 0.0f, FLAKE->LIFE - FADE_IN, FLAKE->AGE - FADE_IN);
  }
  FLAKE->POSITION.x += STEP.x;
  FLAKE->POSITION.y += STEP.y;
  FLAKE->POSITION.z += STEP.z;
  return 1;
}

static inline Snowflake *next_flake(PartPool *POOL, Snowflake *FLAKE) {
  if (FLAKE == NULL) {
    return POOL->head;
  }
  return FLAKE->next;
}

static inline void free_flake(PartPool *POOL, Snowflake *FLAKE) {
  if (FLAKE != NULL) {
    if (FLAKE->next != NULL) {
      FLAKE->next->prev = FLAKE->prev;
    }
    if (FLAKE->prev != NULL) {
      FLAKE->prev->next = FLAKE->next;
    }
    if (FLAKE == POOL->head) {
      POOL->head = FLAKE->next;
    }
    if (FLAKE == POOL->tail) {
      POOL->tail = FLAKE->prev;
    }
    POOL->free--;
    POOL->count--;
    *POOL->free = FLAKE;
  }
}

// new flakes from above the map and the old ones moved on. the first time it does 60 ticks at once, so that snow is already
// falling. the original has no break between the two kinds of map: a chapter gets the flakes of a battle, too
#pragma push
#pragma use_lmw_stmw on
void MapSnowUpdate(WeatherParticlesProc *PROC) {
  s32 TICKS;
  f32 LIFE;
  Obj8037554C *MAP;
  s32 k;
  Vec FROM;
  Vec TO;
  s32 i;
  Snowflake *FLAKE;

  TICKS = 1;
  start_fast_cast();
  if (PROC->W.FIRST_TICK) {
    TICKS = 60;
  }
  PROC->W.FIRST_TICK = 0;
  // the stronger the wind, the shorter
  LIFE = 100.0f - EaseStraight(0.0f, 100.0f, 1.0f, PSVECMag(&PROC->W.WIND) / PROC->W.MAP_SCALE);
  LIFE = clamp(LIFE, 10.0f, 100.0f);
  PROC->W.LIFE = LIFE;

  MAP = current_map();
  for (k = 0; k < TICKS; k++) {
    switch (MAP->MODE) {
    case MAP_FIELD:
      if (!map_is_shown()) {
        return;
      }
      FROM.x = -8.0f;
      FROM.y = -8.0f;
      TO.x = MAP->W + 8;
      TO.y = MAP->H + 8;
      FROM.z = 20.0f * PROC->W.MAP_SCALE;
      TO.z = 40.0f * PROC->W.MAP_SCALE;
      for (i = 0; i < PROC->W.PER_TICK; i++) {
        MapSnowAddFlake(PROC, FROM, TO);
      }
    case MAP_BATTLE:
      FROM.x = -80.0f * PROC->W.MAP_SCALE;
      FROM.y = -60.0f * PROC->W.MAP_SCALE;
      TO.x = 80.0f * PROC->W.MAP_SCALE;
      TO.y = 30.0f * PROC->W.MAP_SCALE;
      FROM.z = 10.0f * PROC->W.MAP_SCALE;
      TO.z = 40.0f * PROC->W.MAP_SCALE;
      for (i = 0; i < PROC->W.PER_TICK; i++) {
        MapSnowAddFlake(PROC, FROM, TO);
      }
    }
    FLAKE = NULL;
    while ((FLAKE = next_flake(PROC->W.POOL, FLAKE)) != NULL) {
      if (!move_flake(PROC, FLAKE)) {
        free_flake(PROC->W.POOL, FLAKE);
      }
    }
  }
  CameraAddDrawAt(PASS_TRANSLUCENT, 3, MapSnowDraw, (sptr)PROC);
}
#pragma pop

#ifndef PORT_GAME_SDK
// aurora's __OSf32tos16 doesn't look at the format
#define __OSf32tos16 port_f32tos16_gqr5
#endif
static inline s16 __OSf32tos16(register f32 inF) {
  register s16 out;
  u32 tmp;
  register u32 *tmpPtr = &tmp;
#ifdef __MWERKS__
  asm {
    psq_st inF, 0(tmpPtr), 0x1, 5
    lha out, 0(tmpPtr)
  }
#else
  out = (s16)port_psq_st1(inF, 5);
#endif
  return out;
}

static inline Snowflake *take_flake(PartPool *POOL) {
  Snowflake *FLAKE = *POOL->free;
  if (FLAKE == NULL) {
    return NULL;
  }
  FLAKE->prev = POOL->tail;
  FLAKE->next = NULL;
  if (POOL->tail != NULL) {
    POOL->tail->next = FLAKE;
  }
  if (POOL->head == NULL) {
    POOL->head = FLAKE;
  }
  POOL->tail = FLAKE;
  POOL->free++;
  POOL->count++;
  return FLAKE;
}

// a new flake somewhere between the two corners, whose Z is the height. it gets a drift of its own to the side
void MapSnowAddFlake(WeatherParticlesProc *PROC, Vec FROM, Vec TO) {
  Snowflake *FLAKE;
  u32 LIFE;
  s16 X;
  s16 Y;
  s16 Z;
  f32 DRIFT_X;
  f32 DRIFT_Y;
  f32 DRIFT_Z;
  f32 WIDTH;
  f32 HEIGHT;
  register f32 AT_X;
  register f32 AT_Z;
  f32 DEPTH;
  f32 AT_Y;
  register f32 TENTHS_X;
  register f32 TENTHS_Y;
  register f32 TENTHS_Z;
  register f32 PART_X;
  register f32 PART_Z;

  FLAKE = take_flake(PROC->W.POOL);
  if (FLAKE != NULL) {
    LIFE = (PROC->W.LIFE * (GetVisualRnd() % 200 + 200)) / 100;
    set_halfword_format(WHOLE_NUMBERS);
    WIDTH = TO.x - FROM.x;
    DEPTH = TO.y - FROM.y;
    HEIGHT = TO.z - FROM.z;
    X = __OSf32tos16(WIDTH);
    Y = __OSf32tos16(DEPTH);
    Z = __OSf32tos16(HEIGHT);
    X = GetVisualRnd() % (X * 10);
    Y = GetVisualRnd() % (Y * 10);
    Z = GetVisualRnd() % (Z * 10);
    {
      register s16 *IN_X = &X;
      register s16 *IN_Y = &Y;
      register s16 *IN_Z = &Z;
      FROM_HALFWORD(TENTHS_X, IN_X);
      FROM_HALFWORD(TENTHS_Y, IN_Y);
      FROM_HALFWORD(TENTHS_Z, IN_Z);
    }
    AT_X = 0.1f * TENTHS_X + FROM.x;
    AT_Z = 0.1f * TENTHS_Z + FROM.z;
    AT_Y = 0.1f * TENTHS_Y + FROM.y;
#ifdef __MWERKS__
    asm { ps_mr AT_X, AT_X; ps_mr AT_Z, AT_Z }
#endif
    X = GetVisualRnd() % 100;
    Z = GetVisualRnd() % 100;
    {
      register s16 *IN_X = &X;
      register s16 *IN_Z = &Z;
      FROM_HALFWORD(PART_X, IN_X);
      FROM_HALFWORD(PART_Z, IN_Z);
    }
    DRIFT_X = 0.0001f * PART_X;
    DRIFT_Y = 0.0f;
    DRIFT_Z = 0.0001f * PART_Z;
    FLAKE->POSITION.x = AT_X;
    FLAKE->POSITION.y = AT_Z;
    FLAKE->POSITION.z = AT_Y;
    set_halfword_format(FRACTIONS);
    FLAKE->DRIFT[0] = __OSf32tos16(DRIFT_X);
    FLAKE->DRIFT[1] = __OSf32tos16(DRIFT_Y);
    FLAKE->DRIFT[2] = __OSf32tos16(DRIFT_Z);
    FLAKE->LIFE = LIFE;
    FLAKE->AGE = 0;
  }
}

#define FLAKES 2000

#ifdef __MWERKS__
void *__construct_new_array(void *, void (*)(void *), void (*)(void *), u32, u32);

static inline void make_pool(PartPool *POOL, s32 COUNT) {
  s32 n;
  u32 SIZE;
  s32 i;

  POOL->capacity = COUNT;
  n = POOL->capacity;
  SIZE = n * sizeof(Snowflake);
  POOL->arr = __construct_new_array(ArenaAllocPlain(SIZE + 0x10), SnowflakeInit, 0, sizeof(Snowflake), n);
  POOL->ptrs = ArenaAllocPlain((POOL->capacity + 1) * sizeof(Snowflake *));
  DCFlushRange(POOL->arr, SIZE);
  DCFlushRange(POOL->ptrs, (POOL->capacity + 1) * sizeof(Snowflake *));
  for (POOL->count = i = 0; i < POOL->capacity; i++) {
    POOL->ptrs[i] = &POOL->arr[i];
  }
  POOL->ptrs[POOL->capacity] = NULL;
  POOL->free = POOL->ptrs;
  POOL->head = NULL;
  POOL->tail = NULL;
}
#endif

// a blizzard has a sandstorm in front of it
void MapSnowInit(WeatherParticlesProc *PROC) {
#ifdef __MWERKS__
  PartPool *NEW_POOL;
  PartPool *POOL;
#endif
  Proc802B0BB8 *STORM;

  switch (PROC->W.KIND) {
  case WEATHER_LIGHT_SNOW:
    PROC->W.PER_TICK = 1;
    PROC->W.WIND.x = 0.005f;
    PROC->W.WIND.y = -0.025f;
    PROC->W.WIND.z = 0.005f;
    break;
  case WEATHER_SNOW:
    PROC->W.PER_TICK = 2;
    PROC->W.WIND.x = 0.025f;
    PROC->W.WIND.y = -0.05f;
    PROC->W.WIND.z = 0.025f;
    ENVPlay(STR_SFX_WEATHER_SNOW1, SOUND_LEVEL, 1);
    break;
  case WEATHER_BLIZZARD:
    PROC->W.PER_TICK = 50;
    PROC->W.WIND.x = 1.0f;
    PROC->W.WIND.y = -0.5f;
    PROC->W.WIND.z = 0.5f;
    STORM = ProcStart(MAP_SAND_STORM_SCRIPT, PROC_OF(PROC));
    PROC_VIEW_OF(WeatherHazeProc, STORM)->W.IN_BLIZZARD = 1;
    ENVPlay(STR_SFX_WEATHER_BLIZARD1, SOUND_LEVEL, 1);
    break;
  }
  PROC->W.MAP_SCALE = current_map()->SCALE;
  PSVECScale(&PROC->W.WIND, &PROC->W.WIND, PROC->W.MAP_SCALE);
  PROC->W.F34 = 0.0f;
  PROC->W.OPACITY = 0xC0;
  PROC->W.TEXTURE = TexturesLoad(STR_ZMAP_COMMON_TPL);
#ifdef __MWERKS__
  NEW_POOL = __nw__FUl(sizeof(PartPool));
  if (NEW_POOL != NULL) {
    NEW_POOL->arr = NULL;
    NEW_POOL->ptrs = NULL;
    NEW_POOL->free = NULL;
    NEW_POOL->count = 0;
    NEW_POOL->head = NULL;
    NEW_POOL->tail = NULL;
  }
  PROC->W.POOL = NEW_POOL;
  POOL = PROC->W.POOL;
  make_pool(POOL, FLAKES);
#else
  {
    PartPool *POOL = (PartPool *)__nw__FUl(sizeof(PartPool));
    s32 i;

    POOL->arr = ArenaAllocPlain(FLAKES * sizeof(Snowflake));
    POOL->ptrs = ArenaAllocPlain((FLAKES + 1) * sizeof(Snowflake *));
    for (i = 0; i < FLAKES; i++) {
      POOL->ptrs[i] = &POOL->arr[i];
    }
    POOL->ptrs[FLAKES] = NULL;
    POOL->free = POOL->ptrs;
    POOL->head = NULL;
    POOL->tail = NULL;
    POOL->count = 0;
    PROC->W.POOL = POOL;
  }
#endif
  PROC->W.FIRST_TICK = 1;
  PROC->W.LIFE = 100;
}

// draws every flake as a point with a picture
void MapSnowDraw(WeatherParticlesProc *PROC) {
  GXTexObj TEXTURE;
  Mtx MATRIX;
  Snowflake *FLAKE;
  Obj8037554C *MAP;
  f32 CORNER;

  TexturesInitTexObj(PROC->W.TEXTURE, &TEXTURE, PICTURE_SNOWFLAKE);
  GXLoadTexObj(&TEXTURE, GX_TEXMAP0);
  GXClearVtxDesc();
  GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
  GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
  GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
  GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
  GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
  GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
  GXCacheNumTexGens(1);
  GXCacheTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
  GXCacheNumChans(1);
  GXCacheChanCtrl(GX_COLOR0A0, 0, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
  GXCacheNumTevStages(1);
  GXCacheTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
  GXCacheTevOp(GX_TEVSTAGE0, GX_MODULATE);
  GXCacheBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
  GXCacheZMode(1, GX_LEQUAL, 0);
  GXCacheCullMode(GX_CULL_BACK);
  MAP = current_map();
  PSMTXConcat(*CameraGetView(), MAP->MTX, MATRIX);
  PORT_INTERP_GROUP(PROC, PROC->W.POOL, 0, 0.0f, 0);
  GXLoadPosMtxImm(MATRIX, GX_PNMTX0);
  GXCacheCurrentMtx(GX_PNMTX0);
  GXEnableTexOffsets(GX_TEXCOORD0, 0, 1);
  // 8 pixels
  GXSetPointSize(48, GX_TO_ONE);
  CORNER = 0.0f;
  FLAKE = NULL;
  while ((FLAKE = next_flake(PROC->W.POOL, FLAKE)) != NULL) {
    PORT_INTERP_MEMBER((uptr)FLAKE, FLAKE->AGE);
    GXBegin(GX_POINTS, GX_VTXFMT0, 1);
    GXPosition3f32(FLAKE->POSITION.x, FLAKE->POSITION.y, FLAKE->POSITION.z);
    GXColor4u8(255, 255, 255, FLAKE->ALPHA);
    GXTexCoord2f32(CORNER, CORNER);
    GX_BATCH_END();
  }
  GXEnableTexOffsets(GX_TEXCOORD0, 0, 0);
  CameraSetPass(PASS_CURRENT);
}

void MapSandStormKill(WeatherHazeProc *PROC) {
  if (PROC->W.IN_BLIZZARD == 0) {
    ENVStop(STR_SFX_WEATHER_SAND1, SOUND_FADE);
  }
  TexturesRelease(PROC->W.TEXTURE);
}

// the picture is as large as 128 pixels in both directions, so a place can start over there
static inline f32 wrap(f32 PLACE) {
  return PLACE - (f32)((s32)(PLACE / 128.0f) << 7);
}

// moves the two layers, the second one and a half times as fast as the first. on a map they also go with the ground when the
// camera moves
void MapSandStormUpdate(WeatherHazeProc *PROC) {
  Vec NOW = lbl_8027E328;
  Vec BEFORE = lbl_8027E334;
  Cam80375590 *CAMERA;
  f32 SPEED;
  s32 i;

  if (PROC->W.IN_BATTLE == 0) {
    if (!map_is_shown()) {
      return;
    }
    CAMERA = CameraGet();
    CameraWorldToScreen(NULL, &CAMERA->at, &NOW);
    CameraWorldToScreen(NULL, &PROC->W.LAST_AT, &BEFORE);
    NOW.x -= BEFORE.x;
    NOW.y -= BEFORE.y;
    PROC->W.LAST_AT.x = CAMERA->at.x;
    PROC->W.LAST_AT.y = CAMERA->at.y;
    PROC->W.LAST_AT.z = CAMERA->at.z;
  }
  for (i = 0, SPEED = 1.0f; i < 2; i++, SPEED *= 1.5f) {
    PROC->W.U[i] += PROC->W.DRIFT_X * SPEED - NOW.x;
    PROC->W.V[i] += PROC->W.DRIFT_Y * SPEED - NOW.y;
    PROC->W.U[i] = wrap(PROC->W.U[i]);
    PROC->W.V[i] = wrap(PROC->W.V[i]);
  }
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 800.0f, 1.0f);
  Gfx2DStatePicture(PROC->W.TEXTURE, PICTURE_SAND, 0x411);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(0xB);
#ifdef __MWERKS__
  Gfx2DSetCall((sptr)MapSandStormDraw, PROC);
#else
  port_gfx2d_draw_action(port_gfx2d_80126424, PROC);
#endif
  Gfx2DEndDraw();
}

void MapSandStormInit(WeatherHazeProc *PROC) {
  PROC->W.TEXTURE = TexturesLoad(STR_ZMAP_COMMON_TPL);
  PROC->W.OPACITY = 0x40;
  PROC->W.LAST_AT.x = 0.0f;
  PROC->W.LAST_AT.y = 0.0f;
  PROC->W.LAST_AT.z = 0.0f;
  PROC->W.U[0] = 0.0f;
  PROC->W.V[0] = 0.0f;
  PROC->W.U[1] = 0.0f;
  PROC->W.V[1] = 0.0f;
  if (PROC->W.IN_BLIZZARD == 0) {
    ENVPlay(STR_SFX_WEATHER_SAND1, SOUND_LEVEL, 1);
  }
  if (current_map()->MODE == MAP_BATTLE) {
    PROC->W.IN_BATTLE = 1;
    PROC->W.DRIFT_X = 3.0f;
    PROC->W.DRIFT_Y = 0.5f;
  } else {
    PROC->W.IN_BATTLE = 0;
    PROC->W.DRIFT_X = 2.0f;
    PROC->W.DRIFT_Y = 1.0f;
  }
}

#pragma push
#pragma use_lmw_stmw on
// draws the two layers of the sandstorm, denser at the bottom of the screen
void MapSandStormDraw(WeatherHazeProc *PROC) {
  s32 LAYER;
  WeatherPositions8027E2E8 CORNERS;
  Vec PLACES[4];
  WeatherColors8027E318 COLORS;
  Vec *CORNER;
  Vec *PLACE;
  GXColor *COLOR;
  s32 i;
  f32 BOTTOM, RIGHT;
  f32 LEFT, TOP;
  f32 ZERO, HEIGHT, WIDTH;

  CORNERS = lbl_8027E2E8;
  COLORS = lbl_8027E318;
  ZERO = 0.0f;
  WIDTH = 304.0f;
  HEIGHT = 224.0f;
  for (LAYER = 0; LAYER < 2; LAYER++) {
    COLOR = COLORS.c;
    PLACE = PLACES;
    CORNER = CORNERS.v;
    LEFT = -PROC->W.U[LAYER];
    TOP = -PROC->W.V[LAYER];
    RIGHT = LEFT + WIDTH;
    BOTTOM = TOP + HEIGHT;
    PLACES[0].x = LEFT;
    PLACES[0].y = TOP;
    PLACES[1].x = RIGHT;
    PLACES[1].y = TOP;
    PLACES[2].x = LEFT;
    PLACES[2].y = BOTTOM;
    PLACES[3].x = RIGHT;
    PLACES[3].y = BOTTOM;
    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 4);
    for (i = 0; i < 4; i++) {
      GXPosition3f32(PORT_2D_EDGE(CORNER->x), CORNER->y, ZERO);
      GXColor4u8(COLOR->r, COLOR->g, COLOR->b, COLOR->a);
      GXTexCoord2f32(PORT_2D_EDGE_U(PLACE->x, CORNER->x, WIDTH), PLACE->y);
      CORNER++;
      COLOR++;
      PLACE++;
    }
    GX_BATCH_END();
  }
}

#ifndef __MWERKS__
PORT_C_ENTRY void port_gfx2d_80126424(void *ARGUMENT) {
  MapSandStormDraw((WeatherHazeProc *)ARGUMENT);
}
#endif
#pragma pop

// a wave every 1000 / STEP ticks, between 0 and HEIGHT
void WaterWaveUpdate(WeatherPulseProc *PROC) {
  f32 HEIGHT;
  if (map_is_shown()) {
    PROC->W.PHASE += PROC->W.STEP;
    if (PROC->W.PHASE >= 1000.0f) {
      PROC->W.PHASE -= 1000.0f;
    }
    {
      f32 WAVE = sin(EaseStraight(0.0f, 6.2831855f, 1000.0f, PROC->W.PHASE));
      HEIGHT = PROC->W.HEIGHT * (1.0 + WAVE) / 2;
    }
    PROC_VIEW_OF(MapWeatherProc, current_map()->WEATHER)->W.WAVE_HEIGHT = HEIGHT;
  }
}

void WaterWaveInit(WeatherPulseProc *PROC) {
  PROC->W.PHASE = 0.0f;
  PROC->W.STEP = 5.0f;
  PROC->W.HEIGHT = 0.1f;
}

static inline Vec moved_to(Vec PLACE, f32 X, f32 Y) {
  PLACE.x = X;
  PLACE.y = Y;
  return PLACE;
}

PORT_C_BEGIN
// 32, half the size of the picture of the clouds in tiles. the original doesn't work with it as a literal
extern const f32 lbl_8037874C;
PORT_C_END
#define CLOUD_SPAN lbl_8037874C

#pragma push
#pragma use_lmw_stmw on
// one more step for a material of the map: its color times the picture of the clouds, which is thrown on it from above
s32 MapCloudMaterial(void) {
  Mtx MATRIX;
  Mtx PROJECTION;
  Mtx VIEW;
  Mtx SHAPE;
  GXTexObj TEXTURE;
  Vec AT;
  Vec EYE;
  Vec UP;
  WeatherTextureProc *PROC;
  WeatherCamera8027E2B8 *ABOVE;
  s32 STAGE;
  s32 COORD;
  s32 MAP;
  s32 MATRIX_ID;
  f32 X;
  f32 Y;

  ABOVE = &lbl_8027E2B8;
  PROC = PROC_VIEW_OF(WeatherTextureProc, ProcFind(MAP_CLOUD_SCRIPT));
  if (PROC == NULL) {
    return 1;
  }
  ShapeGetMatrix(SHAPE);
  COORD = ChipTakeCoord();
  STAGE = ChipTakeStage();
  MAP = ChipTakeTexture();
  MATRIX_ID = ChipTakeMatrix();
  X = CLOUD_SPAN + PROC->W.X;
  Y = CLOUD_SPAN + PROC->W.Y;
  AT = moved_to(ABOVE->at, X, Y);
  EYE = moved_to(ABOVE->eye, X, Y);
  UP = ABOVE->up;
  C_MTXLookAt(VIEW, &EYE, &UP, &AT);
  C_MTXLightOrtho(PROJECTION, -CLOUD_SPAN, CLOUD_SPAN, -CLOUD_SPAN, CLOUD_SPAN, 0.5f, 0.5f, 0.5f, 0.5f);
  PSMTXConcat(VIEW, SHAPE, VIEW);
  PSMTXConcat(PROJECTION, VIEW, MATRIX);
  GXLoadTexMtxImm(MATRIX, MATRIX_ID, GX_MTX3x4);
  TexturesInitTexObj(PROC->W.TEXTURE, &TEXTURE, PICTURE_CLOUDS);
  GXLoadTexObj(&TEXTURE, MAP);
  GXCacheTexCoordGen(COORD, GX_TG_MTX3x4, GX_TG_POS, MATRIX_ID);
  GXCacheTevOrder(STAGE, COORD, MAP, GX_COLOR0A0);
  GXCacheTevColorIn(STAGE, GX_CC_ZERO, GX_CC_CPREV, GX_CC_TEXC, GX_CC_ZERO);
  GXCacheTevColorOp(STAGE, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
  GXCacheTevAlphaIn(STAGE, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
  GXCacheTevAlphaOp(STAGE, GX_TEV_SUB, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
  return 1;
}
#pragma pop

static inline void move_clouds(WeatherTextureProc *PROC) {
  PROC->W.X = PROC->W.STEP_X * PROC->W.SPEED + PROC->W.X;
  PROC->W.Y = PROC->W.STEP_Y * PROC->W.SPEED + PROC->W.Y;
}

void MapCloudFadeOut(WeatherTextureProc *PROC) {
  if (map_is_shown()) {
    PROC->W.OPACITY--;
    if (PROC->W.OPACITY == 0) {
      PROC->W.OPACITY = 0;
      ProcWake(PROC_OF(PROC));
    }
    move_clouds(PROC);
  }
}

void MapCloudUpdate(WeatherTextureProc *PROC) {
  if (map_is_shown()) {
    move_clouds(PROC);
  }
}

void MapCloudFadeIn(WeatherTextureProc *PROC) {
  if (map_is_shown()) {
    PROC->W.OPACITY++;
    if (PROC->W.OPACITY >= 0x80) {
      PROC->W.OPACITY = 0x80;
      ProcWake(PROC_OF(PROC));
    }
    move_clouds(PROC);
  }
}

// the clouds go over everything that doesn't float
void MapCloudInit(WeatherTextureProc *PROC) {
  PROC->W.X = 0.0f;
  PROC->W.Y = 0.0f;
  PROC->W.SPEED = 0.1f;
  PROC->W.STEP_X = 0.1f;
  PROC->W.STEP_Y = 0.05f;
  PROC->W.F40 = 0.0f;
  PROC->W.OPACITY = 0;
  PROC->W.TEXTURE = TexturesLoad(STR_ZMAP_COMMON_TPL);
  MapAddMaterialCallback(MapGetCurrent(), 0, (sptr)MapCloudMaterial, 0, BUILDING_FLOATS, 0x8000);
}
