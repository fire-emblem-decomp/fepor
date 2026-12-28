#ifdef __MWERKS__
#include "m2c/m2c_prelude.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/texture_image.h"
#include "game/proto/arena.h"
#include "game/gfx/texture_palette.h"
#include "game/gfx/icon_color.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
PORT_SECTION(".sdata2") const Col802FA7E8 lbl_80377490__raw = {{0x00, 0x00, 0x00, 0xFF}};
#define lbl_80377490 lbl_80377490__raw
#pragma push
#pragma cplusplus on
#include "game/proto/icon_sheet.h"
#include "game/proto/system_functions.h"
extern "C" {
void IconSheetDrawTransformed(Icon802FA7E8 *SHEET, u8 ALPHA, s32 FLAGS, s32 INDEX, f32 X, f32 Y, f32 Z);
void IconSheetDrawAlpha(Icon802FA7E8 *SHEET, u8 ALPHA, s32 INDEX, f32 X, f32 Y);
void IconSheetDrawTinted(Icon802FA7E8 *SHEET, s32 X, s32 Y, s32 INDEX, u8 *COLOR);
void IconSheetLoad(Icon802FA7E8 *SHEET);
void IconSheetPreload(Icon802FA7E8 *SHEET);
}
#pragma pop
void IconSheetRelease(IconSheet8005A498Native *SHEET);
#include "game/gfx/icon_sheet_tables.h"
extern void * lbl_8028FBA4[];
static void tu_pool_lbl_80273C48(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "";
  P[5] = "window/icon.tpl";
}

// a sheet as it is when a class of its own does not say otherwise: the picture's number, its width and height, how many icons
// stand beside and below each other, and the size of one

/* tu file IconSheetGetTextureIndex */
#pragma push
#pragma force_active on
s32 IconSheetGetTextureIndex(void) {
  return 0;
}
#pragma pop

/* tu file IconSheetGetWidth */
#pragma push
#pragma force_active on
s32 IconSheetGetWidth(void) {
  return 32 * 24;
}
#pragma pop

/* tu file IconSheetGetHeight */
#pragma push
#pragma force_active on
s32 IconSheetGetHeight(void) {
  return 10 * 24;
}
#pragma pop

/* tu file IconSheetGetColumns */
#pragma push
#pragma force_active on
s32 IconSheetGetColumns(void) {
  return 32;
}
#pragma pop

/* tu file IconSheetGetRows */
#pragma push
#pragma force_active on
s32 IconSheetGetRows(void) {
  return 10;
}
#pragma pop

/* tu file IconSheetGetTileWidth */
#pragma push
#pragma force_active on
s32 IconSheetGetTileWidth(void) {
  return 24;
}
#pragma pop

/* tu file IconSheetGetTileHeight */
#pragma push
#pragma force_active on
s32 IconSheetGetTileHeight(void) {
  return 24;
}
#pragma pop

#pragma push
#pragma force_active on
// the vtable of the plain sheet, in the order of Icon802FA7E8
PORT_SECTION(".data") void * lbl_8028FB38[18] = {(void *)0x00000000, (void *)0x00000000, (void *)&IconSheetPreload, (void *)&IconSheetLoad, (void *)&IconSheetRelease, (void *)&IconSheetDraw, (void *)&IconSheetPulse, (void *)&IconSheetDrawTinted, (void *)&IconSheetDrawAlpha, (void *)&IconSheetDrawTransformed, (void *)0x00000000, (void *)&IconSheetGetTextureIndex, (void *)&IconSheetGetWidth, (void *)&IconSheetGetHeight, (void *)&IconSheetGetColumns, (void *)&IconSheetGetRows, (void *)&IconSheetGetTileWidth, (void *)&IconSheetGetTileHeight};
#pragma pop

#else
#include "icon_sheet_host.inc"
#endif
#include "game/item/item_ids.h"

/* tu file IconOfWeaponKind */
#pragma push
#pragma force_active on
// the icon of a kind of weapon. light magic and staves share a kind but have an icon each
#ifdef __MWERKS__
s32 IconOfWeaponKind(IconSheet8005A498Native *SHEET, u8 KIND, u8 STAFF) {
#else
s32 IconOfWeaponKind(IconSheet8005A498 *SHEET, u8 KIND, u8 STAFF) {
#endif
  switch (KIND) {
  case ITEM_KIND_SWORD:
  case ITEM_KIND_KNIFE:
    return 0x10;
  case ITEM_KIND_LANCE:
    return 0x11;
  case ITEM_KIND_AXE:
    return 0x12;
  case ITEM_KIND_BOW:
    return 0x13;
  case ITEM_KIND_FLAME:
    return 0x15;
  case ITEM_KIND_THUNDER:
    return 0x17;
  case ITEM_KIND_WIND:
    return 0x16;
  case ITEM_KIND_ROD:
    if (STAFF != 0) {
      return 0x18;
    }
    return 0x14;
  }
  return 0;
}
#pragma pop

#ifdef __MWERKS__
/* tu file IconSheetDrawTransformed */
#pragma push
#pragma cplusplus on
extern "C" {
void Gfx2DStateBegin(void);
void Gfx2DStateTransform(f32 X, f32 Y, f32 Z, f32 SCALE);
void Gfx2DStateTexture(void *TEXTURE, s32 FLAGS);
void Gfx2DStatePaletteTexture(void *TEXTURE, void *PALETTE, s32 SLOT, s32 FLAGS);
void Gfx2DStateEnd(void);
void Gfx2DBeginDraw(u8 COUNT);
void Gfx2DSetPiece(f32 X, f32 Y, f32 U, f32 V, f32 WIDTH, f32 HEIGHT);
void Gfx2DSetDrawAlpha(u8 ALPHA);
void Gfx2DSetColor(u8 RED, u8 GREEN, u8 BLUE, u8 ALPHA);
void Gfx2DEndDraw(void);

#pragma push
#pragma force_active on
// draws an icon at a depth of its own, see-through, with the caller's draw flags
void IconSheetDrawTransformed(Icon802FA7E8 *SHEET, u8 ALPHA, s32 FLAGS, s32 INDEX, f32 X, f32 Y, f32 Z) {
  f32 U;
  f32 V;
  if (INDEX != 0) {
    Gfx2DStateBegin();
    Gfx2DStateTransform(X, Y, Z, 1.0f);
    Gfx2DStateTexture(&SHEET->STATE.TEXTURE, FLAGS);
    Gfx2DStateEnd();
    U = (f32)(((INDEX - 1) % SHEET->columns()) * SHEET->tile_width());
    V = (f32)(((INDEX - 1) / SHEET->columns()) * SHEET->tile_height());
    Gfx2DBeginDraw(1);
    Gfx2DSetPiece(0.0f, 0.0f, U, V, (f32)SHEET->tile_width(), (f32)SHEET->tile_height());
    Gfx2DSetColor(0xff, 0xff, 0xff, ALPHA);
    Gfx2DEndDraw();
  }
}
#pragma pop
}
#pragma pop

/* tu file IconSheetDrawAlpha */
#pragma push
#pragma cplusplus on
extern "C" {
#pragma push
#pragma force_active on
// draws an icon see-through
void IconSheetDrawAlpha(Icon802FA7E8 *SHEET, u8 ALPHA, s32 INDEX, f32 X, f32 Y) {
  f32 U;
  f32 V;
  if (INDEX != 0) {
    Gfx2DStateBegin();
    if (SHEET->STATE.HAS_PALETTE) {
      Gfx2DStatePaletteTexture(&SHEET->STATE.TEXTURE, &SHEET->STATE.PALETTE, 0, 0x11);
    } else {
      Gfx2DStateTexture(&SHEET->STATE.TEXTURE, 0x11);
    }
    Gfx2DStateEnd();
    U = (f32)(((INDEX - 1) % SHEET->columns()) * SHEET->tile_width());
    V = (f32)(((INDEX - 1) / SHEET->columns()) * SHEET->tile_height());
    Gfx2DBeginDraw(1);
    Gfx2DSetPiece(X, Y, U, V, (f32)SHEET->tile_width(), (f32)SHEET->tile_height());
    Gfx2DSetDrawAlpha(ALPHA);
    Gfx2DEndDraw();
  }
}
#pragma pop
}
#pragma pop

/* tu file IconSheetDrawTinted */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" {
void *GXGetTlutObjData(void *);
u16 GXGetTlutObjNumEntries(void *);
#ifdef PORT_GAME_SDK
void *memcpy(void *, const void *, u32);
void DCFlushRange(void *, u32);
#endif
}

#pragma optimization_level 3
extern "C" {
#pragma push
#pragma force_active on
// draws an icon with a colour added to it. the colour goes into a copy of the palette, 5 bits for each of red, green and
// blue, and leaves the transparent entries alone
void IconSheetDrawTinted(Icon802FA7E8 *SHEET, s32 X, s32 Y, s32 INDEX, u8 *COLOR) {
  f32 U;
  f32 V;
  if (INDEX != 0) {
    Gfx2DStateBegin();
    if (SHEET->STATE.HAS_PALETTE) {
      if (COLOR[0] == 0 && COLOR[1] == 0 && COLOR[2] == 0) {
        Gfx2DStatePaletteTexture(&SHEET->STATE.TEXTURE, &SHEET->STATE.PALETTE, 0, 0x11);
      } else {
        u16 COUNT;
        uptr BYTES;
        s32 i;
        BYTES = (uptr)GXGetTlutObjData(&SHEET->STATE.PALETTE);
        COUNT = GXGetTlutObjNumEntries(&SHEET->STATE.PALETTE);
        void *COLORS = (void *)(BYTES + 0x80000000);
        BYTES = COUNT * 2;
        memcpy(SHEET->STATE.TINTED_DATA, COLORS, BYTES);
        for (i = 0; i < COUNT; i++) {
          u16 ENTRY = SHEET->STATE.TINTED_DATA[i];
          if (ENTRY & 0x8000) {
            u16 RED = (ENTRY & 0x7C00) >> 10;
            u16 GREEN = (ENTRY & 0x3E0) >> 5;
            u16 BLUE = ENTRY & 0x1F;
            RED += COLOR[0] >> 3;
            if (RED > 0x1F) RED = 0x1F;
            GREEN += COLOR[1] >> 3;
            if (GREEN > 0x1F) GREEN = 0x1F;
            BLUE += COLOR[2] >> 3;
            if (BLUE > 0x1F) BLUE = 0x1F;
            SHEET->STATE.TINTED_DATA[i] = 0x8000 | (RED << 10) | (GREEN << 5) | BLUE;
          }
        }
        DCFlushRange(SHEET->STATE.TINTED_DATA, COUNT * 2);
        Gfx2DStatePaletteTexture(&SHEET->STATE.TEXTURE, &SHEET->STATE.TINTED_PALETTE, 0, 0x11);
      }
    } else {
      Gfx2DStateTexture(&SHEET->STATE.TEXTURE, 0x11);
    }
    Gfx2DStateEnd();
    U = (f32)(((INDEX - 1) % SHEET->columns()) * SHEET->tile_width());
    V = (f32)(((INDEX - 1) / SHEET->columns()) * SHEET->tile_height());
    Gfx2DBeginDraw(1);
    Gfx2DSetPiece((f32)X, (f32)Y, U, V, (f32)SHEET->tile_width(), (f32)SHEET->tile_height());
    Gfx2DEndDraw();
  }
}
#pragma pop
}
#pragma pop

/* tu file IconSheetPulse */
#pragma push
#pragma cplusplus on

#ifdef PORT_GAME_SDK
typedef Col802FA7E8 GXColor;
#endif
extern "C" {
#ifdef PORT_GAME_SDK
s64 OSGetTime(void);
#endif

static inline GXColor gray(u8 LEVEL) {
  GXColor COLOR;
  COLOR = lbl_80377490;
  COLOR.c.r = LEVEL;
  COLOR.c.g = LEVEL;
  COLOR.c.b = LEVEL;
  return COLOR;
}
}

#pragma force_active on
extern "C" {
// draws an icon that lights up and fades again every 600 milliseconds, or a still one
void IconSheetPulse(IconSheet8005A498Native *ICON, s32 X, s32 Y, s32 INDEX, u8 ACTIVE) {
  u32 TIME;
  u8 LEVEL;

  if (ACTIVE == 0) {
    ((Icon802FA7E8 *)ICON)->draw(X, Y, INDEX);
    return;
  }
  TIME = (u32)(OSGetTime() / (*(u32 *)0x800000F8 / 4 / 1000)) % 600;
  if (TIME < 300) {
    LEVEL = Ease(0, (0.0f), (255.0f), TIME, (300.0f));
  } else {
    LEVEL = Ease(0, (255.0f), (0.0f), TIME - 300, (300.0f));
  }
  ((Icon802FA7E8 *)ICON)->draw_tinted(X, Y, INDEX, gray(LEVEL));
}
}
#pragma pop

/* tu file IconSheetDraw */
#pragma push
#pragma cplusplus on

extern "C" {
#pragma push
#pragma force_active on
void IconSheetDraw(IconSheet8005A498Native *ICON, s32 X, s32 Y, s32 INDEX) {
  ((Icon802FA7E8 *)ICON)->draw_tinted(X, Y, INDEX, lbl_8037A938);
}
#pragma pop
}
#pragma pop

/* tu file IconSheetRelease */
#pragma push
#pragma force_active on
void IconSheetRelease(IconSheet8005A498Native *SHEET) {
  if (SHEET->STATE.RESOURCE != NULL) {
    TexturesReleaseSlot(&SHEET->STATE.RESOURCE);
  }
}
#pragma pop

/* tu file IconSheetLoad */
#pragma push
#pragma cplusplus on

extern "C" {
#ifdef PORT_GAME_SDK
void GXInitTlutObj(void *obj, void *lut, s32 fmt, u16 n);
#endif

#pragma push
#pragma force_active on
// loads the sheet, with room for the tinted palette when the picture has one
void IconSheetLoad(Icon802FA7E8 *SHEET) {
  u16 COUNT;

  if (SHEET->STATE.RESOURCE == NULL) {
    TexturesLoadSlot(&SHEET->STATE.RESOURCE, SHEET->path());
    if (PORT_PTR(ResFixB, TexturesGet(SHEET->STATE.RESOURCE, SHEET->texture_index())->b) != NULL) {
      SHEET->STATE.HAS_PALETTE = 1;
      TexturesInitTexObjCI(SHEET->STATE.RESOURCE, &SHEET->STATE.TEXTURE, &SHEET->STATE.PALETTE, 0, SHEET->texture_index());
      GXGetTlutObjData(&SHEET->STATE.PALETTE);
      COUNT = GXGetTlutObjNumEntries(&SHEET->STATE.PALETTE);
      SHEET->STATE.TINTED_DATA = (u16 *)ArenaAlloc(COUNT * 2, "", 0);
      GXInitTlutObj(&SHEET->STATE.TINTED_PALETTE, SHEET->STATE.TINTED_DATA, 2, COUNT);
    } else {
      SHEET->STATE.HAS_PALETTE = 0;
      TexturesInitTexObj(SHEET->STATE.RESOURCE, &SHEET->STATE.TEXTURE, SHEET->texture_index());
    }
  }
}
#pragma pop
}
#pragma pop

/* tu file IconSheetPreload */
#pragma push
#pragma cplusplus on
extern "C" {
void CachePreload(void *PATH);

#pragma push
#pragma force_active on
// has the sheet's file loaded ahead
void IconSheetPreload(Icon802FA7E8 *SHEET) {
  CachePreload(SHEET->path());
}
#pragma pop
}
#pragma pop

/* tu file IconSheetsConstruct */
#pragma push
#pragma push
#pragma force_active on
// the constructors of both sheets. the first table is the plain sheet's, then comes its own
void IconSheetsConstruct(void) {
  lbl_802FA7E8->DISPATCH = lbl_8028FB38;
  lbl_802FA7E8->DISPATCH = lbl_8028FBEC;
  lbl_802FA830->DISPATCH = lbl_8028FB38;
  lbl_802FA830->DISPATCH = lbl_8028FBA4;
}
#pragma pop

// its .ctors entry belongs to this unit
#pragma force_active on
PORT_CTOR_ENTRY static void *const IconSheetsConstruct__ctor = (void *)IconSheetsConstruct;
#pragma pop

// the second sheet

/* tu file StatusIconSheetGetPath */
#pragma push
#pragma force_active on
char *StatusIconSheetGetPath(void) {
  return "window/icon.tpl";
}
#pragma pop

/* tu file StatusIconSheetGetTextureIndex */
#pragma push
#pragma force_active on
s32 StatusIconSheetGetTextureIndex(void) {
  return 1;
}
#pragma pop

/* tu file StatusIconSheetGetWidth */
#pragma push
#pragma force_active on
s32 StatusIconSheetGetWidth(void) {
  return 32 * 32;
}
#pragma pop

/* tu file StatusIconSheetGetHeight */
#pragma push
#pragma force_active on
s32 StatusIconSheetGetHeight(void) {
  return 96;
}
#pragma pop

/* tu file StatusIconSheetGetColumns */
#pragma push
#pragma force_active on
s32 StatusIconSheetGetColumns(void) {
  return 32;
}
#pragma pop

/* tu file StatusIconSheetGetRows */
#pragma push
#pragma force_active on
s32 StatusIconSheetGetRows(void) {
  return 2;
}
#pragma pop

/* tu file StatusIconSheetGetTileWidth */
#pragma push
#pragma force_active on
s32 StatusIconSheetGetTileWidth(void) {
  return 32;
}
#pragma pop

/* tu file StatusIconSheetGetTileHeight */
#pragma push
#pragma force_active on
s32 StatusIconSheetGetTileHeight(void) {
  return 32;
}
#pragma pop

// the sheet of the items

/* tu file ItemIconSheetGetPath */
#pragma push
#pragma force_active on
char *ItemIconSheetGetPath(void) {
  return "window/icon.tpl";
}
#pragma pop
#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8028FBA4[18] = {(void *)0x00000000, (void *)0x00000000, (void *)&IconSheetPreload, (void *)&IconSheetLoad, (void *)&IconSheetRelease, (void *)&IconSheetDraw, (void *)&IconSheetPulse, (void *)&IconSheetDrawTinted, (void *)&IconSheetDrawAlpha, (void *)&IconSheetDrawTransformed, (void *)&StatusIconSheetGetPath, (void *)&StatusIconSheetGetTextureIndex, (void *)&StatusIconSheetGetWidth, (void *)&StatusIconSheetGetHeight, (void *)&StatusIconSheetGetColumns, (void *)&StatusIconSheetGetRows, (void *)&StatusIconSheetGetTileWidth, (void *)&StatusIconSheetGetTileHeight};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8028FBEC[19] = {(void *)0x00000000, (void *)0x00000000, (void *)&IconSheetPreload, (void *)&IconSheetLoad, (void *)&IconSheetRelease, (void *)&IconSheetDraw, (void *)&IconSheetPulse, (void *)&IconSheetDrawTinted, (void *)&IconSheetDrawAlpha, (void *)&IconSheetDrawTransformed, (void *)&ItemIconSheetGetPath, (void *)&IconSheetGetTextureIndex, (void *)&IconSheetGetWidth, (void *)&IconSheetGetHeight, (void *)&IconSheetGetColumns, (void *)&IconSheetGetRows, (void *)&IconSheetGetTileWidth, (void *)&IconSheetGetTileHeight, (void *)0x00000000};
#pragma pop

#endif
