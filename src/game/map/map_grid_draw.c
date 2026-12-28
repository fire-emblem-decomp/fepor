#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/map/map_literals.h"
#ifndef __MWERKS__
#include "game/mtx.h"
#endif
#include "game/proto/gfx_functions.h"
#include "game/proto/GMaterial.h"
#include "game/proto/gx_cache.h"
#include "game/proto/map_sight.h"
#include "game/map/game_state.h"
#include "game/gxcolor.h"
#include "game/map/current_map.h"

PORT_C_ENTRY Mtx *CameraGetView(void);

#ifdef PORT_GAME_SDK
void GXCallDisplayList(void *, u32);
void GXClearVtxDesc(void);
void GXLoadNrmMtxImm(void *, u32);
void GXLoadPosMtxImm(void *, u32);
void GXSetLineWidth(u8, s32);
void GXSetVtxAttrFmt(s32, s32, s32, s32, u8);
void GXSetVtxDesc(s32, s32);
void PSMTXConcat(void *, void *, void *);
void PSMTXInvXpose(void *, void *);
void PSMTXTrans(void *, f32, f32, f32);
#endif
#include "game/map/map_light.h"
extern const GXColor lbl_803771F0;

extern const f32 lbl_80377264;

// draws the grid of the map, as strong as the option says
void MapGridDraw(Obj8037554C *MAP) {
  f32 VIEW[3][4];
  GXColor COLOUR;
  s32 STAGE;

  if (MAP->FLAGS & MAP_GRID_CHANGED) {
    MAP->FLAGS &= ~MAP_GRID_CHANGED;
    MapGridMake(MAP);
  }
  COLOUR = MAP->GRID_COLOUR;
  COLOUR.a = (lbl_8033A708.GRID_ALPHA * 0xFF) / 100;
  ChipReset();
  STAGE = ChipTakeStage();
  // a little above the ground
  PSMTXTrans(VIEW, lbl_803771F4, lbl_803771F4, lbl_80377264);
  PSMTXConcat(*CameraGetView(), VIEW, VIEW);
  GXLoadPosMtxImm(VIEW, 0);
  GXCacheCurrentMtx(0);
  PSMTXInvXpose(VIEW, VIEW);
  GXLoadNrmMtxImm(VIEW, 0);
  GXSetLineWidth(6, 0);
  GXCacheNumChans(1);
  GXCacheMatColor(4, COLOUR);
  GXCacheAmbColor(4, lbl_803771F0);
  GXCacheChanCtrl(4, 0, 0, 0, 0, 0, 2);
  GXCacheTevOrder(STAGE, 0xFF, 0xFF, 4);
  GXCacheTevOp(STAGE, 4);
  GXClearVtxDesc();
  GXSetVtxDesc(9, 1);
  GXSetVtxAttrFmt(0, 9, 1, 4, 0);
  GXCacheBlendMode(1, 4, 5, 0);
  GXCacheZCompLoc(1);
  GXCacheAlphaCompare(0, 0, 1, 7, 0);
  GXCacheZMode(1, 3, 0);
  if (has_fog_of_war()) {
    MapSightDarkenShape();
  }
  GXCacheNumTevStages(ChipCountStages());
  GXCacheNumTexGens(ChipCountCoords());
  GXCallDisplayList(MAP->GRID, MAP->GRID_SIZE);
  CameraSetPass(-1);
}
