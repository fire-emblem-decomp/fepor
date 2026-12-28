#include "m2c/m2c_prelude.h"
#include "game/window_and_item_vtbl.h"
#include "game/widget_and_panel_vtbl.h"
#include "game/menu/ref_window_vtbl.h"
#include "game/native_vtbl.h"
#include "game/menu/window_record.h"
#include "game/game_new.h"
#include "game/gfx/gfx2d_actions.h"
#include "game/mtx.h"
#include "game/port_wide.h"
#include "game/proto/model_functions.h"
#include "game/proto/menu_functions_apart.h"
#include "game/proto/Prim2D.h"
#include "game/proto/text_draw.h"
#include "game/proto/file_cache.h"
#include "game/proto/GActor.h"
#include "game/proto/tex_db.h"
#include "game/proto/unit_summary.h"
#include "game/proto/bases_draw.h"
#pragma cplusplus on
#include "game/bases/forge_preview_window.h"
#include "game/str_class_views.h"
#include "game/menu/window_client_position.h"

// the window of the forge with the model of the weapon, and the first half of the window with the picked item (V802A0384), which
// goes on in item_window_item_style.c

extern "C" {
void WeaponSetForgeColor(void *MODEL, sptr SLOT);
void DrawItem(ItemSlot *SLOT, s32 STYLE, s32 X, s32 Y);
#ifdef PORT_GAME_SDK
#ifdef __MWERKS__
// three rows are enough for the perspective, that is the room the original has for it
typedef Mtx Projection;
#else
typedef Mtx44 Projection;
#endif
void C_MTXPerspective(Projection MATRIX, f32 FIELD_OF_VIEW, f32 ASPECT, f32 NEAREST, f32 FURTHEST);
void GXSetProjection(Projection MATRIX, s32 TYPE);
void GXGetViewportv(f32 *VIEWPORT);
void GXSetViewport(f32 X, f32 Y, f32 WIDTH, f32 HEIGHT, f32 NEAREST, f32 FURTHEST);
void PSMTXScale(Mtx MATRIX, f32 X, f32 Y, f32 Z);
void PSMTXTransApply(Mtx FROM, Mtx TO, f32 X, f32 Y, f32 Z);
int sprintf(char *TEXT, const char *FORMAT, ...);
u32 strlen(const char *TEXT);
#else
typedef Mtx44 Projection;
#endif

extern char lbl_80283930[];
}
#define PATH_FORMAT (lbl_80283930 + 0x8) // "%sforge/"
#define WEAPON_FOLDER (lbl_80283930 + 0x11) // "xwp/"
#define PACKED_SUFFIX (lbl_80283930 + 0x16) // "_b.cmp"
#define SKELETON_SUFFIX (lbl_80283930 + 0x1D) // "_b.g"
#define MODEL_SUFFIX (lbl_80283930 + 0x22) // "_b.gs"
#define TEXTURES_SUFFIX (lbl_80283930 + 0x28) // "_b.tpl"

// a whole number, 2 for this window
static inline s32 aspect(s16 WIDTH, s16 HEIGHT) {
#ifndef __MWERKS__
  if (HEIGHT == 0) {
    return 0;
  }
#endif
  return WIDTH / HEIGHT;
}

#pragma use_lmw_stmw on
#pragma force_active on
// draws the model with a camera of its own, when the 2d queue gets to it
extern "C" void ForgePreviewDrawNow(V802A0350 *WINDOW) {
  f32 VIEWPORT[6];
  Projection PROJECTION;
  s16 WIDTH;
  s16 HEIGHT;
  s16 X;
  s16 Y;

  X = WINDOW->LEFT + WINDOW->CLIENT_LEFT;
  Y = WINDOW->TOP + WINDOW->CLIENT_TOP;
  WIDTH = WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT;
  HEIGHT = WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP;
  C_MTXPerspective(PROJECTION, 30.0f, aspect(WIDTH, HEIGHT), 1.0f, 1000.0f);
  GXSetProjection(PROJECTION, PORT_SDK_ENUM(GXProjectionType, 0));
  GXGetViewportv(VIEWPORT);
  GXSetViewport(PORT_2D_X(X), Y, WIDTH, HEIGHT, VIEWPORT[4], VIEWPORT[5]);
  ActorDrawNow((sptr)WINDOW->MODEL);
  GXSetViewport(VIEWPORT[0], VIEWPORT[1], VIEWPORT[2], VIEWPORT[3], VIEWPORT[4], VIEWPORT[5]);
}

#ifndef __MWERKS__
extern "C" void port_gfx2d_80192564(void *ARGUMENT) {
  ForgePreviewDrawNow(static_cast<V802A0350 *>(ARGUMENT));
}
#endif

// V4 of the window
extern "C" void ForgePreviewDraw(V802A0350 *WINDOW, BasesListProc *OWNER) {
  if (WINDOW->SHOW_FRAME) {
    WINDOW->V9(OWNER);
  }
  WINDOW->V10(OWNER);
}

static inline void set_clip(V802A0350 *WINDOW, s16 WIDTH, s16 HEIGHT) {
  WINDOW->CLIP_START.X = 0;
  WINDOW->CLIP_START.Y = 0;
  WINDOW->CLIP_END.X = WIDTH;
  WINDOW->CLIP_END.Y = HEIGHT;
}

#ifdef __MWERKS__
#define WINDOW_ALPHA(WINDOW) (*(u8 (*)(V8029C298 *))&(*(u8 (*)(V8029C298 *))&WindowAlpha))(WINDOW)
#else
#define WINDOW_ALPHA(WINDOW) (u8)WindowAlpha(WINDOW)
#endif

// draws the model, cut off at the edges of the client area
extern "C" void ForgePreviewDrawModel(V802A0350 *WINDOW, BasesListProc *OWNER) {
  Mtx PLACE;

  WINDOW->V3(OWNER);
  if (WINDOW->WEAPON == NULL) return;
  set_clip(WINDOW, WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT, WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP);
  window_client_point(WINDOW, &WINDOW->CLIP_START);
  window_client_point(WINDOW, &WINDOW->CLIP_END);
  PSMTXScale(PLACE, 1.0f, 1.0f, 1.0f);
  PSMTXTransApply(PLACE, WINDOW->MODEL->m10, 0.0f, 0.0f, -10.0f);
  ActorSetColor(WINDOW->MODEL, 0x80, 0x80, 0x80);
  ActorSetAlpha(WINDOW->MODEL, WINDOW_ALPHA(WINDOW));
  ActorUpdate(WINDOW->MODEL);
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, WINDOW->DRAW_FLAGS | 0x410);
  Gfx2DStateAlpha(WINDOW_ALPHA(WINDOW));
#ifdef __MWERKS__
  Gfx2DStateSetCall((Gfx2DStateCall)Gfx2DCallSetClip, &WINDOW->CLIP_START);
#else
  port_gfx2d_clip(&WINDOW->CLIP_START);
#endif
  Gfx2DStateEnd();
  Gfx2DBeginDraw(0xB);
#ifdef __MWERKS__
  Gfx2DSetCall((sptr)ForgePreviewDrawNow, WINDOW);
#else
  port_gfx2d_draw_action(port_gfx2d_80192564, WINDOW);
#endif
  Gfx2DEndDraw();
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateEnd();
}

// draws the frame
extern "C" void ForgePreviewDrawFrame(V802A0350 *WINDOW, BasesListProc *OWNER) {
  WINDOW->V2(OWNER);
  ModelFrameDraw(0, 0, WINDOW->RIGHT - WINDOW->LEFT, WINDOW->BOTTOM - WINDOW->TOP, 0xB3, 0x10);
}

#ifndef __MWERKS__
void V802A0350::V4(BasesListProc *OWNER) { ForgePreviewDraw(this, OWNER); }
void V802A0350::V9(BasesListProc *OWNER) { ForgePreviewDrawFrame(this, OWNER); }
void V802A0350::V10(BasesListProc *OWNER) { ForgePreviewDrawModel(this, OWNER); }
#endif

static inline void release_model(V802A0350 *WINDOW) {
  if (WINDOW->MODEL != NULL) {
    ActorDelete(WINDOW->MODEL);
    WINDOW->MODEL = 0;
  }
  if (WINDOW->FILE != NULL) {
    CacheRelease(WINDOW->FILE);
    WINDOW->FILE = 0;
  }
}

static inline char *chars(const Str &TEXT) { return StrChars(&TEXT); }

// shows the weapon in SLOT, NULL takes it out. the files are xwp/forge/NAME_b.*, NAME is the item's id without "IID_"
extern "C" void ForgePreviewSetWeapon(V802A0350 *WINDOW, const ItemSlot *SLOT) {
  char FOLDER[0x48];
  const char *NAME;

#ifndef __MWERKS__
  // the console reads low memory here and goes on
  if (WINDOW == NULL) {
    return;
  }
  if (SLOT != NULL && (SLOT->ITEM == NULL || SLOT->ITEM->name == NULL || strlen(SLOT->ITEM->name) < 4)) {
    SLOT = NULL;
  }
#endif
  if (SLOT == NULL) {
    WINDOW->WEAPON = SLOT;
    release_model(WINDOW);
  } else {
    if (WINDOW->WEAPON != NULL && WINDOW->WEAPON->ITEM == SLOT->ITEM) {
      WINDOW->WEAPON = SLOT;
      WeaponSetForgeColor(WINDOW->MODEL, (sptr)WINDOW->WEAPON);
      return;
    }
#ifndef __MWERKS__
    // the original forgets the old model here
    release_model(WINDOW);
#endif
    WINDOW->WEAPON = SLOT;
    WINDOW->MODEL = GActorCreate();
#ifndef __MWERKS__
    if (WINDOW->MODEL == NULL) {
      WINDOW->WEAPON = NULL;
      return;
    }
#endif
    sprintf(FOLDER, PATH_FORMAT, WEAPON_FOLDER);
    Str PATH(FOLDER);
    NAME = WINDOW->WEAPON->ITEM->name + 4;
    StrAppendChars(&PATH, (sptr)NAME, strlen(NAME));
    WINDOW->FILE = CacheLoad(chars(StrConcatChars(PATH, PACKED_SUFFIX)));
    ActorSetSkeleton(WINDOW->MODEL, chars(StrConcatChars(PATH, SKELETON_SUFFIX)));
    ActorSetModel(WINDOW->MODEL, chars(StrConcatChars(PATH, MODEL_SUFFIX)));
    ActorSetTextures(WINDOW->MODEL, chars(StrConcatChars(PATH, TEXTURES_SUFFIX)));
    WINDOW->MODEL->flags |= NODE_DEPTH_NOT_WRITTEN | NODE_UNLIT;
    ActorPrepare(WINDOW->MODEL);
    WeaponSetForgeColor(WINDOW->MODEL, (sptr)WINDOW->WEAPON);
    WINDOW->WEAPON = SLOT;
  }
}

// the destructor of the window
#ifdef __MWERKS__
extern "C" void __dl__FPv(void *MEMORY);
#define TABLE_OF(WINDOW) (((Win8029C298 *)(WINDOW))->VT)
extern "C" V802A0350 *ForgePreviewDestroy(V802A0350 *WINDOW, s16 FLAGS) {
  if (WINDOW != NULL) {
    TABLE_OF(WINDOW) = VTABLE_ADDRESS8028EBB8(__vt__9V802A0350);
    if (WINDOW->MODEL != NULL) {
      ActorDelete(WINDOW->MODEL);
    }
    if (WINDOW->FILE != NULL) {
      CacheRelease(WINDOW->FILE);
    }
    if (WINDOW != NULL) {
      TABLE_OF(WINDOW) = VTABLE_ADDRESS_8028E1BC(__vt__9V8029C298);
      if (WINDOW != NULL) {
        TABLE_OF(WINDOW) = __vt__9V80299D84;
      }
    }
    if (FLAGS > 0) {
      __dl__FPv(WINDOW);
    }
  }
  return WINDOW;
}
#else
extern "C" void *ForgePreviewDestroy(void *OBJECT, s16 FLAGS) {
  V802A0350 *WINDOW = static_cast<V802A0350 *>(OBJECT);
  if (WINDOW != NULL) {
    if (FLAGS > 0) delete WINDOW;
    else WINDOW->~V802A0350();
  }
  return OBJECT;
}
#endif

// V5 of the windows, nothing goes on top of them
extern "C" void WindowDrawNoOverlay(void) {
}

// V4 of the window with the picked item
extern "C" void ItemWindowDraw(V802A0384 *WINDOW, BasesListProc *OWNER) {
  if (WINDOW->SHOW_FRAME) {
    WINDOW->V10(OWNER);
  }
  WINDOW->V11(OWNER);
}

static inline s32 margin_x(const V802A0384 *WINDOW) { return WINDOW->MARGIN_X; }

#pragma optimization_level 2
// draws the item with its icon, in the middle of the line
extern "C" void ItemWindowDrawItem(V802A0384 *WINDOW, BasesListProc *OWNER) {
  s16 HEIGHT;
  s16 X;
  ItemSlot *SLOT;
  s16 Y;
  s32 TEXT_HEIGHT;

  WINDOW->V3(OWNER);
  HEIGHT = WINDOW->LINE_HEIGHT;
  TEXT_HEIGHT = TextLineHeight(-1, 1.0f);
  SLOT = static_cast<ItemSlot *>(WINDOW->ITEM);
  Y = (s16)((HEIGHT - TEXT_HEIGHT) >> 1);
  X = margin_x(WINDOW);
  Y += WINDOW->MARGIN_Y;
  if (SLOT != NULL) {
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(-1.0f);
    Gfx2DStateEnd();
    DrawItem(SLOT, WINDOW->V9(SLOT), X, Y);
  }
}

// for item_window_draw_frame.c
#ifdef __MWERKS__
extern "C" PORT_SECTION(".sdata2") const u32 lbl_803791BC = 0xC0000000;
#else
#include "game/bases/item_window_literal.h"
const f32 lbl_803791BC = -2.0f;
#endif
