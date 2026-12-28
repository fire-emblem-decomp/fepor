#include "m2c/m2c_prelude.h"
#include "game/map/game_state.h"
#include "game/map/mu_effect_work.h"
#include "game/system/pad_record.h"
#include "game/map/map_cursor_path.h"
#include "game/system/game_flags.h"
#include "game/system/sound_thread_flag.h"
#include "game/gfx/camera_record.h"
#include "game/menu/route_texture.h"
#include "game/map/order_marks.h"
#include "game/model/node.h"
#include "game/gx_batch.h"
#include "game/gx_fifo.h"
#include "game/gx_ids.h"
#include "game/map/map_grids.h"
#include "game/mtx.h"
#include "game/port_float.h"
#include "game/quat.h"
#include "game/tex_obj.h"
#include "game/unit/unit_ids.h"
#include "game/proto/system_functions.h"
#include "game/proto/map_functions.h"
#include "game/proto/map_functions_apart.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/map_buildings.h"
#include "game/proto/mu_effect.h"
#include "game/proto/file_cache.h"
#include "game/proto/GActor.h"
#include "game/proto/GAnim.h"
#include "game/proto/skeleton.h"
#include "game/proto/GCamera.h"
#include "game/proto/model_file.h"
#include "game/proto/gx_cache.h"
#include "game/proto/texture_image.h"
#include "game/proto/map_cursor.h"
#include "game/proto/sound_manager.h"
#include "game/proto/bm_state.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off

// the cursor on the map, the arrow that shows the way a unit will go, and the marks on the tiles an army has been sent to

// the strings of the file and those before it, in the original's order. the function itself is stripped
static void tu_pool_lbl_8027BFC8(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\202\310\202\265";
  P[5] = "\203v\203\214\203C\203\204\201[";
  P[6] = "\202b\202o";
  P[7] = "EID_MARKING1";
  P[8] = "EID_MARKING2";
  P[9] = "SFX_SYS_CURSOR_MAP_MOVE1";
  P[10] = "etc/curt.g";
  P[11] = "etc/curt.gs";
  P[12] = "etc/curt.ga";
  P[13] = "etc/curb.g";
  P[14] = "etc/curb.gs";
  P[15] = "etc/curb.ga";
  P[16] = "etc/curb.tpl";
}

#ifdef __MWERKS__
f32 MapGetCursorCornerHeight(Map802D49F8 *MAP, s8 X, s8 Y, u8 CORNER);
f32 MapGetCursorHeight(Map802D49F8 *MAP, f32 X, f32 Y);
f32 MapGetHeight(Map802D49F8 *MAP, f32 X, f32 Y);
s16 MapGetStepCost(Map802D49F8 *MAP, s32 X, s32 Y);
u8 MapCanStepTo(Map802D49F8 *MAP, s32 X1, s32 Y1, s32 X2, s32 Y2);
u8 *MapRouteMakeTo(u8 *MAP, s32 X, s32 Y);
void MapMeasureSteps(Map802D49F8 *MAP, s32 X, s32 Y, s32 LIMIT, s32 FLIES_THROUGH, s32 WALKS_THROUGH);
void MapUseOwnGrid(Map802D49F8 *MAP, s32 GRID);
#else
#include "game/proto/map_route.h"
#endif
PORT_C_BEGIN
#ifdef PORT_GAME_SDK
void C_QUATMtx(Quaternion *TO, const Mtx MATRIX);
void C_QUATSlerp(const Quaternion *FROM, const Quaternion *TO, Quaternion *RESULT, f32 PART);
void GXBegin(s32 PRIMITIVE, s32 FORMAT, u16 COUNT);
void GXClearVtxDesc(void);
void GXLoadPosMtxImm(Mtx MATRIX, u32 SLOT);
void GXLoadTexMtxImm(Mtx MATRIX, u32 SLOT, s32 TYPE);
void GXLoadTexObj(TexObj *TEXTURE, s32 MAP);
void GXSetVtxAttrFmt(s32 FORMAT, s32 ATTRIBUTE, s32 COUNT, s32 TYPE, u8 FRACTION);
void GXSetVtxDesc(s32 ATTRIBUTE, s32 TYPE);
void PSMTXConcat(Mtx LEFT, Mtx RIGHT, Mtx TO);
void PSMTXCopy(const Mtx FROM, Mtx TO);
void PSMTXIdentity(Mtx MATRIX);
void PSMTXQuat(Mtx MATRIX, const Quaternion *TURN);
void PSMTXRotRad(Mtx MATRIX, char AXIS, f32 ANGLE);
void PSMTXScale(Mtx MATRIX, f32 X, f32 Y, f32 Z);
void PSMTXTrans(Mtx MATRIX, f32 X, f32 Y, f32 Z);
double cos(double ANGLE);
double sin(double ANGLE);
#endif
void PathDraw(PathState803352B8 *PATH);
void PathLeadTo(PathState803352B8 *PATH, s32 X, s32 Y);
void PathAddTile(PathState803352B8 *PATH, s32 X, s32 Y);
void MapCursorDrawOf(PathCursor80334C58 *CURSOR);
void MapCursorMoveOf(PathCursor80334C58 *CURSOR);
PORT_C_END

#define DEGREE 0.0174532924f
#define BRACKETS 4
#define ARROW 4
// of the brackets again, drawn where something hides them
#define HIDDEN_BRACKET 5
#define MODEL_OF(ENTRY) ((GNode *)&(ENTRY).MODEL)
// the smallest and the largest part of a tile that still belongs to it
#define CORNER_LOW 0.01f
#define CORNER_HIGH 0.99f

#pragma force_active on
#pragma defer_codegen on
#pragma use_lmw_stmw on
// for move_cursor
#pragma inline_max_size(2000)

// where in its tile each bracket is
PORT_SECTION(".data") f32 CursorBracketX[BRACKETS] = {CORNER_LOW, CORNER_HIGH, CORNER_HIGH, CORNER_LOW};
PORT_SECTION(".data") f32 CursorBracketY[BRACKETS] = {CORNER_LOW, CORNER_LOW, CORNER_HIGH, CORNER_HIGH};

static inline void load_brackets(PathMarker80334C58 *MARKERS) {
  s32 i;
  for (i = 0; i < BRACKETS; i++, MARKERS++) {
    ActorInit(MODEL_OF(*MARKERS));
    MARKERS->MODEL.SKELETON = SkeletonLoad("etc/curb.g");
    MARKERS->MODEL.MODEL = ModelLoad("etc/curb.gs");
    MARKERS->MODEL.ANIMATION = AnimLoad("etc/curb.ga");
    MARKERS->MODEL.TEXTURES = TexturesLoad("etc/curb.tpl");
    ActorPrepare(MODEL_OF(*MARKERS));
    ActorInit(MODEL_OF(MARKERS[HIDDEN_BRACKET]));
    MARKERS[HIDDEN_BRACKET].MODEL.parent = MODEL_OF(*MARKERS);
    ActorPrepare(MODEL_OF(MARKERS[HIDDEN_BRACKET]));
  }
}

static inline void reset_bracket(PathCursor80334C58 *CURSOR, s32 INDEX) {
  CURSOR->H[INDEX] = 0.0f;
  CURSOR->Q[INDEX].x = 0.0f;
  CURSOR->Q[INDEX].y = 0.0f;
  CURSOR->Q[INDEX].z = 0.0f;
  CURSOR->Q[INDEX].w = 1.0f;
}

// loads the models of the cursor
void MapCursorInit(void) {
  GNode *ABOVE;

  CachePreloadToAram("etc/curt.g");
  CachePreloadToAram("etc/curt.gs");
  CachePreloadToAram("etc/curt.ga");
  CachePreloadToAram("etc/curb.g");
  CachePreloadToAram("etc/curb.gs");
  CachePreloadToAram("etc/curb.ga");
  CachePreloadToAram("etc/curb.tpl");
  ABOVE = MODEL_OF(MapCursor.E[ARROW]);
  ActorInit(ABOVE);
  MapCursor.E[ARROW].MODEL.SKELETON = SkeletonLoad("etc/curt.g");
  MapCursor.E[ARROW].MODEL.MODEL = ModelLoad("etc/curt.gs");
  MapCursor.E[ARROW].MODEL.ANIMATION = AnimLoad("etc/curt.ga");
  ActorPrepare(ABOVE);
  load_brackets(MapCursor.E);
  MapCursor.Y = 0.0f;
  MapCursor.X = 0.0f;
  reset_bracket(&MapCursor, 0);
  reset_bracket(&MapCursor, 1);
  reset_bracket(&MapCursor, 2);
  reset_bracket(&MapCursor, 3);
  MapCursor.LAST_TICK = -2;
  MapCursor.IS_DRAWN = 0;
}

static inline void delete_brackets(PathMarker80334C58 *MARKERS) {
  s32 i;
  for (i = 0; i < BRACKETS; i++) {
    ActorDelete(MODEL_OF((MARKERS + HIDDEN_BRACKET)[i]));
    ActorDelete(MODEL_OF(MARKERS[i]));
  }
}

void MapCursorDelete(void) {
  delete_brackets(MapCursor.E);
  ActorDelete(MODEL_OF(MapCursor.E[ARROW]));
}

// whether the cursor has been drawn since MapCursorSetDrawn cleared it. roofs are cut open around it then
u8 MapCursorIsDrawn(void) {
  return MapCursor.IS_DRAWN;
}

void MapCursorSetDrawn(u8 IS_DRAWN) {
  MapCursor.IS_DRAWN = IS_DRAWN;
}

// one tile left, right, down and up, by the bits of the cross. down is towards larger y
extern s8 CursorSteps[];

static inline u32 newly_pressed(Pad802F9918 *PAD) {
  return PAD->held & (PAD->prev ^ PAD->held);
}

static inline f32 add(f32 X, f32 Y) {
  return X + Y;
}

static inline s8 stick_x(Pad802F9918 *PAD) { return PAD->status->stickX; }
static inline s8 stick_y(Pad802F9918 *PAD) { return PAD->status->stickY; }

#define CROSS (PAD_KEY_LEFT | PAD_KEY_RIGHT | PAD_KEY_DOWN | PAD_KEY_UP)
#define CLOSE_TO 0.001f

// moves the point the cursor goes to one tile in a direction of the cross, from FROM_X and FROM_Y. it stays on the map without its
// border. a held direction stops at the edge of the tiles a unit can get to, a new press goes past it
#define STEP_POINT(BUTTONS, FROM_X, FROM_Y, STAYS) { \
    s32 OFFSET; \
    s8 *STEP; \
    f32 TO_Y; \
    f32 TO_X; \
    f32 BORDER; \
    OFFSET = (BUTTONS) * 2; \
    STEP = CursorSteps + (int)OFFSET; \
    TO_X = CursorSteps[OFFSET] + (FROM_X); \
    TO_Y = *++STEP + (FROM_Y); \
    BORDER = MapGetBorder(MapGetCurrent()); \
    if (TO_X <= BORDER || TO_X >= lbl_802D49F8.W - BORDER) { \
      TO_X -= CursorSteps[OFFSET]; \
    } \
    if (TO_Y <= BORDER || TO_Y >= lbl_802D49F8.H - BORDER) { \
      TO_Y -= *STEP; \
    } \
    if (lbl_803753B0 & MAP_SHOWS_REACH) { \
      s32 FROM_TILE_Y = lbl_8033A708.GRID_Y; \
      s32 FROM_TILE_X = lbl_8033A708.GRID_X; \
      s32 TO_TILE_X = TO_X; \
      s32 TO_TILE_Y = TO_Y; \
      if ((s16)lbl_802D49F8.TAIL.DIST[(s8)FROM_TILE_X + (s8)FROM_TILE_Y * 64] >= 0 && \
          lbl_802D49F8.TAIL.DIST[(s8)TO_TILE_X + (s8)TO_TILE_Y * 64] < 0) { \
        if ((BUTTONS) != (newly_pressed(PLAYER_PAD) & CROSS)) { \
          goto STAYS; \
        } \
      } \
    } \
    lbl_8033A708.GRID_X = TO_X; \
    lbl_8033A708.GRID_Y = TO_Y; \
    HALF = 0.5f; \
    lbl_8033A708.CURSOR_Y = HALF + (s32)lbl_8033A708.CURSOR_Y; \
    lbl_8033A708.CURSOR_X = HALF + (s32)lbl_8033A708.CURSOR_X; \
STAYS:; \
  }

// lets the cursor catch up with that point, by SPEED tiles in a tick
static inline void catch_up(f32 SPEED) {
  f32 X = lbl_8033A708.CURSOR_X;
  f32 Y = lbl_8033A708.CURSOR_Y;
  if (lbl_8033A708.GRID_X < X - CLOSE_TO) {
    X -= SPEED;
  }
  if (lbl_8033A708.GRID_X > add(X, CLOSE_TO)) {
    X += SPEED;
  }
  if (lbl_8033A708.GRID_Y < Y - CLOSE_TO) {
    Y -= SPEED;
  }
  if (lbl_8033A708.GRID_Y > add(Y, CLOSE_TO)) {
    Y += SPEED;
  }
  lbl_8033A708.CURSOR_X = X;
  lbl_8033A708.CURSOR_Y = Y;
  BMSetCursorPoint(&lbl_8033A708, X, Y);
}

// moves the cursor as the stick is held, seen from the camera. a full push is about 110, which DIVISOR turns into tiles
#define MOVE_BY_STICK(DIVISOR, STATUS, ACROSS, UP, TURN, COSINE, SINE, X, Y) \
  TURN = DEGREE * -CameraGet()->fFC.x; \
  STATUS = PLAYER_PAD->status; \
  ACROSS = STATUS->stickX / DIVISOR; \
  UP = STATUS->stickY / DIVISOR; \
  COSINE = cos(TURN); \
  SINE = sin(TURN); \
  X = OLD_X + PORT_FMSUBS(COSINE, ACROSS, SINE * UP); \
  Y = OLD_Y - PORT_FMADDS(SINE, ACROSS, COSINE * UP); \
  BORDER = MapGetBorder(MapGetCurrent()); \
  if (X < BORDER) { \
    X = BORDER; \
  } \
  END = lbl_802D49F8.W - BORDER; \
  if (X >= END) { \
    X = END - 0.01f; \
  } \
  if (Y < BORDER) { \
    Y = BORDER; \
  } \
  END = lbl_802D49F8.H - BORDER; \
  if (Y >= END) { \
    Y = END - 0.01f; \
  } \
  lbl_8033A708.GRID_X = X; \
  lbl_8033A708.GRID_Y = Y; \
  lbl_8033A708.CURSOR_X = X; \
  lbl_8033A708.CURSOR_Y = Y; \
  BMSetCursorPoint(&lbl_8033A708, X, Y);

// a tick of the player's input: moves the cursor's point (CURSOR_X and CURSOR_Y), and the point it goes to (GRID_X and GRID_Y).
// b makes both ways faster
static inline void move_cursor(PathCursor80334C58 *CURSOR) {
  f32 HALF;
  f32 BORDER;
  f32 X;
  f32 Y;
  f32 END;
  f32 OLD_Y;
  f32 OLD_X;
  f32 FROM_X;
  f32 FROM_Y;
  f32 SINE;
  f32 TURN;
  f32 COSINE;
  f32 SLOW_UP;
  f32 FAST_X;
  f32 FAST_Y;
  f32 SLOW_X;
  f32 SLOW_Y;
  f32 FAST_ACROSS;
  f32 SLOW_ACROSS;
  f32 FAST_UP;
  f32 MIDDLE_X;
  f32 MIDDLE_Y;
  s32 OLD_TILE_Y;
  s32 OLD_TILE_X;
  u32 FAST_BUTTONS;
  u32 BUTTONS;
  s32 HELD;
  s32 COUNTING;
  PADStatus *STATUS;

  if (PLAYER_PAD->trig & CROSS) {
    CURSOR->DIGITAL = 1;
  }
  if ((stick_x(PLAYER_PAD) | stick_y(PLAYER_PAD)) != 0) {
    CURSOR->DIGITAL = 0;
  }
  BORDER = MapGetBorder(MapGetCurrent());
  X = lbl_8033A708.CURSOR_X;
  Y = lbl_8033A708.CURSOR_Y;
  if (lbl_8033A708.CURSOR_X < BORDER) {
    X = BORDER;
  }
  END = lbl_802D49F8.W - BORDER;
  if (X >= END) {
    X = END - 0.5f;
  }
  if (lbl_8033A708.CURSOR_Y < BORDER) {
    Y = BORDER;
  }
  END = lbl_802D49F8.H - BORDER;
  if (Y >= END) {
    Y = END - 0.5f;
  }
  if (X != lbl_8033A708.CURSOR_X || Y != lbl_8033A708.CURSOR_Y) {
    lbl_8033A708.CURSOR_X = X;
    lbl_8033A708.GRID_X = X;
    lbl_8033A708.GRID_Y = Y;
    lbl_8033A708.CURSOR_Y = Y;
  }
  OLD_X = lbl_8033A708.CURSOR_X;
  OLD_Y = lbl_8033A708.CURSOR_Y;
  OLD_TILE_X = OLD_X;
  OLD_TILE_Y = OLD_Y;
  MapCursorIsFast = 0;
  if (CURSOR->DIGITAL) {
    FROM_X = (s32)lbl_8033A708.GRID_X;
    Y = lbl_8033A708.GRID_Y;
    FROM_Y = (f32)(s32)Y;
    HALF = 0.5f;
    FROM_X = FROM_X + HALF;
    FROM_Y = FROM_Y + HALF;
    lbl_8033A708.GRID_X = FROM_X;
    lbl_8033A708.GRID_Y = FROM_Y;
    HELD = PLAYER_PAD->held;
    if (HELD & PAD_KEY_B) {
      // a tile every other tick
      if (HELD & (PLAYER_PAD->prev ^ HELD) & PAD_KEY_B) {
        PLAYER_PAD->frames = 0;
      }
      if (PLAYER_PAD->frames & 1) {
        COUNTING = 0;
      } else {
        COUNTING = PLAYER_PAD->held;
      }
      FAST_BUTTONS = COUNTING & CROSS;
      if (FAST_BUTTONS != 0 && !(lbl_803753B0 & EVENT_RECORDED_PAD)) {
        STEP_POINT(FAST_BUTTONS, lbl_8033A708.GRID_X, lbl_8033A708.GRID_Y, FAST_STAYS);
      }
      catch_up(0.5f);
      MapCursorIsFast = 1;
    } else {
      BUTTONS = PLAYER_PAD->trig & CROSS;
      if (BUTTONS != 0 && !(lbl_803753B0 & EVENT_RECORDED_PAD)) {
        STEP_POINT(BUTTONS, FROM_X, FROM_Y, STAYS);
      }
      catch_up(0.25f);
    }
  } else {
    if ((stick_x(PLAYER_PAD) | stick_y(PLAYER_PAD)) != 0) {
      if (PLAYER_PAD->held & PAD_KEY_B) {
        if (!(lbl_803753B0 & EVENT_RECORDED_PAD)) {
          MOVE_BY_STICK(133.33333f, STATUS, FAST_ACROSS, FAST_UP, TURN, COSINE, SINE, FAST_X, FAST_Y);
        }
        MapCursorIsFast = 1;
      } else if (!(lbl_803753B0 & EVENT_RECORDED_PAD)) {
        MOVE_BY_STICK(400.0f, STATUS, SLOW_ACROSS, SLOW_UP, TURN, COSINE, SINE, SLOW_X, SLOW_Y);
      }
    } else {
      // let go of the stick, it glides to the middle of the tile
      BMSetCursorPoint(&lbl_8033A708, lbl_8033A708.GRID_X, lbl_8033A708.GRID_Y);
      CURSOR->E[0].RESET_Y = 0.0f;
      CURSOR->E[0].RESET_X = 0.0f;
      HALF = 0.5f;
      MIDDLE_X = HALF + (s32)lbl_8033A708.CURSOR_X;
      MIDDLE_Y = HALF + (s32)lbl_8033A708.CURSOR_Y;
      MIDDLE_X = PORT_FMADDS(3.0f, lbl_8033A708.CURSOR_X, MIDDLE_X) / 4.0f;
      MIDDLE_Y = PORT_FMADDS(3.0f, lbl_8033A708.CURSOR_Y, MIDDLE_Y) / 4.0f;
      lbl_8033A708.CURSOR_X = MIDDLE_X;
      lbl_8033A708.CURSOR_Y = MIDDLE_Y;
      lbl_8033A708.GRID_X = MIDDLE_X;
      lbl_8033A708.GRID_Y = MIDDLE_Y;
      BMSetCursorPoint(&lbl_8033A708, MIDDLE_X, MIDDLE_Y);
    }
  }
  if (OLD_TILE_X != (s32)lbl_8033A708.CURSOR_X || OLD_TILE_Y != (s32)lbl_8033A708.CURSOR_Y) {
    SFXPlay("SFX_SYS_CURSOR_MAP_MOVE1", 100);
  }
  CURSOR->IS_DRAWN = 0;
}

#pragma push
#pragma auto_inline off
void MapCursorMoveOf(PathCursor80334C58 *CURSOR) {
  move_cursor(CURSOR);
}
#pragma pop

void MapCursorMove(void) {
  MapCursorMoveOf(&MapCursor);
}

static inline void advance_brackets(PathMarker80334C58 *MARKERS) {
  s32 i;
  for (i = 0; i < BRACKETS; i++) {
    ActorAdvance(MODEL_OF(MARKERS[i]));
  }
}

// a tick of the cursor: its animation, and it is drawn
void MapCursorTick(void) {
  ActorAdvance(MODEL_OF(MapCursor.E[ARROW]));
  advance_brackets(MapCursor.E);
  MapCursorDrawOf(&MapCursor);
}

static inline s32 was_drawn_last_tick(PathCursor80334C58 *CURSOR) {
  return GameGetTicks() - 1 == CURSOR->LAST_TICK;
}

// the brackets are drawn behind the cursor's point: a step with the cross moves them at once, with the stick they glide after it
// to the tile the point is on
static inline void follow_point(PathCursor80334C58 *CURSOR, Glb8033A708 *GLOBAL, u8 GLIDES) {
  if (CURSOR->DIGITAL) {
    CURSOR->X = GLOBAL->CURSOR_X - 0.5f;
    CURSOR->Y = GLOBAL->CURSOR_Y - 0.5f;
  } else if (GLIDES) {
    CURSOR->X = 0.5f * (CURSOR->X + (s8)GLOBAL->CURSOR_X);
    CURSOR->Y = 0.5f * (CURSOR->Y + (s8)GLOBAL->CURSOR_Y);
  } else {
    CURSOR->X = (s8)GLOBAL->CURSOR_X;
    CURSOR->Y = (s8)GLOBAL->CURSOR_Y;
  }
}

static inline void follow_ground(PathCursor80334C58 *CURSOR, u8 GLIDES) {
  s32 i;
  f32 HEIGHT;
  for (i = 0; i < BRACKETS; i++) {
    HEIGHT = MapGetCursorHeight(&lbl_802D49F8, CURSOR->X + CursorBracketX[i], CURSOR->Y + CursorBracketY[i]) - 0.1f;
    if (GLIDES) {
      CURSOR->H[i] = 0.5f * (CURSOR->H[i] + HEIGHT);
    } else {
      CURSOR->H[i] = HEIGHT;
    }
  }
}

static inline void copy_quaternion(Quaternion *TO, const Quaternion *FROM) {
  TO->x = FROM->x;
  TO->y = FROM->y;
  TO->z = FROM->z;
  TO->w = FROM->w;
}

// each bracket lies on the ground, a quarter turn from the one before. it is drawn twice, the second time only where something
// hides it, in violet
static inline void draw_brackets(PathCursor80334C58 *CURSOR) {
  Quaternion SLOPE;
  Mtx MATRIX;
  Mtx SCALE;
  Mtx UPRIGHT;
  Mtx MOVE;
  Mtx LEAN;
  Mtx TURN;
  void *MAP;
  PathMarker80334C58 *BRACKET;
  s32 i;
  f32 X;
  f32 Y;
  f32 Z;

  PSMTXScale(SCALE, 0.2f, 0.2f, 0.2f);
  PSMTXRotRad(UPRIGHT, 'X', 4.71238899f);
  MAP = MapGetCurrent();
  for (i = 0; i < BRACKETS; i++) {
    X = CURSOR->X + CursorBracketX[i];
    Y = CURSOR->Y + CursorBracketY[i];
    Z = CURSOR->H[i];
    if (MAP) {
      MapGetSlope(MAP, X, Y, MATRIX);
      C_QUATMtx(&SLOPE, MATRIX);
      C_QUATSlerp(&CURSOR->Q[i], &SLOPE, &SLOPE, 0.2f);
      copy_quaternion(&CURSOR->Q[i], &SLOPE);
      PSMTXQuat(LEAN, &SLOPE);
    } else {
      PSMTXIdentity(LEAN);
    }
    PSMTXRotRad(TURN, 'Z', DEGREE * (90.0f * i));
    PSMTXTrans(MOVE, X, Y, Z);
    PSMTXConcat(UPRIGHT, SCALE, MATRIX);
    PSMTXConcat(TURN, MATRIX, MATRIX);
    PSMTXConcat(LEAN, MATRIX, MATRIX);
    BRACKET = &CURSOR->E[i];
    PSMTXConcat(MOVE, MATRIX, BRACKET[0].MODEL.m10);
    BRACKET[0].MODEL.flags |= NODE_DEPTH_WRITTEN | NODE_UNLIT;
    PSMTXCopy(BRACKET[0].MODEL.m10, BRACKET[HIDDEN_BRACKET].MODEL.m10);
    BRACKET[HIDDEN_BRACKET].MODEL.flags |= NODE_DEPTH_OTHER | NODE_UNLIT;
    ActorSetAlpha(MODEL_OF(BRACKET[HIDDEN_BRACKET]), 0xF0);
    ActorSetColor(MODEL_OF(BRACKET[HIDDEN_BRACKET]), 0x80, 0x20, 0x80);
    BRACKET[HIDDEN_BRACKET].MODEL.FRAME = BRACKET[0].MODEL.FRAME;
    ActorUpdateAndDraw(MODEL_OF(BRACKET[0]));
    ActorUpdateAndDraw(MODEL_OF(BRACKET[HIDDEN_BRACKET]));
  }
}

// draws the cursor where its point is
#pragma push
#pragma auto_inline off
void MapCursorDrawOf(PathCursor80334C58 *CURSOR) {
  Mtx MOVE;
  Mtx UPRIGHT;
  Mtx SCALE;
  Mtx MATRIX;
  Glb8033A708 *GLOBAL;
  f32 HEIGHT;
  s32 GLIDES;
  f32 Y;
  f32 X;

  GLOBAL = &lbl_8033A708;
  Y = GLOBAL->CURSOR_Y;
  X = GLOBAL->CURSOR_X;
  HEIGHT = MapGetCursorHeight(&lbl_802D49F8, X, Y);
  PSMTXScale(SCALE, 0.2f, 0.2f, 0.2f);
  PSMTXRotRad(UPRIGHT, 'X', 4.71238899f);
  PSMTXConcat(UPRIGHT, SCALE, MATRIX);
  // a smaller z is higher up
  PSMTXTrans(MOVE, X, Y, HEIGHT - 1.5f);
  PSMTXConcat(MOVE, MATRIX, CURSOR->E[ARROW].MODEL.m10);
  ActorUpdateAndDraw(MODEL_OF(CURSOR->E[ARROW]));
  GLIDES = was_drawn_last_tick(CURSOR);
  CURSOR->LAST_TICK = GameGetTicks();
  follow_point(CURSOR, GLOBAL, GLIDES);
  follow_ground(CURSOR, GLIDES);
  draw_brackets(CURSOR);
  CURSOR->IS_DRAWN = 1;
}
#pragma pop

void MapCursorDraw(void) {
  MapCursorDrawOf(&MapCursor);
}

// draws the brackets around a tile that isn't the cursor's, for an event
void MapCursorDrawAt(s32 X, s32 Y) {
  ActorAdvance(MODEL_OF(MapCursor.E[ARROW]));
  advance_brackets(MapCursor.E);
  MapCursor.X = X;
  MapCursor.Y = Y;
  follow_ground(&MapCursor, 0);
  draw_brackets(&MapCursor);
  MapCursor.IS_DRAWN = 1;
}

// the pictures of the arrow side by side in the first picture of lbl_803757B8: straight pieces, the first one, the heads, corners
// named by the step onto the tile and the one off it, and a tile alone
typedef enum PathPicture {
  PATH_DOWN,
  PATH_LEFT,
  PATH_RIGHT,
  PATH_UP,
  PATH_STARTS_DOWN,
  PATH_STARTS_LEFT,
  PATH_STARTS_RIGHT,
  PATH_STARTS_UP,
  PATH_ENDS_DOWN,
  PATH_ENDS_LEFT,
  PATH_ENDS_RIGHT,
  PATH_ENDS_UP,
  PATH_LEFT_DOWN,
  PATH_UP_RIGHT,
  PATH_RIGHT_DOWN,
  PATH_UP_LEFT,
  PATH_DOWN_RIGHT,
  PATH_LEFT_UP,
  PATH_DOWN_LEFT,
  PATH_RIGHT_UP,
  PATH_NONE,
  PATH_PICTURES
} PathPicture;

static inline u8 step_between(s8 FROM_X, s8 FROM_Y, s8 TO_X, s8 TO_Y) {
  if (FROM_X < TO_X) {
    return STEP_RIGHT;
  } else if (FROM_X > TO_X) {
    return STEP_LEFT;
  } else if (FROM_Y < TO_Y) {
    return STEP_DOWN;
  } else if (FROM_Y > TO_Y) {
    return STEP_UP;
  }
  return STEP_END;
}

#define BOTH_STEPS(ONTO, OFF) ((ONTO) << 4 | (OFF))
#define STEP_ONTO(TILE) step_between(PATH->X[(TILE) - 1], PATH->Y[(TILE) - 1], PATH->X[TILE], PATH->Y[TILE])

// adds a tile to the end of the way and picks all pictures anew
void PathAddTile(PathState803352B8 *PATH, s32 X, s32 Y) {
  s32 i;
  s8 LAST;

  PATH->LAST++;
  PATH->X[PATH->LAST] = X;
  PATH->Y[PATH->LAST] = Y;
  LAST = PATH->LAST;
  PATH->STEPS_LEFT[LAST] = PATH->STEPS_LEFT[LAST - 1] - MapGetStepCost(&lbl_802D49F8, X, Y);
  switch (step_between(PATH->X[0], PATH->Y[0], PATH->X[1], PATH->Y[1])) {
  case STEP_UP:
    PATH->PICTURE[0] = PATH_STARTS_UP;
    break;
  case STEP_DOWN:
    PATH->PICTURE[0] = PATH_STARTS_DOWN;
    break;
  case STEP_LEFT:
    PATH->PICTURE[0] = PATH_STARTS_LEFT;
    break;
  case STEP_RIGHT:
    PATH->PICTURE[0] = PATH_STARTS_RIGHT;
    break;
  }
  for (i = 1; i < PATH->LAST; i++) {
    switch ((STEP_ONTO(i) << 4) + step_between(PATH->X[i], PATH->Y[i], PATH->X[i + 1], PATH->Y[i + 1])) {
    case BOTH_STEPS(STEP_UP, STEP_UP):
      PATH->PICTURE[i] = PATH_UP;
      break;
    case BOTH_STEPS(STEP_DOWN, STEP_DOWN):
      PATH->PICTURE[i] = PATH_DOWN;
      break;
    case BOTH_STEPS(STEP_LEFT, STEP_LEFT):
      PATH->PICTURE[i] = PATH_LEFT;
      break;
    case BOTH_STEPS(STEP_RIGHT, STEP_RIGHT):
      PATH->PICTURE[i] = PATH_RIGHT;
      break;
    case BOTH_STEPS(STEP_UP, STEP_RIGHT):
      PATH->PICTURE[i] = PATH_UP_RIGHT;
      break;
    case BOTH_STEPS(STEP_LEFT, STEP_DOWN):
      PATH->PICTURE[i] = PATH_LEFT_DOWN;
      break;
    case BOTH_STEPS(STEP_UP, STEP_LEFT):
      PATH->PICTURE[i] = PATH_UP_LEFT;
      break;
    case BOTH_STEPS(STEP_RIGHT, STEP_DOWN):
      PATH->PICTURE[i] = PATH_RIGHT_DOWN;
      break;
    case BOTH_STEPS(STEP_DOWN, STEP_RIGHT):
      PATH->PICTURE[i] = PATH_DOWN_RIGHT;
      break;
    case BOTH_STEPS(STEP_LEFT, STEP_UP):
      PATH->PICTURE[i] = PATH_LEFT_UP;
      break;
    case BOTH_STEPS(STEP_DOWN, STEP_LEFT):
      PATH->PICTURE[i] = PATH_DOWN_LEFT;
      break;
    case BOTH_STEPS(STEP_RIGHT, STEP_UP):
      PATH->PICTURE[i] = PATH_RIGHT_UP;
      break;
    }
  }
  switch (STEP_ONTO(i)) {
  case STEP_UP:
    PATH->PICTURE[i] = PATH_ENDS_UP;
    break;
  case STEP_DOWN:
    PATH->PICTURE[i] = PATH_ENDS_DOWN;
    break;
  case STEP_LEFT:
    PATH->PICTURE[i] = PATH_ENDS_LEFT;
    break;
  case STEP_RIGHT:
    PATH->PICTURE[i] = PATH_ENDS_RIGHT;
    break;
  }
}

static inline s8 find_tile(PathState803352B8 *PATH, s8 X, s8 Y) {
  s32 i;
  for (i = 0; i < PATH->LAST; i++) {
    if (X == PATH->X[i] && PATH->Y[i] == Y) return i;
  }
  return -1;
}

static inline u8 crosses_itself(PathState803352B8 *PATH) {
  s32 FIRST;
  s32 SECOND;
  for (FIRST = PATH->LAST; FIRST >= 0; FIRST--) {
    for (SECOND = FIRST - 1; SECOND >= 0; SECOND--) {
      if (PATH->X[FIRST] == PATH->X[SECOND] && PATH->Y[FIRST] == PATH->Y[SECOND]) return 1;
    }
  }
  return 0;
}

static inline s32 absolute(s32 VALUE) {
  s32 RESULT = VALUE;
  if (VALUE < 0) RESULT = -VALUE;
  return RESULT;
}

// what the unit could still reach from the end of the way
static inline void search_from_end(PathState803352B8 *PATH) {
  MapUseOwnGrid(&lbl_802D49F8, MAP_GRID_COST);
  MapMeasureSteps(&lbl_802D49F8, (u8)PATH->X[PATH->LAST], (u8)PATH->Y[PATH->LAST], (s64)PATH->STEPS_LEFT[PATH->LAST], 1, 1);
}

// goes on along the shortest way to a tile, from the search above
#define ADD_ROUTE(PATH, X, Y, ROUTE, AT_X, AT_Y, END) { \
  u8 *FOUND = MapRouteMakeTo((u8 *)&lbl_802D49F8, X, Y); \
  MapUseOwnGrid(&lbl_802D49F8, MAP_GRID_MOVE); \
  ROUTE = FOUND; \
  AT_X = ((const u8 *)PATH->X)[PATH->LAST]; \
  AT_Y = ((const u8 *)PATH->Y)[PATH->LAST]; \
  while (1) { \
    switch (*ROUTE++) { \
    case STEP_UP: AT_Y--; break; \
    case STEP_DOWN: AT_Y++; break; \
    case STEP_LEFT: AT_X--; break; \
    case STEP_RIGHT: AT_X++; break; \
    case STEP_END: goto END; \
    } \
    PathAddTile(PATH, AT_X, AT_Y); \
  } \
END:; }

// takes the way to the tile the cursor is on now. back onto the way shortens it, a tile beside its end goes on, and for any
// other the shortest way is added. one that the unit can't walk to the end, or that crosses itself, starts over
void PathLeadTo(PathState803352B8 *PATH, s32 X, s32 Y) {
  u8 *SECOND_ROUTE;
  s32 SECOND_X;
  s32 SECOND_Y;
  u8 *FIRST_ROUTE;
  s32 FIRST_X;
  s32 FIRST_Y;
  s8 INDEX;
  if ((s8)X == PATH->X[PATH->LAST] && (s8)(s64)Y == PATH->Y[PATH->LAST]) return;
  if (lbl_802D49F8.MOVE_STEPS[(s8)X + ((s8)Y * 64)] < 0) return;
  INDEX = find_tile(PATH, X, Y);
  if (INDEX >= 0) {
    PATH->LAST = INDEX - 1;
    if (PATH->LAST < 0) {
      PATH->X[0] = X;
      PATH->Y[0] = Y;
      PATH->PICTURE[0] = PATH_NONE;
      PATH->LAST = 0;
      return;
    }
    PathAddTile(PATH, X, Y);
    return;
  }
  {
    s16 COST = MapGetStepCost(&lbl_802D49F8, X, Y);
    if (PATH->STEPS_LEFT[PATH->LAST] >= COST) {
      s32 DOWN = absolute((s8)Y - PATH->Y[PATH->LAST]);
      s32 ACROSS = absolute((s8)X - PATH->X[PATH->LAST]);
      if (ACROSS + DOWN == 1 && (u8)MapCanStepTo(&lbl_802D49F8, X, Y, (u8)PATH->X[PATH->LAST], (u8)PATH->Y[PATH->LAST])) {
        PathAddTile(PATH, X, Y);
        return;
      }
    }
  }
  search_from_end(PATH);
  MapUseOwnGrid(&lbl_802D49F8, MAP_GRID_MOVE);
  if (lbl_802D49F8.PATH_STEPS[(s8)X + ((s8)Y * 64)] < 0) {
    PATH->LAST = 0;
    search_from_end(PATH);
    ADD_ROUTE(PATH, X, Y, FIRST_ROUTE, FIRST_X, FIRST_Y, FIRST_DONE);
    return;
  }
  MapUseOwnGrid(&lbl_802D49F8, MAP_GRID_COST);
  ADD_ROUTE(PATH, X, Y, SECOND_ROUTE, SECOND_X, SECOND_Y, SECOND_DONE);
  if (crosses_itself(PATH)) {
    PATH->LAST = 0;
    search_from_end(PATH);
    {
      u8 *ROUTE;
      s32 AT_X;
      s32 AT_Y;
      ADD_ROUTE(PATH, X, Y, ROUTE, AT_X, AT_Y, DONE);
    }
  }
}

// draws the arrow of the way over the ground
void PathDraw(PathState803352B8 *PATH) {
  Mtx TO_TEXTURE;
  Mtx MATRIX;
  TexObj TEXTURE;
  s8 X;
  s8 Y;
  s32 i;
  f32 LEFT;
  f32 TOP;
  f32 RIGHT;
  f32 BOTTOM;

  TexturesInitTexObj(lbl_803757B8, &TEXTURE, 0);
  GXClearVtxDesc();
  GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
  GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
  GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
  GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_S8, 0);
  GXCacheNumChans(1);
  GXCacheChanCtrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_NONE, GX_AF_NONE);
  GXCacheNumTevStages(1);
  GXCacheTevOp(GX_TEVSTAGE0, GX_REPLACE);
  GXCacheTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
  GXCacheNumTexGens(1);
  GXCacheTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0);
  PSMTXScale(TO_TEXTURE, 1.0f / PATH_PICTURES, 1.0f, 1.0f);
  GXLoadTexMtxImm(TO_TEXTURE, GX_TEXMTX0, GX_MTX2x4);
  GXCacheCullMode(GX_CULL_NONE);
  GXLoadTexObj(&TEXTURE, GX_TEXMAP0);
  PSMTXTrans(MATRIX, 0.0f, 0.0f, -0.03f);
  PSMTXConcat(*CameraGetView(), MATRIX, MATRIX);
  GXLoadPosMtxImm(MATRIX, 0);
  GXCacheCurrentMtx(0);
  GXCacheBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
  for (i = 0; i <= PATH->LAST; i++) {
    X = PATH->X[i];
    Y = PATH->Y[i];
    LEFT = X;
    TOP = Y;
    RIGHT = 1.0f + LEFT;
    BOTTOM = 1.0f + TOP;
    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 4);
    GXPosition3f32(LEFT, TOP, MapGetCursorCornerHeight(&lbl_802D49F8, X, Y, 0));
    GXTexCoord2u8(PATH->PICTURE[i], 0);
    GXPosition3f32(RIGHT, TOP, MapGetCursorCornerHeight(&lbl_802D49F8, X, Y, 1));
    GXTexCoord2u8(PATH->PICTURE[i] + 1, 0);
    GXPosition3f32(LEFT, BOTTOM, MapGetCursorCornerHeight(&lbl_802D49F8, X, Y, 2));
    GXTexCoord2u8(PATH->PICTURE[i], 1);
    GXPosition3f32(RIGHT, BOTTOM, MapGetCursorCornerHeight(&lbl_802D49F8, X, Y, 3));
    GXTexCoord2u8(PATH->PICTURE[i] + 1, 1);
    GX_BATCH_END();
  }
  CameraSetPass(PASS_CURRENT);
}

// starts a way at a unit's tile, which can go STEPS from there
void PathStart(u8 X, u8 Y, s32 STEPS) {
  MapPath.X[0] = X;
  MapPath.Y[0] = Y;
  MapPath.STEPS_LEFT[0] = STEPS;
  MapPath.PICTURE[0] = PATH_NONE;
  MapPath.LAST = 0;
}

void PathFollowCursor(s32 X, s32 Y) {
  PathLeadTo(&MapPath, X, Y);
}

void PathDrawLater(void) {
  CameraAddDraw(PASS_CUTOUT, (void *)PathDraw, &MapPath);
}

static inline void write_steps(const PathState803352B8 *PATH, s8 *STEPS) {
  s32 i;
  for (i = 0; i < PATH->LAST; i++) {
    s8 ACROSS = PATH->X[i + 1] - PATH->X[i];
    s8 DOWN = PATH->Y[i + 1] - PATH->Y[i];
    if (ACROSS < 0) {
      *STEPS++ = STEP_LEFT;
    } else if (ACROSS > 0) {
      *STEPS++ = STEP_RIGHT;
    } else if (DOWN < 0) {
      *STEPS++ = STEP_UP;
    } else if (DOWN > 0) {
      *STEPS++ = STEP_DOWN;
    }
  }
  *STEPS = STEP_END;
}

// the way as the steps the unit then walks
void PathGetSteps(s8 *STEPS) {
  write_steps(&MapPath, STEPS);
}

// the head of the arrow for a piece of it that has become the last one
static inline u8 head_for(u8 PICTURE) {
  switch (PICTURE) {
  case PATH_DOWN:
  case PATH_DOWN_RIGHT:
  case PATH_DOWN_LEFT:
    PICTURE = PATH_ENDS_DOWN;
    break;
  case PATH_UP:
  case PATH_UP_RIGHT:
  case PATH_UP_LEFT:
    PICTURE = PATH_ENDS_UP;
    break;
  case PATH_LEFT:
  case PATH_LEFT_DOWN:
  case PATH_LEFT_UP:
    PICTURE = PATH_ENDS_LEFT;
    break;
  case PATH_RIGHT:
  case PATH_RIGHT_DOWN:
  case PATH_RIGHT_UP:
    PICTURE = PATH_ENDS_RIGHT;
    break;
  }
  return PICTURE;
}

// the unit can go STEPS now, less or more than when the way was drawn: cuts it off where they end
void PathCutToMove(s32 STEPS) {
  s8 CHANGE;

  CHANGE = STEPS - (u8)MapPath.STEPS_LEFT[0];
  for (MapPath.LAST = 0; MapPath.LAST < 0x40; MapPath.LAST++) {
    MapPath.STEPS_LEFT[MapPath.LAST] += CHANGE;
    if ((s8)MapPath.PICTURE[MapPath.LAST] < PATH_LEFT_DOWN && (s8)MapPath.PICTURE[MapPath.LAST] >= PATH_ENDS_DOWN) {
      break;
    }
    if (MapPath.STEPS_LEFT[MapPath.LAST] <= 0) {
      break;
    }
  }
#ifndef __MWERKS__
  // a way of one tile has no head to stop at, and the original leaves LAST behind all 64 tiles then. its next look at the cursor finds the
  // first tile and starts over there, which is what 0 says
  if (MapPath.LAST == 0x40) {
    MapPath.LAST = 0;
    return;
  }
#endif
  MapPath.PICTURE[MapPath.LAST] = head_for(MapPath.PICTURE[MapPath.LAST]);
}

// makes the marks for the tiles the player's army and the brother army have been told to go to
void OrderMarksStart(void *PARENT) {
  if ((u8)BMHasOrders(&lbl_8033A708)) {
    OrderMarkPlayer = (void *)MuEffectTrustStart("EID_MARKING1", (uptr)PARENT);
    OrderMarkBrother = (void *)MuEffectTrustStart("EID_MARKING2", (uptr)PARENT);
    ((MuEffectProc *)OrderMarkPlayer)->W.DATA->FLAGS |= MU_EFFECT_KEEP_IN_ARAM | MU_EFFECT_ON_SLOPE | MU_EFFECT_WITH_MAP | MU_EFFECT_LOOPS;
    ((MuEffectProc *)OrderMarkBrother)->W.DATA->FLAGS |= MU_EFFECT_KEEP_IN_ARAM | MU_EFFECT_ON_SLOPE | MU_EFFECT_WITH_MAP | MU_EFFECT_LOOPS;
  }
}

static inline void place_mark(Fx80375B90 *MARK, u8 ARMY) {
  Selection800152E8 *ORDER;
  f32 X;
  f32 Y;

  if (MARK != NULL) {
    ORDER = (Selection800152E8 *)BMGetOrder((u8 *)&lbl_8033A708, ARMY);
    if (ORDER->ORDER != ORDER_MOVE) {
      ((MuEffectProc *)MARK)->W.DATA->FLAGS |= MU_EFFECT_HIDDEN;
    } else {
      ((MuEffectProc *)MARK)->W.DATA->FLAGS &= ~MU_EFFECT_HIDDEN;
      X = 0.5f + ORDER->X;
      Y = 0.5f + ORDER->Y;
      MuEffectSetPosition(MARK, X, Y, MapGetHeight(&lbl_802D49F8, X, Y) - 0.1f);
    }
  }
}

// puts the marks there, or hides them
void OrderMarksUpdate(void) {
  if ((u8)BMHasOrders(&lbl_8033A708)) {
    place_mark(OrderMarkPlayer, FACTION_PLAYER);
    place_mark(OrderMarkBrother, FACTION_BROTHER);
  }
}

PORT_SECTION(".rodata") s8 CursorSteps[32] = {
  0, 0, -1, 0, 1, 0, 0, 0, 0, 1, -1, 1, 1, 1, 0, 0,
  0, -1, -1, -1, 1, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
