#include "m2c/m2c_prelude.h"
#include "game/gx_batch.h"
#include "game/port_interp.h"
#include "game/menu/route_texture.h"
#include "game/map/move_limit_view_script.h"
#include "game/map/move_limit_view_work.h"
#include "game/proto/move_limit_view.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/map_functions.h"
#include "game/proto/proc.h"
#include "game/proto/map_route.h"
#include "game/proto/gx_cache.h"
#include "game/proto/texture_image.h"
#include "game/model/node_names.h"
#include "game/map/map_grids.h"
#include "game/system/game_flags.h"
#pragma force_active off
PORT_ALIGNED(4, PORT_SECTION(".sdata2") const GXColor lbl_80377290__raw) = {0xFF, 0x60, 0x00, 0xFF};
#define lbl_80377290 lbl_80377290__raw

/* tu file ThreatDraw */
#pragma push
#include "game/ppcwgpipe.h"
#define GXWGFifo (*(volatile PPCWGPipe *)0xCC008000)

#include "game/mtx.h"
#include "game/gxcolor.h"
#ifdef PORT_GAME_SDK
#include "game/gx_texobj.h"
#endif

PORT_C_ENTRY Mtx *CameraGetView(void);

void CameraSetPass(s32 arg0);
#ifdef PORT_GAME_SDK
void GXBegin(s32, s32, u16);
void GXClearVtxDesc(void);
void GXLoadPosMtxImm(Mtx, u32);
void GXLoadTexObj(GXTexObj *, s32);
void GXSetTevSwapModeTable(s32, s32, s32, s32, s32);
void GXSetVtxAttrFmt(s32, s32, s32, s32, u8);
void GXSetVtxDesc(s32, s32);
void PSMTXConcat(const Mtx, const Mtx, Mtx);
void PSMTXTrans(Mtx, f32, f32, f32);

static inline void GXPosition3f32(f32 x, f32 y, f32 z) {
  GXWGFifo.f32 = x;
  GXWGFifo.f32 = y;
  GXWGFifo.f32 = z;
}

static inline void GXTexCoord2u8(u8 s, u8 t) {
  GXWGFifo.u8 = s;
  GXWGFifo.u8 = t;
}
#endif

#pragma use_lmw_stmw on
#pragma force_active on
// marks the tiles in reach of the enemies the player has picked, with an edge around all of them
void ThreatDraw(void) {
  GXColor COLOUR;
  Mtx VIEW;
  GXTexObj TEXTURES[16];
  void *SHEET;
  s8 Y;
  s8 X;
  GXTexObj *TEXTURE;
  s32 i;
  u16 TILE;
  f32 X0;
  f32 Y0;
  f32 X1;
  f32 Y1;

  if ((u8)MapViewIsShown() != 0 && !(lbl_803753B0 & MAP_EDGE_OPEN)) {
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xD, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 0, 0);
    GXCacheNumChans(1);
    GXCacheChanCtrl(4, 0, 0, 0, 0, 0, 2);
    COLOUR = lbl_80377290;
    GXCacheMatColor(4, COLOUR);
    GXCacheNumTevStages(1);
    GXCacheTevOp(0, 0);
    GXCacheTevOrder(0, 0, 0, 4);
    GXCacheNumTexGens(1);
    GXCacheTexCoordGen(0, 1, 4, 0x3C);
    PSMTXTrans(VIEW, 0.0f, 0.0f, -0.02f);
    PSMTXConcat(*CameraGetView(), VIEW, VIEW);
    GXLoadPosMtxImm(VIEW, 0);
    GXCacheCurrentMtx(0);
    GXCacheBlendMode(1, 4, 5, 0);
    GXCacheTevSwapMode(0, 0, 3);
    GXSetTevSwapModeTable(3, 0, 1, 2, 0);
    SHEET = lbl_803757B8;
    TEXTURE = TEXTURES;
    for (i = 0; i < 16; i++) {
      TexturesInitTexObj(SHEET, TEXTURE, i + 1);
      TEXTURE++;
    }
    for (Y = lbl_802D49F8.H - 1; Y >= 0; Y--) {
      for (X = lbl_802D49F8.W - 1; X >= 0; X--) {
        TILE = lbl_802D49F8.TAIL.THREAT[X + (Y << 6)];
        if (TILE & THREAT_MARKED) {
          GXLoadTexObj(&TEXTURES[THREAT_PICTURE(TILE)], 0);
          X0 = X;
          Y0 = Y;
          X1 = 1.0f + X0;
          Y1 = 1.0f + Y0;
          GXBegin(0x98, 0, 4);
          GXPosition3f32(X0, Y0, MapGetCursorCornerHeight(&lbl_802D49F8, X, Y, 0));
          GXTexCoord2u8(0, 0);
          GXPosition3f32(X1, Y0, MapGetCursorCornerHeight(&lbl_802D49F8, X, Y, 1));
          GXTexCoord2u8(1, 0);
          GXPosition3f32(X0, Y1, MapGetCursorCornerHeight(&lbl_802D49F8, X, Y, 2));
          GXTexCoord2u8(0, 1);
          GXPosition3f32(X1, Y1, MapGetCursorCornerHeight(&lbl_802D49F8, X, Y, 3));
          GXTexCoord2u8(1, 1);
          GX_BATCH_END();
        }
      }
    }
    GXCacheTevSwapMode(0, 0, 0);
    GXSetTevSwapModeTable(3, 0, 1, 2, 3);
    CameraSetPass(-1);
  }
}
#pragma pop

/* tu file MoveLimitViewClose */
#pragma push
#pragma force_active on
// the tiles a unit can get to are no longer shown
PORT_C_ENTRY void MoveLimitViewClose(void) {
  ProcEndScript(lbl_8028F778);
  lbl_803753B0 &= ~MAP_SHOWS_REACH;
}
#pragma pop

/* tu file MoveLimitViewOpen */
#pragma push
#pragma force_active on
// shows the tiles a unit can get to, and those it could attack from there
void MoveLimitViewOpen(void) {
  MoveLimitViewProc *PROC = PROC_VIEW_OF(MoveLimitViewProc, ProcStart(lbl_8028F778, (void *)4));
  PROC->W.TIMER = 0;
  lbl_803753B0 |= MAP_SHOWS_REACH;
}
#pragma pop

/* tu file MoveLimitViewUpdate */
#pragma push
f32 Ease(s32 a, f32 b, f32 c, f32 d, f32 e);
void CameraAddDraw(s32 a, void (*cb)(void *), void *p);

#pragma force_active on
// the marks open within 8 ticks
void MoveLimitViewUpdate(void *PROC) {
  extern void MoveLimitViewDraw(MoveLimitViewProc *arg0);
  ((MoveLimitViewProc *)PROC)->W.TIMER = ((MoveLimitViewProc *)PROC)->W.TIMER + 1;
  if (((MoveLimitViewProc *)PROC)->W.TIMER <= 8) {
    ((MoveLimitViewProc *)PROC)->W.SIZE = Ease(6, (0.0f), (1.0f), ((MoveLimitViewProc *)PROC)->W.TIMER, (8.0f));
  }
  CameraAddDraw(2, (void (*)(void *))MoveLimitViewDraw, PROC);
}
#pragma pop

/* tu file MoveLimitViewDraw */
#pragma push
#define GXWGFifo (*(volatile PPCWGPipe *)0xCC008000)

extern GXColor lbl_8028F748[12];

static inline void put_colour(GXColor *COLOUR) {
#ifdef PORT_GAME_SDK
  GXWGFifo.u8 = COLOUR->r;
  GXWGFifo.u8 = COLOUR->g;
  GXWGFifo.u8 = COLOUR->b;
  GXWGFifo.u8 = COLOUR->a;
#else
  GXColor4u8(COLOUR->r, COLOUR->g, COLOUR->b, COLOUR->a);
#endif
}

#pragma use_lmw_stmw on
#pragma force_active on
// one square per tile, with the ground under it and a colour for each corner
void MoveLimitViewDraw(MoveLimitViewProc *PROC) {
  Mtx VIEW;
  s8 Y;
  s8 X;
  f32 Y1;
  f32 X1;
  f32 Y0;
  f32 X0;
  f32 REACH_Y1;
  f32 REACH_X1;
  f32 REACH_Y0;
  f32 REACH_X0;

  if ((u8)MapViewIsShown() != 0) {
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXCacheNumChans(1);
    GXCacheChanCtrl(4, 0, 0, 1, 0, 0, 2);
    GXCacheNumTevStages(1);
    GXCacheTevOp(0, 4);
    GXCacheTevOrder(0, 0xFF, 0xFF, 4);
    GXCacheNumTexGens(0);
    GXCacheTexCoordGen(0, 1, 4, 0x3C);
    GXCacheCullMode(0);
    PSMTXTrans(VIEW, (0.0f), (0.0f), (-0.0199999996f));
    PSMTXConcat(*CameraGetView(), VIEW, VIEW);
    PORT_INTERP_GROUP(PROC, NULL, 0, 0.0f, 0);
    GXLoadPosMtxImm(VIEW, 0);
    GXCacheCurrentMtx(0);
    GXCacheBlendMode(1, 4, 1, 0);
    for (Y = lbl_802D49F8.H - 1; Y >= 0; Y--) {
      f32 BOTTOM;
      X = lbl_802D49F8.W - 1;
      BOTTOM = (1.0f) + Y;
      for (; X >= 0; X--) {
        if (lbl_802D49F8.NO_STOP[X + (Y << 6)] == 0) {
          // it can go there
          if (lbl_802D49F8.MOVE_STEPS[X + (Y << 6)] >= 0) {
            Y0 = BOTTOM - PROC->W.SIZE;
            X0 = X;
            X1 = X0 + PROC->W.SIZE;
            Y1 = Y + 1;
            PORT_INTERP_MEMBER(X + (Y << 6), PROC->W.TIMER);
            GXBegin(0x98, 0, 4);
            GXPosition3f32(X0, Y0, MapGetCursorCornerHeight(&lbl_802D49F8, X, Y, 0));
            put_colour(&lbl_8028F748[4]);
            GXPosition3f32(X1, Y0, MapGetCursorCornerHeight(&lbl_802D49F8, X, Y, 1));
            put_colour(&lbl_8028F748[5]);
            GXPosition3f32(X0, Y1, MapGetCursorCornerHeight(&lbl_802D49F8, X, Y, 2));
            put_colour(&lbl_8028F748[6]);
            GXPosition3f32(X1, Y1, MapGetCursorCornerHeight(&lbl_802D49F8, X, Y, 3));
            put_colour(&lbl_8028F748[7]);
            GX_BATCH_END();
          } else if (lbl_802D49F8.REACH[X + (Y << 6)] != 0) {
            REACH_Y0 = BOTTOM - PROC->W.SIZE;
            REACH_X0 = X;
            REACH_X1 = REACH_X0 + PROC->W.SIZE;
            REACH_Y1 = Y + 1;
            PORT_INTERP_MEMBER(0x10000 + X + (Y << 6), PROC->W.TIMER);
            GXBegin(0x98, 0, 4);
            GXPosition3f32(REACH_X0, REACH_Y0, MapGetCursorCornerHeight(&lbl_802D49F8, X, Y, 0));
            put_colour(&lbl_8028F748[8]);
            GXPosition3f32(REACH_X1, REACH_Y0, MapGetCursorCornerHeight(&lbl_802D49F8, X, Y, 1));
            put_colour(&lbl_8028F748[9]);
            GXPosition3f32(REACH_X0, REACH_Y1, MapGetCursorCornerHeight(&lbl_802D49F8, X, Y, 2));
            put_colour(&lbl_8028F748[10]);
            GXPosition3f32(REACH_X1, REACH_Y1, MapGetCursorCornerHeight(&lbl_802D49F8, X, Y, 3));
            put_colour(&lbl_8028F748[11]);
            GX_BATCH_END();
          }
        }
      }
    }
    CameraSetPass(-1);
  }
}
#pragma pop

/* tu file ColorTileDraw */
#pragma push
#define GXWGFifo (*(volatile PPCWGPipe *)0xCC008000)

static inline void GXPosition3f32__5(const f32 x, const f32 y, const f32 z) {
  GXPosition3f32(x, y, z);
}
#ifdef PORT_GAME_SDK
static inline void GXColor4u8(const u8 r, const u8 g, const u8 b, const u8 a) {
  GXWGFifo.u8 = r;
  GXWGFifo.u8 = g;
  GXWGFifo.u8 = b;
  GXWGFifo.u8 = a;
}
#endif
static inline void put_corner(f32 X, f32 Y, f32 Z, GXColor *COLOUR) {
  GXPosition3f32__5(X, Y, Z);
  GXColor4u8(COLOUR->r, COLOUR->g, COLOUR->b, COLOUR->a);
}
#pragma force_active on
// a tile in one colour, between ColorTileDrawBegin and the end of the drawing
void ColorTileDraw(s32 TILE_X, s32 TILE_Y, GXColor COLOUR) {
  f32 HEIGHT;
  GXBegin(0x98, 0, 4);
#define V(X, Y, K) HEIGHT = MapGetCornerHeight(&lbl_802D49F8, TILE_X, TILE_Y, K); put_corner(X, Y, HEIGHT, &COLOUR);
  V(TILE_X, TILE_Y, 0) V(TILE_X + 1, TILE_Y, 1) V(TILE_X, TILE_Y + 1, 2) V(TILE_X + 1, TILE_Y + 1, 3)
  GX_BATCH_END();
}
#pragma pop

/* tu file ColorTileDrawBegin */
#pragma push
#pragma force_active on
// sets the drawing of coloured tiles up, a little above the ground
void ColorTileDrawBegin(void) {
    f32 VIEW[3][4];

    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXCacheNumChans(1U);
    GXCacheChanCtrl(4, 0, 0, 1, 0, 0, 2);
    GXCacheNumTevStages(1);
    GXCacheTevOp(0, 4U);
    GXCacheTevOrder(0, 0xFF, 0xFF, 4);
    GXCacheNumTexGens(0);
    GXCacheTexCoordGen(0U, 1U, 4U, 0x3CU);
    GXCacheCullMode(0U);
    PSMTXTrans(VIEW, (0.0f), (0.0f), (-0.0199999996f));
    PSMTXConcat(*CameraGetView(), VIEW, VIEW);
    GXLoadPosMtxImm(VIEW, 0);
    GXCacheCurrentMtx(0U);
    GXCacheBlendMode(1, 4, 1, 0);
}
#pragma pop
