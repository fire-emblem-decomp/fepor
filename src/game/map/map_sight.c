#include "m2c/m2c_prelude.h"
#include "game/map/map_sight_changed_work.h"
#include "game/map/unit_sight_changed_work.h"
#include "game/map/vertical_vision_work.h"
#include "game/system/proc_record.h"
#include "game/map/map_look.h"
#include "game/gfx/camera_record.h"
#include "game/gx_batch.h"
#include "game/gx_fifo.h"
#include "game/gx_ids.h"
#include "game/gxcolor.h"
#include "game/map/map_grids.h"
#include "game/mtx.h"
#include "game/port_wide.h"
#include "game/unit/unit_lookup.h"
#include "game/proto/system_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/map_functions.h"
#include "game/proto/map_is_loaded.h"
#include "game/proto/map_functions_apart.h"
#include "game/proto/proc.h"
#include "game/proto/army.h"
#include "game/proto/map_buildings.h"
#include "game/proto/GActor.h"
#include "game/proto/GCamera.h"
#include "game/proto/GMaterial.h"
#include "game/proto/GShape.h"
#include "game/proto/gx_cache.h"
#include "game/proto/map_sight.h"
#include "game/proto/arena.h"

#ifdef PORT_GAME_SDK
void C_MTXLightOrtho(Mtx m, f32, f32, f32, f32, f32, f32, f32, f32);
void DCFlushRange(void *, u32);
void GXBegin(s32, s32, u16);
void GXClearVtxDesc(void);
void GXCopyTex(void *, s32);
void GXDrawDone(void);
s32 GXGetTexBufferSize(u16 w, u16 h, u32 fmt, u8 mip, u8 maxlod);
void GXInitTexObj(void *obj, void *image, u16 w, u16 h, s32 fmt, s32 ws, s32 wt, u8 mip);
void GXInitTexObjLOD(void *obj, s32 min, s32 mag, f32 minlod, f32 maxlod, f32 bias, u8 clamp, u8 edge, s32 aniso);
void GXLoadPosMtxImm(Mtx m, s32);
void GXLoadTexMtxImm(Mtx m, s32, s32);
void GXLoadTexObj(void *, s32);
void GXPixModeSync(void);
void GXSetTevKColor(s32, GXColor *);
void GXSetTevKColorSel(s32, s32);
void GXSetTexCopyDst(u16, u16, s32, s32);
void GXSetTexCopySrc(u16, u16, u16, u16);
void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
void GXSetVtxDesc(s32, s32);
void PSMTXConcat(Mtx a, Mtx b, Mtx ab);
void PSMTXIdentity(Mtx m);
void PSMTXRotRad(Mtx m, s32 axis, f32 a);
void PSMTXScale(Mtx m, f32, f32, f32);
void PSMTXTrans(Mtx m, f32, f32, f32);
#endif
void GXInvalidateTexAll(void);

#pragma force_active off
static const GXColor SIGHT_3_COLOR = {0x20, 0x20, 0x20, 0x00};
#pragma force_active on
// the texts of this file in one, a few of a header come first
PORT_SECTION(".rodata")
const char lbl_80279008[88] = "-\0C\0B\0A\0\202\310\202\265\0\203v\203\214\203C\203\204\201[\0\202b\202o\0"
  "E_MapSightChanged\0E_UnitSightChanged\0E_VerticalVision\0";
#define STR_MAP_SIGHT_CHANGED (lbl_80279008 + 0x1D)
#define STR_UNIT_SIGHT_CHANGED (lbl_80279008 + 0x2F)
#define STR_VERTICAL_VISION (lbl_80279008 + 0x42)
#define STR_EMPTY ((char *)((uptr)lbl_80279008 + 0x53))

// the picture that darkens what the player doesn't see. it lies over the map with a texel for each tile and one more around the
// edge
#define SIGHT_SIZE 0x80
#define SIGHT_BYTES (SIGHT_SIZE * SIGHT_SIZE / 2)
// there are three of it: the one on the screen, the one before and the one after. MAP_SIGHT_CURRENT is the number of the first
#define SIGHT_PICTURES 3
extern s32 MAP_SIGHT_CURRENT;
extern u8 *MAP_SIGHT_PICTURES[3];
#ifdef PORT_GAME_SDK
extern u8 MAP_SIGHT_TEXTURES[][0x20];
#else
GXTexObj MAP_SIGHT_TEXTURES[SIGHT_PICTURES];
PORT_DISC_CHECK(sizeof(MAP_SIGHT_TEXTURES) == SIGHT_PICTURES * sizeof(GXTexObj))
#endif
// 0x4000, and the height and the width of the picture
extern s32 lbl_80375AF8;
extern s32 lbl_80375AFC;
extern s32 lbl_80375B00;

// how many updates a change of the picture takes
#define SIGHT_CHANGE_TIME 16

void VerticalVisionEnd(VerticalVisionProc *PROC);
void VerticalVisionTick(VerticalVisionProc *PROC);
void VerticalVisionInit(VerticalVisionProc *PROC);
void UnitSightChangedEnd(void);
void UnitSightChangedTick(UnitSightChangedProc *PROC);
void UnitSightChangedInit(UnitSightChangedProc *PROC);
void MapSightChangedEnd(void);
void MapSightChangedTick(MapSightChangedProc *PROC);
void MapSightChangedInit(MapSightChangedProc *PROC);
void MapSightWritePicture(u8 *TILES);

PORT_SECTION(".data") ProcWord lbl_802974F8[10] = {
  0x00001008,
  0x00002003, (ProcWord)(void *)STR_MAP_SIGHT_CHANGED,
  0x00002004, (ProcWord)&MapSightChangedEnd,
  0x0000200F, (ProcWord)&MapSightChangedInit,
  0x0000201A, (ProcWord)&MapSightChangedTick,
  0x00000000
};
PORT_SECTION(".data") ProcWord lbl_80297520[12] = {
  0x00002003, (ProcWord)(void *)STR_UNIT_SIGHT_CHANGED,
  0x00001008,
  0x00002004, (ProcWord)&UnitSightChangedEnd,
  0x0000200F, (ProcWord)&UnitSightChangedInit,
  0x0000200F, (ProcWord)&UnitSightChangedTick,
  0x0000201A, (ProcWord)&UnitSightChangedTick,
  0x00000000
};
PORT_SECTION(".data") ProcWord lbl_80297550[10] = {
  0x00002003, (ProcWord)(void *)STR_VERTICAL_VISION,
  0x00001007,
  0x00002004, (ProcWord)&VerticalVisionEnd,
  0x0000200F, (ProcWord)&VerticalVisionInit,
  0x0000201A, (ProcWord)&VerticalVisionTick,
  0x00000000
};

// turns the picture of the game on its side, or back again, for a screen that stands upright. only the debug menu has it
void VerticalVisionToggle(void) {
  if (ProcFind(lbl_80297550)) {
    ProcEndScript(lbl_80297550);
  } else {
    ProcStart(lbl_80297550, (void *)7);
  }
}

void VerticalVisionEnd(VerticalVisionProc *PROC) {
  ArenaFree(PROC->W.IMAGE);
  PROC->W.IMAGE = 0;
}

#define SCREEN_W 608
#define SCREEN_H 480

// copies the screen into a texture and draws it over the screen again, a quarter turn further
void VerticalVisionTick(VerticalVisionProc *PROC) {
  Mtx TURN;
  Mtx CENTER;
  Mtx PLACE;
  Mtx SCALE;
  Mtx MATRIX;
  // the square is 1 by 1
  f32 NEAR_EDGE = 0.0f;
  f32 FAR_EDGE = 1.0f;

  GXDrawDone();
  GXSetTexCopySrc(PORT_2D_X_INT(0), 0, SCREEN_W, SCREEN_H);
  GXSetTexCopyDst(SCREEN_W, SCREEN_H, GX_TF_RGB565, 0);
  GXCopyTex(PROC->W.IMAGE, 1);
  GXPixModeSync();
  GXInvalidateTexAll();
  CameraSetFlat(0);
  GXClearVtxDesc();
  GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
  GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
  GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
  GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
  GXCacheNumTexGens(1);
  GXCacheTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
  GXCacheNumChans(0);
  GXCacheNumTevStages(1);
  GXCacheTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
  GXCacheTevOp(GX_TEVSTAGE0, GX_REPLACE);
  PSMTXTrans(CENTER, -0.5f, -0.5f, 0.0f);
  PSMTXTrans(PLACE, PORT_2D_X(304.0f), 240.0f, 0.0f);
  PSMTXRotRad(TURN, 'Z', 4.712389f);
  PSMTXScale(SCALE, 480.00003f, 378.94739f, 1.0f);
  PSMTXConcat(SCALE, CENTER, MATRIX);
  PSMTXConcat(TURN, MATRIX, MATRIX);
  PSMTXConcat(PLACE, MATRIX, MATRIX);
  GXLoadPosMtxImm(MATRIX, GX_PNMTX0);
  GXLoadTexObj(&PROC->W.TEXTURE, GX_TEXMAP0);
  GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 4);
  GXPosition3f32(NEAR_EDGE, NEAR_EDGE, NEAR_EDGE);
  GXTexCoord2f32(NEAR_EDGE, NEAR_EDGE);
  GXPosition3f32(FAR_EDGE, NEAR_EDGE, NEAR_EDGE);
  GXTexCoord2f32(FAR_EDGE, NEAR_EDGE);
  GXPosition3f32(NEAR_EDGE, FAR_EDGE, NEAR_EDGE);
  GXTexCoord2f32(NEAR_EDGE, FAR_EDGE);
  GXPosition3f32(FAR_EDGE, FAR_EDGE, NEAR_EDGE);
  GXTexCoord2f32(FAR_EDGE, FAR_EDGE);
  GX_BATCH_END();
}

#pragma push
#pragma opt_common_subs off
void VerticalVisionInit(VerticalVisionProc *PROC) {
  PROC->W.IMAGE = (u8 *)ArenaAllocForFile(-GXGetTexBufferSize(SCREEN_W, SCREEN_H, GX_TF_RGB565, 0, 0), STR_EMPTY, 0);
  GXInitTexObj(&PROC->W.TEXTURE, PROC->W.IMAGE, SCREEN_W, SCREEN_H, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, 0);
  GXInitTexObjLOD(&PROC->W.TEXTURE, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);
}
#pragma pop

// frees the pictures with the map
void MapSightFree(void) {
  s32 i;
  ProcEndScript(lbl_80297520);
  ProcEndScript(lbl_802974F8);
  for (i = 0; i < SIGHT_PICTURES; i++) {
    ArenaFree(MAP_SIGHT_PICTURES[i]);
    MAP_SIGHT_PICTURES[i] = NULL;
    MAP_SIGHT_PICTURES[i] = NULL;
  }
}

// whether a change is still on its way
s32 MapSightIsChanging(void) {
  if (ProcFind(lbl_802974F8)) {
    return 1;
  }
  return ProcFind(lbl_80297520) != NULL;
}

// fades from what the army saw to what it sees now, and the enemies that came into sight or went out of it with it
void MapSightChange(Proc802B0BB8 *PARENT) {
  if (MapIsLoaded(PARENT)) {
    ProcStartUnder(lbl_802974F8, (uptr)PARENT);
    ProcStartUnder(lbl_80297520, (uptr)PARENT);
  }
}

void UnitSightChangedEnd(void) {
  UnitsUpdatePlaces();
}

void UnitSightChangedTick(UnitSightChangedProc *PROC) {
  u8 FACTIONS[8];
  s32 i;
  s32 ALPHA;
  Unit802BB9C4 *UNIT;

  PROC->W.ALPHA += 0x100 / SIGHT_CHANGE_TIME;
  FactionMaskSet(0, 1, 0, 0, 0, 0, 0, 0, FACTIONS);
  for (i = 1; i <= UNIT_IDS; i++) {
    UNIT = unit_by_id(i);
    if (UNIT->PERSON != NULL && FACTIONS[UNIT->GROUP->FACTION] != 0 && (UNIT->FLAGS & UNIT_SIGHT_CHANGED)) {
      if (UNIT->FLAGS & UNIT_IN_FOG) {
        ALPHA = 0xFF - PROC->W.ALPHA;
        if (ALPHA < 0) ALPHA = 0;
        if (UNIT->SPR.ALPHA == 0) continue;
      } else {
        ALPHA = PROC->W.ALPHA;
        if (ALPHA > 0xFF) ALPHA = 0xFF;
        if (UNIT->SPR.ALPHA == 0xFF) continue;
      }
      ActorSetAlpha((GNode *)&UNIT->SPR, ALPHA);
    }
  }
}

void UnitSightChangedInit(UnitSightChangedProc *PROC) {
  PROC->W.ALPHA = -1;
  PROC_OF(PROC)->TIMER = SIGHT_CHANGE_TIME;
}

// the end of a change: the new picture as it is. a byte has two texels
void MapSightChangedEnd(void) {
  s32 i;
  u32 j;
  u8 *TO;
  u8 *NEW;

  NEW = MAP_SIGHT_PICTURES[(MAP_SIGHT_CURRENT + 2) % SIGHT_PICTURES];
  TO = MAP_SIGHT_PICTURES[MAP_SIGHT_CURRENT];
  for (i = 0; i < SIGHT_SIZE; i++) {
    for (j = 0; j < SIGHT_SIZE / 2; j++) {
      *TO++ = (((*NEW << 4) & 0xF0) >> 4) + (*NEW & 0xF0);
      NEW++;
    }
  }
  DCFlushRange(MAP_SIGHT_PICTURES[MAP_SIGHT_CURRENT], SIGHT_BYTES);
}

// a step of a change, the old picture and the new one mixed. the inner loop counts down so that only the backend unrolls it, by
// two
void MapSightChangedTick(MapSightChangedProc *PROC) {
  s32 i;
  u32 j;
  s32 NEW_SHARE;
  u8 *TO;
  s32 OLD_SHARE;
  u8 *OLD;
  u8 *NEW;

  PROC->W.FRAME++;
  NEW_SHARE = PROC->W.FRAME;
  OLD_SHARE = SIGHT_CHANGE_TIME - NEW_SHARE;
  NEW = MAP_SIGHT_PICTURES[(MAP_SIGHT_CURRENT + 2) % SIGHT_PICTURES];
  OLD = MAP_SIGHT_PICTURES[(MAP_SIGHT_CURRENT + 1) % SIGHT_PICTURES];
  TO = MAP_SIGHT_PICTURES[MAP_SIGHT_CURRENT];
  for (i = 0; i < SIGHT_SIZE; i++) {
    for (j = SIGHT_SIZE / 2; j != 0; j--) {
      *TO++ = ((((*NEW & 0xF) * NEW_SHARE) + ((*OLD & 0xF) * OLD_SHARE)) >> 4) +
        ((((*NEW & 0xF0) * NEW_SHARE) + ((*OLD & 0xF0) * OLD_SHARE)) >> 4 & 0xF0);
      NEW++;
      OLD++;
    }
  }
  DCFlushRange(MAP_SIGHT_PICTURES[MAP_SIGHT_CURRENT], SIGHT_BYTES);
  if (PROC->W.FRAME == SIGHT_CHANGE_TIME) {
    ProcWake(PROC_OF(PROC));
  }
}

// the start of a change: the picture on the screen becomes the old one, the next is drawn new, and the third is shown
void MapSightChangedInit(MapSightChangedProc *PROC) {
  void *PICTURE;
  s32 i;

  PROC->W.FRAME = 0;
  for (i = 1; i < SIGHT_PICTURES; i++) {
    PICTURE = MAP_SIGHT_PICTURES[(MAP_SIGHT_CURRENT + i) % SIGHT_PICTURES];
    MemCopyWords2(PICTURE, MAP_SIGHT_PICTURES[MAP_SIGHT_CURRENT], SIGHT_BYTES);
    DCFlushRange(PICTURE, SIGHT_BYTES);
  }
  MapSightUpdate();
  MAP_SIGHT_CURRENT++;
  MAP_SIGHT_CURRENT = MAP_SIGHT_CURRENT % SIGHT_PICTURES;
}

// what puts the first tile of the map on the second texel
extern const f32 lbl_803780D0;

// darkens the ground by the picture, for a shape whose vertices are places on the map
void MapSightDarkenShape(void) {
  Mtx SHIFT;
  Mtx PROJECTION;
  Mtx MATRIX;
  s32 STAGE;
  s32 COORDINATES;
  s32 TEXTURE;
  s32 MATRIX_ID;

  C_MTXLightOrtho(PROJECTION, 64.0f, -64.0f, -64.0f, 64.0f, 0.5f, 0.5f, 0.5f, 0.5f);
  PSMTXTrans(SHIFT, lbl_803780D0, lbl_803780D0, 0.0f);
  PSMTXIdentity(MATRIX);
  PSMTXConcat(SHIFT, MATRIX, MATRIX);
  PSMTXConcat(PROJECTION, MATRIX, MATRIX);
  STAGE = ChipTakeStage();
  COORDINATES = ChipTakeCoord();
  TEXTURE = ChipTakeTexture();
  GXLoadTexObj(&MAP_SIGHT_TEXTURES[MAP_SIGHT_CURRENT], TEXTURE);
  MATRIX_ID = ChipTakeMatrix();
  GXLoadTexMtxImm(MATRIX, MATRIX_ID, GX_MTX2x4);
  GXCacheTexCoordGen(COORDINATES, GX_TG_MTX2x4, GX_TG_POS, MATRIX_ID);
  GXCacheTevOrder(STAGE, COORDINATES, TEXTURE, GX_COLOR_NULL);
  GXCacheTevColorIn(STAGE, GX_CC_ZERO, GX_CC_CPREV, GX_CC_TEXC, GX_CC_ZERO);
  GXCacheTevColorOp(STAGE, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
  GXCacheTevAlphaIn(STAGE, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
  GXCacheTevAlphaOp(STAGE, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
}

// the same for each material of the map's model (MapSightApply). under the deeper fog what isn't lit also loses its color, and the
// third kind adds a grey
s32 MapSightDarkenMaterial(void) {
  Mtx SHIFT;
  Mtx PROJECTION;
  Mtx MATRIX;
  GXColor COLOR;
  s32 STAGE;
  s32 COORDINATES;
  s32 TEXTURE;
  s32 MATRIX_ID;

  if ((s32)lbl_80375529 == SIGHT_ALL) {
    return 0;
  }
  C_MTXLightOrtho(PROJECTION, 64.0f, -64.0f, -64.0f, 64.0f, 0.5f, 0.5f, 0.5f, 0.5f);
  PSMTXTrans(SHIFT, lbl_803780D0, lbl_803780D0, 0.0f);
  ShapeGetMatrix(MATRIX);
  PSMTXConcat(SHIFT, MATRIX, MATRIX);
  PSMTXConcat(PROJECTION, MATRIX, MATRIX);
  STAGE = ChipTakeStage();
  COORDINATES = ChipTakeCoord();
  TEXTURE = ChipTakeTexture();
  MATRIX_ID = ChipTakeMatrix();
#ifdef PORT_AURORA
  GXLoadTexObj(&MAP_SIGHT_TEXTURES[MAP_SIGHT_CURRENT], TEXTURE);
#else
  GXLoadTexObj(MAP_SIGHT_TEXTURES[MAP_SIGHT_CURRENT], TEXTURE);
#endif
  GXLoadTexMtxImm(MATRIX, MATRIX_ID, GX_MTX2x4);
  GXCacheTexCoordGen(COORDINATES, GX_TG_MTX2x4, GX_TG_POS, MATRIX_ID);
  GXCacheTevOrder(STAGE, COORDINATES, TEXTURE, GX_COLOR0A0);
  switch (lbl_80375529) {
  case SIGHT_FOG:
    GXCacheTevColorIn(STAGE, GX_CC_ZERO, GX_CC_CPREV, GX_CC_TEXC, GX_CC_ZERO);
    GXCacheTevColorOp(STAGE, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    break;
  case SIGHT_DARK_FOG:
    GXCacheTevColorIn(STAGE, GX_CC_HALF, GX_CC_ZERO, GX_CC_TEXC, GX_CC_CPREV);
    GXCacheTevColorOp(STAGE, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    break;
  case SIGHT_3:
    COLOR = SIGHT_3_COLOR;
#ifdef PORT_GAME_SDK
    GXSetTevKColor(3, &COLOR);
#else
    // aurora takes the color by value. the game prototype spells the eabi pointer to a copy
    GXSetTevKColor(GX_KCOLOR3, COLOR);
#endif
    GXSetTevKColorSel(STAGE, GX_TEV_KCSEL_K3);
    GXCacheTevColorIn(STAGE, GX_CC_CPREV, GX_CC_KONST, GX_CC_TEXC, GX_CC_CPREV);
    GXCacheTevColorOp(STAGE, GX_TEV_ADD, GX_TB_ZERO, GX_CS_DIVIDE_2, 1, GX_TEVPREV);
    break;
  }
  GXCacheTevAlphaIn(STAGE, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
  GXCacheTevAlphaOp(STAGE, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
  return 1;
}

// puts the darkening on the map's model, or takes it off when the player sees everything
void MapSightApply(void) {
  if (lbl_80375529 == SIGHT_ALL) {
    MapRemoveMaterialCallback(MapGetCurrent(), 0, (sptr)MapSightDarkenMaterial);
    return;
  }
  MapAddMaterialCallback(MapGetCurrent(), 0, (sptr)MapSightDarkenMaterial, 0, 0, 0x8000);
}

// writes the current picture from a byte per tile, NULL makes it black. the texture has 4 bits for a texel, in blocks of 8 by 8
void MapSightWritePicture(u8 *TILES) {
  s32 K;
  u8 *TILE;
  u8 *BLOCK;
  PORT_BE32(u32) *TO;
  u32 LINE;
  s32 Y;
  s32 X;
  s32 ROW;

  if (TILES == NULL) {
    MemFillWords2(MAP_SIGHT_PICTURES[MAP_SIGHT_CURRENT], 0, SIGHT_BYTES);
  } else {
    LINE = 0;
    TO = (PORT_BE32(u32) *)MAP_SIGHT_PICTURES[MAP_SIGHT_CURRENT];
    for (Y = 0; Y < lbl_80375AFC; Y += 8) {
      for (X = 0; X < lbl_80375B00; X += 8) {
        BLOCK = TILES + X;
        for (ROW = 0; ROW < 8; ROW++) {
          // the pointer takes both offsets in turn, which fixes the registers
          TILE = (u8 *)(s32)(Y + ROW);
          TILE = (u8 *)(lbl_80375B00 * (sptr)TILE);
          TILE = BLOCK + (sptr)TILE;
          for (K = 8; K != 0; K--) {
            LINE <<= 4;
            LINE |= (*TILE++ >> 4) & 0xF;
          }
          // the texture is read as bytes, so a word goes out in the console's order
          PORT_WR32(u32, *TO++, LINE);
        }
      }
    }
  }
  DCFlushRange(MAP_SIGHT_PICTURES[MAP_SIGHT_CURRENT], SIGHT_BYTES);
}

#pragma push
// or MapSightWritePicture ends up inside it
#pragma dont_inline on
// draws the next picture from what the units see. in the fog a tile out of sight keeps half its light, or a quarter. the third
// kind marks what lies outside the border of the map
void MapSightUpdate(void) {
  u8 *TILES;
  s32 BORDER;
  s32 SHADE;

  MAP_SIGHT_CURRENT++;
  MAP_SIGHT_CURRENT %= SIGHT_PICTURES;
  if (lbl_80375529 == SIGHT_ALL) {
    MapSightWritePicture(NULL);
    return;
  }
  TILES = ArenaAllocForFile(-lbl_80375AFC * lbl_80375B00, STR_EMPTY, 0);
  BORDER = MapGetBorder(MapGetCurrent());
  SHADE = 0;
  switch (lbl_80375529) {
  case SIGHT_FOG:
    SHADE = 0x80808080;
    break;
  case SIGHT_DARK_FOG:
    SHADE = 0x40404040;
    break;
  }
  switch (lbl_80375529) {
  case SIGHT_FOG:
  case SIGHT_DARK_FOG: {
    s32 X;
    s32 Y;
    u8 *TILE;
    MemFillWords2(TILES, SHADE, lbl_80375AFC * lbl_80375B00);
    TILE = TILES + lbl_80375B00;
    for (Y = 1; Y < lbl_80375AFC - 1; Y++) {
      TILE++;
      for (X = 1; X < lbl_80375B00 - 1; X++, TILE++) {
        if (lbl_802D49F8.SIGHT[((s8)(Y - 1) << 6) + (s8)(X - 1)] != 0) {
          *TILE = 0xFF;
        }
      }
      TILE++;
    }
    break;
  }
  case SIGHT_3: {
    u8 *TILE;
    s32 Y;
    s32 X;
    MemFillWords2(TILES, -1, lbl_80375AFC * lbl_80375B00);
    TILE = TILES + lbl_80375B00;
    for (Y = 1; Y < lbl_80375AFC - 1; Y++) {
      s32 MAP_Y = Y - 1;
      TILE++;
      for (X = 1; X < lbl_80375B00 - 1; X++, TILE++) {
        s32 MAP_X = X - 1;
        if (MAP_X >= BORDER && MAP_Y >= BORDER && MAP_X < lbl_802D49F8.W - BORDER && MAP_Y < lbl_802D49F8.H - BORDER) {
          *TILE = 0;
        }
      }
      TILE++;
    }
    break;
  }
  }
  MapSightWritePicture(TILES);
  ArenaFree(TILES);
}
#pragma pop

#pragma push
#pragma opt_loop_invariants off
#pragma opt_common_subs off
// makes the pictures when a map is loaded, and draws the first one
void MapSightInit(void) {
  s32 i;

  lbl_80375AF8 = 0x4000;
  lbl_80375AFC = SIGHT_SIZE;
  lbl_80375B00 = SIGHT_SIZE;
  MAP_SIGHT_CURRENT = 0;
  for (i = 0; i < SIGHT_PICTURES; i++) {
    MAP_SIGHT_PICTURES[i] = ArenaAlloc(SIGHT_BYTES, STR_EMPTY, 0);
    GXInitTexObj(&MAP_SIGHT_TEXTURES[i], MAP_SIGHT_PICTURES[i], SIGHT_SIZE, SIGHT_SIZE, GX_TF_I4, GX_CLAMP, GX_CLAMP, 0);
    GXInitTexObjLOD(&MAP_SIGHT_TEXTURES[i], GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);
    DCFlushRange(MAP_SIGHT_PICTURES[i], SIGHT_BYTES);
  }
  MapSightUpdate();
}
#pragma pop

PORT_SECTION(".sdata2") const f32 lbl_803780D0 = -63.0f;
PORT_SECTION(".sdata2") const u32 CONSTANT_PADDING = 0;
