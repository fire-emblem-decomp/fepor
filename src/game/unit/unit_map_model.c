#include "m2c/m2c_prelude.h"
#include "game/gx_fifo.h"
#include "game/gx_batch.h"
#include "game/port_wide.h"

// the strings of this file by their place in the native pool, UNIT_STRING(AID_DUMMY_N) is "AID_DUMMY_N". the models of the
// marks over units in a state are zmap/EID_BS1 to EID_BS5, by how many states the unit is in
enum {
  POOL_GUTIL_H = 0x2B,
  POOL_LOG_POSE = 0x33,
  POOL_EMPTY = 0x52,
  POOL_AID_DUMMY_N = 0x53,
  POOL_TWO_PARTS = 0x5F,
  POOL_ONE_PART = 0x64,
  POOL_LOG_NO_FILE = 0x67,
  POOL_FOOT1 = 0x8F,
  POOL_FOOT2 = 0x92,
  POOL_COMMON_TPL = 0x95,
  POOL_MARK_ALL = 0xA5,
  POOL_ZMAP = 0xB0,
  POOL_MODEL_SUFFIX = 0xB6,
  POOL_MARK_COUNT = 0xBA,
  POOL_SKELETON_SUFFIX = 0xC7,
  POOL_ANIMATION_SUFFIX = 0xCA,
  POOL_TEXTURE_SUFFIX = 0xCE
};
#ifdef __MWERKS__
#define UNIT_STRING(NAME) (lbl_802738D8 + POOL_##NAME)
#else
PORT_C_BEGIN
extern char fepor_unit_model_strings[];
PORT_C_END
#define UNIT_STRING(NAME) (fepor_unit_model_strings + (POOL_##NAME - 0x2B))
#endif

#ifndef __MWERKS__
#include "game/gfx/camera_record.h"
#endif
#include "game/gfx/gfx2d_actions.h"
#include "game/game_new.h"
#include "game/proto/debug_functions.h"
#include "game/proto/system_functions.h"
#include "game/proto/map_functions.h"
#include "game/proto/map_is_loaded.h"
#include "game/proto/map_functions_apart.h"
#include "game/proto/unit_functions.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/model_functions.h"
#include "game/proto/save_functions.h"
#include "game/proto/Prim2D.h"
#include "game/proto/army.h"
#include "game/proto/map_camera.h"
#include "game/proto/unit_map_model.h"
#include "game/proto/GMaterial.h"
#include "game/proto/gx_cache.h"
#include "game/proto/texture_image.h"
#include "game/proto/arena.h"
#include "game/proto/map_cursor.h"
#include "game/proto/stream_write.h"
#include "game/proto/unit_motion.h"
#include "game/model/model_record_names.h"
#include "game/unit/unit_model_data.h"
#include "game/unit/unit_animation_ids.h"
#include "game/map/current_map.h"
#include "game/unit/unit_record_names.h"
#include "game/gfx/light_fog.h"
#include "game/model/node.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#include "game/map/game_state.h"
#include "game/proto/unit_stats.h"
#include "game/proto/icon_sheet.h"
#include "game/map/map_camera_record.h"
#pragma force_active off

PORT_ALIGNED(4, static const GXColor POOL_WORD_803772B8) = {0xFF, 0xFF, 0xFF, 0x00};
#define COLOR_803772B8 POOL_WORD_803772B8
PORT_ALIGNED(4, static const GXColor POOL_WORD_803772BC) = {0xFF, 0xFF, 0xFF, 0x00};
#define COLOR_803772BC POOL_WORD_803772BC
PORT_ALIGNED(4, static const GXColor POOL_WORD_803772C0) = {0x00, 0x00, 0x00, 0xFF};
#define COLOR_803772C0 POOL_WORD_803772C0
PORT_ALIGNED(4, static const GXColor POOL_WORD_803772C4) = {0xFF, 0xFF, 0xFF, 0x00};
#define COLOR_803772C4 POOL_WORD_803772C4
static void SEED_COLOURS(const void **OUT) {
  OUT[0] = &POOL_WORD_803772B8;
  OUT[1] = &POOL_WORD_803772BC;
  OUT[2] = &POOL_WORD_803772C0;
  OUT[3] = &POOL_WORD_803772C4;
}
static f32 SEED_803772C8(void) { return (4.7123889923095703f); }
static f32 SEED_803772CC(void) { return (0.10000000149011612f); }
static f32 SEED_803772D0(void) { return (1.0f); }
static f32 SEED_803772D4(void) { return (0.5f); }
static f32 SEED_803772D8(void) { return (192.0f); }
static f32 SEED_803772DC(void) { return (0.0f); }
static f32 SEED_803772E0(void) { return (60.0f); }
static f32 SEED_803772E4(void) { return (128.0f); }
static f32 SEED_803772E8(void) { return (0.01745329238474369f); }
static f32 SEED_803772EC(void) { return (-0.5f); }
static f64 SEED_803772F0(void) { return (4503601774854144.0); }
static f64 SEED_803772F8(void) { return (4503599627370496.0); }
static f32 SEED_80377300(void) { return (-0.014999999664723873f); }
static f32 SEED_80377304(void) { return (0.25f); }
static f32 SEED_80377308(void) { return (50.0f); }
static f32 SEED_8037730C(void) { return (-1.0f); }
static f32 SEED_80377310(void) { return (255.0f); }
static f32 SEED_80377314(void) { return (4.0f); }
static f32 SEED_80377318(void) { return (1000.0f); }
static f32 SEED_8037731C(void) { return (5.0f); }
static f32 SEED_80377320(void) { return (0.20000000298023224f); }
static f32 SEED_80377324(void) { return (57.295780181884766f); }
static f32 SEED_80377328(void) { return (-0.20000000298023224f); }
static f32 SEED_8037732C(void) { return (990.0f); }
static f32 SEED_80377330(void) { return (32.0f); }
static f32 SEED_80377334(void) { return (16.0f); }
static f32 SEED_80377338(void) { return (14.0f); }
static f32 SEED_8037733C(void) { return (160.0f); }
static f32 SEED_80377340(void) { return (120.0f); }
static f32 SEED_80377344(void) { return (48.0f); }
static f32 SEED_80377348(void) { return (608.0f); }
static f32 SEED_8037734C(void) { return (448.0f); }
static f32 SEED_80377350(void) { return (25.0f); }
static f32 SEED_80377354(void) { return (2.0f); }
static f32 SEED_80377358(void) { return (1.5f); }
static f32 SEED_8037735C(void) { return (0.44999998807907104f); }
static f32 SEED_80377360(void) { return (0.55000001192092896f); }

/* tu file UnitDrawStates */
#pragma push
#include "game/mtx.h"

s32 UnitStatesGetCount(void *arg0);
#ifdef PORT_GAME_SDK
void PSMTXRotRad(void *arg0, s32 arg1, f32 farg0);
#endif
void ActorSetAlpha(void *arg0, u8 arg1);
void ActorAdvance(void *arg0);
void ActorUpdate(void *arg0);

#ifdef PORT_GAME_SDK
void PSMTXConcat(Mtx a, Mtx b, Mtx ab);
void PSMTXScale(Mtx m, f32 x, f32 y, f32 z);
void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
#endif
PORT_C_BEGIN
extern GNode lbl_802FA4C8[5];
PORT_C_END

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID) return &lbl_802BB9C4[ID - 1];
  return NULL;
}

// whether the model of a unit is drawn
static inline u8 is_shown(Unit802BB9C4 *UNIT) {
  if (UNIT->FLAGS & (UNIT_NOT_SHOWN | UNIT_OFF_SCREEN)) return 0;
  if ((u8)(UNIT->B03 & (UNIT_MODEL_HIDDEN | UNIT_MODEL_LOADED)) != UNIT_MODEL_LOADED) return 0;
  if (UNIT->SPR.ALPHA == 0) return 0;
  return 1;
}

#pragma force_active on
// draws the mark over each unit that is poisoned, asleep, silenced, shocked or paralysed. how many of these it is picks the
// model
void UnitDrawStates(void) {
  u8 ON_MAP[8];
  Mtx TURN;
  Mtx SCALE;
  Mtx PLACE;
  s32 i;
  Unit802BB9C4 *UNIT;
  GNode *MARK;
  s32 COUNT;

  FactionMaskForQuery(FACTIONS_ON_MAP, ON_MAP);
  for (i = 1; i <= 0x9F; i++) {
    UNIT = unit_by_id(i);
    if (UNIT->PERSON != NULL && ON_MAP[UNIT->GROUP->FACTION] != 0) {
      if (is_shown(UNIT)) {
        MARK = (GNode *)UNIT->MODEL;
        COUNT = UnitStatesGetCount(&UNIT->ST);
        if (COUNT > 5) COUNT = 5;
        if (COUNT > 0) {
          MARK->parent = &lbl_802FA4C8[COUNT - 1];
          PSMTXRotRad(TURN, 'X', (4.71238899f));
          PSMTXScale(SCALE, (0.100000001f), (0.100000001f), (0.100000001f));
          PSMTXTrans(PLACE, UNIT->MODEL_X + UNIT->SHIFT_X, UNIT->MODEL_Y + UNIT->SHIFT_Y, (UNIT->MODEL_Z + UNIT->SHIFT_Z) - (1.0f));
          PSMTXConcat(TURN, SCALE, SCALE);
          PSMTXConcat(PLACE, SCALE, MARK->m10);
          ActorSetAlpha(MARK, UNIT->SPR.ALPHA);
          ActorAdvance(MARK);
          ActorUpdate(MARK);
          ActorAddDraw(MARK);
        }
      }
    }
  }
}
#pragma pop

/* tu file UnitMaterial */
#pragma push
#pragma use_lmw_stmw on
#ifdef PORT_GAME_SDK
typedef struct { u32 d[8]; } GXTexObj;

void GXLoadTexObj(GXTexObj *obj, s32 id);
void GXSetTevSwapModeTable(s32 a, s32 b, s32 c, s32 d, s32 e);
#endif

#pragma force_active on
// the material of every unit model: one that has acted loses its colour
s32 UnitMaterial(void *MATERIAL, void *TEXTURES) {
  GXTexObj TEXTURE;
  void *NODE;
  void *MESH;
  Unit802BB9C4 *UNIT;
  s32 STAGE;
  s32 MAP;
  u32 COORD;

  NODE = ShapeGetActor();
  MESH = ShapeGetMesh();
  UNIT = (Unit802BB9C4 *)(sptr)((GNode *)NODE)->f90;
  STAGE = ChipTakeStage();
  if (((GNode *)NODE)->flags & 0x2000) {
    GXCacheTevOrder(STAGE, 0xFF, 0xFF, 4);
    GXCacheTevOp(STAGE, 4);
  } else {
    TexturesInitTexObj(TEXTURES, &TEXTURE, PORT_PTR(TexInfo_80068804, ((Mat80068CB4 *)MATERIAL)->TEXTURES)->idx);
    MAP = ChipTakeTexture();
    COORD = ChipTakeCoord();
    GXCacheTexCoordGen(COORD, 1, 4, 0x3C);
    GXLoadTexObj(&TEXTURE, MAP);
    GXCacheTevOrder(STAGE, COORD, MAP, 4);
    GXCacheTevOp(STAGE, 0);
  }
  if (UNIT->FLAGS & UNIT_ACTED) {
    GXSetTevSwapModeTable(1, 1, 1, 1, 3);
    GXCacheTevSwapMode(STAGE, 0, 1);
    GXCacheTevColorIn(STAGE, 0xF, 8, 0xA, 0xA);
    GXCacheTevColorOp(STAGE, 0, 2, 3, 1, 0);
    GXCacheTevAlphaIn(STAGE, 7, 4, 5, 7);
    GXCacheTevAlphaOp(STAGE, 0, 0, 0, 1, 0);
  }
  MaterialSetSides(NODE, MESH);
  MaterialSetLight(NODE, MESH, MATERIAL);
  MaterialSetColor(NODE, 0, MESH, MATERIAL);
  return 1;
}
#pragma pop

/* tu file UnitTraceDrawOne */
/* tu file UnitTraceAdd */
/* tu file UnitTraceUpdate */
/* tu file UnitTraceDraw */
/* tu file UnitModelStateLoad */
/* tu file UnitModelStateSave */
/* tu file UnitGetModelShift */
/* tu file UnitGetAngleToPoint */
/* tu file UnitGetAngleToUnit */
/* tu file UnitPutCursorOn */
/* tu file UnitAnimToEnd */
/* tu file UnitAnimIsOver */
/* tu file UnitIsOffTile */
/* tu file UnitIsInBorder */
/* tu file UnitHasModel */
/* tu file UnitDrawRingsLater */
/* tu file UnitDrawRings */
/* tu file UnitDrawRing */
/* tu file UnitDrawShadows */
/* tu file UnitDrawShadow */
/* tu file UnitDrawShadowsLater */
/* tu file UnitDraw */
/* tu file UnitSpotsInitTexture */
/* tu file UnitSpotsDrawLater */
/* tu file UnitSpotsDraw */
/* tu file UnitSpotDraw */
/* tu file UnitShowRings */
/* tu file UnitOutlinesDrawLater */
/* tu file UnitOutlinesDraw */
/* tu file UnitOutlinesDrawFlat */
/* tu file UnitOutlinesClear */
/* tu file UnitOutlinesDrawScreen */
/* tu file UnitScreenAreaReset */
/* tu file UnitAnimate */
/* tu file UnitUpdateBones */
/* tu file UnitUpdateMatrix */
/* tu file UnitUpdateScreenPos */
/* tu file UnitGetScreenPos */
/* tu file UnitReloadModel */
/* tu file UnitFreeModel */
/* tu file UnitLoadModel */
/* tu file UnitModelIsReady */
/* tu file UnitRequestModel */
/* tu file UnitAnimIsReady */
/* tu file UnitRequestAnim */
/* tu file UnitModelClear */
/* tu file UnitSetAnimId */
/* tu file UnitSetAnim */
/* tu file UnitUpdateArmyColor */
/* tu file UnitHasAnim */
/* tu file UnitGetAnimPath */
/* tu file UnitGetModel */
/* tu file UnitGetModelName */
/* tu file UnitSetLight */
/* tu file UnitSetAlpha */
/* tu file UnitSetTint */
/* tu file UnitSetModelPosition */
/* tu file UnitUpdatePlace */
/* tu file UnitTracesClear */
/* tu file UnitDrawingFree */
/* tu file UnitDrawingInit */
/* tu file FlatMarkGetMatrix */
/* tu file FlatMarkDrawFor */
/* tu file FlatMarkDraw */
#pragma push
/* tu file (*(void (*)(void))&(*(void (*)(void))&UnitDrawStates)) */
#pragma push
#pragma pop

/* tu file (*(s32 (*)(void *arg0, void *arg1))&(*(s32 (*)(void *arg0, void *arg1))&UnitMaterial)) */
#pragma push
#pragma use_lmw_stmw on
#pragma pop

/* tu file UnitTraceDrawOne */
#pragma push
#include "game/vec3.h"
#include "game/gxcolor.h"
f32 EaseStraight(f32 farg0, f32 farg1, f32 farg2, f32 farg3);
f32 EaseOut(s32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3);
#ifdef PORT_GAME_SDK
void C_MTXLightOrtho(Mtx m, f32 t, f32 b, f32 l, f32 r, f32 scaleS, f32 scaleT, f32 transS, f32 transT);
void C_MTXLookAt(Mtx m, Vec *camPos, Vec *camUp, Vec *target);
void GXLoadTexMtxImm(Mtx m, u32 id, s32 type);
#endif
#include "game/unit/unit_shadow_vectors.h"
#include "game/unit/unit_traces.h"
extern ResFixHdr *lbl_80375550;

#pragma opt_propagation off
#pragma force_active on
// draws a trace: a footprint fades in its last 60 ticks, a ring grows and fades
void UnitTraceDrawOne(TraceData *TRACE) {
  Mtx MATRIX;
  Mtx MOVE;
  Mtx TURN;
  Mtx VIEW;
  Mtx LENS;
  GXTexObj TEXTURE;
  Vec FROM;
  Vec AT;
  Vec UP;
  Vec POS;
  Vec TGT;
  GXColor COLOUR;
  f32 X;
  f32 Y;
  f32 ANGLE;
  f32 SIZE;
  s32 ALPHA;
  const UnitMarks80273858 *MARKS;

  MARKS = &lbl_80273858;
  SIZE = (0.5f);
  ALPHA = 0xFF;
  switch (TRACE->KIND) {
  case TRACE_FOOT:
    ALPHA = 0xC0;
    if (TRACE->AGE > 120) {
      ALPHA = (s32)EaseStraight(192.0f, (0.0f), (60.0f), TRACE->AGE - 120);
    }
    TexturesInitTexObj(lbl_80375550, &TEXTURE, 3);
    break;
  case TRACE_RING:
    ALPHA = (s32)EaseOut(2, (128.0f), (0.0f), (60.0f), TRACE->AGE);
    SIZE = EaseOut(2, (0.10000000149011612f), (0.5f), (60.0f), TRACE->AGE);
    TexturesInitTexObj(lbl_80375550, &TEXTURE, 4);
    break;
  }
  GXLoadTexObj(&TEXTURE, 0);
  ANGLE = TRACE->ANGLE;
  COLOUR = COLOR_803772C4;
  COLOUR.a = (u8)ALPHA;
  AT = VIEW_80273858(MARKS).AT;
  X = TRACE->X;
  Y = TRACE->Y;
  AT.x = X;
  AT.y = Y;
  TGT = AT;
  FROM = VIEW_80273858(MARKS).FROM;
  FROM.y = Y;
  FROM.x = X;
  POS = FROM;
  UP = VIEW_80273858(MARKS).UP;
  if ((0.0f) != ANGLE) {
    PSMTXRotRad(TURN, 'Z', (0.01745329238474369f) * ANGLE);
    C_MTXLookAt(VIEW, &POS, &UP, &TGT);
    C_MTXLightOrtho(LENS, -SIZE, SIZE, -SIZE, SIZE, (0.5f), (0.5f), (0.5f), (0.5f));
    PSMTXConcat(LENS, VIEW, MATRIX);
    PSMTXTrans(MOVE, (-0.5f), (-0.5f), (0.0f));
    PSMTXConcat(TURN, MOVE, TURN);
    PSMTXTrans(MOVE, (0.5f), (0.5f), (0.0f));
    PSMTXConcat(MOVE, TURN, TURN);
    PSMTXConcat(TURN, MATRIX, MATRIX);
  } else {
    C_MTXLookAt(VIEW, &POS, &UP, &TGT);
    C_MTXLightOrtho(LENS, -SIZE, SIZE, -SIZE, SIZE, (0.5f), (0.5f), (0.5f), (0.5f));
    PSMTXConcat(LENS, VIEW, MATRIX);
  }
  GXLoadTexMtxImm(MATRIX, 0x1E, 0);
  GXCacheTexCoordGen(0, 0, 0, 0x1E);
  {
    extern void FlatMarkDraw(GXColor c, u8 flag, f32 fx, f32 fy);
    ((void (*)(GXColor, u8, f32, f32))&FlatMarkDraw)(COLOUR, 0, TRACE->X, TRACE->Y);
  }
}
#pragma pop

/* tu file UnitTraceAdd */
#pragma push
static inline PoolNode8037556C *new_trace(Pool8037556C *POOL) {
  PoolNode8037556C *TRACE = *POOL->free;
  if (TRACE == NULL) {
    return NULL;
  }
  TRACE->prev = POOL->tail;
  TRACE->next = NULL;
  if (POOL->tail != NULL) {
    POOL->tail->next = TRACE;
  }
  if (POOL->head == NULL) {
    POOL->head = TRACE;
  }
  POOL->tail = TRACE;
  POOL->free++;
  POOL->count++;
  return TRACE;
}

#pragma force_active on
// a unit leaves a trace on the ground, a TraceKind
void UnitTraceAdd(s16 ANGLE, s8 KIND, f32 X, f32 Y) {
  PoolNode8037556C *TRACE = new_trace(lbl_8037556C);

  if (TRACE != NULL) {
    TRACE->DATA.X = X;
    TRACE->DATA.Y = Y;
    TRACE->DATA.ANGLE = ANGLE;
    TRACE->DATA.AGE = 0;
    TRACE->DATA.KIND = KIND;
  }
}
#pragma pop

/* tu file UnitTraceUpdate */
#pragma push
void CameraAddDrawAt(sptr arg0, s32 arg1, void (*arg2)(void), sptr arg3);

static inline PoolNode8037556C *next_trace(Pool8037556C *POOL, PoolNode8037556C *TRACE) {
  if (TRACE == NULL) {
    return POOL->head;
  }
  return TRACE->next;
}

static inline u8 trace_goes_on(PoolNode8037556C *TRACE) {
  TRACE->DATA.AGE++;
  switch (TRACE->DATA.KIND) {
  case TRACE_FOOT:
    if (TRACE->DATA.AGE == 180) {
      return 0;
    }
    break;
  case TRACE_RING:
    if (TRACE->DATA.AGE == 60) {
      return 0;
    }
    break;
  }
  return 1;
}

static inline void free_trace(Pool8037556C *POOL, PoolNode8037556C *TRACE) {
  if (TRACE == NULL) {
    return;
  }
  if (TRACE->next != NULL) {
    TRACE->next->prev = TRACE->prev;
  }
  if (TRACE->prev != NULL) {
    TRACE->prev->next = TRACE->next;
  }
  if (TRACE == POOL->head) {
    POOL->head = TRACE->next;
  }
  if (TRACE == POOL->tail) {
    POOL->tail = TRACE->prev;
  }
  POOL->free--;
  POOL->count--;
  *POOL->free = TRACE;
}

#pragma force_active on
// every tick: the traces get older, and what is left is drawn
void UnitTraceUpdate(void) {
  extern void UnitTraceDraw();
  PoolNode8037556C *TRACE;

  if (lbl_8037556C == NULL) {
    return;
  }
  TRACE = NULL;
  while ((TRACE = next_trace(lbl_8037556C, TRACE)) != NULL) {
    if (!trace_goes_on(TRACE)) {
      free_trace(lbl_8037556C, TRACE);
    }
  }
  CameraAddDrawAt(2, 2, UnitTraceDraw, 0);
}
#pragma pop

/* tu file UnitTraceDraw */
#pragma push
PORT_C_ENTRY Mtx *CameraGetView(void);

#ifdef PORT_GAME_SDK
void GXClearVtxDesc(void);
void GXLoadPosMtxImm(Mtx m, u32 id);
void GXSetVtxAttrFmt(s32 a, s32 b, s32 c, s32 d, s32 e);
void GXSetVtxDesc(s32 a, s32 b);
#endif

#pragma opt_propagation off
#pragma force_active on
void UnitTraceDraw(void) {
  Mtx VIEW;
  Mtx MOVE;
  PoolNode8037556C *TRACE;

  if (lbl_8037556C->count != 0) {
    GXCacheCullMode(2);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXCacheNumChans(1);
    GXCacheChanCtrl(4, 0, 1, 1, 0, 0, 2);
    GXCacheNumTevStages(1);
    GXCacheTevOrder(0, 0, 0, 4);
    GXCacheNumTexGens(1);
    PSMTXTrans(MOVE, (0.0f), (0.0f), (-0.014999999664723873f));
    PSMTXConcat(*CameraGetView(), MOVE, VIEW);
    GXLoadPosMtxImm(VIEW, 0);
    GXCacheCurrentMtx(0);
    GXCacheZMode(1, 3, 0);
    GXCacheBlendMode(1, 4, 5, 7);
    GXCacheAlphaCompare(7, 0, 1, 7, 0);
    GXCacheTevOp(0, 0);
    TRACE = NULL;
    while ((TRACE = next_trace(lbl_8037556C, TRACE)) != NULL) {
      UnitTraceDrawOne(&TRACE->DATA);
    }
  }
}
#pragma pop

/* tu file UnitModelStateLoad */
#pragma push
static inline void clear_model(Unit802BB9C4 *UNIT) {
  UNIT->B03 = 0;
  UNIT->ANGLE = 0;
  UNIT->H00 = 0;
  UNIT->H16E = -1;
  UNIT->S16D = -1;
  UNIT->S16C = -1;
  UNIT->F170 = (0.0f);
  UNIT->F174 = (0.0f);
  UNIT->F178 = (0.0f);
  UNIT->W17C = 0;
}

#pragma force_active on
// reads what a suspended game keeps of a model: which way it looks, and two bytes for nothing
void UnitModelStateLoad(void *OBJECT, void *STREAM) {
  Unit802BB9C4 *UNIT = OBJECT;
  clear_model(UNIT);
  UNIT->ANGLE = StreamGetU16(STREAM);
  StreamGetU8(STREAM);
  StreamGetU8(STREAM);
}
#pragma pop

/* tu file UnitModelStateSave */
#pragma push
#pragma force_active on
// writes what a suspended game keeps of a model
void UnitModelStateSave(void *OBJECT, void *STREAM) {
    const Unit802BB9C4 *UNIT = OBJECT;
    StreamPutU16(STREAM, (u16)UNIT->ANGLE);
    StreamPutU8(STREAM, 0);
    StreamPutU8(STREAM, 0);
}
#pragma pop

/* tu file UnitGetModelShift */
#pragma push
#pragma force_active on
// how far the middle of the model lies beside the middle of its tile. the file of the model has it in quarters of its size
void UnitGetModelShift(void *OBJECT, Vec *SHIFT, f32 SIZE) {
  Vec OFFSET;
  const Unit802BB9C4 *UNIT = OBJECT;
  const Anim80375494 *MODEL;

  OFFSET.x = 0.0f; OFFSET.y = 0.0f; OFFSET.z = 0.0f;
  MODEL = (const Anim80375494 *)UNIT->W17C;
  if (MODEL != NULL) {
    OFFSET.x = (f32) (s8)MODEL->b[2];
    OFFSET.y = (f32) (s8)MODEL->b[3];
  }
  SHIFT->x = (OFFSET.x * SIZE) / 4.0f;
  SHIFT->y = (OFFSET.y * SIZE) / 4.0f;
  SHIFT->z = (OFFSET.z * SIZE) / 4.0f;
}
#pragma pop

/* tu file UnitGetAngleToPoint */
#pragma push
f32 AngleBetween(f32, f32, f32, f32);

#pragma force_active on
// which way a unit has to look to face a point, or the way it looks when it stands there
f32 UnitGetAngleToPoint(void *OBJECT, f32 X, f32 Y) {
  const Unit802BB9C4 *UNIT = OBJECT;
  if (X == UNIT->MODEL_X && Y == UNIT->MODEL_Y) {
    return (f32)UNIT->ANGLE / (50.0f);
  }
  return AngleBetween(UNIT->MODEL_X, UNIT->MODEL_Y, X, Y);
}
#pragma pop

/* tu file UnitGetAngleToUnit */
#pragma push
#pragma force_active on
// the same for another unit
f32 UnitGetAngleToUnit(void *OBJECT, void *TARGET) {
  const Unit802BB9C4 *UNIT = OBJECT;
  const Unit802BB9C4 *OTHER = TARGET;
  f32 X = OTHER->MODEL_X;
  f32 Y = OTHER->MODEL_Y;
  if (X == UNIT->MODEL_X && Y == UNIT->MODEL_Y) {
    return (f32)UNIT->ANGLE / (50.0f);
  }
  return AngleBetween(UNIT->MODEL_X, UNIT->MODEL_Y, X, Y);
}
#pragma pop

/* tu file UnitPutCursorOn */
#pragma push
#ifdef __MWERKS__
void BMSetCursor(void *, f32, f32);
#endif

#pragma force_active on
// the cursor goes to a unit on the map, and the camera at once with CENTRE
void UnitPutCursorOn(void *OBJECT, u8 CENTRE) {
  const Unit802BB9C4 *UNIT = OBJECT;
  if (!(UNIT->FLAGS & 0x18)) {
    BMSetCursor(&lbl_8033A708, (f32) (s32) UNIT->MODEL_X, (f32) (s32) UNIT->MODEL_Y);
    if (CENTRE != 0) {
      MapCameraJump();
    }
  }
}
#pragma pop

/* tu file UnitAnimToEnd */
#pragma push
void ActorSetFrame(void *, f32);
void *ActorGetAnimation(void *arg0);

#pragma force_active on
// goes to the last frame of an animation that doesn't go round
void UnitAnimToEnd(Unit802BB9C4 *UNIT) {
  if (UNIT->B03 & UNIT_MODEL_LOADED) {
    Unit802BB9C4Spr *SPRITE = &UNIT->SPR;
    void *ANIMATION = ActorGetAnimation(SPRITE);
    if (ANIMATION != NULL && ((const Anim8006387C *)ANIMATION)->LOOPS == 0) {
      ActorSetFrame(SPRITE, -1.0f);
    }
  }
}
#pragma pop

/* tu file UnitAnimIsOver */
#pragma push
#pragma force_active on
// whether a unit has nothing to play: no model, not on the map, an animation that goes round, or one at its end
u8 UnitAnimIsOver(Unit802BB9C4 *UNIT) {
  Unit802BB9C4Spr *SPRITE;
  void *ANIMATION;
  if (!(UNIT->B03 & UNIT_MODEL_LOADED)) {
    return 1;
  }
  if (UNIT->FLAGS & UNIT_NOT_SHOWN) {
    return 1;
  }
  SPRITE = &UNIT->SPR;
  ANIMATION = ActorGetAnimation(SPRITE);
  if (ANIMATION == 0) {
    return 1;
  }
  if (((const Anim8006387C *)ANIMATION)->LOOPS != 0) {
    return 1;
  }
  return (SPRITE->FLAGS >> 4U) & 1;
}
#pragma pop

/* tu file UnitIsOffTile */
#pragma push
#pragma force_active on
// whether the model stands anywhere else than on the middle of its tile
u8 UnitIsOffTile(void *OBJECT) {
  const Unit802BB9C4 *UNIT = OBJECT;
  if (0.5f + (f32)UNIT->X != UNIT->MODEL_X + UNIT->SHIFT_X) {
    return 1;
  }
  if (0.5f + (f32)UNIT->Y != UNIT->MODEL_Y + UNIT->SHIFT_Y) {
    return 1;
  }
  return 0;
}
#pragma pop

/* tu file UnitIsInBorder */
#pragma push
#pragma force_active on
// whether it stands in the border of the map
u8 UnitIsInBorder(void *OBJECT) {
    const Unit802BB9C4 *UNIT = OBJECT;
    return MapIsInBorder(MapGetCurrent(), (s32) UNIT->MODEL_X, (s32) UNIT->MODEL_Y);
}
#pragma pop

/* tu file UnitHasModel */
#pragma push
#pragma force_active on
s32 UnitHasModel(u8 *OBJECT) { return (u8)(((Unit802BB9C4 *)OBJECT)->B03 & UNIT_MODEL_LOADED) != 0; }
#pragma pop

/* tu file UnitDrawRingsLater */
#pragma push
extern u8 lbl_8037555C;

#pragma force_active on
// the rings under the units, unless UnitShowRings turned them off
void UnitDrawRingsLater(void) {
  extern void UnitDrawRings();
  if (lbl_8037555C != 0) {
    CameraAddDrawAt(2, 1, UnitDrawRings, 0);
  }
}
#pragma pop

/* tu file UnitDrawRings */
#pragma push
void *LightGet(s32 arg0);

void CameraSetPass(s32 arg0);

#pragma opt_propagation off
#pragma force_active on
// draws them in the light of the map
void UnitDrawRings(void) {
  extern void UnitDrawRing(Unit802BB9C4 *arg0);
  Mtx VIEW;
  Mtx MOVE;
  GXTexObj TEXTURE;
  u8 ON_MAP[8];
  GXColor COLOUR;
  Unit802BB9C4 *UNIT;
  s32 i;
  Light80067370 *LIGHT;
  s32 RED;
  s32 GREEN;
  s32 BLUE;

  TexturesInitTexObj(lbl_80375550, &TEXTURE, 1);
  GXLoadTexObj(&TEXTURE, 0);
  GXCacheCullMode(2);
  GXClearVtxDesc();
  GXSetVtxDesc(9, 1);
  GXSetVtxDesc(0xB, 1);
  GXSetVtxAttrFmt(0, 9, 1, 4, 0);
  GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
  GXCacheNumChans(1);
  GXCacheChanCtrl(0, 1, 0, 1, 0, 0, 2);
  GXCacheChanCtrl(2, 0, 1, 1, 0, 0, 2);
  LIGHT = LightGet(0);
  RED = LIGHT->DIFFUSE.r + LIGHT->AMBIENT.r;
  GREEN = LIGHT->DIFFUSE.g + LIGHT->AMBIENT.g;
  BLUE = LIGHT->DIFFUSE.b + LIGHT->AMBIENT.b;
  if (RED > 0xFF) RED = 0xFF;
  if (GREEN > 0xFF) GREEN = 0xFF;
  if (BLUE > 0xFF) BLUE = 0xFF;
  COLOUR = COLOR_803772C0;
  COLOUR.r = RED;
  COLOUR.g = GREEN;
  COLOUR.b = BLUE;
  GXCacheAmbColor(4, COLOUR);
  GXCacheNumTevStages(1);
  GXCacheTevOrder(0, 0, 0, 4);
  GXCacheNumTexGens(1);
  PSMTXTrans(MOVE, (0.0f), (0.0f), (-0.014999999664723873f));
  PSMTXConcat(*CameraGetView(), MOVE, VIEW);
  GXLoadPosMtxImm(VIEW, 0);
  GXCacheCurrentMtx(0);
  GXCacheZMode(1, 3, 0);
  GXCacheBlendMode(1, 4, 5, 7);
  GXCacheAlphaCompare(7, 0, 1, 7, 0);
  GXCacheTevOp(0, 0);
  FactionMaskForQuery(FACTIONS_ON_MAP, ON_MAP);
  for (i = 1; i <= 0x9F; i++) {
    UNIT = unit_by_id(i);
    if (UNIT->PERSON != NULL && ON_MAP[UNIT->GROUP->FACTION] != 0 && !MapIsInBorder(MapGetCurrent(), UNIT->MODEL_X, UNIT->MODEL_Y)) {
      if (is_shown(UNIT)) {
        UnitDrawRing(UNIT);
      }
    }
  }
  CameraSetPass(-1);
}
#pragma pop

/* tu file UnitDrawRing */
#pragma push
f32 EaseUpAndDown(s32 arg0, s32 arg1, f32 farg0, f32 farg1);

#pragma opt_propagation off
#pragma force_active on
// the ring under a unit in the colour of its army. it turns while the unit can still act, and is half as bright once it has
void UnitDrawRing(Unit802BB9C4 *UNIT) {
  extern void FlatMarkDraw(GXColor c, u8 flag, f32 fx, f32 fy);
  Mtx MATRIX;
  Mtx MOVE;
  Mtx TURN;
  Mtx VIEW;
  Mtx LENS;
  CameraColors80273898 RINGS;
  Vec FROM;
  Vec AT;
  Vec UP;
  Vec POS;
  Vec TGT;
  GXColor COLOUR;
  f32 X;
  f32 Y;
  f32 ANGLE;
  f32 HALF;
  u8 ALPHA;
  const UnitMarks80273858 *MARKS;

  MARKS = &lbl_80273858;
  ANGLE = UNIT->H00;
  X = UNIT->MODEL_X;
  Y = UNIT->MODEL_Y;
  ALPHA = (UNIT->SPR.ALPHA * EaseUpAndDown(0x80, GameGetTicks(), 128.0f, 255.0f)) / 255.0f;
  AT = VIEW_80273858(MARKS).AT;
  AT.x = X;
  AT.y = Y;
  TGT = AT;
  FROM = VIEW_80273858(MARKS).FROM;
  FROM.x = X;
  FROM.y = Y;
  POS = FROM;
  UP = VIEW_80273858(MARKS).UP;
  if ((0.0f) != ANGLE) {
    PSMTXRotRad(TURN, 'Z', (0.01745329238474369f) * ANGLE);
    C_MTXLookAt(VIEW, &POS, &UP, &TGT);
    HALF = (0.5f);
    C_MTXLightOrtho(LENS, -HALF, (0.5f), -HALF, (0.5f), (0.5f), (0.5f), (0.5f), (0.5f));
    PSMTXConcat(LENS, VIEW, MATRIX);
    PSMTXTrans(MOVE, (-0.5f), (-0.5f), (0.0f));
    PSMTXConcat(TURN, MOVE, TURN);
    PSMTXTrans(MOVE, (0.5f), (0.5f), (0.0f));
    PSMTXConcat(MOVE, TURN, TURN);
    PSMTXConcat(TURN, MATRIX, MATRIX);
  } else {
    C_MTXLookAt(VIEW, &POS, &UP, &TGT);
    HALF = (0.5f);
    C_MTXLightOrtho(LENS, -HALF, (0.5f), -HALF, (0.5f), (0.5f), (0.5f), (0.5f), (0.5f));
    PSMTXConcat(LENS, VIEW, MATRIX);
  }
  GXLoadTexMtxImm(MATRIX, 0x1E, 0);
  GXCacheTexCoordGen(0, 0, 0, 0x1E);
  RINGS = SHADOW_80273858(MARKS).RINGS;
  RINGS.COLORS[0].a = ALPHA;
  RINGS.COLORS[1].a = ALPHA;
  RINGS.COLORS[2].a = ALPHA;
  RINGS.COLORS[3].a = ALPHA;
  switch (UNIT->GROUP->FACTION) {
  case FACTION_PLAYER:
    COLOUR.r = RINGS.COLORS[0].r;
    COLOUR.g = RINGS.COLORS[0].g;
    COLOUR.b = RINGS.COLORS[0].b;
    COLOUR.a = ALPHA;
    break;
  case FACTION_ENEMY:
    COLOUR.r = RINGS.COLORS[1].r;
    COLOUR.g = RINGS.COLORS[1].g;
    COLOUR.b = RINGS.COLORS[1].b;
    COLOUR.a = ALPHA;
    break;
  case FACTION_THIRD:
    COLOUR.r = RINGS.COLORS[2].r;
    COLOUR.g = RINGS.COLORS[2].g;
    COLOUR.b = RINGS.COLORS[2].b;
    COLOUR.a = ALPHA;
    break;
  case FACTION_BROTHER:
    COLOUR.r = RINGS.COLORS[3].r;
    COLOUR.g = RINGS.COLORS[3].g;
    COLOUR.b = RINGS.COLORS[3].b;
    COLOUR.a = ALPHA;
    break;
  }
  if (UNIT->FLAGS & UNIT_ACTED) {
    COLOUR.r = COLOUR.r >> 1;
    COLOUR.g = COLOUR.g >> 1;
    COLOUR.b = COLOUR.b >> 1;
  }
  FlatMarkDraw(COLOUR, 0, X, Y);
}
#pragma pop

/* tu file UnitDrawShadows */
#pragma push
#pragma opt_propagation off
#pragma force_active on
// the shadows of the units, stronger the more light comes from one side
void UnitDrawShadows(void) {
  extern void UnitDrawShadow(Unit802BB9C4 *arg0, s32 arg1);
  Mtx VIEW;
  Mtx MOVE;
  GXTexObj TEXTURE;
  u8 ON_MAP[8];
  s32 STRENGTH;
  Unit802BB9C4 *UNIT;
  s32 i;
  Light80067370 *LIGHT;

  TexturesInitTexObj(lbl_80375550, &TEXTURE, 0);
  GXLoadTexObj(&TEXTURE, 0);
  GXCacheCullMode(2);
  GXClearVtxDesc();
  GXSetVtxDesc(9, 1);
  GXSetVtxDesc(0xB, 1);
  GXSetVtxAttrFmt(0, 9, 1, 4, 0);
  GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
  GXCacheNumChans(1);
  GXCacheChanCtrl(4, 0, 1, 1, 0, 0, 2);
  GXCacheNumTevStages(1);
  GXCacheTevOrder(0, 0, 0, 4);
  GXCacheNumTexGens(1);
  PSMTXTrans(MOVE, (0.0f), (0.0f), (-0.014999999664723873f));
  PSMTXConcat(*CameraGetView(), MOVE, VIEW);
  GXLoadPosMtxImm(VIEW, 0);
  GXCacheCurrentMtx(0);
  GXCacheZMode(1, 3, 0);
  GXCacheBlendMode(1, 4, 5, 7);
  GXCacheAlphaCompare(7, 0, 1, 7, 0);
  GXCacheTevOp(0, 0);
  LIGHT = LightGet(0);
  STRENGTH = ((LIGHT->DIFFUSE.r + LIGHT->DIFFUSE.g + LIGHT->DIFFUSE.b) / 3) * (0xFF - (LIGHT->AMBIENT.r + LIGHT->AMBIENT.g + LIGHT->AMBIENT.b) / 3) / 255;
  STRENGTH *= 2;
  if (STRENGTH < 0) STRENGTH = 0;
  if (STRENGTH > 0xFF) STRENGTH = 0xFF;
  FactionMaskForQuery(FACTIONS_ON_MAP, ON_MAP);
  for (i = 1; i <= 0x9F; i++) {
    UNIT = unit_by_id(i);
    if (UNIT->PERSON != NULL && ON_MAP[UNIT->GROUP->FACTION] != 0) {
      if (is_shown(UNIT)) {
        UnitDrawShadow(UNIT, STRENGTH);
      }
    }
  }
  CameraSetPass(-1);
}
#pragma pop

/* tu file UnitDrawShadow */
#pragma push
f32 MapGetCursorHeight(void *arg0, f32 farg0, f32 farg1);
void *DebugFlagIsSet(s32);
void ActorGetJointPosition(void *arg0, s32 arg1, Vec *out);
#ifdef PORT_GAME_SDK
f64 acos(f32);
void PSMTXMultVec(Mtx m, Vec *src, Vec *dst);
void PSVECNormalize(Vec *src, Vec *dst);
f32 PSVECDotProduct(Vec *a, Vec *b);
#endif

#pragma opt_propagation off
#pragma use_lmw_stmw on
// the texture matrix of a flat picture that lies on the map at a point, turned by an angle
static inline void flat_matrix(const UnitMarks80273858 *MARKS, u8 IN_PLACE, Mtx MATRIX, f32 X, f32 Y, f32 HALF_WIDE, f32 HALF_HIGH, f32 ANGLE) {
  Vec AT;
  Vec FROM;
  Vec UP;
  Vec TO;
  Vec EYE;
  Mtx LENS;
  Mtx VIEW;
  Mtx TURN;
  Mtx MOVE;

  TO = VIEW_80273858(MARKS).AT;
  TO.x = X;
  TO.y = Y;
  AT = TO;
  EYE = VIEW_80273858(MARKS).FROM;
  EYE.x = X;
  EYE.y = Y;
  FROM = EYE;
  UP = VIEW_80273858(MARKS).UP;
  if (0.0f != ANGLE) {
    PSMTXRotRad(TURN, 'Z', 0.017453292f * ANGLE);
    if (IN_PLACE == 0) {
      PSMTXMultVec(TURN, &UP, &UP);
    }
    C_MTXLookAt(VIEW, &FROM, &UP, &AT);
    C_MTXLightOrtho(LENS, -HALF_WIDE, HALF_WIDE, -HALF_HIGH, HALF_HIGH, 0.5f, 0.5f, 0.5f, 0.5f);
    PSMTXConcat(LENS, VIEW, MATRIX);
    PSMTXTrans(MOVE, -0.5f, -0.5f, 0.0f);
    PSMTXConcat(TURN, MOVE, TURN);
    PSMTXTrans(MOVE, 0.5f, 0.5f, 0.0f);
    PSMTXConcat(MOVE, TURN, TURN);
    PSMTXConcat(TURN, MATRIX, MATRIX);
  } else {
    C_MTXLookAt(VIEW, &FROM, &UP, &AT);
    C_MTXLightOrtho(LENS, -HALF_WIDE, HALF_WIDE, -HALF_HIGH, HALF_HIGH, 0.5f, 0.5f, 0.5f, 0.5f);
    PSMTXConcat(LENS, VIEW, MATRIX);
  }
}

static inline f32 angle(f32 COSINE) {
  if (COSINE > 1.0f) {
    COSINE = 1.0f;
  }
  if (COSINE < -1.0f) {
    COSINE = -1.0f;
  }
  return acos(COSINE);
}

#pragma force_active on
// the shadow of a unit, smaller the higher it flies. with two feet it lies between them, turned the way they stand apart
void UnitDrawShadow(Unit802BB9C4 *UNIT, s32 STRENGTH) {
  extern void FlatMarkDraw(GXColor c, u8 flag, f32 fx, f32 fy);
  f32 ABOVE;
  Vec FEET[2];
  Vec AXIS;
  Vec WAY;
  Vec HIP;
  Vec STEP_NOW;
  Vec STEP;
  GXColor FOOT_COLOUR;
  GXColor COLOUR;
  const UnitMarks80273858 *MARKS;
  s32 ALPHA;
  void *NODE;
  s32 FOOT0;
  s32 FOOT1;
  f32 SIZE;
  f32 X;
  f32 Y;
  f32 WIDE;
  f32 HIGH;
  f32 LONG;
  f32 BROAD;
  f32 TURN;
  Mtx MATRIX;
  f32 ANGLE;

  MARKS = &lbl_80273858;
  ALPHA = (STRENGTH * UNIT->SPR.ALPHA) / 255;
  X = UNIT->MODEL_X;
  Y = UNIT->MODEL_Y;
  NODE = &UNIT->NODE;
  WIDE = 4.0f * (UNIT->H15E / 1000.0f);
  ABOVE = UNIT->MODEL_Z;
  FOOT0 = UNIT->S168;
  FOOT1 = UNIT->S169;
  HIGH = 4.0f * (UNIT->H162 / 1000.0f);
  ABOVE = -(ABOVE - MapGetCursorHeight(&lbl_802D49F8, UNIT->MODEL_X, UNIT->MODEL_Y));
  if (ABOVE > 5.0f) {
    ABOVE = 5.0f;
  }
  SIZE = EaseStraight(1.0f, 0.1f, 5.0f, ABOVE);
  if (FOOT0 >= 0 && FOOT1 >= 0) {
    ActorGetJointPosition(NODE, FOOT0, &FEET[0]);
    ActorGetJointPosition(NODE, FOOT1, &FEET[1]);
    ANGLE = 0.0f;
    {
      f32 AX = FEET[0].x;
      f32 AY = FEET[0].y;
      X = (AX + FEET[1].x) / 2;
      Y = (AY + FEET[1].y) / 2;
    }
    LONG = X - FEET[0].x;
    BROAD = Y - FEET[0].y;
    if (ANGLE != LONG || ANGLE != BROAD) {
      AXIS = SHADOW_80273858(MARKS).AXIS;
      STEP_NOW = SHADOW_80273858(MARKS).WAY;
      STEP_NOW.x = (s32)(1000.0f * LONG);
      STEP_NOW.y = (s32)(1000.0f * BROAD);
      WAY = STEP_NOW;
      PSVECNormalize(&WAY, &WAY);
      TURN = angle(PSVECDotProduct(&AXIS, &WAY));
      if (BROAD < 0.0f) {
        TURN *= -1;
      }
      STEP = SHADOW_80273858(MARKS).STEP;
      STEP.x = LONG;
      STEP.y = BROAD;
      WAY.x = STEP.x;
      WAY.y = STEP.y;
      WAY.z = STEP.z;
      PSMTXRotRad(MATRIX, 'z', -TURN);
      PSMTXMultVec(MATRIX, &WAY, &WAY);
      ANGLE = 57.29578f * TURN;
      LONG = 0.2f + WAY.x;
      BROAD = 0.2f + WAY.y;
    }
    if (LONG < WIDE) {
      LONG = WIDE;
    }
    if (BROAD < HIGH) {
      BROAD = HIGH;
    }
    flat_matrix(MARKS, 0, MATRIX, X, Y, BROAD * SIZE, LONG * SIZE, ANGLE);
    if (DebugFlagIsSet(0x100) != NULL) {
      FOOT_COLOUR = COLOR_803772B8;
      FOOT_COLOUR.a = ALPHA;
      flat_matrix(MARKS, 0, MATRIX, FEET[0].x, FEET[0].y, 0.2f, 0.2f, 0.0f);
      GXLoadTexMtxImm(MATRIX, 0x1E, 0);
      GXCacheTexCoordGen(0, 0, 0, 0x1E);
      FlatMarkDraw(FOOT_COLOUR, 1, X, Y);
      flat_matrix(MARKS, 0, MATRIX, FEET[1].x, FEET[1].y, 0.2f, 0.2f, 0.0f);
      GXLoadTexMtxImm(MATRIX, 0x1E, 0);
      GXCacheTexCoordGen(0, 0, 0, 0x1E);
      FlatMarkDraw(FOOT_COLOUR, 1, X, Y);
      return;
    }
  } else {
    ActorGetJointPosition(NODE, 1, &HIP);
    flat_matrix(MARKS, 0, MATRIX, HIP.x, HIP.y, WIDE * SIZE, HIGH * SIZE, 0.0f);
  }
  GXLoadTexMtxImm(MATRIX, 0x1E, 0);
  GXCacheTexCoordGen(0, 0, 0, 0x1E);
  COLOUR = COLOR_803772BC;
  COLOUR.a = ALPHA;
  FlatMarkDraw(COLOUR, 1, X, Y);
}
#pragma pop

/* tu file UnitDrawShadowsLater */
#pragma push
#pragma force_active on
void UnitDrawShadowsLater(void) {
  CameraAddDrawAt(2, 1, UnitDrawShadows, 0);
}
#pragma pop

/* tu file UnitDraw */
#pragma push
void ActorSetOpaqueAlpha(void *arg0, u8 arg1);
#ifdef __MWERKS__
#include "game/gfx/icon_sheet_class.h"
#endif

#pragma force_active on
// draws a unit, and beside its head the sign for a passenger and the blinking one for marked reach. its pixels get a number
// by its tile, for the outlines (UnitOutlinesDraw)
void UnitDraw(Unit802BB9C4 *UNIT) {
  u8 ALPHA;

  if (is_shown(UNIT)) {
    ActorAddDraw(&UNIT->SPR);
    if (UNIT->FLAGS & UNIT_CARRIES) {
      ALPHA = UNIT->SPR.ALPHA;
      Gfx2DStateBegin();
      Gfx2DStateTransform((s32)((0.5f) + UNIT->F170), (s32)((0.5f) + UNIT->F174), (990.0f), (1.0f));
      Gfx2DStateAlpha(ALPHA);
      Gfx2DStateEnd();
      IconSheetDraw(lbl_802FA7E8, 0, -0x14, 0x4F);
      Gfx2DStateReset();
    }
    if ((UNIT->FLAGS & UNIT_REACH_MARKED) && (GameGetTicks() & 0x1F) < 0x14) {
      Gfx2DStateBegin();
      Gfx2DStateTransform((s32)((0.5f) + UNIT->F170), (s32)((0.5f) + UNIT->F174), (990.0f), (1.0f));
      Gfx2DStateEnd();
      IconSheetDraw(lbl_802FA7E8, -0xC, -0x18, 0x38);
    }
    ActorSetOpaqueAlpha(&UNIT->SPR, ((((s32)UNIT->MODEL_X + (s32)UNIT->MODEL_Y * 7) % 49) + 10) * 4);
  }
}
#pragma pop

/* tu file UnitSpotsInitTexture */
#pragma push
extern void *lbl_80375558;
#ifdef PORT_GAME_SDK
void GXInitTexObj(void *obj, void *image, u16 width, u16 height, s32 format, s32 wrap_s, s32 wrap_t, u8 mipmap);
void GXInitTexObjLOD(void *obj, s32 min_filt, s32 mag_filt, f32 min_lod, f32 max_lod, f32 lod_bias, u8 bias_clamp, u8 do_edge_lod, s32 max_aniso);
#endif

#pragma force_active on
// the picture of where the units are on the screen, which the shader of the map takes
void UnitSpotsInitTexture(void *TEXTURE) {
  GXInitTexObj(TEXTURE, lbl_80375558, 0xa0, 0x78, 0, 0, 0, 0);
  GXInitTexObjLOD(TEXTURE, 1, 1, (0.0f), (0.0f), (0.0f), 0, 0, 0);
}
#pragma pop

/* tu file UnitSpotsDrawLater */
#pragma push
#pragma force_active on
// that picture is drawn in this frame, on a map that needs it
void UnitSpotsDrawLater(void) {
  extern void UnitSpotsDraw();
  if (((Obj8037554C *)MapGetCurrent())->FLAGS & 0x10) {
    CameraAddDrawAt(3, 1, UnitSpotsDraw, 0);
  }
}
#pragma pop

/* tu file UnitSpotsDraw */
#pragma push
#include "game/ppcwgpipe.h"
#define GXWGFifo (*(volatile PPCWGPipe *)0xCC008000)

#ifdef __MWERKS__
void CameraWorldToScreen(void *CAMERA, const Vec *POSITION, Vec *PROJECTED);
#endif
void CameraSetViewport(f32 farg0, f32 farg1, f32 farg2, f32 farg3);
void CameraSetScissor(s16 arg0, s16 arg1, s16 arg2, s16 arg3);
void CameraSetFlat(void *arg0);
void CameraRestore(void *arg0);

#ifdef PORT_GAME_SDK
void GXBegin(s32 a, s32 b, u16 n);
void GXCopyTex(void *dest, u8 clear);
#endif
void GXInvalidateTexAll(void);
#ifdef PORT_GAME_SDK
void GXPixModeSync(void);
void GXSetTexCopyDst(u16 w, u16 h, s32 fmt, u8 mipmap);
void GXSetTexCopySrc(u16 l, u16 t, u16 w, u16 h);
#endif
#ifdef __MWERKS__
extern const Vec lbl_80273898;
#endif

static inline void put_corner(f32 X, f32 Y, f32 Z, u8 GREY, f32 S, f32 T) {
  GXPosition3f32(X, Y, Z);
  GXColor4u8(GREY, GREY, GREY, 0xFF);
  GXTexCoord2f32(S, T);
}

#pragma force_active on
// draws it, 160 by 120: a spot for each unit and one for the cursor, larger the closer the camera is
void UnitSpotsDraw(void) {
  extern void UnitSpotDraw(void *arg0, f32 r);
  GXTexObj TEXTURE;
  Vec CURSOR;
  u8 ON_MAP[8];
  s32 i;
  Unit802BB9C4 *UNIT;
  V8028E0F4 *CAMERA;
  f32 Y;
  f32 X;
  f32 RADIUS;
  f32 WIDTH;
  f32 ZERO;
  f32 ONE;

  RADIUS = (32.0f);
  CAMERA = MapCameraGet();
  if (CAMERA != NULL) {
    RADIUS = EaseStraight(32.0f, (16.0f), (16.0f), CAMERA->DISTANCE - (14.0f));
  }
  TexturesInitTexObj(lbl_80375550, &TEXTURE, 2);
  GXLoadTexObj(&TEXTURE, 0);
  GXClearVtxDesc();
  GXSetVtxDesc(9, 1);
  GXSetVtxDesc(0xB, 1);
  GXSetVtxDesc(0xD, 1);
  GXSetVtxAttrFmt(0, 9, 1, 4, 0);
  GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
  GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
  GXCacheNumTexGens(1);
  GXCacheTexCoordGen(0, 1, 4, 0x3C);
  GXCacheNumChans(1);
  GXCacheChanCtrl(4, 0, 1, 1, 0, 0, 2);
  GXCacheNumTevStages(1);
  GXCacheTevOrder(0, 0, 0, 4);
  GXCacheCullMode(2);
  GXCacheTevColorIn(0, 0xF, 8, 0xA, 0xF);
  GXCacheTevColorOp(0, 0, 0, 0, 1, 0);
  GXCacheTevAlphaIn(0, 7, 7, 7, 6);
  GXCacheTevAlphaOp(0, 0, 0, 0, 1, 0);
  GXCacheBlendMode(1, 1, 1, 0);
  GXCacheZMode(0, 3, 0);
  FactionMaskForQuery(FACTIONS_ON_MAP, ON_MAP);
  for (i = 1; i <= 0x9F; i++) {
    UNIT = unit_by_id(i);
    if (UNIT->PERSON != NULL && ON_MAP[UNIT->GROUP->FACTION] != 0) {
      if (is_shown(UNIT)) {
        UnitSpotDraw(UNIT, RADIUS);
      }
    }
  }
  if (MapCursorIsDrawn()) {
    CURSOR = BASE_80273898;
    CURSOR.x = lbl_8033A708.CURSOR_X;
    CURSOR.y = lbl_8033A708.CURSOR_Y;
    CURSOR.z = MapGetCursorHeight(&lbl_802D49F8, lbl_8033A708.CURSOR_X, lbl_8033A708.CURSOR_Y);
    CameraWorldToScreen(NULL, &CURSOR, &CURSOR);
    X = CURSOR.x;
    Y = CURSOR.y;
    CameraSetViewport(0.0f, (0.0f), (160.0f), (120.0f));
    CameraSetScissor(0, 0, 0xA0, 0x78);
    CameraSetFlat(NULL);
    GXBegin(0x98, 0, 4);
    WIDTH = (48.0f);
    ZERO = (0.0f);
    ONE = (1.0f);
    put_corner(X - WIDTH, Y - WIDTH, ZERO, 0xFF, ZERO, ZERO);
    put_corner(X + WIDTH, Y - WIDTH, ZERO, 0xFF, ONE, ZERO);
    put_corner(X - WIDTH, Y + WIDTH, ZERO, 0xFF, ZERO, ONE);
    put_corner(X + WIDTH, Y + WIDTH, ZERO, 0xFF, ONE, ONE);
    GX_BATCH_END();
    CameraRestore(NULL);
    MapCursorSetDrawn(0);
  }
  GXSetTexCopySrc(0, 0, 0xA0, 0x78);
  GXSetTexCopyDst(0xA0, 0x78, 0x20, 0);
  GXCopyTex(lbl_80375558, 1);
  GXPixModeSync();
  GXInvalidateTexAll();
  CameraSetPass(-1);
}
#pragma pop

/* tu file UnitSpotDraw */
#pragma push
#define GXWGFifo (*(volatile PPCWGPipe *)0xCC008000)

#pragma force_active on
// the spot of one unit, as bright as the unit shows
void UnitSpotDraw(void *OBJECT, f32 RADIUS) {
  Unit802BB9C4Position PLACE;
  u8 GREY;
  f32 ZERO;
  f32 ONE;

  const Unit802BB9C4 *UNIT = OBJECT;

  PLACE = UNIT->F170_VEC;
  CameraSetViewport(0.0f, 0.0f, 160.0f, 120.0f);
  CameraSetScissor(0, 0, 0xA0, 0x78);
  CameraSetFlat(NULL);
  GREY = UNIT->SPR.ALPHA;
  GXBegin(0x98, 0, 4);
  ZERO = 0.0f;
  ONE = 1.0f;
  GXPosition3f32(PLACE.x - RADIUS, PLACE.y - RADIUS, ZERO);
  GXColor4u8(GREY, GREY, GREY, 0xFF);
  GXTexCoord2f32(ZERO, ZERO);
  GXPosition3f32(PLACE.x + RADIUS, PLACE.y - RADIUS, ZERO);
  GXColor4u8(GREY, GREY, GREY, 0xFF);
  GXTexCoord2f32(ONE, ZERO);
  GXPosition3f32(PLACE.x - RADIUS, PLACE.y + RADIUS, ZERO);
  GXColor4u8(GREY, GREY, GREY, 0xFF);
  GXTexCoord2f32(ZERO, ONE);
  GXPosition3f32(PLACE.x + RADIUS, PLACE.y + RADIUS, ZERO);
  GXColor4u8(GREY, GREY, GREY, 0xFF);
  GXTexCoord2f32(ONE, ONE);
  GX_BATCH_END();
  CameraRestore(NULL);
}
#pragma pop

/* tu file UnitShowRings */
#pragma push
#pragma force_active on
// shows or hides the rings under the units
void UnitShowRings(s32 SHOW) {
    lbl_8037555C = SHOW;
}
#pragma pop

/* tu file UnitOutlinesDrawLater */
#pragma push
#pragma force_active on
// the outlines of the units, in one of the draw lists
void UnitOutlinesDrawLater(void *LIST) {
  extern void UnitOutlinesDraw();
  CameraAddDrawAt((sptr)LIST, 1, UnitOutlinesDraw, 0);
}
#pragma pop

/* tu file UnitOutlinesDraw */
#pragma push
void GfxCopyAlpha(s32 arg0, s32 arg1, s32 arg2, s32 arg3, void *TARGET);
#ifdef __MWERKS__
void GfxDrawAlphaOutline(s32 arg0, s32 arg1, s32 arg2, s32 arg3, f32 farg0, u8 arg4, GXColor *arg5, void *IMAGE);
#else
PORT_C_ENTRY void GfxDrawAlphaOutline(s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 OFFSET, sptr COLOR, void *DATA, f32 Z);
#endif
extern void *lbl_80375554;
// the width of the outline, how strong it is in each corner of the screen, and the part of the screen with units
extern u8 lbl_8037555D;
extern GXColor lbl_80375560;
extern s16 lbl_80375564;
extern s16 lbl_80375566;
extern s16 lbl_80375568;
extern s16 lbl_8037556A;

#pragma force_active on
// outlines the units. UnitDraw leaves a number in the alpha of their pixels, and a dark line comes where two numbers
// meet, stronger toward the bottom of the screen. only in the part of the screen with units
void UnitOutlinesDraw(void) {
    if (DebugFlagIsSet(0x80) == 0) {
        lbl_80375560.r = 0x30;
        lbl_80375560.g = 0x30;
        lbl_80375560.b = 0x60;
        lbl_80375560.a = 0x60;
        lbl_8037555D = 1;
        if (lbl_80375564 < PORT_2D_LEFT_INT(0)) {
            lbl_80375564 = PORT_2D_LEFT_INT(0);
        }
        if (lbl_80375566 < 0) {
            lbl_80375566 = 0;
        }
        if (lbl_80375568 > PORT_2D_RIGHT_INT(0x260)) {
            lbl_80375568 = PORT_2D_RIGHT_INT(0x260);
        }
        if (lbl_8037556A > 0x1C0) {
            lbl_8037556A = 0x1C0;
        }
        if (!(lbl_80375564 < lbl_80375568) || !(lbl_80375566 < lbl_8037556A)) {
            return;
        }
        {
            (*(void (*)(u16 x, u16 y, u16 w, u16 h))&(*(void (*)(u16 x, u16 y, u16 w, u16 h))&CameraSetScissor))(PORT_2D_X_INT(lbl_80375564), lbl_80375566, lbl_80375568 - lbl_80375564, lbl_8037556A - lbl_80375566);
            CameraSetFlat(NULL);
            GfxCopyAlpha(0, 0, PORT_SCREEN_W(0x260), 0x1C0, lbl_80375554);
#ifdef __MWERKS__
            GfxDrawAlphaOutline(0, 0, PORT_SCREEN_W(0x260), 0x1C0, (0.0f), lbl_8037555D, &lbl_80375560, lbl_80375554);
#else
            GfxDrawAlphaOutline(0, 0, PORT_SCREEN_W(0x260), 0x1C0, lbl_8037555D, (sptr)&lbl_80375560, lbl_80375554, 0.0f);
#endif
            CameraRestore(NULL);
        }
    }
}
#pragma pop

/* tu file UnitOutlinesDrawFlat */
#pragma push
#pragma force_active on
// the same over the whole screen, as one draw of the 2d layer
void UnitOutlinesDrawFlat(s32 DEPTH) {
  extern void UnitOutlinesDrawScreen();
  if (DebugFlagIsSet(0x80) == 0) {
    lbl_80375560.r = 0x60;
    lbl_80375560.g = 0x60;
    lbl_80375560.b = 0x60;
    lbl_80375560.a = 0x60;
    lbl_8037555D = 1;
    Gfx2DStateBegin();
    Gfx2DStateTransform(0.0f, (0.0f), (f32)DEPTH, (1.0f));
    Gfx2DStateTexture(0, 0x410);
    Gfx2DStateAlpha(0xff);
    Gfx2DStateEnd();
    Gfx2DBeginDraw(0xB);
#ifdef __MWERKS__
    Gfx2DSetCall((sptr)(UnitOutlinesDrawScreen), 0);
#else
    port_gfx2d_draw_action(port_gfx2d_8004E034, NULL);
#endif
    Gfx2DEndDraw();
    Gfx2DStateReset();
  }
}
#pragma pop

/* tu file UnitOutlinesClear */
#pragma push
void GfxFillAlpha(s32 x, s32 y, s32 w, s32 h, GXColor *c);

#pragma force_active on
// clears the numbers for the outlines, in the alpha of the whole screen
void UnitOutlinesClear(void) {
    GfxFillAlpha(PORT_2D_LEFT_INT(0), 0, PORT_SCREEN_W(0x260), 0x1C0, 0);
}
#pragma pop

/* tu file UnitOutlinesDrawScreen */
#pragma push
// float position in the parameter list changes evaluation order

#pragma force_active on
// takes the picture of the numbers and draws the outlines over the whole screen
void UnitOutlinesDrawScreen(void) {
  GfxCopyAlpha(0, 0, PORT_SCREEN_W(0x260), 0x1C0, lbl_80375554);
#ifdef __MWERKS__
  GfxDrawAlphaOutline(PORT_2D_LEFT_INT(0), 0, PORT_SCREEN_W(0x260), 0x1C0, (0.0f), lbl_8037555D, &lbl_80375560, lbl_80375554);
#else
  GfxDrawAlphaOutline(PORT_2D_LEFT_INT(0), 0, PORT_SCREEN_W(0x260), 0x1C0, lbl_8037555D, (sptr)&lbl_80375560, lbl_80375554, 0.0f);
#endif
}

#ifndef __MWERKS__
PORT_C_ENTRY void port_gfx2d_8004E034(void *ARGUMENT) {
  (void)ARGUMENT;
  UnitOutlinesDrawScreen();
}
#endif
#pragma pop

/* tu file UnitScreenAreaReset */
#pragma push
#pragma force_active on
// the part of the screen with units, taken together again by UnitUpdateScreenPos in every frame
void UnitScreenAreaReset(void) {
    lbl_80375564 = 0x3E8;
    lbl_80375566 = 0x3E8;
    lbl_80375568 = -0x3E8;
    lbl_8037556A = -0x3E8;
}
#pragma pop

/* tu file UnitAnimate */
#pragma push
#pragma force_active on
// the next frame of the animation of a unit
void UnitAnimate(Unit802BB9C4 *UNIT) {
  if ((UNIT->B03 & UNIT_MODEL_LOADED) && !(UNIT->B03 & UNIT_MODEL_PAUSED)) {
    ActorAdvance(&UNIT->SPR);
  }
}
#pragma pop

/* tu file UnitUpdateBones */
#pragma push
#pragma force_active on
// works the bones of a unit out, and turns the ring of one that can still act
void UnitUpdateBones(Unit802BB9C4 *UNIT) {
  Unit802BB9C4Spr *SPRITE = &UNIT->SPR;
  if (UNIT->B03 & UNIT_MODEL_PAUSED) {
    return;
  }
  if (is_shown(UNIT)) {
    ActorUpdate(SPRITE);
  }
  if (!(UNIT->FLAGS & UNIT_ACTED) && UNIT->GROUP->FACTION == lbl_8033A708.PHASE) {
    UNIT->H00 = (UNIT->H00 + 1) % 360;
  }
}
#pragma pop

/* tu file UnitUpdateMatrix */
#pragma push
#pragma force_active on
// the matrix of a unit: its size in thousandths, the way it looks, upright on the map
void UnitUpdateMatrix(Unit802BB9C4 *UNIT) {
  Mtx MOVE;
  Mtx LIE;
  Mtx TURN;
  Mtx RESULT;

  PSMTXRotRad(TURN, 'Y', 0.01745329238474369f * (UNIT->ANGLE / 50.0f));
  PSMTXRotRad(LIE, 'X', 4.7123889923095703f);
  PSMTXScale(RESULT, UNIT->H15E / 1000.0f, UNIT->H160 / 1000.0f, UNIT->H162 / 1000.0f);
  PSMTXTrans(MOVE, UNIT->MODEL_X + UNIT->SHIFT_X, UNIT->MODEL_Y + UNIT->SHIFT_Y, UNIT->MODEL_Z + UNIT->SHIFT_Z);
  PSMTXConcat(TURN, RESULT, RESULT);
  PSMTXConcat(LIE, RESULT, RESULT);
  PSMTXConcat(MOVE, RESULT, UNIT->NODE.m10);
}
#pragma pop

/* tu file UnitUpdateScreenPos */
#pragma push
extern GXColor lbl_8028F808[];

#pragma push
#pragma force_active on
PORT_SECTION(".data") GXColor lbl_8028F808[13] = {
  {0x80, 0x80, 0x80, 0xFF},
  {0xFF, 0xFF, 0xE0, 0xFF},
  {0x40, 0x40, 0x40, 0xFF},
  {0x80, 0x80, 0x80, 0x00},
  {0xFF, 0xFF, 0xFF, 0xFF},
  {0x00, 0x00, 0x00, 0xFF},
  {0x80, 0x00, 0x00, 0xFF},
  {0x00, 0x80, 0x00, 0xFF},
  {0x00, 0x00, 0x80, 0xFF},
  {0x80, 0x80, 0x00, 0xFF},
  {0x80, 0x00, 0x80, 0xFF},
  {0xC0, 0xC0, 0xC0, 0xFF},
  {0xC0, 0xC0, 0xC0, 0x00},
};
#pragma pop

/* tu file UnitUpdateScreenPos */
#pragma push
u8 UnitTstSkill(void *arg0, u8 arg1);

#ifdef PORT_GAME_SDK
void C_QUATMtx(void *q, Mtx m);
void PSMTXCopy(void *src, Mtx dst);
#endif
extern char lbl_802738D8[];

static inline void pose_matrix(GNode *NODE, Mtx MATRIX) {
  Mtx SCALE;
  Mtx MOVE;
  Mtx FIRST;
  Mtx SECOND;
  Mtx THIRD;

  switch (NODE->ORDER) {
  case 1:
    PSMTXRotRad(FIRST, 'X', (0.01745329238474369f) * NODE->TRS.R[0]);
    PSMTXRotRad(SECOND, 'Y', (0.01745329238474369f) * NODE->TRS.R[1]);
    PSMTXRotRad(THIRD, 'Z', (0.01745329238474369f) * NODE->TRS.R[2]);
    break;
  case 2:
    PSMTXRotRad(FIRST, 'Y', (0.01745329238474369f) * NODE->TRS.R[1]);
    PSMTXRotRad(SECOND, 'Z', (0.01745329238474369f) * NODE->TRS.R[2]);
    PSMTXRotRad(THIRD, 'X', (0.01745329238474369f) * NODE->TRS.R[0]);
    break;
  case 3:
    PSMTXRotRad(FIRST, 'Z', (0.01745329238474369f) * NODE->TRS.R[2]);
    PSMTXRotRad(SECOND, 'X', (0.01745329238474369f) * NODE->TRS.R[0]);
    PSMTXRotRad(THIRD, 'Y', (0.01745329238474369f) * NODE->TRS.R[1]);
    break;
  case 4:
    PSMTXRotRad(FIRST, 'X', (0.01745329238474369f) * NODE->TRS.R[0]);
    PSMTXRotRad(SECOND, 'Z', (0.01745329238474369f) * NODE->TRS.R[2]);
    PSMTXRotRad(THIRD, 'Y', (0.01745329238474369f) * NODE->TRS.R[1]);
    break;
  case 5:
    PSMTXRotRad(FIRST, 'Y', (0.01745329238474369f) * NODE->TRS.R[1]);
    PSMTXRotRad(SECOND, 'X', (0.01745329238474369f) * NODE->TRS.R[0]);
    PSMTXRotRad(THIRD, 'Z', (0.01745329238474369f) * NODE->TRS.R[2]);
    break;
  case 6:
    PSMTXRotRad(FIRST, 'Z', (0.01745329238474369f) * NODE->TRS.R[2]);
    PSMTXRotRad(SECOND, 'Y', (0.01745329238474369f) * NODE->TRS.R[1]);
    PSMTXRotRad(THIRD, 'X', (0.01745329238474369f) * NODE->TRS.R[0]);
    break;
  case 8:
    PSMTXScale(SCALE, NODE->TRS.S[0], NODE->TRS.S[1], NODE->TRS.S[2]);
    PSMTXTrans(MOVE, NODE->TRS.T[0], NODE->TRS.T[1], NODE->TRS.T[2]);
    C_QUATMtx(&NODE->TRS.T[0], FIRST);
    PSMTXConcat(FIRST, SCALE, MATRIX);
    PSMTXConcat(FIRST, MATRIX, MATRIX);
    PSMTXConcat(MOVE, MATRIX, MATRIX);
    return;
  case 7:
    PSMTXCopy(NODE->m10, MATRIX);
    return;
  default:
    DebugStop((UNIT_STRING(GUTIL_H)), (void *)(0xB8), UNIT_STRING(LOG_POSE));
    break;
  }
  PSMTXScale(SCALE, NODE->TRS.S[0], NODE->TRS.S[1], NODE->TRS.S[2]);
  PSMTXTrans(MOVE, NODE->TRS.T[0], NODE->TRS.T[1], NODE->TRS.T[2]);
  PSMTXConcat(FIRST, SCALE, MATRIX);
  PSMTXConcat(SECOND, MATRIX, MATRIX);
  PSMTXConcat(THIRD, MATRIX, MATRIX);
  PSMTXConcat(MOVE, MATRIX, MATRIX);
}

#pragma force_active on
// where a unit is on the screen, and whether it is outside. the part of the screen with units grows by it
void UnitUpdateScreenPos(Unit802BB9C4 *UNIT) {
  Mtx MATRIX;
  f32 LEFT;
  f32 RIGHT;
  f32 TOP;
  f32 BOTTOM;
  f32 MARGIN;
  V8028E0F4 *CAMERA;
  s32 X;
  s32 Y;

  if (!(UNIT->FLAGS & UNIT_NOT_SHOWN) && (UNIT->B03 & UNIT_MODEL_LOADED) && UNIT->SPR.ALPHA != 0) {
    LEFT = (0.0f);
    RIGHT = PORT_2D_RIGHT(608.0f);
    TOP = LEFT;
    BOTTOM = (448.0f);
    CAMERA = MapCameraGet();
    if (CAMERA != NULL) {
      MARGIN = EaseStraight(50.0f, (25.0f), (16.0f), CAMERA->DISTANCE - (14.0f));
      if (MARGIN < (25.0f)) MARGIN = (25.0f);
      if (MARGIN > (50.0f)) MARGIN = (50.0f);
      if (UnitTstSkill(UNIT->SKILLS, SID_FINAL)) {
        MARGIN *= (2.0f);
      }
      LEFT -= MARGIN;
      RIGHT += MARGIN;
      TOP -= MARGIN;
      BOTTOM += (1.5f) * MARGIN;
    }
    pose_matrix(&UNIT->NODE, MATRIX);
    UNIT->F170_VEC.x = MATRIX[0][3];
    UNIT->F170_VEC.y = MATRIX[1][3];
    UNIT->F170_VEC.z = MATRIX[2][3] - (0.5f);
    CameraWorldToScreen(NULL, (Vec *)&UNIT->F170_VEC, (Vec *)&UNIT->F170_VEC);
    if (UNIT->F170_VEC.x > PORT_2D_LEFT(LEFT) && UNIT->F170_VEC.x < RIGHT && UNIT->F170_VEC.y > TOP && UNIT->F170_VEC.y < BOTTOM) {
      UNIT->FLAGS &= ~UNIT_OFF_SCREEN;
      Y = UNIT->F170_VEC.y;
      X = UNIT->F170_VEC.x;
      if (lbl_80375564 > X - 0x40) lbl_80375564 = X - 0x40;
      if (lbl_80375566 > Y - 0x40) lbl_80375566 = Y - 0x40;
      if (lbl_80375568 < X + 0x40) lbl_80375568 = X + 0x40;
      if (lbl_8037556A < Y + 0x40) lbl_8037556A = Y + 0x40;
    } else {
      UNIT->FLAGS |= UNIT_OFF_SCREEN;
    }
  }
}
#pragma pop
#pragma pop

/* tu file UnitGetScreenPos */
#pragma push
/* tu file UnitGetScreenPos */
#pragma push
#pragma force_active on
// the same place, worked out again with UPDATE
Vec UnitGetScreenPos(Unit802BB9C4 *UNIT, u8 UPDATE) {
  Mtx MATRIX;

  if (UPDATE) {
    pose_matrix(&UNIT->NODE, MATRIX);
    UNIT->F170_VEC.x = MATRIX[0][3];
    UNIT->F170_VEC.y = MATRIX[1][3];
    UNIT->F170_VEC.z = MATRIX[2][3] - (0.5f);
    CameraWorldToScreen(NULL, (Vec *)&UNIT->F170_VEC, (Vec *)&UNIT->F170_VEC);
  }
  return *(Vec *)&UNIT->F170_VEC;
}
#pragma pop
#pragma pop

/* tu file UnitReloadModel */
#pragma push
void ActorDelete(void *p);

void CacheRelease(void *p);

#pragma force_active on
// loads the model of a unit again, when its class or its weapon has changed
void UnitReloadModel(void *OBJECT, s32 LOAD) {

  Unit802BB9C4 *UNIT;
  ActorDelete(((Unit802BB9C4 *)OBJECT)->MODEL);
  UNIT = OBJECT;
  if (UNIT->B03 & UNIT_MODEL_LOADED) {
    UNIT->B03 &= ~UNIT_MODEL_LOADED;
    UnitMotionsEnd((sptr)UNIT);
    ActorDelete(&UNIT->SPR);
    if (UNIT->RENDER_FILE != NULL) {
      CacheRelease(UNIT->RENDER_FILE);
    }
    UNIT->RENDER_FILE = NULL;
    UNIT->W17C = 0;
  }
  UnitLoadModel(OBJECT, LOAD);
}
#pragma pop

/* tu file UnitFreeModel */
#pragma push
#pragma force_active on
// frees the model of a unit
void UnitFreeModel(Unit802BB9C4 *UNIT, u8 RESET) {
  ActorDelete(&UNIT->ACTOR);
  if (UNIT->B03 & UNIT_MODEL_LOADED) {
    UNIT->B03 &= ~UNIT_MODEL_LOADED;
    UnitMotionsEnd((sptr)UNIT);
    ActorDelete(&UNIT->NODE);
    if (UNIT->RENDER_FILE != NULL) {
      CacheRelease(UNIT->RENDER_FILE);
    }
    UNIT->RENDER_FILE = NULL;
    UNIT->W17C = 0;
    if (RESET) {
      clear_model(UNIT);
    }
  }
}
#pragma pop

/* tu file UnitLoadModel */
#pragma push
// declared in this order because it fixes the registers
#pragma use_lmw_stmw on

sptr IdentFind(void *s);

uptr WeaponHoldGetSuffix(s32 arg0);
char *UnitModelPackPath(sptr arg0);
s32 CacheGetFlagsOrDisc(char *arg0);

void ActorInit(void *p);
void *CacheLoadWithFlags(char *PATH, u16 FLAGS);
void ActorSetSkeleton(void *arg0, char *arg1);
char *UnitModelSkeletonPath(void *arg0);
void ActorSetModel(void *arg0, char *arg1);
char *UnitModelBodyPath(void *arg0);
char *UnitModelTexturePath(sptr arg0, s32 arg1);
void ActorSetTexturesWithFlags(void *arg0, char *arg1, u16 arg2);
void ActorPrepare(void *arg0);
s32 ActorFindJoint(u8 *A0, sptr A1);

void *ActorGetModel(void *arg0);
u8 CacheIsReady(char *arg0);
u8 UnitModelHasTexture(u8 *arg0, s32 arg1);
#ifdef PORT_GAME_SDK
int sprintf(char *s, const char *fmt, ...);
#endif
extern char *lbl_80375068;

// how a unit holds its weapon. a fight on the map sets S16C for the weapon it uses and the distance
static inline s32 hold_of(Unit802BB9C4 *UNIT) {
  s32 HOLD = UNIT->S16C;
  if (0 <= (s32)HOLD) return (s32)HOLD;
  return WeaponGetHold(UnitGetWeapon(UNIT), 0);
}

// the record of the model a unit has now: the one of its person, else the one of its class, by the form of a laguz or the
// tier of anyone else, and by the way it holds its weapon. a dummy stands in for a missing one. the original has this
// inlined everywhere, and each copy below keeps the order of locals its place needs
static inline sptr find_model_and_class(Unit802BB9C4 *UNIT, s32 HOLD, char *BUFFER, Unit802BB9C4Class **CLASS) {
  s32 FORM;
  char *NAME;
  sptr MODEL;

  *CLASS = UNIT->CLASS;
  if (UNIT->B03 & UNIT_MODEL_REPLACE) {
    *CLASS = PORT_PTR(char, (*CLASS)->COUNTERPART) != NULL ? (Unit802BB9C4Class *)IdentFind(PORT_PTR(char, (*CLASS)->COUNTERPART)) : NULL;
  }
  FORM = 0;
  if (UnitTstSkill(UNIT->SKILLS, SID_ANIMALIZE)) {
    if (UnitTstSkill((*CLASS)->SKILL_BYTES, SID_LYCANTHROPE)) FORM = 1;
  } else if (UnitTstSkill((*CLASS)->SKILL_BYTES, SID_HIGHER)) {
    FORM = 1;
  }
  NAME = PORT_PTR(char, UNIT->PERSON->NAME[FORM]);
  if (NAME == NULL) NAME = PORT_PTR(char, (*CLASS)->NAME);
  if (NAME == NULL) {
    ConsoleSetHidden(0);
    NAME = UNIT_STRING(EMPTY);
  }
  if (NAME == NULL || *NAME == 0) {
    return IdentFind(UNIT_STRING(AID_DUMMY_N));
  }
  sprintf(BUFFER, UNIT_STRING(TWO_PARTS), NAME, WeaponHoldGetSuffix(HOLD));
  MODEL = IdentFind(BUFFER);
  if (MODEL == 0) {
    ConsoleSetHidden(0);
    return IdentFind(UNIT_STRING(AID_DUMMY_N));
  }
  sprintf(BUFFER, UNIT_STRING(ONE_PART), UnitModelPackPath(MODEL));
  if ((u16)CacheGetFlagsOrDisc(BUFFER) == 0x8000) {
    DebugPrint(UNIT_STRING(LOG_NO_FILE), BUFFER);
    return IdentFind(UNIT_STRING(AID_DUMMY_N));
  }
  return MODEL;
}

// the texture for the army of the unit, or the default
static inline char *texture_of(Unit802BB9C4 *UNIT, char *BUFFER, Unit802BB9C4Class **CLASS) {
  sptr MODEL = find_model_and_class(UNIT, hold_of(UNIT), BUFFER, CLASS);
  char *TEXTURE;

  switch (UNIT->GROUP->FACTION) {
  case FACTION_PLAYER:
    TEXTURE = UnitModelTexturePath(MODEL, 0);
    break;
  case FACTION_ENEMY:
    TEXTURE = UnitModelTexturePath(MODEL, 1);
    break;
  case FACTION_THIRD:
    TEXTURE = UnitModelTexturePath(MODEL, 2);
    break;
  case FACTION_BROTHER:
    TEXTURE = UnitModelTexturePath(MODEL, 3);
    break;
  default:
    TEXTURE = UnitModelTexturePath(MODEL, 0);
    break;
  }
  if (TEXTURE == NULL || (u16)CacheGetFlagsOrDisc(TEXTURE) == 0x8000) {
    TEXTURE = lbl_80375068;
  }
  return TEXTURE;
}

static inline void keep_feet(Unit802BB9C4 *UNIT, s32 *FEET) {
  UNIT->S168 = FEET[0];
  UNIT->S169 = FEET[1];
}

#pragma force_active on
// loads the model of a unit and stands it up
void UnitLoadModel(Unit802BB9C4 *UNIT, s32 LOAD) {
  char NAME[32];
  char TEXTURE_NAME[32];
  s32 FEET[2];
  GNode *NODE;
  sptr MODEL;
  Unit802BB9C4Class *CLASS;
  Unit802BB9C4Class *TEXTURE_CLASS;
  GNode *MARK;
  GNode *MATERIALS;
  char *TEXTURE;
  GNode *POSED;
  void *ANIMATION;

  if (UNIT->B03 & UNIT_MODEL_LOADED) return;
  UNIT->B03 &= ~UNIT_MODEL_REQUESTED;
  UNIT->B03 |= UNIT_MODEL_LOADED;
  MODEL = find_model_and_class(UNIT, hold_of(UNIT), NAME, &CLASS);
  NODE = &UNIT->NODE;
  UNIT->W17C = MODEL;
  ActorInit(NODE);
  NODE->LAYER = 1;
  UNIT->RENDER_FILE = CacheLoadWithFlags(UnitModelPackPath(MODEL), LOAD = (u16)LOAD | 8);
  ActorSetSkeleton(NODE, UnitModelSkeletonPath((void *)MODEL));
  ActorSetModel(NODE, UnitModelBodyPath((void *)MODEL));
  TEXTURE = texture_of(UNIT, TEXTURE_NAME, &TEXTURE_CLASS);
  ActorSetTexturesWithFlags(NODE, TEXTURE, LOAD);
  ActorPrepare(NODE);
  if (NODE->SKIN_MATRICES != NULL) {
    ConsoleSetHidden(0);
  }
  // it lay there before the model was freed
  if (UNIT->B03 & UNIT_MODEL_LIES) {
    UnitSetAnim(UNIT, UNIT_ANIM_DEAD);
    if (UNIT->B03 & UNIT_MODEL_LOADED) {
      POSED = &UNIT->NODE;
      ANIMATION = ActorGetAnimation(POSED);
      if (ANIMATION != NULL && ((const Anim8006387C *)ANIMATION)->LOOPS == 0) {
        ActorSetFrame(POSED, (-1.0f));
      }
    }
    UNIT->B03 &= ~UNIT_MODEL_LIES;
  } else {
    UnitSetAnim(UNIT, UNIT_ANIM_WAIT);
  }
  NODE->flags |= 0x61108000;
  UNIT->SHIFT_X = (0.0f);
  UNIT->SHIFT_Y = (0.0f);
  UNIT->SHIFT_Z = (0.0f);
  // its size
  UNIT->H15E = 0x3C;
  UNIT->H160 = 0x3C;
  UNIT->H162 = 0x3C;
  {
    s32 *next_trace = FEET;
    *next_trace++ = ActorFindJoint((u8 *)NODE, (sptr)(UNIT_STRING(FOOT1)));
    *next_trace = ActorFindJoint((u8 *)NODE, (sptr)(UNIT_STRING(FOOT2)));
  }
  keep_feet(UNIT, FEET);
  MATERIALS = &UNIT->NODE;
  // every material of it goes through UnitMaterial
  ModelAddCallback(ActorGetModel(MATERIALS), 0, UnitMaterial, 0x4000);
  MATERIALS->f90 = (sptr)UNIT;
  ActorSetAlpha(MATERIALS, 0);
  MARK = &UNIT->ACTOR;
  ActorInit(MARK);
  MARK->parent = lbl_802FA4C8;
  ActorPrepare(MARK);
  MARK->flags |= 0x100;
  MARK->parent = NULL;
}
#pragma pop

/* tu file UnitModelIsReady */
#pragma push
static inline s32 hold_of_2(Unit802BB9C4 *UNIT) {
  s32 HOLD = UNIT->S16C;
  if (HOLD >= 0) return HOLD;
  return WeaponGetHold(UnitGetWeapon(UNIT), 0);
}

static inline sptr find_model_2(Unit802BB9C4 *UNIT, s32 HOLD, char *BUFFER, sptr *MODEL, Unit802BB9C4Class **CLASS) {
  s32 FORM;
  char *NAME;

  (*CLASS) = UNIT->CLASS;
  if (UNIT->B03 & UNIT_MODEL_REPLACE) {
    (*CLASS) = PORT_PTR(char, (*CLASS)->COUNTERPART) != NULL ? (Unit802BB9C4Class *)IdentFind(PORT_PTR(char, (*CLASS)->COUNTERPART)) : NULL;
  }
  FORM = 0;
  if (UnitTstSkill(UNIT->SKILLS, SID_ANIMALIZE)) {
    if (UnitTstSkill((*CLASS)->SKILL_BYTES, SID_LYCANTHROPE)) FORM = 1;
  } else if (UnitTstSkill((*CLASS)->SKILL_BYTES, SID_HIGHER)) {
    FORM = 1;
  }
  NAME = PORT_PTR(char, UNIT->PERSON->NAME[FORM]);
  if (NAME == NULL) NAME = PORT_PTR(char, (*CLASS)->NAME);
  if (NAME == NULL) {
    ConsoleSetHidden(0);
    NAME = UNIT_STRING(EMPTY);
  }
  if (NAME == NULL || *NAME == 0) {
    return IdentFind(UNIT_STRING(AID_DUMMY_N));
  }
  sprintf(BUFFER, UNIT_STRING(TWO_PARTS), NAME, WeaponHoldGetSuffix(HOLD));
  (*MODEL) = IdentFind(BUFFER);
  if ((*MODEL) == 0) {
    ConsoleSetHidden(0);
    return IdentFind(UNIT_STRING(AID_DUMMY_N));
  }
  sprintf(BUFFER, UNIT_STRING(ONE_PART), UnitModelPackPath((*MODEL)));
  if ((u16)CacheGetFlagsOrDisc(BUFFER) == 0x8000) {
    DebugPrint(UNIT_STRING(LOG_NO_FILE), BUFFER);
    return IdentFind(UNIT_STRING(AID_DUMMY_N));
  }
  return (*MODEL);
}

static inline sptr find_model_3(Unit802BB9C4 *UNIT, s32 HOLD, char *BUFFER, Unit802BB9C4Class **CLASS, s32 *FORM, char **NAME) {
  sptr MODEL;

  (*CLASS) = UNIT->CLASS;
  if (UNIT->B03 & UNIT_MODEL_REPLACE) {
    (*CLASS) = PORT_PTR(char, (*CLASS)->COUNTERPART) != NULL ? (Unit802BB9C4Class *)IdentFind(PORT_PTR(char, (*CLASS)->COUNTERPART)) : NULL;
  }
  (*FORM) = 0;
  if (UnitTstSkill(UNIT->SKILLS, SID_ANIMALIZE)) {
    if (UnitTstSkill((*CLASS)->SKILL_BYTES, SID_LYCANTHROPE)) (*FORM) = 1;
  } else if (UnitTstSkill((*CLASS)->SKILL_BYTES, SID_HIGHER)) {
    (*FORM) = 1;
  }
  (*NAME) = PORT_PTR(char, UNIT->PERSON->NAME[(*FORM)]);
  if ((*NAME) == NULL) (*NAME) = PORT_PTR(char, (*CLASS)->NAME);
  if ((*NAME) == NULL) {
    ConsoleSetHidden(0);
    (*NAME) = UNIT_STRING(EMPTY);
  }
  if ((*NAME) == NULL || *(*NAME) == 0) {
    return IdentFind(UNIT_STRING(AID_DUMMY_N));
  }
  sprintf(BUFFER, UNIT_STRING(TWO_PARTS), (*NAME), WeaponHoldGetSuffix(HOLD));
  MODEL = IdentFind(BUFFER);
  if (MODEL == 0) {
    ConsoleSetHidden(0);
    return IdentFind(UNIT_STRING(AID_DUMMY_N));
  }
  sprintf(BUFFER, UNIT_STRING(ONE_PART), UnitModelPackPath(MODEL));
  if ((u16)CacheGetFlagsOrDisc(BUFFER) == 0x8000) {
    DebugPrint(UNIT_STRING(LOG_NO_FILE), BUFFER);
    return IdentFind(UNIT_STRING(AID_DUMMY_N));
  }
  return MODEL;
}

static inline char *texture_of_2(Unit802BB9C4 *UNIT, char *BUFFER, sptr *WORK, Unit802BB9C4Class **CLASS) {
  sptr MODEL = find_model_2(UNIT, hold_of_2(UNIT), BUFFER, WORK, CLASS);
  char *TEXTURE;

  switch (UNIT->GROUP->FACTION) {
  case FACTION_PLAYER:
    TEXTURE = UnitModelTexturePath(MODEL, 0);
    break;
  case FACTION_ENEMY:
    TEXTURE = UnitModelTexturePath(MODEL, 1);
    break;
  case FACTION_THIRD:
    TEXTURE = UnitModelTexturePath(MODEL, 2);
    break;
  case FACTION_BROTHER:
    TEXTURE = UnitModelTexturePath(MODEL, 3);
    break;
  default:
    TEXTURE = UnitModelTexturePath(MODEL, 0);
    break;
  }
  if (TEXTURE == NULL || (u16)CacheGetFlagsOrDisc(TEXTURE) == 0x8000) {
    TEXTURE = lbl_80375068;
  }
  return TEXTURE;
}

#pragma force_active on
// whether the files of a model that was requested have arrived
u8 UnitModelIsReady(Unit802BB9C4 *UNIT) {
  char NAME[32];
  char TEXTURE_NAME[32];
  sptr MODEL;
  char *TEXTURE;
  sptr SECOND_WORK;
  Unit802BB9C4Class *SECOND_CLASS;
  Unit802BB9C4Class *FIRST_CLASS;
  s32 FIRST_FORM;
  char *FIRST_NAME;

  if (UNIT->B03 & UNIT_MODEL_LOADED) return 1;
  if (!(UNIT->B03 & UNIT_MODEL_REQUESTED)) return 1;
  MODEL = find_model_3(UNIT, hold_of_2(UNIT), NAME, &FIRST_CLASS, &FIRST_FORM, &FIRST_NAME);
  if (!CacheIsReady(UnitModelPackPath(MODEL))) return 0;
  if (!UnitModelHasTexture((u8 *)MODEL, UNIT->GROUP->FACTION)) {
    TEXTURE = texture_of_2(UNIT, TEXTURE_NAME, &SECOND_WORK, &SECOND_CLASS);
    if (TEXTURE != lbl_80375068 && !CacheIsReady(TEXTURE)) return 0;
  }
  return 1;
}
#pragma pop

/* tu file UnitRequestModel */
#pragma push
#pragma use_lmw_stmw on
void CachePreloadWithFlags(char *arg0, u16 arg1);

#pragma force_active on
// requests the files of the model of a unit
void UnitRequestModel(Unit802BB9C4 *UNIT, s32 LOAD) {
  char NAME[32];
  char TEXTURE_NAME[32];
  sptr MODEL;
  char *TEXTURE;
  sptr SECOND_WORK;
  Unit802BB9C4Class *SECOND_CLASS;
  Unit802BB9C4Class *FIRST_CLASS;
  s32 FIRST_FORM;
  char *FIRST_NAME;

  if ((UNIT->B03 & (UNIT_MODEL_REQUESTED | UNIT_MODEL_LOADED)) && !(UNIT->B03 & UNIT_MODEL_REPLACE)) return;
  MODEL = find_model_3(UNIT, hold_of_2(UNIT), NAME, &FIRST_CLASS, &FIRST_FORM, &FIRST_NAME);
  CachePreloadWithFlags(UnitModelPackPath(MODEL), LOAD = (u16)LOAD | 8);
  if (!UnitModelHasTexture((u8 *)MODEL, UNIT->GROUP->FACTION)) {
    TEXTURE = texture_of_2(UNIT, TEXTURE_NAME, &SECOND_WORK, &SECOND_CLASS);
    if (TEXTURE != lbl_80375068) CachePreloadWithFlags(TEXTURE, LOAD);
  }
  UNIT->B03 |= UNIT_MODEL_REQUESTED;
}
#pragma pop

/* tu file UnitAnimIsReady */
#pragma push
#pragma use_lmw_stmw on
char *UnitModelAnimPath(u8 *arg0, s32 arg1);

static inline sptr find_model(Unit802BB9C4 *UNIT, s32 HOLD, char *BUFFER) {
  Unit802BB9C4Class *CLASS;
  s32 FORM;
  char *NAME;
  sptr MODEL;

  CLASS = UNIT->CLASS;
  if (UNIT->B03 & UNIT_MODEL_REPLACE) {
    CLASS = PORT_PTR(char, CLASS->COUNTERPART) != NULL ? (Unit802BB9C4Class *)IdentFind(PORT_PTR(char, CLASS->COUNTERPART)) : NULL;
  }
  FORM = 0;
  if (UnitTstSkill(UNIT->SKILLS, SID_ANIMALIZE)) {
    if (UnitTstSkill(CLASS->SKILL_BYTES, SID_LYCANTHROPE)) FORM = 1;
  } else if (UnitTstSkill(CLASS->SKILL_BYTES, SID_HIGHER)) {
    FORM = 1;
  }
  NAME = PORT_PTR(char, UNIT->PERSON->NAME[FORM]);
  if (NAME == NULL) NAME = PORT_PTR(char, CLASS->NAME);
  if (NAME == NULL) {
    ConsoleSetHidden(0);
    NAME = UNIT_STRING(EMPTY);
  }
  if (NAME == NULL || *NAME == 0) {
    return IdentFind(UNIT_STRING(AID_DUMMY_N));
  }
  sprintf(BUFFER, UNIT_STRING(TWO_PARTS), NAME, WeaponHoldGetSuffix(HOLD));
  MODEL = IdentFind(BUFFER);
  if (MODEL == 0) {
    ConsoleSetHidden(0);
    return IdentFind(UNIT_STRING(AID_DUMMY_N));
  }
  sprintf(BUFFER, UNIT_STRING(ONE_PART), UnitModelPackPath(MODEL));
  if ((u16)CacheGetFlagsOrDisc(BUFFER) == 0x8000) {
    DebugPrint(UNIT_STRING(LOG_NO_FILE), BUFFER);
    return IdentFind(UNIT_STRING(AID_DUMMY_N));
  }
  return MODEL;
}

#pragma force_active on
// whether the file of an animation is there
u8 UnitAnimIsReady(Unit802BB9C4 *UNIT, s32 ANIMATION) {
  char BUFFER[32];

  return CacheIsReady(UnitModelAnimPath((u8 *)(find_model(UNIT, hold_of_2(UNIT), BUFFER)), ANIMATION));
}
#pragma pop

/* tu file UnitRequestAnim */
#pragma push
#pragma use_lmw_stmw on
void CachePreload(char *arg0);

#pragma force_active on
// requests it
void UnitRequestAnim(Unit802BB9C4 *UNIT, s32 ANIMATION) {
  char BUFFER[32];

  CachePreload(UnitModelAnimPath((u8 *)(find_model(UNIT, hold_of_2(UNIT), BUFFER)), ANIMATION));
}
#pragma pop

/* tu file UnitModelClear */
#pragma push
#pragma force_active on
void UnitModelClear(void *UNIT) {
  clear_model(UNIT);
}
#pragma pop

/* tu file UnitSetAnimId */
#pragma push
#pragma force_active on
// notes which animation a unit plays
void UnitSetAnimId(void *OBJECT, s8 ANIMATION) {
    Unit802BB9C4 *UNIT = OBJECT;
    UNIT->B02 = ANIMATION;
}
#pragma pop

/* tu file UnitSetAnim */
#pragma push
// the wrapper keeps M and T above the locals of the inline, which fixes the registers
#pragma use_lmw_stmw on

s32 GActorBlendDelete(void *arg0, void *arg1);
void ActorSetAnimation(void *arg0, char *arg1);

#pragma always_inline on
static inline s32 hold_of_3(Unit802BB9C4 *UNIT) {
  s32 HOLD = UNIT->S16C;
  if (0 <= (s32)HOLD) return (s32)HOLD;
  return WeaponGetHold(UnitGetWeapon(UNIT), 0);
}

static inline sptr find_model_4(Unit802BB9C4 *UNIT, s32 HOLD, char *BUFFER, sptr *MODEL) {
  Unit802BB9C4Class *CLASS;
  s32 FORM;
  char *NAME;

  CLASS = UNIT->CLASS;
  if (UNIT->B03 & UNIT_MODEL_REPLACE) {
    CLASS = PORT_PTR(char, CLASS->COUNTERPART) != NULL ? (Unit802BB9C4Class *)IdentFind(PORT_PTR(char, CLASS->COUNTERPART)) : NULL;
  }
  FORM = 0;
  if (UnitTstSkill(UNIT->SKILLS, SID_ANIMALIZE)) {
    if (UnitTstSkill(CLASS->SKILL_BYTES, SID_LYCANTHROPE)) FORM = 1;
  } else if (UnitTstSkill(CLASS->SKILL_BYTES, SID_HIGHER)) {
    FORM = 1;
  }
  NAME = PORT_PTR(char, UNIT->PERSON->NAME[FORM]);
  if (NAME == NULL) NAME = PORT_PTR(char, CLASS->NAME);
  if (NAME == NULL) {
    ConsoleSetHidden(0);
    NAME = UNIT_STRING(EMPTY);
  }
  if (NAME == NULL || *NAME == 0) {
    return IdentFind(UNIT_STRING(AID_DUMMY_N));
  }
  sprintf(BUFFER, UNIT_STRING(TWO_PARTS), NAME, WeaponHoldGetSuffix(HOLD));
  *MODEL = IdentFind(BUFFER);
  if (*MODEL == 0) {
    ConsoleSetHidden(0);
    return IdentFind(UNIT_STRING(AID_DUMMY_N));
  }
  {
    char *PATH = UnitModelPackPath(*MODEL);
    sprintf(BUFFER, UNIT_STRING(ONE_PART), PATH);
  }
  if ((u16)CacheGetFlagsOrDisc(BUFFER) == 0x8000) {
    DebugPrint(UNIT_STRING(LOG_NO_FILE), BUFFER);
    return IdentFind(UNIT_STRING(AID_DUMMY_N));
  }
  return *MODEL;
}

static inline void play_animation(Unit802BB9C4 *UNIT, s32 ANIMATION) {
  char NAME[32];
  char BUFFER[32];
  GNode *NODE;
  char *PATH;
  sptr MODEL;

  if (UNIT->B03 & UNIT_MODEL_LOADED) {
    UNIT->W17C = find_model(UNIT, hold_of_3(UNIT), BUFFER);
    NODE = (GNode *)&UNIT->SPR;
    PATH = UnitModelAnimPath((u8 *)(find_model_4(UNIT, hold_of_3(UNIT), NAME, &MODEL)), ANIMATION);
    if (PATH != NULL) {
      GActorBlendDelete((void *)NODE, (void *)(1));
      ActorSetAnimation(NODE, PATH);
      UNIT->B02 = ANIMATION;
    }
  }
}

#pragma push
#pragma force_active on
// a unit goes over to another animation at once (UnitAnimationId)
void UnitSetAnim(Unit802BB9C4 *UNIT, s32 ANIMATION) {
  play_animation(UNIT, ANIMATION);
}
#pragma pop
#pragma always_inline reset
#pragma pop

/* tu file UnitUpdateArmyColor */
#pragma push
// the results go through locals before the next call, which fixes the registers
#pragma use_lmw_stmw on

static inline sptr find_model_5(Unit802BB9C4 *UNIT, s32 HOLD, char *BUFFER) {
  Unit802BB9C4Class *CLASS;
  s32 FORM;
  char *NAME;
  sptr MODEL;

  CLASS = UNIT->CLASS;
  if (UNIT->B03 & UNIT_MODEL_REPLACE) {
    CLASS = PORT_PTR(char, CLASS->COUNTERPART) != NULL ? (Unit802BB9C4Class *)IdentFind(PORT_PTR(char, CLASS->COUNTERPART)) : NULL;
  }
  FORM = 0;
  if (UnitTstSkill(UNIT->SKILLS, SID_ANIMALIZE)) {
    if (UnitTstSkill(CLASS->SKILL_BYTES, SID_LYCANTHROPE)) FORM = 1;
  } else if (UnitTstSkill(CLASS->SKILL_BYTES, SID_HIGHER)) {
    FORM = 1;
  }
  NAME = PORT_PTR(char, UNIT->PERSON->NAME[FORM]);
  if (NAME == NULL) NAME = PORT_PTR(char, CLASS->NAME);
  if (NAME == NULL) {
    ConsoleSetHidden(0);
    NAME = UNIT_STRING(EMPTY);
  }
  if (NAME == NULL || *NAME == 0) {
    return IdentFind(UNIT_STRING(AID_DUMMY_N));
  }
  {
    uptr PART = WeaponHoldGetSuffix(HOLD);
    sprintf(BUFFER, UNIT_STRING(TWO_PARTS), NAME, PART);
  }
  MODEL = IdentFind(BUFFER);
  if (MODEL == 0) {
    ConsoleSetHidden(0);
    MODEL = IdentFind(UNIT_STRING(AID_DUMMY_N));
    return MODEL;
  }
  {
    char *PART = UnitModelPackPath(MODEL);
    sprintf(BUFFER, UNIT_STRING(ONE_PART), PART);
  }
  if ((u16)CacheGetFlagsOrDisc(BUFFER) == 0x8000) {
    DebugPrint(UNIT_STRING(LOG_NO_FILE), BUFFER);
    return IdentFind(UNIT_STRING(AID_DUMMY_N));
  }
  return MODEL;
}

static inline char *texture_of_3(Unit802BB9C4 *UNIT, char *BUFFER) {
  sptr MODEL = find_model_5(UNIT, hold_of_2(UNIT), BUFFER);
  char *TEXTURE;

  switch (UNIT->GROUP->FACTION) {
  case FACTION_PLAYER:
    TEXTURE = UnitModelTexturePath(MODEL, 0);
    break;
  case FACTION_ENEMY:
    TEXTURE = UnitModelTexturePath(MODEL, 1);
    break;
  case FACTION_THIRD:
    TEXTURE = UnitModelTexturePath(MODEL, 2);
    break;
  case FACTION_BROTHER:
    TEXTURE = UnitModelTexturePath(MODEL, 3);
    break;
  default:
    TEXTURE = UnitModelTexturePath(MODEL, 0);
    break;
  }
  if (TEXTURE == NULL || (u16)CacheGetFlagsOrDisc(TEXTURE) == 0x8000) {
    TEXTURE = lbl_80375068;
  }
  return TEXTURE;
}

#pragma force_active on
// a unit takes on the colours of its army, which has changed
void UnitUpdateArmyColor(Unit802BB9C4 *UNIT) {
  char BUFFER[32];
  GNode *NODE;
  char *TEXTURE;

  if (UNIT->B03 & UNIT_MODEL_LOADED) {
    NODE = (GNode *)&UNIT->SPR;
    TEXTURE = texture_of_3(UNIT, BUFFER);
    ActorSetTexturesWithFlags(NODE, TEXTURE, 8);
  }
}
#pragma pop

/* tu file UnitHasAnim */
#pragma push
#pragma use_lmw_stmw on
s32 UnitModelHasAnim(void *arg0, s32 arg1);

#pragma force_active on
// whether the model of a unit has an animation
s32 UnitHasAnim(Unit802BB9C4 *UNIT, s32 ANIMATION) {
  char BUFFER[32];

  return UnitModelHasAnim((void *)(find_model(UNIT, hold_of_2(UNIT), BUFFER)), ANIMATION);
}
#pragma pop

/* tu file UnitGetAnimPath */
#pragma push
#pragma use_lmw_stmw on

#pragma force_active on
// the path of an animation of a unit
char *UnitGetAnimPath(Unit802BB9C4 *UNIT, s32 ANIMATION) {
  char BUFFER[32];

  return UnitModelAnimPath((u8 *)(find_model(UNIT, hold_of_2(UNIT), BUFFER)), ANIMATION);
}
#pragma pop

/* tu file UnitGetModel */
#pragma push
#pragma opt_propagation off

static inline sptr find_model_6(Unit802BB9C4 *UNIT, s32 HOLD, char *BUFFER) {
  s32 FORM;
  sptr MODEL;
  Unit802BB9C4Class *CLASS;
  char *NAME;

  CLASS = UNIT->CLASS;
  if (UNIT->B03 & UNIT_MODEL_REPLACE) {
    CLASS = PORT_PTR(char, CLASS->COUNTERPART) != NULL ? (Unit802BB9C4Class *)IdentFind(PORT_PTR(char, CLASS->COUNTERPART)) : NULL;
  }
  FORM = 0;
  if (UnitTstSkill(UNIT->SKILLS, SID_ANIMALIZE)) {
    if (UnitTstSkill(CLASS->SKILL_BYTES, SID_LYCANTHROPE)) FORM = 1;
  } else if (UnitTstSkill(CLASS->SKILL_BYTES, SID_HIGHER)) {
    FORM = 1;
  }
  NAME = PORT_PTR(char, UNIT->PERSON->NAME[FORM]);
  if (NAME == NULL) NAME = PORT_PTR(char, CLASS->NAME);
  if (NAME == NULL) {
    ConsoleSetHidden(0);
    NAME = UNIT_STRING(EMPTY);
  }
  if (NAME == NULL || *NAME == 0) {
    return IdentFind(UNIT_STRING(AID_DUMMY_N));
  }
  sprintf(BUFFER, UNIT_STRING(TWO_PARTS), NAME, WeaponHoldGetSuffix(HOLD));
  MODEL = IdentFind(BUFFER);
  if (MODEL == 0) {
    ConsoleSetHidden(0);
    return IdentFind(UNIT_STRING(AID_DUMMY_N));
  }
  sprintf(BUFFER, UNIT_STRING(ONE_PART), UnitModelPackPath(MODEL));
  if ((u16)CacheGetFlagsOrDisc(BUFFER) == 0x8000) {
    DebugPrint(UNIT_STRING(LOG_NO_FILE), BUFFER);
    return IdentFind(UNIT_STRING(AID_DUMMY_N));
  }
  return MODEL;
}

#pragma force_active on
// the record of the model of a unit
sptr UnitGetModel(Unit802BB9C4 *UNIT) {
  char BUFFER[32];
  s32 HOLD;
  s32 SAME;

  HOLD = hold_of_2(UNIT);
  SAME = HOLD;
  return find_model_6(UNIT, SAME, BUFFER);
}
#pragma pop

/* tu file UnitGetModelName */
#pragma push
static inline Unit802BB9C4Class *next_class(Unit802BB9C4Class *CLASS) {
  char *next_trace = PORT_PTR(char, CLASS->COUNTERPART);
  if (next_trace != NULL) {
    return (void *)IdentFind(next_trace);
  }
  return NULL;
}

#pragma force_active on
#ifdef __MWERKS__
// the name of the model of a unit, without the way it holds its weapon. the battle scene has the same names
char *UnitGetModelName(u8 *UNIT) {
#else
char *UnitGetModelName(Battle8033AEACSide *SIDE) {
  Unit802BB9C4 *UNIT = &SIDE->unit;
#endif
  Unit802BB9C4Class *CLASS;
  s32 FORM;
  char *RESULT;

  Unit802BB9C4Class *OWN_CLASS = ((Unit802BB9C4 *)UNIT)->CLASS;
  CLASS = OWN_CLASS;
#ifdef __MWERKS__
  if (((Unit802BB9C4 *)UNIT)->B03 & UNIT_MODEL_REPLACE) {
    CLASS = next_class(OWN_CLASS);
#else
  if (UNIT->B03 & UNIT_MODEL_REPLACE) {
    CLASS = next_class(OWN_CLASS);
#endif
  }
  FORM = 0;
  if (UnitTstSkill(((Unit802BB9C4 *)UNIT)->SKILLS, 8) != 0) {
    if (UnitTstSkill(CLASS->SKILL_BYTES, SID_LYCANTHROPE) != 0) {
      FORM = 1;
    }
  } else if (UnitTstSkill(CLASS->SKILL_BYTES, SID_HIGHER) != 0) {
    FORM = 1;
  }
  {
    char *NAME = PORT_PTR(char, ((Unit802BB9C4 *)UNIT)->PERSON->NAME[FORM]);
    RESULT = NAME;
    if (NAME == NULL) {
      RESULT = PORT_PTR(char, CLASS->NAME);
    }
  }
  if (RESULT == NULL) {
    ConsoleSetHidden(0);
    RESULT = UNIT_STRING(EMPTY);
  }
  return RESULT;
}
#pragma pop

/* tu file UnitSetLight */
#pragma push
#ifdef __MWERKS__
void ActorSetLight(sptr, s32, s32);
#else
#include "game/model/node_names.h"
void ActorSetLight(Obj8005F6B0 *, s32, u8);
#endif

#pragma force_active on
void UnitSetLight(sptr UNIT, s32 FROM, s32 FRAMES) {
#ifdef __MWERKS__
  ActorSetLight(UNIT + 0x1C, FROM, FRAMES);
#else
  ActorSetLight(&((Unit802BB9C4 *)UNIT)->NODE, FROM, (u8)FRAMES);
#endif
}
#pragma pop

/* tu file UnitSetAlpha */
#pragma push
#pragma force_active on
// how much shows of a unit
void UnitSetAlpha(sptr UNIT, u8 ALPHA) {
#ifdef __MWERKS__
    (*(void (*)())&(*(void (*)())&ActorSetAlpha))(UNIT + 0x1C, ALPHA);
#else
    ActorSetAlpha(&((Unit802BB9C4 *)UNIT)->NODE, ALPHA);
#endif
}
#pragma pop

/* tu file UnitSetTint */
#pragma push
void ActorSetColor(GNode *arg0, s32 arg1, s32 arg2, s32 arg3);

#pragma force_active on
// gives a unit a tint, a UnitTintId
void UnitSetTint(Unit802BB9C4 *UNIT, s32 TINT) {
  Unit802BB9C4Spr *SPRITE = &UNIT->SPR;
  GXColor COLOUR = lbl_8028F808[TINT];
  ActorSetColor((GNode *)SPRITE, COLOUR.r, COLOUR.g, COLOUR.b);
  ActorSetAlpha(SPRITE, COLOUR.a);
}
#pragma pop

/* tu file UnitSetModelPosition */
#pragma push
PORT_C_ENTRY f32 MapGetHeight(Map802D49F8 *MAP, f32 X, f32 Y);

#pragma force_active on
// puts the model of a unit on a point of the map
void UnitSetModelPosition(u8 *OBJECT, f32 X, f32 Y) {
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)OBJECT;
  UNIT->MODEL_X = X;
  UNIT->MODEL_Y = Y;
  UNIT->MODEL_Z = MapGetHeight(&lbl_802D49F8, X, Y);
}
#pragma pop

/* tu file UnitUpdatePlace */
#pragma push
#include "game/map/map_look.h"

static inline u8 has_fog_of_war(void) {
  return lbl_80375529 == 1 || lbl_80375529 == 2;
}

#pragma force_active on
// puts a unit on its tile, and works out whether it shows: not for an enemy in the fog of war, and not under a closed roof
void UnitUpdatePlace(Unit802BB9C4 *UNIT) {
  s32 X;
  s32 Y;
  f32 CENTRE_X;
  f32 CENTRE_Y;

  if (MapIsLoaded(UNIT)) {
    X = UNIT->X;
    Y = UNIT->Y;
    CENTRE_X = 0.5f + X;
    CENTRE_Y = 0.5f + Y;
    UNIT->MODEL_X = CENTRE_X;
    UNIT->MODEL_Y = CENTRE_Y;
    UNIT->MODEL_Z = MapGetHeight(&lbl_802D49F8, CENTRE_X, CENTRE_Y);
    UNIT->FLAGS &= ~(UNIT_IN_FOG | UNIT_SIGHT_CHANGED);
    ActorSetAlpha(&UNIT->NODE, 0xFF);
    if (has_fog_of_war() && UNIT->GROUP->FACTION == FACTION_ENEMY && lbl_802D49F8.SIGHT[X + Y * 64] == 0) {
      UNIT->FLAGS |= UNIT_IN_FOG;
      ActorSetAlpha(&UNIT->NODE, 0);
    }
    if (MapIsUnderRoof(MapGetCurrent(), X, Y)) {
      UNIT->FLAGS |= UNIT_UNDER_ROOF;
    } else {
      UNIT->FLAGS &= ~UNIT_UNDER_ROOF;
    }
  } else {
    ActorSetAlpha(&UNIT->NODE, 0xFF);
  }
}
#pragma pop

/* tu file UnitTracesClear */
#pragma push
typedef PoolNode8037556C E;

static inline void clear_pool(Pool8037556C *POOL) {
  s32 i;
  POOL->count = 0;
  for (i = 0; i < POOL->SIZE; i++) {
    POOL->SLOTS[i] = &POOL->NODES[i];
  }
  POOL->SLOTS[POOL->SIZE] = 0;
  POOL->free = POOL->SLOTS;
  POOL->head = 0;
  POOL->tail = 0;
}

#pragma force_active on
// no more traces
void UnitTracesClear(u16 UNUSED_ARG) {
  if (lbl_8037556C) {
    clear_pool(lbl_8037556C);
  }
}
#pragma pop

/* tu file UnitDrawingFree */
#pragma push
#ifdef __MWERKS__
void __dl__FPv(void *p);
#endif

static inline void free_pool(Pool8037556C *POOL) {
  if (POOL != NULL) {
    if (POOL != NULL) {
      if (POOL->NODES != NULL) {
        if (POOL->NODES != NULL) {
          // rule: bytes the array begins 0x10 behind its allocation, after the count of the constructor
          ArenaFreeTagged((u8 *)POOL->NODES - 0x10);
        }
        POOL->NODES = NULL;
      }
      if (POOL->SLOTS != NULL) {
        ArenaFreeTagged(POOL->SLOTS);
        POOL->SLOTS = NULL;
      }
      __dl__FPv(POOL);
    }
  }
}

#pragma force_active on
// frees the models of the units and what was drawn with them
void UnitDrawingFree(void) {
  s32 i;
  UnitsFreeModels();
  for (i = 0; i < 5; i++) {
    ActorDelete(&lbl_802FA4C8[i]);
  }
  if (lbl_80375558 != NULL) {
    ArenaFree(lbl_80375558);
  }
  lbl_80375558 = NULL;
  if (lbl_80375554 != NULL) {
    PORT_MASK_FREE(lbl_80375554);
  }
  lbl_80375554 = NULL;
  free_pool(lbl_8037556C);
  lbl_8037556C = NULL;
  TexturesRelease(lbl_80375550);
}
#pragma pop

/* tu file UnitDrawingInit */
#pragma push
typedef PoolNode8037556C PoolNode8037556C;

void ActorSetTextures(void *arg0, char *arg1);
#ifdef PORT_GAME_SDK
void DCFlushRange(void *, u32);
s32 GXGetTexBufferSize(u16, u16, u32, u8, u8);
#endif
#ifdef __MWERKS__
void *__construct_new_array(void *block, void (*ctor)(void *), void (*dtor)(void *), u32 size, u32 n);
#else
#include "m2c/port_runtime.h"
#endif
#ifdef __MWERKS__
void *__nw__FUl(u32);
#endif

static inline void mark_name(char *BUFFER, s32 COUNT, char *SUFFIX) {
  if (COUNT < 0) {
    sprintf(BUFFER, UNIT_STRING(MARK_ALL), UNIT_STRING(ZMAP), SUFFIX);
  } else {
    sprintf(BUFFER, UNIT_STRING(MARK_COUNT), UNIT_STRING(ZMAP), COUNT, SUFFIX);
  }
}

static inline void fill_pool(Pool8037556C *POOL) {
  s32 COUNT = POOL->SIZE;
  s32 SIZE = COUNT * sizeof(PoolNode8037556C);
  s32 i;
#ifdef __MWERKS__
  POOL->NODES = __construct_new_array(ArenaAllocPlain(SIZE + 0x10), TraceNodeConstruct, 0, sizeof(PoolNode8037556C), COUNT);
  POOL->SLOTS = ArenaAllocPlain((POOL->SIZE + 1) * 4);
  DCFlushRange(POOL->NODES, SIZE);
  DCFlushRange(POOL->SLOTS, (POOL->SIZE + 1) * 4);
#else
  POOL->NODES = port_rt_construct_new_array(ArenaAllocPlain(SIZE + PORT_RT_ARRAY_HEADER_SIZE), TraceNodeConstruct,
    NULL, sizeof(PoolNode8037556C), COUNT);
  POOL->SLOTS = ArenaAllocPlain((COUNT + 1) * sizeof(*POOL->SLOTS));
  DCFlushRange(POOL->NODES, SIZE);
  DCFlushRange(POOL->SLOTS, (COUNT + 1) * sizeof(*POOL->SLOTS));
#endif
  i = 0;
  POOL->count = 0;
  for (; i < POOL->SIZE; i++) {
    POOL->SLOTS[i] = &POOL->NODES[i];
  }
  POOL->SLOTS[POOL->SIZE] = 0;
  POOL->free = POOL->SLOTS;
  POOL->head = 0;
  POOL->tail = 0;
}

#pragma opt_loop_invariants off
#pragma opt_common_subs off
#pragma force_active on
// gets everything ready that is drawn with the units: their shadows, rings and traces, the marks of the states, and the
// pictures of where they are
PORT_C_ENTRY void UnitDrawingInit(void *MAP) {
  u8 ON_ANY[8];
  char NAME[0x20];
  GNode *MARK;
  s32 i;
  Pool8037556C *POOL;
  u8 ID;
  s32 j;

  lbl_80375550 = TexturesLoad(UNIT_STRING(COMMON_TPL));
  POOL = __nw__FUl(sizeof(Pool8037556C));
  if (POOL != NULL) {
    POOL->NODES = 0;
    POOL->SLOTS = 0;
    POOL->free = 0;
    POOL->count = 0;
    POOL->head = 0;
    POOL->tail = 0;
  }
  lbl_8037556C = POOL;
  POOL->SIZE = 0x40;
  fill_pool(POOL);
  lbl_80375554 = PORT_MASK_ALLOC(ArenaAllocForFile(GXGetTexBufferSize(0x260, 0x1C0, 0x27, 0, 0), UNIT_STRING(EMPTY), 0));
  lbl_80375558 = ArenaAllocForFile(GXGetTexBufferSize(0xA0, 0x78, 0, 0, 0), UNIT_STRING(EMPTY), 0);
  CameraAddDrawAt(3, 1, UnitOutlinesClear, 0);
  for (i = 0; i < 5; i++) {
    MARK = &lbl_802FA4C8[i];
    ActorInit(MARK);
    mark_name(NAME, i + 1, UNIT_STRING(MODEL_SUFFIX));
    ActorSetModel(MARK, NAME);
    mark_name(NAME, i + 1, UNIT_STRING(SKELETON_SUFFIX));
    ActorSetSkeleton(MARK, NAME);
    mark_name(NAME, i + 1, UNIT_STRING(ANIMATION_SUFFIX));
    ActorSetAnimation(MARK, NAME);
    mark_name(NAME, -1, UNIT_STRING(TEXTURE_SUFFIX));
    ActorSetTextures(MARK, NAME);
    ActorPrepare(MARK);
  }
  FactionMaskForQuery(FACTIONS_ALL, ON_ANY);
  for (ID = 1, j = 0; j < 0x9F; j++, ID++) {
    Unit802BB9C4 *UNIT = unit_by_id(ID);
    if (UNIT->PERSON && ON_ANY[UNIT->GROUP->FACTION]) {
      clear_model(UNIT);
    }
  }
  lbl_8037555C = 1;
}
#pragma pop

/* tu file FlatMarkGetMatrix */
#pragma push
#pragma opt_propagation off
#pragma force_active on
// the matrix of a picture that lies on the map, for other files
void FlatMarkGetMatrix(u8 IN_PLACE, Mtx MATRIX, f32 X, f32 Y, f32 HALF_WIDE, f32 HALF_HIGH, f32 ANGLE) {
  flat_matrix(&lbl_80273858, IN_PLACE, MATRIX, X, Y, HALF_WIDE, HALF_HIGH, ANGLE);
}
#pragma pop

/* tu file FlatMarkDrawFor */
#pragma push
#pragma force_active on
// the same for other files
void FlatMarkDrawFor(GXColor COLOUR, s32 NOT_ON_SEA, f32 X, f32 Y) {
  extern void FlatMarkDraw(GXColor c, u8 flag, f32 fx, f32 fy);
#ifdef __MWERKS__
  GXColor TINT = COLOUR;
  (*(void (*)(GXColor *, s32, f32, f32))&FlatMarkDraw)(&TINT, NOT_ON_SEA, X, Y);
#else
  FlatMarkDraw(COLOUR, (u8)NOT_ON_SEA, X, Y);
#endif
}
#pragma pop

/* tu file FlatMarkDraw */
#pragma push
#define GXWGFifo (*(volatile PPCWGPipe *)0xCC008000)

f32 MapGetCursorCornerHeight(void *arg0, s8 arg1, s8 arg2, u8 arg3);

// one tile, with the ground under it
static inline void draw_tile(const GXColor COLOUR, s32 X, s32 Y, u8 NOT_ON_SEA) {
  u32 RED, GREEN, BLUE, ALPHA;
  if (X < 0 || Y < 0 || X >= lbl_802D49F8.W || Y >= lbl_802D49F8.H) {
    return;
  }
  if (NOT_ON_SEA && (s32)lbl_802D49F8.terrain[(s8)X + (s8)Y * 64] == TERRAIN_SEA) {
    return;
  }
  GXBegin(0x98, 0, 4);
  GXPosition3f32(X, Y, MapGetCursorCornerHeight(&lbl_802D49F8, X, Y, 0));
  RED = COLOUR.r;
  GREEN = COLOUR.g;
  BLUE = COLOUR.b;
  ALPHA = COLOUR.a;
  GXColor4u8(RED, GREEN, BLUE, ALPHA);
  GXPosition3f32(X + 1, Y, MapGetCursorCornerHeight(&lbl_802D49F8, X, Y, 1));
  GXColor4u8(RED, GREEN, BLUE, ALPHA);
  GXPosition3f32(X, Y + 1, MapGetCursorCornerHeight(&lbl_802D49F8, X, Y, 2));
  GXColor4u8(RED, GREEN, BLUE, ALPHA);
  GXPosition3f32(X + 1, Y + 1, MapGetCursorCornerHeight(&lbl_802D49F8, X, Y, 3));
  GXColor4u8(RED, GREEN, BLUE, ALPHA);
  GX_BATCH_END();
}

// the same. the original keeps the colours of eight of the nine tiles apart
static inline void draw_tile_2(const GXColor COLOUR, s32 X, s32 Y, u8 NOT_ON_SEA, u32 *RED, u32 *GREEN, u32 *BLUE, u32 *ALPHA) {
  if (X < 0 || Y < 0 || X >= lbl_802D49F8.W || Y >= lbl_802D49F8.H) {
    return;
  }
  if (NOT_ON_SEA && (s32)lbl_802D49F8.terrain[(s8)X + (s8)Y * 64] == TERRAIN_SEA) {
    return;
  }
  GXBegin(0x98, 0, 4);
  GXPosition3f32(X, Y, MapGetCursorCornerHeight(&lbl_802D49F8, X, Y, 0));
  *RED = COLOUR.r;
  *GREEN = COLOUR.g;
  *BLUE = COLOUR.b;
  *ALPHA = COLOUR.a;
  GXColor4u8(*RED, *GREEN, *BLUE, *ALPHA);
  GXPosition3f32(X + 1, Y, MapGetCursorCornerHeight(&lbl_802D49F8, X, Y, 1));
  GXColor4u8(*RED, *GREEN, *BLUE, *ALPHA);
  GXPosition3f32(X, Y + 1, MapGetCursorCornerHeight(&lbl_802D49F8, X, Y, 2));
  GXColor4u8(*RED, *GREEN, *BLUE, *ALPHA);
  GXPosition3f32(X + 1, Y + 1, MapGetCursorCornerHeight(&lbl_802D49F8, X, Y, 3));
  GXColor4u8(*RED, *GREEN, *BLUE, *ALPHA);
  GX_BATCH_END();
}

#pragma use_lmw_stmw on
#pragma opt_common_subs off
#pragma opt_lifetimes off
#pragma force_active on
// draws something flat around a point, over every tile it can reach (none of the sea with NOT_ON_SEA): its own, and the
// ones beside it that are less than 0.45 away
void FlatMarkDraw(GXColor COLOUR, u8 NOT_ON_SEA, f32 X, f32 Y) {
  u32 G1, R1, B1, A1;
  u32 A2, B2, G2, R2;
  u32 A3, B3, G3, R3;
  u32 A4, B4, G4, R4;
  u32 A5, B5, G5, R5;
  u32 A6, B6, G6, R6;
  u32 A7, B7, G7, R7;
  u32 R8, G8, A8, B8;
  s32 TILE_X = X;
  s32 TILE_Y = Y;
  f32 PART_Y;
  f32 PART;

  draw_tile_2(COLOUR, TILE_X, TILE_Y, NOT_ON_SEA, &R1, &G1, &B1, &A1);
  PART = X - TILE_X;
  if (PART < (0.44999998807907104f)) {
    draw_tile_2(COLOUR, TILE_X - 1, TILE_Y, NOT_ON_SEA, &R2, &G2, &B2, &A2);
    PART_Y = Y - TILE_Y;
    if (PART_Y < (0.44999998807907104f)) {
      draw_tile_2(COLOUR, TILE_X - 1, TILE_Y - 1, NOT_ON_SEA, &R3, &G3, &B3, &A3);
    }
    if (PART_Y > (0.55000001192092896f)) {
      draw_tile_2(COLOUR, TILE_X - 1, TILE_Y + 1, NOT_ON_SEA, &R4, &G4, &B4, &A4);
    }
  }
  if (PART > (0.55000001192092896f)) {
    draw_tile_2(COLOUR, TILE_X + 1, TILE_Y, NOT_ON_SEA, &R5, &G5, &B5, &A5);
    PART = Y - TILE_Y;
    if (PART < (0.44999998807907104f)) {
      draw_tile_2(COLOUR, TILE_X + 1, TILE_Y - 1, NOT_ON_SEA, &R6, &G6, &B6, &A6);
    }
    if (PART > (0.55000001192092896f)) {
      draw_tile_2(COLOUR, TILE_X + 1, TILE_Y + 1, NOT_ON_SEA, &R7, &G7, &B7, &A7);
    }
  }
  PART = Y - TILE_Y;
  if (PART < (0.44999998807907104f)) {
    draw_tile_2(COLOUR, TILE_X, TILE_Y - 1, NOT_ON_SEA, &R8, &G8, &B8, &A8);
  }
  if (PART > (0.55000001192092896f)) {
    draw_tile(COLOUR, TILE_X, TILE_Y + 1, NOT_ON_SEA);
  }
}
#pragma pop

#pragma force_active on
PORT_SECTION(".sdata2") const u32 POOL_PAD_80377364 = 0;
#pragma pop

/* tu file UnitTintGetColor */
#pragma push
#pragma force_active on
u32 UnitTintGetColor(s32 TINT) {
  return PORT_GXCOLOR_TO_WORD(lbl_8028F808[TINT]);
}
#pragma pop
