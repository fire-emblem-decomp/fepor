#include "m2c/m2c_prelude.h"
#include "game/widget_and_panel_vtbl.h"
#include "game/widget/layer_record.h"
#include "game/widget/layout_items.h"
#include "game/proto/widget_functions.h"
#include "game/proto/texture_cells.h"

#pragma cplusplus on
#include "game/widget/finder_string.h"
#include "game/widget/res_iface.h"
#include "game/widget/texdb_class_views.h"
#include "game/proto/widget_functions.h"
#ifndef __MWERKS__
#ifdef PORT_AURORA
#include <new>
#else
inline void *operator new(PORT_SIZE_T, void *STORAGE) { return STORAGE; }
#endif
#endif

extern "C" {
#ifdef PORT_GAME_SDK
u32 strlen(const char *TEXT);
#endif
#ifdef __MWERKS__
void *StrAssignChars(void *TEXT, sptr FROM, u32 LENGTH);
void *LayoutFindTexture(void *LAYOUT, Str0 *NAME);
#endif
extern char PICTURE_STRINGS[];
extern const f32 lbl_80378258; // 0
extern f32 lbl_80378270; // 0.5

#define TEXTURE_KEY PICTURE_STRINGS // "texName"
#define CELL_KEY (PICTURE_STRINGS + 8) // "cell"
#define SCALE_KEY (PICTURE_STRINGS + 0xD) // "scale"
#define FLIP_KEY (PICTURE_STRINGS + 0x13) // "flip_h"
#define CENTER_KEY (PICTURE_STRINGS + 0x1A) // "center"
#define PAGE_KEY (PICTURE_STRINGS + 0x21) // "page"

#pragma force_active on
#ifdef __MWERKS__
// draws a picture, where its layer is and as transparent as that. SCALE 0 is its own size
void PictureDraw(Picture800E2BBC *PICTURE, sptr CONTEXT) {
  Widget800E3540 *WIDGET = &PICTURE->BASE;
  Layer800DC908 *LAYER;
  s32 X;
  s32 Y;
  s32 ALPHA;

  if (PICTURE->TEXTURE != NULL) {
    LAYER = (Layer800DC908 *)WIDGET->BASE.LAYERRES;
    X = LAYER->WAVE + (f32)(LAYER->SIZE[0] + (WIDGET->X - PICTURE->CENTER_X));
    Y = LAYER->SIZE[1] + (WIDGET->Y - PICTURE->CENTER_Y);
    ALPHA = LAYER->OPACITY * WIDGET->UA;
    if (lbl_80378258 == PICTURE->SCALE) {
      if (PICTURE->FLIP_H != 0) {
        TextureDrawCellFlipped(PICTURE->TEXTURE, (void *)CONTEXT, PICTURE->CELL, X, Y, WIDGET->F44, WIDGET->UR, WIDGET->UG, WIDGET->UB, ALPHA, PICTURE->PAGE);
      } else {
        TextureDrawCell(PICTURE->TEXTURE, (void *)CONTEXT, PICTURE->CELL, X, Y, WIDGET->F44, WIDGET->UR, WIDGET->UG, WIDGET->UB, ALPHA, PICTURE->PAGE);
      }
    } else {
      TextureDrawCellScaled(PICTURE->TEXTURE, (void *)CONTEXT, PICTURE->CELL, X, Y, WIDGET->F44, WIDGET->UR, PICTURE->SCALE, WIDGET->UG, WIDGET->UB, ALPHA, PICTURE->PAGE);
    }
  }
}

static inline void clear_text(StrRaw *TEXT) {
  TEXT->size = 0;
  TEXT->cap = 0;
  TEXT->data = 0;
  TEXT->cap = 0;
}

static inline void set_text(StrRaw *TEXT, const char *FROM) {
  StrAssignChars(TEXT, (sptr)FROM, strlen(FROM));
}

// makes a picture from its entry in a layout file
Picture800E2BBC *PictureCreate(Picture800E2BBC *PICTURE, void *SOURCE, void *CONFIG) {
  void *LAYOUT;
  s32 CENTERED;
  StrRaw NAMES; // nothing is ever put into it, the original has it too

  PlacedWidgetConstruct(&PICTURE->BASE, SOURCE, CONFIG);
  PICTURE->BASE.BASE.VT = VTABLE_ADDRESS8028EBB8(PICTURE_VTABLE);
  clear_text(&PICTURE->TEXTURE_NAME);
  LAYOUT = PICTURE->BASE.BASE.RES;
  clear_text(&NAMES);
  set_text(&PICTURE->TEXTURE_NAME, TexDbFind(CONFIG, Str(TEXTURE_KEY)).s);
  PICTURE->CELL = TexDbFind(CONFIG, Str(CELL_KEY)).i;
  PICTURE->SCALE = TexDbFind(CONFIG, Str(SCALE_KEY)).f;
  PICTURE->FLIP_H = TexDbFind(CONFIG, Str(FLIP_KEY)).i;
  CENTERED = TexDbFind(CONFIG, Str(CENTER_KEY)).i;
  PICTURE->PAGE = TexDbFind(CONFIG, Str(PAGE_KEY)).i;
  if (CENTERED != 0) {
    void *TEXTURE = LayoutFindTexture(LAYOUT, (Str0 *)&PICTURE->TEXTURE_NAME);
    if (lbl_80378258 == PICTURE->SCALE) {
      PICTURE->CENTER_X = TextureGetCellWidth(TEXTURE) / 2;
      PICTURE->CENTER_Y = TextureGetCellHeight(TEXTURE) / 2;
    } else {
      f32 WIDTH = PICTURE->SCALE * TextureGetCellWidth(TEXTURE);
      PICTURE->CENTER_X = WIDTH * lbl_80378270;
      f32 HEIGHT = PICTURE->SCALE * TextureGetCellHeight(TEXTURE);
      PICTURE->CENTER_Y = HEIGHT * lbl_80378270;
    }
  } else {
    PICTURE->CENTER_Y = 0;
    PICTURE->CENTER_X = 0;
  }
  PICTURE->TEXTURE = LayoutFindTexture(LAYOUT, (Str0 *)&PICTURE->TEXTURE_NAME);
  ((Str *)&NAMES)->~Str();
  return PICTURE;
}
}
#pragma force_active off
#else
void PictureSetCell(Picture800E2BBC *PICTURE, s32 CELL) {
  PICTURE->CELL = CELL;
}

void PictureDraw(Picture800E2BBC *PICTURE, sptr CONTEXT) {
  PICTURE->Picture800E2BBC::v3((void *)CONTEXT);
}

void *PictureCreate(void *STORAGE, void *SOURCE, void *CONFIG) {
  return ::new (STORAGE) Picture800E2BBC(static_cast<ResIface *>(SOURCE), static_cast<Rec800C9A50 *>(CONFIG));
}
}

Picture800E2BBC::Picture800E2BBC(ResIface *SOURCE, Rec800C9A50 *DB)
  : Widget800E3540(SOURCE, DB), TEXTURE_NAME(), TEXTURE(NULL), CELL(0), FLIP_H(0), SCALE(0),
    CENTER_X(0), CENTER_Y(0), PAGE(0) {
  port_str_init(&TEXTURE_NAME, port_texdb_value(DB, TEXTURE_KEY).s);
  CELL = port_texdb_value(DB, CELL_KEY).i;
  SCALE = port_texdb_value(DB, SCALE_KEY).f;
  FLIP_H = port_texdb_value(DB, FLIP_KEY).i;
  const s32 CENTERED = port_texdb_value(DB, CENTER_KEY).i;
  PAGE = port_texdb_value(DB, PAGE_KEY).i;
  if (SOURCE != NULL) TEXTURE = static_cast<Widget800E4084 *>(SOURCE->v2("Texture", TEXTURE_NAME.data));
  if (CENTERED && TEXTURE != NULL) {
    CENTER_X = SCALE == lbl_80378258 ? TEXTURE->CELLW / 2 : (s32)(SCALE * TEXTURE->CELLW * lbl_80378270);
    CENTER_Y = SCALE == lbl_80378258 ? TEXTURE->CELLH / 2 : (s32)(SCALE * TEXTURE->CELLH * lbl_80378270);
  }
}

Picture800E2BBC::~Picture800E2BBC() {
  port_str_destroy(&TEXTURE_NAME, -1);
}

void Picture800E2BBC::v3(void *CONTEXT) {
  const Layer800DC908 *LAYER_WIDGET = static_cast<const Layer800DC908 *>(LAYERRES);
  if (TEXTURE == NULL || LAYER_WIDGET == NULL) return;
  const s32 LEFT = LAYER_WIDGET->WAVE + (f32)(LAYER_WIDGET->SIZE[0] + (X - CENTER_X));
  const s32 TOP = LAYER_WIDGET->SIZE[1] + Y - CENTER_Y;
  const s32 ALPHA = LAYER_WIDGET->OPACITY * (u8)A;
  if (SCALE == lbl_80378258) {
    if (FLIP_H) {
      TextureDrawCellFlipped(TEXTURE, CONTEXT, CELL, LEFT, TOP, F44, R, G, B, ALPHA, PAGE);
    } else {
      TextureDrawCell(TEXTURE, CONTEXT, CELL, LEFT, TOP, F44, R, G, B, ALPHA, PAGE);
    }
  } else {
    TextureDrawCellScaled(TEXTURE, CONTEXT, CELL, LEFT, TOP, F44, R, SCALE, G, B, ALPHA, PAGE);
  }
}

#include "game/proto/picture_slots.h"
#endif
