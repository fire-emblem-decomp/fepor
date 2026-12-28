#include "m2c/m2c_prelude.h"
#include "game/gfx/texture_palette.h"
#include "game/proto/system_functions.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/Prim2D.h"
#include "game/proto/icon_sheet.h"
#include "game/proto/file_cache.h"
#include "game/proto/texture_image.h"
#include "game/proto/arena.h"

#ifdef PORT_GAME_SDK
PORT_C_BEGIN
s64 OSGetTime(void);
void GXInitTlutObj(Gfx2DWords3 *, const void *, s32, u16);
PORT_C_END
#endif

// the host's half of icon_sheet.c. the two sheets are objects of these classes, both are pictures of window/icon.tpl: the small
// icons of items and skills, and the larger ones of a status

// how the 2d draw list takes a sheet, and the format of its palette
#define ICON_DRAW_FLAGS 0x11
#define PALETTE_RGB5A3 2

namespace {
struct IconSheet8005B028 final : IconSheet8005A498 {
  const char *path() const override { return "window/icon.tpl"; }
};

struct IconSheet8005AFE0 final : IconSheet8005A498 {
  const char *path() const override { return "window/icon.tpl"; }
  s32 texture_index() const override { return 1; }
  s32 sheet_width() const override { return 32 * 32; }
  s32 sheet_height() const override { return 96; }
  s32 rows() const override { return 2; }
  s32 tile_width() const override { return 32; }
  s32 tile_height() const override { return 32; }
};
}

IconSheet8005A498 *fepor_item_icon_sheet(void) {
  static IconSheet8005B028 ITEMS;
  return &ITEMS;
}

IconSheet8005A498 *fepor_status_icon_sheet(void) {
  static IconSheet8005AFE0 STATUS;
  return &STATUS;
}

PORT_C_ENTRY void IconSheetsConstruct(void) {
  fepor_item_icon_sheet();
  fepor_status_icon_sheet();
}

IconSheet8005A498::IconSheet8005A498()
  : RESOURCE(NULL), TEXTURE(), PALETTE(), TINTED_PALETTE(), PALETTE_DATA(NULL),
    TINTED_DATA(NULL), PALETTE_ENTRIES(0) {}

IconSheet8005A498::~IconSheet8005A498() {
  release();
}

// a sheet as it is when a class of its own does not say otherwise
const char *IconSheet8005A498::path() const { return NULL; }
s32 IconSheet8005A498::texture_index() const { return 0; }
s32 IconSheet8005A498::sheet_width() const { return 32 * 24; }
s32 IconSheet8005A498::sheet_height() const { return 10 * 24; }
s32 IconSheet8005A498::columns() const { return 32; }
s32 IconSheet8005A498::rows() const { return 10; }
s32 IconSheet8005A498::tile_width() const { return 24; }
s32 IconSheet8005A498::tile_height() const { return 24; }

void IconSheet8005A498::preload() {
  if (path() != NULL) CachePreload(const_cast<char *>(path()));
}

// loads the picture. one with a palette gets a second palette for the tint
void IconSheet8005A498::load() {
  if (RESOURCE != NULL || path() == NULL) return;
  RESOURCE = static_cast<ResFixHdr *>(CacheLoad(const_cast<char *>(path())));
  if (RESOURCE == NULL) return;
  resFixup(RESOURCE);
  const ResFixB *CLUT = PORT_PTR(ResFixB, TexturesGet(RESOURCE, texture_index())->b);
  if (CLUT == NULL) {
    TexturesInitTexObj(RESOURCE, &TEXTURE, texture_index());
    return;
  }
  TexturesInitTexObjCI(RESOURCE, &TEXTURE, &PALETTE, 0, texture_index());
  PALETTE_DATA = static_cast<const u8 *>(PORT_PTR(void, CLUT->data));
  PALETTE_ENTRIES = CLUT->numEntries;
  static char FILE[] = "";
  TINTED_DATA = static_cast<u8 *>(ArenaAlloc(PALETTE_ENTRIES * sizeof(u16), FILE, 0));
  if (TINTED_DATA != NULL) {
    GXInitTlutObj(&TINTED_PALETTE, TINTED_DATA, PORT_SDK_ENUM(GXTlutFmt, PALETTE_RGB5A3), PALETTE_ENTRIES);
  }
}

void IconSheet8005A498::release() {
  if (RESOURCE == NULL) return;
#ifdef PORT_AURORA
  GXDestroyTexObj(&TEXTURE);
  if (PALETTE_DATA != NULL) GXDestroyTlutObj(&PALETTE);
  if (TINTED_DATA != NULL) GXDestroyTlutObj(&TINTED_PALETTE);
#endif
  if (TINTED_DATA != NULL) ArenaFreeTagged(TINTED_DATA);
  CacheRelease(RESOURCE);
  RESOURCE = NULL;
  PALETTE_DATA = NULL;
  TINTED_DATA = NULL;
  PALETTE_ENTRIES = 0;
}

void IconSheet8005A498::select_texture(u16 FLAGS) {
  if (PALETTE_DATA != NULL) {
    Gfx2DStatePaletteTexture(&TEXTURE, &PALETTE, 0, FLAGS);
  } else {
    Gfx2DStateTexture(&TEXTURE, FLAGS);
  }
}

// icons count from 1
void IconSheet8005A498::quad(f32 X, f32 Y, s32 INDEX) {
  const s32 TILE = INDEX - 1;
  Gfx2DBeginDraw(1);
  Gfx2DSetPiece(X, Y, (TILE % columns()) * tile_width(), (TILE / columns()) * tile_height(),
    tile_width(), tile_height());
}

void IconSheet8005A498::draw(s32 X, s32 Y, s32 INDEX) {
  draw_tinted(X, Y, INDEX, lbl_8037A938);
}

// an active icon gets brighter and darker again, all the time
#define PULSE_TIME 600
#define HALF_PULSE (PULSE_TIME / 2)

void IconSheet8005A498::pulse(s32 X, s32 Y, s32 INDEX, u8 ACTIVE) {
  if (ACTIVE == 0) {
    draw(X, Y, INDEX);
    return;
  }
#ifdef PORT_AURORA
  const u32 TIME = static_cast<u32>(OSTicksToMilliseconds(OSGetTime())) % PULSE_TIME;
#else
  // 40500 ticks of the console's timer are a millisecond
  const u32 TIME = static_cast<u32>(OSGetTime() / 40500) % PULSE_TIME;
#endif
  const u8 LEVEL = TIME < HALF_PULSE ? Ease(0, 0.0f, 255.0f, TIME, HALF_PULSE)
                                     : Ease(0, 255.0f, 0.0f, TIME - HALF_PULSE, HALF_PULSE);
  const Col802FA7E8 COLOR = {{LEVEL, LEVEL, LEVEL, 0xFF}};
  draw_tinted(X, Y, INDEX, COLOR);
}

// adds a colour to the icon, through the second palette. only the solid entries (bit 15) get it, they have 5 bits for each colour
void IconSheet8005A498::draw_tinted(s32 X, s32 Y, s32 INDEX, Col802FA7E8 COLOR) {
  if (RESOURCE == NULL || INDEX == 0) return;
  Gfx2DStateBegin();
  if (TINTED_DATA != NULL && (COLOR.c.r || COLOR.c.g || COLOR.c.b)) {
    for (u16 i = 0; i < PALETTE_ENTRIES; ++i) {
      u16 PIXEL = port_get_be16(PALETTE_DATA + i * sizeof(u16));
      if (PIXEL & 0x8000) {
        u16 RED = ((PIXEL >> 10) & 31) + (COLOR.c.r >> 3);
        u16 GREEN = ((PIXEL >> 5) & 31) + (COLOR.c.g >> 3);
        u16 BLUE = (PIXEL & 31) + (COLOR.c.b >> 3);
        if (RED > 31) RED = 31;
        if (GREEN > 31) GREEN = 31;
        if (BLUE > 31) BLUE = 31;
        PIXEL = 0x8000 | (RED << 10) | (GREEN << 5) | BLUE;
      }
      port_put_be16(TINTED_DATA + i * sizeof(u16), PIXEL);
    }
#ifdef PORT_AURORA
    GXInitTlutObjData(&TINTED_PALETTE, TINTED_DATA);
#endif
    Gfx2DStatePaletteTexture(&TEXTURE, &TINTED_PALETTE, 0, ICON_DRAW_FLAGS);
  } else {
    select_texture(ICON_DRAW_FLAGS);
  }
  Gfx2DStateEnd();
  quad(X, Y, INDEX);
  Gfx2DEndDraw();
}

void IconSheet8005A498::draw_alpha(u8 ALPHA, s32 INDEX, f32 X, f32 Y) {
  if (RESOURCE == NULL || INDEX == 0) return;
  Gfx2DStateBegin();
  select_texture(ICON_DRAW_FLAGS);
  Gfx2DStateEnd();
  quad(X, Y, INDEX);
  Gfx2DSetDrawAlpha(ALPHA);
  Gfx2DEndDraw();
}

void IconSheet8005A498::draw_transformed(u8 ALPHA, s32 FLAGS, s32 INDEX, f32 X, f32 Y, f32 Z) {
  if (RESOURCE == NULL || INDEX == 0) return;
  Gfx2DStateBegin();
  Gfx2DStateTransform(X, Y, Z, 1.0f);
  Gfx2DStateTexture(&TEXTURE, FLAGS);
  Gfx2DStateEnd();
  quad(0.0f, 0.0f, INDEX);
  Gfx2DSetColor(0xFF, 0xFF, 0xFF, ALPHA);
  Gfx2DEndDraw();
}

// the names the rest of the game calls these by
void IconSheetPulse(IconSheet8005A498 *SHEET, s32 X, s32 Y, s32 INDEX, u8 ACTIVE) {
  SHEET->pulse(X, Y, INDEX, ACTIVE);
}

void IconSheetDraw(IconSheet8005A498 *SHEET, s32 X, s32 Y, s32 INDEX) {
  SHEET->draw(X, Y, INDEX);
}

void IconSheetLoad(IconSheet8005A498 *SHEET) {
  SHEET->load();
}
