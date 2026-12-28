#include "m2c/m2c_prelude.h"
#include "game/proto/gx_cache.h"
#include "game/gfx/gx_cache_state.h"
#pragma force_active off

/* tu file GXCacheReset */
#pragma push
#include "game/gxcolor.h"
#include "game/gx_ids.h"
#ifdef PORT_GAME_SDK
void GXSetChanAmbColor(s32 chan, GXColor color);
void GXSetChanMatColor(s32 chan, GXColor color);
#endif
// what each stage has been told last: how its channels are swapped, its texture, texture coordinates and colour, a finished
// combination of the library, and one by one how it combines colours and alphas and what it takes for that. -1 is anything
static u32 lbl_8031C148[16];
static u32 lbl_8031C188[16];
static u32 lbl_8031C1C8[16];
static u32 lbl_8031C208[16];
static u32 lbl_8031C248[16];
static u32 lbl_8031C288[16];
static u32 lbl_8031C2C8[16];
// how the texture coordinates are made
static u32 lbl_8031C308[8];
// the ambient and the material colour, the lights of the colour and of the alpha, how many channels, the sides that are left out,
// how a point is mixed with the picture, and how many stages, texture coordinates and stages that bend a texture there are
extern s32 lbl_803755B8;
extern s32 lbl_803755BC;
extern s32 lbl_803755C0;
extern s32 lbl_803755C4;
extern u8 lbl_803755C8;
extern s32 lbl_803755CC;
extern s32 lbl_803755D0;
extern u8 lbl_803755D4;
extern u8 lbl_803755D5;
extern u8 lbl_803755D6;
extern GXColor lbl_803775E0;
extern GXColor lbl_803775E4;

static void KEEP_CACHE(void) {
  lbl_8031C148[0] = 0;
  lbl_8031C188[0] = 0;
  lbl_8031C1C8[0] = 0;
  lbl_8031C208[0] = 0;
  lbl_8031C248[0] = 0;
  lbl_8031C288[0] = 0;
  lbl_8031C2C8[0] = 0;
  lbl_8031C308[0] = 0;
}

#pragma force_active on
// forgets all settings of the graphics chip, so the next call of each function below goes through. runs before each picture
void GXCacheReset(void) {
  u32 i;

  for (i = 0; i < 16; i++) {
    lbl_8031C188[i] = -1;
    lbl_8031C208[i] = -1;
    lbl_8031C248[i] = -1;
    lbl_8031C288[i] = -1;
    lbl_8031C2C8[i] = -1;
    lbl_8031C1C8[i] = -1;
    lbl_8031C148[i] = -1;
  }
  for (i = 0; i < 8; i++) {
    lbl_8031C308[i] = -1;
  }
  lbl_803755A8 = -1;
  lbl_803755AC = -1;
  lbl_803755B0 = -1;
  lbl_803755B4 = -1;
  lbl_803755B8 = -1;
  lbl_803755BC = -1;
  lbl_803755CC = -1;
  lbl_803755D0 = -1;
  lbl_803755C0 = -1;
  lbl_803755C4 = -1;
  lbl_803755C8 = 0;
  lbl_803755D4 = 0;
  lbl_803755D5 = 0;
  lbl_803755D6 = 0;
  GXSetChanAmbColor(GX_COLOR0A0, lbl_803775E0);
  GXSetChanMatColor(GX_COLOR0A0, lbl_803775E4);
}
#pragma pop

/* tu file GXCacheTexCoordGen */
#pragma push
extern u32 lbl_8031C308[];
#ifdef PORT_GAME_SDK
void GXSetTexCoordGen2(u32, u32, u32, u32, u32, u32);
#endif

#pragma force_active on
// how texture coordinates are made (GXTexGenType), from what (GXTexGenSrc) and with which matrix
void GXCacheTexCoordGen(u32 COORDINATES, u32 FUNCTION, u32 SOURCE, u32 MATRIX) {
  u32 KEY = (MATRIX << 16) | (FUNCTION | (SOURCE << 8));
  if (KEY != lbl_8031C308[COORDINATES]) {
    GXSetTexCoordGen2(COORDINATES, FUNCTION, SOURCE, MATRIX, 0, GX_PTIDENTITY);
    lbl_8031C308[COORDINATES] = KEY;
  }
}
#pragma pop

/* tu file GXCacheTevOp */
#pragma push
/* tev state cache: file-static arrays in the original tu, addressed from one pooled base */
#ifdef PORT_GAME_SDK
void GXSetTevOp(s32, u32);
#endif

/* stand-in for the tu's earlier users (GXCacheReset init): statics are laid out in first-use order */
void lbl_keep_8006DD8C(void) {
  lbl_8031C148[0] = 0;
  lbl_8031C188[0] = 0;
}

#pragma force_active on
// one of the finished combinations of the library (GXTevMode), which sets everything that the four functions below do
void GXCacheTevOp(s32 STAGE, u32 MODE) {
  if (MODE != lbl_8031C1C8[STAGE]) {
    lbl_8031C208[STAGE] = -1;
    lbl_8031C248[STAGE] = -1;
    lbl_8031C288[STAGE] = -1;
    lbl_8031C2C8[STAGE] = -1;
    GXSetTevOp(STAGE, MODE);
    lbl_8031C1C8[STAGE] = MODE;
  }
}
#pragma pop

/* tu file GXCacheTevAlphaIn */
#pragma push
#ifdef PORT_GAME_SDK
void GXSetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
#endif
extern u32 lbl_8031C2C8[];

#pragma force_active on
// what a stage takes for the alpha it works out (GXTevAlphaArg): D plus A to B by the share C
void GXCacheTevAlphaIn(s32 STAGE, s32 A, s32 B, s32 C, s32 D) {
  u32 KEY = A | (B << 8) | (C << 16) | (D << 24);
  if (KEY != lbl_8031C2C8[STAGE]) {
    GXSetTevAlphaIn(STAGE, A, B, C, D);
    lbl_8031C2C8[STAGE] = KEY;
  }
}
#pragma pop

/* tu file GXCacheTevColorIn */
#pragma push
#ifdef PORT_GAME_SDK
void GXSetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
#endif
extern u32 lbl_8031C288[];

#pragma force_active on
// the same for the colour (GXTevColorArg)
void GXCacheTevColorIn(s32 STAGE, s32 A, s32 B, s32 C, s32 D) {
  u32 KEY = A | (B << 8) | (C << 16) | (D << 24);
  if (KEY != lbl_8031C288[STAGE]) {
    GXSetTevColorIn(STAGE, A, B, C, D);
    lbl_8031C288[STAGE] = KEY;
  }
}
#pragma pop

/* tu file GXCacheTevAlphaOp */
#pragma push
extern u32 lbl_8031C248[];
extern u32 lbl_8031C1C8[];
#ifdef PORT_GAME_SDK
void GXSetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 reg);
#endif

#pragma force_active on
// how a stage puts its alpha together, and where the result goes (GXTevRegID)
void GXCacheTevAlphaOp(s32 STAGE, s32 OPERATION, s32 OFFSET, s32 SCALE, u8 CLAMP, s32 REGISTER) {
  u32 KEY = OPERATION | (OFFSET << 4) | (SCALE << 8) | (CLAMP << 12) | (REGISTER << 16);
  if (KEY != lbl_8031C248[STAGE]) {
    GXSetTevAlphaOp(STAGE, OPERATION, OFFSET, SCALE, CLAMP, REGISTER);
    lbl_8031C248[STAGE] = KEY;
    lbl_8031C1C8[STAGE] = -1;
  }
}
#pragma pop

/* tu file GXCacheTevColorOp */
#pragma push
extern u32 lbl_8031C208[];
#ifdef PORT_GAME_SDK
void GXSetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 reg);
#endif

#pragma force_active on
// the same for its colour
void GXCacheTevColorOp(s32 STAGE, s32 OPERATION, s32 OFFSET, s32 SCALE, u8 CLAMP, s32 REGISTER) {
  u32 KEY = OPERATION | (OFFSET << 4) | (SCALE << 8) | (CLAMP << 12) | (REGISTER << 16);
  if (KEY != lbl_8031C208[STAGE]) {
    GXSetTevColorOp(STAGE, OPERATION, OFFSET, SCALE, CLAMP, REGISTER);
    lbl_8031C208[STAGE] = KEY;
    lbl_8031C1C8[STAGE] = -1;
  }
}
#pragma pop

/* tu file GXCacheTevOrder */
#pragma push
extern u32 lbl_8031C188[];
#ifdef PORT_GAME_SDK
void GXSetTevOrder(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
#endif

#pragma force_active on
// which texture, texture coordinates and light a stage has
void GXCacheTevOrder(s32 STAGE, s32 COORDINATES, s32 TEXTURE, s32 CHANNEL) {
  u32 KEY = (CHANNEL << 16) | (COORDINATES | (TEXTURE << 8));
  if (KEY != lbl_8031C188[STAGE]) {
    GXSetTevOrder(STAGE, COORDINATES, TEXTURE, CHANNEL);
    lbl_8031C188[STAGE] = KEY;
  }
}
#pragma pop

/* tu file GXCacheNumIndStages */
#pragma push
#ifdef PORT_GAME_SDK
M2C_UNK GXSetNumIndStages(u8);
#endif

#pragma force_active on
// how many stages bend a texture
void GXCacheNumIndStages(s32 COUNT) {
    if ((s32) lbl_803755D6 != COUNT) {
        GXSetNumIndStages((u8) COUNT);
        lbl_803755D6 = (u8) COUNT;
    }
}
#pragma pop

/* tu file GXCacheNumTexGens */
#pragma push
#ifdef PORT_GAME_SDK
M2C_UNK GXSetNumTexGens(u8);
#endif

#pragma force_active on
// how many texture coordinates there are
void GXCacheNumTexGens(s32 COUNT) {
    if ((s32) lbl_803755D5 != COUNT) {
        GXSetNumTexGens((u8) COUNT);
        lbl_803755D5 = (u8) COUNT;
    }
}
#pragma pop

/* tu file GXCacheNumTevStages */
#pragma push
#ifdef PORT_GAME_SDK
M2C_UNK GXSetNumTevStages(u8);
#endif

#pragma force_active on
// how many stages there are
void GXCacheNumTevStages(s32 COUNT) {
    if ((s32) lbl_803755D4 != COUNT) {
        GXSetNumTevStages((u8) COUNT);
        lbl_803755D4 = (u8) COUNT;
    }
}
#pragma pop

/* tu file GXCacheBlendMode */
#pragma push
#ifdef PORT_GAME_SDK
void GXSetBlendMode(s32, s32, s32, s32);
#endif

#pragma force_active on
// how a new point is mixed with what is in the picture (GXBlendMode, GXBlendFactor)
void GXCacheBlendMode(s32 MODE, s32 SOURCE, s32 DESTINATION, s32 LOGIC) {
  u32 KEY;

  KEY = (LOGIC << 24) | ((DESTINATION << 16) | (MODE | (SOURCE << 8)));
  if (KEY != ((u32)lbl_803755D0)) {
    GXSetBlendMode(MODE, SOURCE, DESTINATION, LOGIC);
    lbl_803755D0 = KEY;
  }
}
#pragma pop

/* tu file GXCacheCullMode */
#pragma push
#ifdef PORT_GAME_SDK
void GXSetCullMode(u32);
#endif

#pragma force_active on
// which sides of triangles are left out (GXCullMode)
void GXCacheCullMode(u32 SIDES) {
    if (SIDES != (u32) ((u32)lbl_803755CC)) {
        GXSetCullMode(SIDES);
        lbl_803755CC = SIDES;
    }
}
#pragma pop

/* tu file GXCacheNumChans */
#pragma push
#ifdef PORT_GAME_SDK
void GXSetNumChans(u8);
#endif

#pragma force_active on
// how many colour channels there are
void GXCacheNumChans(u8 COUNT) {
  if (COUNT != lbl_803755C8) {
    GXSetNumChans(COUNT);
    lbl_803755C8 = COUNT;
  }
}
#pragma pop

/* tu file GXCacheChanCtrl */
#pragma push
#ifdef PORT_GAME_SDK
void GXSetChanCtrl(s32 chan, u8 enable, s32 amb_src, s32 mat_src, u32 light_mask, s32 diff_fn, s32 attn_fn);
#endif

#pragma force_active on
// how the lights work on a channel: colour, alpha or both (GX_COLOR0A0). AMBIENT and MATERIAL say where the two colours come from
// (GXColorSrc)
void GXCacheChanCtrl(s32 CHANNEL, u8 IS_LIT, s32 AMBIENT, s32 MATERIAL, u32 LIGHT_MASK, s32 DIFFUSE, s32 ATTENUATION) {
  u32 KEY;

  switch (CHANNEL) {
  case GX_COLOR0A0:
    KEY = IS_LIT + (AMBIENT << 1) + (MATERIAL << 2) + (DIFFUSE << 3) + (ATTENUATION << 5) + (LIGHT_MASK << 7);
    if (((u32)lbl_803755C0) + (((u32)lbl_803755C4) << 16) != KEY + (KEY << 16)) {
      GXSetChanCtrl(CHANNEL, IS_LIT, AMBIENT, MATERIAL, LIGHT_MASK, DIFFUSE, ATTENUATION);
      lbl_803755C0 = KEY;
      lbl_803755C4 = KEY;
    }
    break;
  case GX_COLOR0:
    KEY = IS_LIT + (AMBIENT << 1) + (MATERIAL << 2) + (DIFFUSE << 3) + (ATTENUATION << 5) + (LIGHT_MASK << 7);
    if (((u32)lbl_803755C0) != KEY) {
      GXSetChanCtrl(CHANNEL, IS_LIT, AMBIENT, MATERIAL, LIGHT_MASK, DIFFUSE, ATTENUATION);
      lbl_803755C0 = KEY;
    }
    break;
  case GX_ALPHA0:
    KEY = IS_LIT + (AMBIENT << 1) + (MATERIAL << 2) + (DIFFUSE << 3) + (ATTENUATION << 5) + (LIGHT_MASK << 7);
    if (((u32)lbl_803755C4) != KEY) {
      GXSetChanCtrl(CHANNEL, IS_LIT, AMBIENT, MATERIAL, LIGHT_MASK, DIFFUSE, ATTENUATION);
      lbl_803755C4 = KEY;
    }
    break;
  default:
    GXSetChanCtrl(CHANNEL, IS_LIT, AMBIENT, MATERIAL, LIGHT_MASK, DIFFUSE, ATTENUATION);
    break;
  }
}
#pragma pop

/* tu file GXCacheMatColor */
#pragma push
#pragma force_active on
// the colour of the material of a channel
void GXCacheMatColor(s32 CHANNEL, GXColor COLOR) {
  u32 KEY = *(u32 *)&COLOR;

  switch (CHANNEL) {
  case GX_COLOR0:
  case GX_ALPHA0:
  case GX_COLOR0A0:
    if (((u32)lbl_803755BC) != KEY) {
      GXSetChanMatColor(CHANNEL, COLOR);
      lbl_803755BC = KEY;
    }
    break;
  default:
    GXSetChanAmbColor(CHANNEL, COLOR);
    break;
  }
}
#pragma pop

/* tu file GXCacheAmbColor */
#pragma push
#pragma force_active on
// the colour of the light that comes from everywhere
void GXCacheAmbColor(s32 CHANNEL, GXColor COLOR) {
  u32 KEY = *(u32 *)&COLOR;

  switch (CHANNEL) {
  case GX_COLOR0:
  case GX_ALPHA0:
  case GX_COLOR0A0:
    if (((u32)lbl_803755B8) != KEY) {
      GXSetChanAmbColor(CHANNEL, COLOR);
      lbl_803755B8 = KEY;
    }
    break;
  default:
    GXSetChanAmbColor(CHANNEL, COLOR);
    break;
  }
}
#pragma pop

/* tu file GXCacheTevSwapMode */
#pragma push
extern u32 lbl_8031C148[];
#ifdef PORT_GAME_SDK
void GXSetTevSwapMode(s32, s32, s32);
#endif

#pragma force_active on
// how a stage swaps the channels of the light and of its texture
void GXCacheTevSwapMode(s32 STAGE, s32 LIGHT_TABLE, s32 TEXTURE_TABLE) {
  u32 KEY = LIGHT_TABLE + (TEXTURE_TABLE << 16);
  if (KEY != lbl_8031C148[STAGE]) {
    GXSetTevSwapMode(STAGE, LIGHT_TABLE, TEXTURE_TABLE);
    lbl_8031C148[STAGE] = KEY;
  }
}
#pragma pop
