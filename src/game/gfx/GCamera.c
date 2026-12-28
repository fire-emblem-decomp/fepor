#include "m2c/m2c_prelude.h"
#include "game/gx_ids.h"
#include "game/proto/GCamera.h"
#include "game/proto/debug_functions.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/gx_cache.h"
#include "game/proto/arena.h"
#include "game/gfx/camera_record.h"
#include "game/port_wide.h"
#include "game/port_interp.h"
#include "game/gfx/fog_and_lights.h"
#include "game/gxcolor.h"
#include "game/mtx.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off

static void tu_pool_lbl_80274528(const char **P) {
  P[0] = "GCamera.c";
  P[1] = "GCameraDispAlloc():\203f\203B\203X\203v\203\214\203C\203I\203u\203W\203F\203N\203g\202\314\223o\230^\220\224\202\252\214\300\212E\202\360\222\264\202\246\202\334\202\265\202\275";
  P[2] = "GCameraDispAlloc():\203\214\203\223\203_\203\212\203\223\203O\202\314\203O\203\213\201[\203v\216w\222\350\202\252\210\331\217\355\202\305\202\267";
}

#ifdef PORT_GAME_SDK
typedef struct { u32 d[16]; } GXLightObj;
typedef struct GXFogAdjTable { u16 r[10]; } GXFogAdjTable;

void C_MTXLookAt(Mtx m, Vec *pos, Vec *up, Vec *at);
void C_MTXOrtho(Mtx44 m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);
void C_MTXPerspective(Mtx44 m, f32 fovY, f32 aspect, f32 n, f32 f);
void GXInitLightAttn(GXLightObj *, f32, f32, f32, f32, f32, f32);
void GXInitLightColor(GXLightObj *, GXColor);
void GXInitLightDistAttn(GXLightObj *, f32, f32, s32);
void GXInitLightPos(GXLightObj *, f32, f32, f32);
void GXInitLightSpot(GXLightObj *, f32, s32);
void GXInitSpecularDir(GXLightObj *, f32, f32, f32);
void GXLoadLightObjImm(GXLightObj *, s32);
void GXLoadPosMtxImm(Mtx m, u32 id);
void GXSetAlphaUpdate(u8 enable);
void GXSetColorUpdate(u8 enable);
void GXSetCopyClear(GXColor clear_clr, u32 clear_z);
void GXSetFog(s32 type, f32 startz, f32 endz, f32 nearz, f32 farz, GXColor color);
void GXSetFogRangeAdj(u8 enable, u16 center, const GXFogAdjTable *table);
void GXSetProjection(Mtx44 mtx, s32 type);
void GXSetScissor(u32 left, u32 top, u32 wd, u32 ht);
void GXSetViewport(f32 left, f32 top, f32 wd, f32 ht, f32 nearz, f32 farz);
void PSMTXConcat(Mtx a, Mtx b, Mtx ab);
void PSMTXCopy(Mtx src, Mtx dst);
void PSMTXIdentity(Mtx m);
void PSMTXMultVec(void *, Vec *, Vec *);
void PSMTXMultVecSR(void *, Vec *, Vec *);
void PSMTXRotRad(Mtx m, s32 axis, f32 rad);
void PSVECScale(Vec *, Vec *, f32);
#endif
void GXInitFogAdjTable(GXFogAdjTable *table, u16 width, const f32 projmtx[4][4]);
void PSMTX44Concat(Mtx44 a, Mtx44 b, Mtx44 ab);
void PSMTX44Copy(void *, void *);

// where a camera starts, and which way is down. the lights shine down from the beginning
extern u32 lbl_802744E0[];
extern u32 lbl_80274504[];
extern u32 lbl_80274510[];
extern u32 lbl_8027451C[];
#ifdef __MWERKS__
extern u8 lbl_8031BFD8[];
extern u8 lbl_8031BFE4[];
#define DEFAULT_FOG lbl_8031BFD8
#else
#define DEFAULT_FOG (&lbl_8031BFD8)
#endif
// the types of fog of the graphics chip, by the KIND of a fog
extern s32 lbl_8028FD90[];
// the pass whose settings are on (DrawPass), and the last FogSwitch
extern s8 lbl_80375070;
extern u8 lbl_80375078;
// how the camera showed its picture before the last change, for CameraRestore to go back to
extern s8 lbl_80375594;
#define SHOWN_IN_PERSPECTIVE 1
#define SHOWN_FLAT 2
// black, and four empty ones
extern const GXColor lbl_80377530;
extern GXColor lbl_8037A940;
extern GXColor lbl_8037A944;
extern GXColor lbl_8037A948;
extern GXColor lbl_8037A94C;

// the numbers of this file, each named by its value
extern const f32 lbl_80377534;
extern const f32 lbl_80377538;
extern const f32 lbl_8037753C;
extern const f32 lbl_80377540;
extern const f32 lbl_80377544;
extern const f32 lbl_80377548;
extern const f32 lbl_8037754C;
extern const f32 lbl_80377550;
extern const f32 lbl_80377554;
extern const f32 lbl_80377558;
extern const f32 lbl_8037755C;
extern const f32 lbl_80377560;
extern const f32 lbl_80377564;
extern const f32 lbl_80377568;
extern const f32 lbl_8037756C;
#define K_1 lbl_80377534
#define K_0 lbl_80377538
#define K_MINUS_10000 lbl_8037753C
#define K_0_5 lbl_80377540
#define K_30 lbl_80377544
#define K_64 lbl_80377548
#define K_MINUS_63 lbl_8037754C
#define K_10 lbl_80377550
#define K_500 lbl_80377554
#define K_DEGREE lbl_80377558
#define K_640 lbl_8037755C
#define K_480 lbl_80377560
#define K_MINUS_1000 lbl_80377564
#define K_1000 lbl_80377568
#define K_80 lbl_8037756C

// the functions stand in the order of the original source, the compiler puts them out backwards
// tu reverse
// tu pragma defer_codegen on
#pragma defer_codegen on

void CameraDrawLists(Cam80375590 *CAMERA);

/* tu file CameraCreate */
#pragma push
static inline void set_vector(Vec *TO, Vec FROM) {
  TO->x = FROM.x;
  TO->y = FROM.y;
  TO->z = FROM.z;
}

static inline void empty_lists(Cam80375590 *CAMERA) {
  if (CAMERA == NULL) {
    CAMERA = lbl_80375590;
  }
  if (CAMERA != NULL) {
    CAMERA->count = 0;
    CAMERA->lists[0][0] = NULL;
    CAMERA->lists[1][0] = NULL;
    CAMERA->lists[2][0] = NULL;
    CAMERA->lists[3][0] = NULL;
    CAMERA->lists[4][0] = NULL;
    CAMERA->lists[0][1] = NULL;
    CAMERA->lists[1][1] = NULL;
    CAMERA->lists[2][1] = NULL;
    CAMERA->lists[3][1] = NULL;
    CAMERA->lists[4][1] = NULL;
    CAMERA->lists[0][2] = NULL;
    CAMERA->lists[1][2] = NULL;
    CAMERA->lists[2][2] = NULL;
    CAMERA->lists[3][2] = NULL;
    CAMERA->lists[4][2] = NULL;
    CAMERA->lists[0][3] = NULL;
    CAMERA->lists[1][3] = NULL;
    CAMERA->lists[2][3] = NULL;
    CAMERA->lists[3][3] = NULL;
    CAMERA->lists[4][3] = NULL;
    CAMERA->lists[0][4] = NULL;
    CAMERA->lists[1][4] = NULL;
    CAMERA->lists[2][4] = NULL;
    CAMERA->lists[3][4] = NULL;
    CAMERA->lists[4][4] = NULL;
  }
}

#pragma opt_propagation off
#pragma opt_common_subs off
#pragma force_active on
// makes a camera and the current one of it, with room for so many draw calls in a picture
Cam80375590 *CameraCreate(s32 DRAW_CALLS) {
  Cam80375590 *CAMERA;
  Vec *START = (*(Vec (*)[3])&(*(Vec (*)[3])&lbl_802744E0));
  Mtx44 PROJECTION;

  CAMERA = ArenaAlloc(sizeof(Cam80375590), "", 0);
  lbl_80375590 = CAMERA;
  CAMERA->flags = 2;
  CAMERA->x3 = 0;
  lbl_80375590->SCISSOR[0] = 0;
  lbl_80375590->SCISSOR[1] = 0;
  lbl_80375590->SCISSOR[2] = PORT_SCREEN_W(0x260);
  lbl_80375590->SCISSOR[3] = 0x1C0;
  lbl_80375590->VIEWPORT[0] = K_0;
  lbl_80375590->VIEWPORT[1] = K_0;
  lbl_80375590->VIEWPORT[2] = PORT_SCREEN_WF(K_640);
  lbl_80375590->VIEWPORT[3] = K_480;
  lbl_80375590->VIEWPORT[4] = K_0;
  lbl_80375590->VIEWPORT[5] = K_1;
  lbl_80375590->NEAREST = K_1;
  lbl_80375590->FURTHEST = K_1000;
  set_vector(&CAMERA->pos, START[0]);
  set_vector(&CAMERA->at, START[1]);
  set_vector(&CAMERA->up, START[2]);
  CAMERA->fF8 = K_80;
  CAMERA->fFC.x = K_0;
  CAMERA->fFC.y = K_0;
  CAMERA->fFC.z = K_0;
  CAMERA->FIELD_OF_VIEW = K_30;
  CAMERA->aspect = CAMERA->VIEWPORT[2] / CAMERA->VIEWPORT[3];
  CameraLookAt(&CAMERA->pos, &CAMERA->up, &CAMERA->at);
  C_MTXPerspective(PROJECTION, CAMERA->FIELD_OF_VIEW, CAMERA->aspect, CAMERA->NEAREST, CAMERA->FURTHEST);
  CameraSetProjection(PROJECTION, 1);
  CAMERA->pool = ArenaAlloc(DRAW_CALLS * (s32)sizeof(*CAMERA->pool), "", 0);
  CAMERA->max = DRAW_CALLS;
  empty_lists(CAMERA);
  return CAMERA;
}
#pragma pop

/* tu file CameraCopy */
#pragma push
#pragma force_active on
// copies a camera without its lists
void CameraCopy(Cam80375590 *FROM, Cam80375590 *TO) {
  TO->flags = FROM->flags;
  TO->x2 = FROM->x2;
  TO->x3 = FROM->x3;
  TO->VIEWPORT[0] = FROM->VIEWPORT[0];
  TO->VIEWPORT[1] = FROM->VIEWPORT[1];
  TO->VIEWPORT[2] = FROM->VIEWPORT[2];
  TO->VIEWPORT[3] = FROM->VIEWPORT[3];
  TO->VIEWPORT[4] = FROM->VIEWPORT[4];
  TO->VIEWPORT[5] = FROM->VIEWPORT[5];
  TO->SCISSOR[0] = FROM->SCISSOR[0];
  TO->SCISSOR[1] = FROM->SCISSOR[1];
  TO->SCISSOR[2] = FROM->SCISSOR[2];
  TO->SCISSOR[3] = FROM->SCISSOR[3];
  PSMTX44Copy(FROM->PROJECTION, TO->PROJECTION);
  PSMTX44Copy(FROM->VIEW_PROJECTION, TO->VIEW_PROJECTION);
  PSMTXCopy(FROM->view, TO->view);
  TO->pos.x = FROM->pos.x;
  TO->pos.y = FROM->pos.y;
  TO->pos.z = FROM->pos.z;
  TO->at.x = FROM->at.x;
  TO->at.y = FROM->at.y;
  TO->at.z = FROM->at.z;
  TO->up.x = FROM->up.x;
  TO->up.y = FROM->up.y;
  TO->up.z = FROM->up.z;
  TO->fF8 = FROM->fF8;
  TO->fFC.x = FROM->fFC.x;
  TO->fFC.y = FROM->fFC.y;
  TO->fFC.z = FROM->fFC.z;
  TO->NEAREST = FROM->NEAREST;
  TO->FURTHEST = FROM->FURTHEST;
  TO->FIELD_OF_VIEW = FROM->FIELD_OF_VIEW;
  TO->aspect = FROM->aspect;
}
#pragma pop

/* tu file CameraSetProjection */
#pragma push
#pragma force_active on
// gives the camera a finished projection
void CameraSetProjection(void *PROJECTION, u8 PERSPECTIVE) {
  if (PERSPECTIVE) {
    lbl_80375590->flags |= CAMERA_PERSPECTIVE;
  } else {
    lbl_80375590->flags &= ~CAMERA_PERSPECTIVE;
  }
  PSMTX44Copy(PROJECTION, lbl_80375590->PROJECTION);
}
#pragma pop

/* tu file CameraSetScissor */
#pragma push
#pragma force_active on
// the part of the picture that may be drawn on
void CameraSetScissor(s16 LEFT, s16 TOP, s16 WIDTH, s16 HEIGHT) {
  lbl_80375590->SCISSOR[0] = LEFT;
  lbl_80375590->SCISSOR[1] = TOP;
  lbl_80375590->SCISSOR[2] = WIDTH;
  lbl_80375590->SCISSOR[3] = HEIGHT;
}
#pragma pop

/* tu file CameraSetViewport */
#pragma push
#pragma force_active on
// the part of the picture the view fills
void CameraSetViewport(f32 LEFT, f32 TOP, f32 WIDTH, f32 HEIGHT) {
  lbl_80375590->VIEWPORT[0] = LEFT;
  lbl_80375590->VIEWPORT[1] = TOP;
  lbl_80375590->VIEWPORT[2] = WIDTH;
  lbl_80375590->VIEWPORT[3] = HEIGHT;
  lbl_80375590->VIEWPORT[4] = K_0;
  lbl_80375590->VIEWPORT[5] = K_1;
}
#pragma pop

/* tu file CameraSetDepth */
#pragma push
#pragma force_active on
// the nearest and the furthest that shows
void CameraSetDepth(f32 NEAR_LIMIT, f32 FAR_LIMIT) {
  lbl_80375590->NEAREST = NEAR_LIMIT;
  lbl_80375590->FURTHEST = FAR_LIMIT;
}
#pragma pop

/* tu file CameraLookAt */
#pragma push
#pragma force_active on
// points the camera at something, and works out the matrix that takes a place on the map to the picture
void CameraLookAt(void *POSITION, void *UP, void *TARGET) {
  Mtx44 VIEW;

  C_MTXLookAt(lbl_80375590->view, POSITION, UP, TARGET);
  PSMTXCopy(lbl_80375590->view, (f32 (*)[4])VIEW);
  VIEW[3][0] = K_0;
  VIEW[3][1] = K_0;
  VIEW[3][2] = K_0;
  VIEW[3][3] = K_1;
  PSMTX44Concat(lbl_80375590->PROJECTION, VIEW, lbl_80375590->VIEW_PROJECTION);
}
#pragma pop

/* tu file CameraGetView */
#pragma push
#pragma force_active on
// from the map to the camera
Mtx *CameraGetView(void) {
  return &lbl_80375590->view;
}
#pragma pop

/* tu file CameraGetViewProjection */
#pragma push
#pragma force_active on
// from the map to the picture
Mtx44 *CameraGetViewProjection(void) {
  return &lbl_80375590->VIEW_PROJECTION;
}
#pragma pop

/* tu file CameraSetFlat */
#pragma push
static inline Cam80375590 *or_current(Cam80375590 *CAMERA) {
  if (CAMERA == NULL) {
    CAMERA = lbl_80375590;
  }
  return CAMERA;
}

static inline void send_projection(Cam80375590 *CAMERA) {
  CAMERA = or_current(CAMERA);
  if (CAMERA != NULL) {
    GXSetScissor(CAMERA->SCISSOR[0], CAMERA->SCISSOR[1], CAMERA->SCISSOR[2], CAMERA->SCISSOR[3]);
    GXSetViewport(CAMERA->VIEWPORT[0], CAMERA->VIEWPORT[1], CAMERA->VIEWPORT[2], CAMERA->VIEWPORT[3], CAMERA->VIEWPORT[4], CAMERA->VIEWPORT[5]);
    GXSetProjection(CAMERA->PROJECTION, CAMERA->flags & CAMERA_PERSPECTIVE ? GX_PERSPECTIVE : GX_ORTHOGRAPHIC);
  }
}

#pragma force_active on
// changes to the flat picture of windows and texts, 640 units wide and 480 high, y down
void CameraSetFlat(Cam80375590 *CAMERA) {
  Mtx IDENTITY;

  if (CAMERA == NULL) {
    CAMERA = lbl_80375590;
  }
  if (CAMERA == NULL) {
    return;
  }
  lbl_80375594 = (CAMERA->flags & CAMERA_PERSPECTIVE) ? SHOWN_IN_PERSPECTIVE : SHOWN_FLAT;
  C_MTXOrtho(CAMERA->PROJECTION, K_0, K_480, K_0, PORT_SCREEN_ORTHO_W(K_640, CAMERA->VIEWPORT[2]), K_0, K_MINUS_1000);
  CAMERA->flags &= ~CAMERA_PERSPECTIVE;
  PSMTXIdentity(IDENTITY);
  GXLoadPosMtxImm(IDENTITY, GX_PNMTX0);
  GXCacheCurrentMtx(GX_PNMTX0);
  PSMTXIdentity(CAMERA->view);
  send_projection(CAMERA);
}
#pragma pop

/* tu file CameraSetPerspective */
#pragma push
#pragma force_active on
// changes to the picture of the map or a scene
void CameraSetPerspective(Cam80375590 *CAMERA) {
  Mtx IDENTITY;

  if (CAMERA == NULL) {
    CAMERA = lbl_80375590;
  }
  if (CAMERA == NULL) {
    return;
  }
  lbl_80375594 = (CAMERA->flags & CAMERA_PERSPECTIVE) ? SHOWN_IN_PERSPECTIVE : SHOWN_FLAT;
  C_MTXPerspective(CAMERA->PROJECTION, CAMERA->FIELD_OF_VIEW, PORT_SCREEN_CAMERA_ASPECT(CAMERA->aspect, CAMERA->VIEWPORT[2], CAMERA->VIEWPORT[3]), CAMERA->NEAREST, CAMERA->FURTHEST);
  CAMERA->flags |= CAMERA_PERSPECTIVE;
  PSMTXIdentity(IDENTITY);
  GXLoadPosMtxImm(IDENTITY, GX_PNMTX0);
  GXCacheCurrentMtx(GX_PNMTX0);
  CameraLookAt(&CAMERA->pos, &CAMERA->up, &CAMERA->at);
  PORT_INTERP_CAMERA(CAMERA, lbl_80375590->view, CAMERA->PROJECTION);
  send_projection(CAMERA);
}
#pragma pop

/* tu file CameraSetOrtho */
#pragma push
#pragma force_active on
// a view without perspective, so many units wide and high around the place the camera looks at
void CameraSetOrtho(Cam80375590 *CAMERA, f32 WIDTH, f32 HEIGHT) {
  Mtx IDENTITY;

  if (CAMERA == NULL) CAMERA = lbl_80375590;
  if (CAMERA != NULL) {
    lbl_80375594 = (CAMERA->flags & CAMERA_PERSPECTIVE) ? SHOWN_IN_PERSPECTIVE : SHOWN_FLAT;
    C_MTXOrtho(CAMERA->PROJECTION, HEIGHT * K_0_5, -HEIGHT * K_0_5, -WIDTH * K_0_5, WIDTH * K_0_5, CAMERA->NEAREST, CAMERA->FURTHEST);
    CAMERA->flags &= ~CAMERA_PERSPECTIVE;
    PSMTXIdentity(IDENTITY);
    GXLoadPosMtxImm(IDENTITY, GX_PNMTX0);
    GXCacheCurrentMtx(GX_PNMTX0);
    send_projection(CAMERA);
    CameraLookAt(&CAMERA->pos, &CAMERA->up, &CAMERA->at);
  }
}
#pragma pop

/* tu file CameraRestore */
#pragma push
#pragma force_active on
// gives the camera the whole screen again, and the kind of picture it had before the last change
void CameraRestore(Cam80375590 *CAMERA) {
  s8 SHOWN;

  CameraSetViewport(K_0, K_0, PORT_SCREEN_WF(K_640), K_480);
  CameraSetScissor(0, 0, PORT_SCREEN_W(0x260), 0x1C0);
  SHOWN = lbl_80375594;
  if (SHOWN != 0) {
    if (CAMERA == NULL) {
      CAMERA = lbl_80375590;
    }
    if (CAMERA != NULL) {
      switch (SHOWN) {
      case SHOWN_IN_PERSPECTIVE:
        CameraSetPerspective(CAMERA);
        break;
      case SHOWN_FLAT:
        CameraSetFlat(CAMERA);
        break;
      }
      lbl_80375594 = 0;
    }
  }
}
#pragma pop

/* tu file CameraAddDraw */
#pragma push
#pragma use_lmw_stmw on

static inline CamNode80375590 *take_call(void) {
  CamNode80375590 *CALL = &lbl_80375590->pool[lbl_80375590->count++];
  if (lbl_80375590->count > lbl_80375590->max) {
    DebugStop(("GCamera.c"), (void *)(0x158), "GCameraDispAlloc():\203f\203B\203X\203v\203\214\203C\203I\203u\203W\203F\203N\203g\202\314\223o\230^\220\224\202\252\214\300\212E\202\360\222\264\202\246\202\334\202\265\202\275");
  }
  return CALL;
}

static inline CamNode80375590 **list_of(sptr PASS, s32 ORDER) {
  CamNode80375590 **LIST;
  switch (PASS) {
  case PASS_FIRST:
    LIST = &lbl_80375590->lists[PASS_FIRST][ORDER];
    break;
  case PASS_OPAQUE:
    LIST = &lbl_80375590->lists[PASS_OPAQUE][ORDER];
    break;
  case PASS_CUTOUT:
    LIST = &lbl_80375590->lists[PASS_CUTOUT][ORDER];
    break;
  case PASS_TRANSLUCENT:
    LIST = &lbl_80375590->lists[PASS_TRANSLUCENT][ORDER];
    break;
  case PASS_LAST:
    LIST = &lbl_80375590->lists[PASS_LAST][ORDER];
    break;
  default:
    DebugStop(("GCamera.c"), (void *)(0x161), "GCameraDispAlloc():\203\214\203\223\203_\203\212\203\223\203O\202\314\203O\203\213\201[\203v\216w\222\350\202\252\210\331\217\355\202\305\202\267");
    break;
  }
  return LIST;
}

static inline void append(CamNode80375590 **LIST, CamNode80375590 *CALL) {
  CamNode80375590 *LAST = *LIST;
  if (LAST == NULL) {
    CALL->next = LAST;
    *LIST = CALL;
    return;
  }
  while (LAST->next != NULL) {
    LAST = LAST->next;
  }
  LAST->next = CALL;
}

#pragma force_active on
// draws something in the next picture: the function is called with the value when its pass is due
void CameraAddDraw(s32 PASS, void *FUNCTION, void *VALUE) {
  CamNode80375590 **LIST;
  CamNode80375590 *CALL;

  CALL = take_call();
  LIST = list_of(PASS, DRAW_ORDER_NORMAL);
  append(LIST, CALL);
  CALL->next = NULL;
  CALL->fn = (void (*)(void *))FUNCTION;
  CALL->arg = (void *)VALUE;
}
#pragma pop

/* tu file CameraAddDrawAt */
#pragma push
#pragma use_lmw_stmw on
#pragma force_active on
// the same with a place in the pass, 0 is drawn first
void CameraAddDrawAt(sptr PASS, s32 ORDER, void *FUNCTION, sptr VALUE) {
  CamNode80375590 *CALL;
  CamNode80375590 **LIST;

  CALL = take_call();
  LIST = list_of(PASS, ORDER);
  append(LIST, CALL);
  CALL->next = NULL;
  CALL->fn = (void (*)(void *))FUNCTION;
  CALL->arg = (void *)VALUE;
}
#pragma pop

/* tu file CameraDraw */
#pragma push
static inline void empty_lists_2(Cam80375590 *CAMERA) {
  s32 ORDER;
  s32 PASS;
  CAMERA = or_current(CAMERA);
  if (CAMERA != NULL) {
    CAMERA->count = 0;
    for (ORDER = 0; ORDER < DRAW_ORDERS; ORDER++) {
      for (PASS = 0; PASS < DRAW_PASSES; PASS++) {
        CAMERA->lists[PASS][ORDER] = NULL;
      }
    }
  }
}

#pragma force_active on
// makes a camera the current one, draws everything in its lists and empties them
void CameraDraw(Cam80375590 *CAMERA) {
  Cam80375590 *CURRENT;
  if (CAMERA == NULL) {
    CAMERA = lbl_80375590;
  }
  CURRENT = CAMERA;
  if (CURRENT != NULL) {
    lbl_80375590 = CURRENT;
    send_projection(CURRENT);
    CameraDrawLists(CURRENT);
    empty_lists_2(CURRENT);
    CURRENT->x3++;
  }
}
#pragma pop

/* tu file FogGet */
#pragma push
#pragma force_active on
void *FogGet(void) {
  return lbl_80375074;
}
#pragma pop

/* tu file FogSet */
#pragma push
#pragma force_active on
// another fog, the first one for NULL
void FogSet(void *FOG) {
  if (FOG == NULL) {
    FOG = DEFAULT_FOG;
  }
  (*(void *(*))&lbl_80375074) = FOG;
}
#pragma pop

/* tu file FogApply */
#pragma push
#pragma force_active on
// turns the fog on or off (FogSwitch), or gives the fog of the map another kind for now
void FogApply(s32 SWITCH) {
  Fog80067510 *FOG = lbl_80375074;
  s32 KIND = SWITCH;
  GXFogAdjTable TABLE;

  switch (KIND) {
  case FOG_AS_BEFORE:
    if (lbl_80375078 == FOG_OFF) {
      return;
    }
    KIND = FOG->KIND;
    lbl_80375078 = FOG_ON;
    break;
  case FOG_ON:
    KIND = FOG->KIND;
    lbl_80375078 = FOG_ON;
    break;
  case FOG_OFF:
    KIND = FOG_NONE;
    lbl_80375078 = FOG_OFF;
    break;
  }
  if (KIND == FOG_NONE) {
    GXSetFog(GX_FOG_NONE, K_10, K_30, K_1, K_500, lbl_8037A940);
    GXSetFogRangeAdj(0, 0, NULL);
  } else {
    GXColor COLOR = lbl_80377530;
    Cam80375590 *CAMERA;
    COLOR.r = FOG->COLOUR.r;
    COLOR.g = FOG->COLOUR.g;
    COLOR.b = FOG->COLOUR.b;
    CAMERA = lbl_80375590;
    GXSetFog(lbl_8028FD90[KIND], FOG->START, FOG->END, CAMERA->NEAREST, CAMERA->FURTHEST, COLOR);
    // the corners of the picture are further away than its middle
    GXInitFogAdjTable(&TABLE, 640, (const f32 (*)[4])CAMERA->PROJECTION);
    GXSetFogRangeAdj(1, 320, &TABLE);
  }
}
#pragma pop

/* tu file FogClear */
#pragma push
#pragma force_active on
void FogClear(void) {
  lbl_80375074->KIND = FOG_NONE;
}
#pragma pop

/* tu file LightsGet */
#pragma push
#pragma force_active on
void *LightsGet(void) {
  return lbl_8037507C;
}
#pragma pop

/* tu file LightsSet */
#pragma push
#pragma force_active on
// other lights, the first ones for NULL
void LightsSet(void *SET) {
  if (SET == NULL) {
    SET = lbl_8031BFE4;
  }
  (*(void *(*))&lbl_8037507C) = SET;
}
#pragma pop

/* tu file LightGet */
#pragma push
#pragma force_active on
void *LightGet(s32 LIGHT) {
  if (lbl_8037507C == NULL) {
    return 0;
  }
  return &lbl_8037507C[LIGHT];
}
#pragma pop

/* tu file LightCopy */
#pragma push
#pragma force_active on
void LightCopy(Light80067370 *FROM, Light80067370 *TO) {
  TO->AMBIENT_RGBA = FROM->AMBIENT_RGBA;
  TO->DIFFUSE_RGBA = FROM->DIFFUSE_RGBA;
  TO->POSITION = FROM->POSITION;
  TO->DIRECTION = FROM->DIRECTION;
  TO->RADIUS = FROM->RADIUS;
  TO->ANGLE_Y = FROM->ANGLE_Y;
  TO->ANGLE_Z = FROM->ANGLE_Z;
}
#pragma pop

/* tu file LightClear */
#pragma push
static inline void set_color(GXColor *TO, GXColor FROM) {
  TO->r = FROM.r;
  TO->g = FROM.g;
  TO->b = FROM.b;
  TO->a = FROM.a;
}

#pragma force_active on
// a light that shines down and has no colour
void LightClear(Light80067370 *LIGHT) {
  set_vector(&LIGHT->DIRECTION, (*(const Vec (*))&(*(const Vec (*))&(*(Vec (*))&lbl_80274504))));
  set_vector(&LIGHT->POSITION, (*(Vec (*))&(*(Vec (*))&lbl_80274510)));
  LIGHT->RADIUS = K_1;
  set_color(&LIGHT->AMBIENT_RGBA, lbl_8037A944);
  set_color(&LIGHT->DIFFUSE_RGBA, lbl_8037A948);
  LIGHT->ANGLE_Y = K_0;
  LIGHT->ANGLE_Z = K_0;
}
#pragma pop

/* tu file LightsUpdateDirections */
#pragma push
static inline void turn_lights(Mtx TURN) {
  Mtx MATRIX;
  Mtx TURN_X;
  s32 i;
  Light80067370 *LIGHT;
  Light80067370 *FIRST;
  Mtx TURN_Y;
  Vec DOWN;
  if ((FIRST = lbl_8037507C) != NULL) {
    LIGHT = FIRST;
    for (i = 0; i < LIGHTS; i++, LIGHT++) {
      DOWN = (*(Vec (*))&(*(Vec (*))&lbl_8027451C));
      PSMTXRotRad(TURN_X, 'Z', K_DEGREE * LIGHT->ANGLE_Z);
      PSMTXRotRad(TURN_Y, 'Y', K_DEGREE * -LIGHT->ANGLE_Y);
      PSMTXConcat(TURN_Y, TURN_X, MATRIX);
      if (TURN != NULL) { PSMTXConcat(TURN, MATRIX, MATRIX); }
      PSMTXMultVec(MATRIX, &DOWN, &LIGHT->DIRECTION);
    }
  }
}

#pragma force_active on
// works out where the lights shine to from their angles, turned with the map
void LightsUpdateDirections(Mtx TURN) {
  turn_lights(TURN);
}
#pragma pop

/* tu file LightsLoad */
#pragma push
#pragma force_active on
// loads the lights into the graphics chip, as the camera sees them
void LightsLoad(void) {
  GXLightObj CHIP_LIGHT;
  Vec PLACE;
  Vec DIRECTION;
  Light80067370 *LIGHT;
  s32 i;

  if ((LIGHT = lbl_8037507C) != NULL) {
    for (i = 0; i < LIGHTS; i++, LIGHT++) {
      switch (i) {
      case 0:
      case 1:
        // so far away that it comes from one direction
        PSVECScale(&LIGHT->DIRECTION, &PLACE, K_MINUS_10000);
        PSMTXMultVecSR(lbl_80375590->view, &PLACE, &PLACE);
        GXInitLightPos(&CHIP_LIGHT, PLACE.x, PLACE.y, PLACE.z);
        GXInitLightDistAttn(&CHIP_LIGHT, K_0, K_0_5, GX_DA_OFF);
        GXInitLightSpot(&CHIP_LIGHT, K_30, GX_SP_OFF);
        break;
      case 2:
      case 3:
        PSMTXMultVecSR(lbl_80375590->view, &LIGHT->DIRECTION, &DIRECTION);
        GXInitSpecularDir(&CHIP_LIGHT, DIRECTION.x, DIRECTION.y, DIRECTION.z);
        GXInitLightDistAttn(&CHIP_LIGHT, K_0, K_0_5, GX_DA_OFF);
        GXInitLightSpot(&CHIP_LIGHT, K_30, GX_SP_OFF);
        GXInitLightAttn(&CHIP_LIGHT, K_0, K_0, K_1, K_64, K_0, K_MINUS_63);
        break;
      case 4:
      case 5:
      case 6:
      case 7:
        PSMTXMultVec(lbl_80375590->view, &LIGHT->POSITION, &PLACE);
        GXInitLightPos(&CHIP_LIGHT, PLACE.x, PLACE.y, PLACE.z);
        GXInitLightDistAttn(&CHIP_LIGHT, LIGHT->RADIUS, K_0_5, GX_DA_MEDIUM);
        GXInitLightSpot(&CHIP_LIGHT, K_30, GX_SP_OFF);
        break;
      }
      GXInitLightColor(&CHIP_LIGHT, LIGHT->DIFFUSE_RGBA);
      GXLoadLightObjImm(&CHIP_LIGHT, 1 << i);
    }
  }
}
#pragma pop

/* tu file LightsClear */
#pragma push
#pragma force_active on
// eight lights without a colour
void LightsClear(void) {
  Light80067370 *LIGHT = lbl_8037507C;
  s32 i;

  for (i = 0; i < LIGHTS; i++) {
    LightClear(LIGHT);
    LIGHT++;
  }
}
#pragma pop

/* tu file CameraSetPass */
#pragma push
static inline void set_up_chip(s32 PASS) {
  switch (PASS) {
  case PASS_OPAQUE:
  case PASS_FIRST:
    GXCacheBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_OR);
    GXCacheZCompLoc(1);
    GXCacheAlphaCompare(GX_NEVER, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXCacheZMode(1, GX_LEQUAL, 1);
    break;
  case PASS_CUTOUT:
    GXCacheBlendMode(GX_BM_NONE, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_OR);
    GXCacheZCompLoc(0);
    GXCacheAlphaCompare(GX_GEQUAL, 0x80, GX_AOP_OR, GX_NEVER, 0);
    GXCacheZMode(1, GX_LEQUAL, 1);
    break;
  case PASS_TRANSLUCENT:
  case PASS_LAST:
    GXCacheBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_OR);
    GXCacheZCompLoc(1);
    GXCacheAlphaCompare(GX_GREATER, 0, GX_AOP_OR, GX_NEVER, 0);
    GXCacheZMode(1, GX_LEQUAL, 0);
    break;
  case PASS_NONE:
    GXCacheAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXCacheZMode(1, GX_LEQUAL, 0);
    break;
  }
  GXSetColorUpdate(1);
  GXSetAlphaUpdate(0);
  GXCacheTevSwapMode(0, 0, 0);
  FogApply(FOG_AS_BEFORE);
}

#pragma force_active on
// sets the graphics chip up for a pass: how a point mixes with what is there already, which points count as empty, and
// whether what is drawn covers later things. PASS_CURRENT puts back what a drawing function has changed
void CameraSetPass(s32 PASS) {
  u8 IS_AGAIN = PASS < 0;

  if (IS_AGAIN) {
    PASS = lbl_80375070;
  }
  if (!IS_AGAIN) {
    lbl_80375070 = PASS;
  }
  set_up_chip(PASS);
}
#pragma pop

/* tu file CameraDrawLists */
#pragma push
static inline void end_fog(void) {
  lbl_80375078 = FOG_OFF;
  GXSetFog(GX_FOG_NONE, K_10, K_30, K_1, K_500, lbl_8037A940);
  GXSetFogRangeAdj(0, 0, NULL);
}

static inline void begin_pass(s32 PASS) {
  lbl_80375070 = PASS;
  set_up_chip(PASS);
}

#ifndef __MWERKS__
static inline void draw_pass(Cam80375590 *CAMERA, s32 PASS) {
  for (s32 ORDER = 0; ORDER < DRAW_ORDERS; ORDER++) {
    for (CamNode80375590 *CALL = CAMERA->lists[PASS][ORDER]; CALL != NULL; CALL = CALL->next) {
      CALL->fn(CALL->arg);
    }
  }
}
#endif

#pragma force_active on
// draws everything in the lists of a camera, pass by pass. for mwcc the camera pointer itself moves on from list to list
void CameraDrawLists(Cam80375590 *CAMERA) {
#ifdef __MWERKS__
  s32 ORDER;
  CamNode80375590 *CALL;
  Cam80375590 *COLUMN;
#endif

  LightsLoad();
  FogApply(FOG_ON);
  GXSetCopyClear(lbl_8037A94C, 0xFFFFFF);
#ifdef __MWERKS__
  begin_pass(PASS_FIRST);
  for (ORDER = 0, COLUMN = CAMERA; ORDER < DRAW_ORDERS; ORDER++, COLUMN = (Cam80375590 *)((u8 *)COLUMN + 4)) {
    for (CALL = COLUMN->lists[PASS_FIRST][0]; CALL != NULL; CALL = CALL->next) {
      CALL->fn(CALL->arg);
    }
  }
  begin_pass(PASS_OPAQUE);
  for (ORDER = 0, COLUMN = CAMERA; ORDER < DRAW_ORDERS; ORDER++, COLUMN = (Cam80375590 *)((u8 *)COLUMN + 4)) {
    for (CALL = COLUMN->lists[PASS_OPAQUE][0]; CALL != NULL; CALL = CALL->next) {
      CALL->fn(CALL->arg);
    }
  }
  begin_pass(PASS_CUTOUT);
  for (ORDER = 0, COLUMN = CAMERA; ORDER < DRAW_ORDERS; ORDER++, COLUMN = (Cam80375590 *)((u8 *)COLUMN + 4)) {
    for (CALL = COLUMN->lists[PASS_CUTOUT][0]; CALL != NULL; CALL = CALL->next) {
      CALL->fn(CALL->arg);
    }
  }
  begin_pass(PASS_TRANSLUCENT);
  for (ORDER = 0, COLUMN = CAMERA; ORDER < DRAW_ORDERS; ORDER++, COLUMN = (Cam80375590 *)((u8 *)COLUMN + 4)) {
    for (CALL = COLUMN->lists[PASS_TRANSLUCENT][0]; CALL != NULL; CALL = CALL->next) {
      CALL->fn(CALL->arg);
    }
  }
  begin_pass(PASS_LAST);
  for (ORDER = 0, COLUMN = CAMERA; ORDER < DRAW_ORDERS; ORDER++, COLUMN = (Cam80375590 *)((u8 *)COLUMN + 4)) {
    for (CALL = COLUMN->lists[PASS_LAST][0]; CALL != NULL; CALL = CALL->next) {
      CALL->fn(CALL->arg);
    }
  }
#else
  begin_pass(PASS_FIRST);
  draw_pass(CAMERA, PASS_FIRST);
  begin_pass(PASS_OPAQUE);
  draw_pass(CAMERA, PASS_OPAQUE);
  begin_pass(PASS_CUTOUT);
  draw_pass(CAMERA, PASS_CUTOUT);
  begin_pass(PASS_TRANSLUCENT);
  draw_pass(CAMERA, PASS_TRANSLUCENT);
  begin_pass(PASS_LAST);
  draw_pass(CAMERA, PASS_LAST);
#endif
  end_fog();
  GXCacheCullMode(GX_CULL_BACK);
  begin_pass(PASS_NONE);
}
#pragma pop

// the functions are put out in front of the next declaration, with the settings of this place
#pragma force_active on
#pragma defer_codegen off

// a vector as the words of its floats
typedef u32 VectorWords[3];

PORT_SECTION(".rodata") u32 lbl_802744E0[9] = {0x00000000, 0x00000000, 0x40A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x00000000};

PORT_SECTION(".rodata") VectorWords lbl_80274504 = {0x00000000, 0xBF800000, 0x00000000};

PORT_SECTION(".rodata") VectorWords lbl_80274510 = {0x00000000, 0x00000000, 0x00000000};

PORT_SECTION(".rodata") VectorWords lbl_8027451C = {0x00000000, 0xBF800000, 0x00000000};
#pragma force_active off
