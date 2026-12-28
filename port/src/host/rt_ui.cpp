// the window classes of the menus: what their virtual methods do on the host
#include "game/menu/ui_constructors.h"
#include "game/system/database_tables.h"
#include "game/map/map_pool.h"
#include "game/game_new.h"
#include "game/proto/Prim2D.h"
#include "game/proto/text_draw.h"
#include "game/proto/list_box_and_window_slots.h"
#include "game/gfx/gfx2d_actions.h"
#include "game/menu/window_scrollbar.h"
#include "game/bases/scroll_bar_parts.h"
#include "game/bases/bases_work.h"
#include "game/event/face_work.h"
#include "game/system/pad_record.h"
#include "game/system/game_flags.h"
#include "game/proto/unit_can_use_or_consume.h"
#include "game/proto/person_get_name.h"
#include "game/proto/unit_stats.h"
#include "game/proto/face.h"
#include "game/proto/menu_frames.h"
#include "game/proto/item_draw.h"
#include "game/proto/sound_manager.h"
#include "game/proto/bases_draw.h"
#include "game/proto/text_color_get.h"

extern "C" {
extern f32 lbl_80378AC0;
void PlainWindowDrawNop(void);
void PlainWindowDrawCursorNop(void);
void PlainWindowMoveCursorNop(void);
void PlainWindowInputNop(void);
void TextLineWindowDraw(V8029C1E0 *WINDOW, BasesListProc *OWNER);
void TextLineWindowDrawBox(V8029C1E0 *WINDOW, BasesListProc *OWNER);
char *MessageGet(const char *ID);
extern char lbl_802800F8[];
extern const f32 lbl_80378A88;
extern const f32 lbl_80378A8C;
}

V80299D84::~V80299D84() = default;
V8029C298::~V8029C298() = default;

V8029C298 *V8029C298::find_child(s16, u8) {
  return nullptr;
}

CtorSize V8029C298::client_position(CtorSize POSITION) const {
  POSITION.x += LEFT;
  POSITION.y += TOP;
  if (PARENT) {
    POSITION = PARENT->client_position(POSITION);
  }
  POSITION.x += CLIENT_LEFT;
  POSITION.y += CLIENT_TOP;
  return POSITION;
}

static f32 window_multiplier(const V8029C298 &WINDOW, f32 V8029C298::*FIELD) {
  f32 VALUE = WINDOW.*FIELD;
  if (WINDOW.PARENT) {
    VALUE *= window_multiplier(*WINDOW.PARENT, FIELD);
  }
  return VALUE;
}

static void set_window_transform(const V8029C298 &WINDOW, CtorSize POSITION, s16 HALF_WIDTH, s16 HALF_HEIGHT) {
  Gfx2DStateBegin();
  const f32 SCALE = window_multiplier(WINDOW, &V8029C298::ZOOM);
  Gfx2DStateTransformAround(POSITION.x, POSITION.y, WINDOW.DEPTH, HALF_WIDTH, HALF_HEIGHT, SCALE, SCALE, 0.0f);
  Gfx2DStateTexture(nullptr, WINDOW.DRAW_FLAGS | 2);
  Gfx2DStateAlpha((s32)(255.990005f * window_multiplier(WINDOW, &V8029C298::OPACITY)));
  Gfx2DStateBrightness((s32)(lbl_80378AC0 * window_multiplier(WINDOW, &V8029C298::BRIGHTNESS)));
  Gfx2DStateEnd();
}

void V8029C298::V2(BasesListProc *) {
  CtorSize POSITION{LEFT, TOP};
  if (PARENT) {
    POSITION = PARENT->client_position(POSITION);
  }
  const s16 WIDTH = RIGHT - LEFT;
  const s16 HEIGHT = BOTTOM - TOP;
  set_window_transform(*this, POSITION, WIDTH >> 1, HEIGHT >> 1);
}

void V8029C298::V3(BasesListProc *) {
  const s16 WIDTH = RIGHT - LEFT;
  const s16 HEIGHT = BOTTOM - TOP;
  set_window_transform(*this, client_position(CtorSize{0, 0}), (WIDTH >> 1) - CLIENT_LEFT, (HEIGHT >> 1) - CLIENT_TOP);
}

void V8029C298::V4(BasesListProc *) {
  PlainWindowDrawNop();
}

void V8029C298::V5(BasesListProc *) {
  PlainWindowDrawCursorNop();
}

void V8029C298::V6() {
  PlainWindowMoveCursorNop();
}

void V8029C298::V7(BasesListProc *) {
  PlainWindowInputNop();
}

#include "game/menu/elem_list.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/file_cache.h"
#include "game/menu/framed_menu_classes.h"
#include "game/proto/GActor.h"

V8028E500::~V8028E500() = default;
V8029C13C::~V8029C13C() = default;
V8029BDD0::~V8029BDD0() = default;

V8029F5E0::~V8029F5E0() {
  if (PICTURES) {
    CacheRelease(PICTURES);
  }
}

void V8029F5E0::V1() {
  PICTURES = TexturesLoad(lbl_80282270);
}

extern "C" const f32 lbl_80378FB8;

s16 V8029F5E0::arrow_width(bool NARROW) const {
  return (s16)(SCALE * (DIRECTION < 2 ? (NARROW ? 8 : 16) : (NARROW ? 16 : 32)));
}

s16 V8029F5E0::arrow_height(bool NARROW) const {
  return (s16)(SCALE * (DIRECTION < 2 ? (NARROW ? 16 : 32) : (NARROW ? 8 : 16)));
}

void V8029F5E0::draw_arrow(u16 FLAGS, bool NARROW) {
  TICK++;
  if (JUMP_TICK != 0) {
    TICK += 2;
    JUMP_TICK++;
  }
  if ((TICK >> 2) >= 12) {
    TICK = 0;
  }
  if ((JUMP_TICK >> 2) > 6) {
    JUMP_TICK = 0;
  }
  if (!SHOWN || PICTURES == nullptr) {
    return;
  }

  const s16 TILE_W = NARROW ? 8 : 16;
  const s16 TILE_H = NARROW ? 16 : 32;
  const s16 WIDTH = arrow_width(NARROW);
  const s16 HEIGHT = arrow_height(NARROW);
  f32 X = POSITION.x - (WIDTH >> 1);
  f32 Y = POSITION.y - (HEIGHT >> 1);
  if (JUMP_TICK > 0 && JUMPS) {
    const s16 OFFSET = 6 - (JUMP_TICK >> 2);
    switch (DIRECTION) {
    case 0: X -= OFFSET; break;
    case 1: X += OFFSET; break;
    case 2: Y -= OFFSET; break;
    case 3: Y += OFFSET; break;
    }
  }
  Gfx2DStateBegin();
  Gfx2DStatePicture(PICTURES, NARROW ? 1 : 0, FLAGS | 1);
  Gfx2DStateMoveDepth(DEPTH);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(2);
  Gfx2DSetDrawDepth(POSITION.z);
  Gfx2DSetRect(X, Y, WIDTH, HEIGHT);
  Gfx2DSetPicturePart((TICK >> 2) * TILE_W, lbl_80378FB8, TILE_W, TILE_H);
  Gfx2DSetOtherCorners();
  GXColor COLOR = { TINT.r, TINT.g, TINT.b, TINT.a };
  Gfx2DSetGXColor(COLOR);
  switch (DIRECTION) {
  case 1: Gfx2DTurnPicture(); Gfx2DTurnPicture(); break;
  case 2: Gfx2DTurnPicture(); break;
  case 3: Gfx2DTurnPictureLeft(); break;
  }
  Gfx2DEndDraw();
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(-DEPTH);
  Gfx2DStateEnd();
}

void *WindowScrollBar::operator new(PORT_SIZE_T SIZE) throw() {
  return __nw__FUl(SIZE);
}

void WindowScrollBar::operator delete(void *OBJECT) throw() {
  __dl__FPv(OBJECT);
}

WindowScrollBar::WindowScrollBar(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, s16 LAYER, s32 STYLE)
  : V8029B91C(1, X, Y, WIDTH, HEIGHT, LAYER) {
  this->STYLE = STYLE;
  CLIENT_LEFT = 0;
  CLIENT_TOP = (s16)(1.5f * FIRST.arrow_height(true));
  CLIENT_RIGHT = WIDTH;
  CLIENT_BOTTOM = HEIGHT - (s16)(1.5f * LAST.arrow_height(true));
  const s16 CENTER = ((s16)(CLIENT_RIGHT - CLIENT_LEFT) + 1) >> 1;
  const s16 EDGE = LAST.arrow_height(true) >> 1;
  FIRST.set_position(CENTER, -EDGE, 0);
  LAST.set_position(CENTER, EDGE + (s16)(CLIENT_BOTTOM - CLIENT_TOP), 0);
}

void WindowScrollBar::set_range(s16 TOTAL, s16 VISIBLE, s16 OFFSET) {
  this->TOTAL = TOTAL;
  this->VISIBLE = VISIBLE;
  this->SCROLL = OFFSET;
}

void WindowScrollBar::move(s16 POSITION) {
  if (TOTAL > 0 && SCROLL != POSITION) {
    V8029F5E0 &ARROW = POSITION < SCROLL ? FIRST : LAST;
    ARROW.JUMP_TICK = 1;
    ARROW.JUMPS = 0;
    SCROLL = POSITION;
  }
}

void WindowScrollBar::V4(BasesListProc *OWNER) {
  if (TOTAL > VISIBLE) {
    V3(OWNER);
    Gfx2DStateBegin();
    Gfx2DStateTexture(nullptr, DRAW_FLAGS | 0x10);
    Gfx2DStateEnd();
    const s16 HEIGHT = CLIENT_BOTTOM - CLIENT_TOP;
    const f32 SCALE = (f32)HEIGHT / TOTAL;
    ScrollBarDrawParts((s8)STYLE, 0, 0, CLIENT_RIGHT - CLIENT_LEFT, HEIGHT, (s16)(SCALE * SCROLL), (s16)(SCALE * VISIBLE), DRAW_FLAGS | 0x10);
    FIRST.SHOWN = SCROLL > 0;
    LAST.SHOWN = SCROLL < TOTAL - VISIBLE;
    FIRST.draw_arrow(DRAW_FLAGS, true);
    LAST.draw_arrow(DRAW_FLAGS, true);
  }
}

void remove_window_scrollbar(V8029C270 &WINDOW, WindowScrollBar *BAR) {
  if (BAR == nullptr) {
    return;
  }
  LinkList *LIST = &WINDOW.ELEMENTS;
  Link *NODE = LIST->END.NEXT;
  while (NODE != &LIST->END && ((LinkPtr *)NODE)->VAL != BAR) {
    NODE = NODE->NEXT;
  }
  if (NODE != &LIST->END) {
    BAR->PARENT = nullptr;
    port_bases_erase(LIST, NODE);
    if (--BAR->REFERENCES == 0) {
      delete BAR;
    }
  }
}

WindowScrollBar *replace_window_scrollbar(V8029C270 &WINDOW, WindowScrollBar *OLD, s16 X, s16 HEIGHT, s32 STYLE) {
  remove_window_scrollbar(WINDOW, OLD);
  LinkList *LIST = &WINDOW.ELEMENTS;
  WindowScrollBar *BAR = new WindowScrollBar(X, 0, 9, HEIGHT, WINDOW.DEPTH - 5, STYLE);
  if (BAR != nullptr) {
    BAR->PARENT = &WINDOW;
    BAR->ROOT_X = WINDOW.LEFT + WINDOW.ROOT_X - BAR->LEFT;
    BAR->ROOT_Y = WINDOW.TOP + WINDOW.ROOT_Y - BAR->TOP;
    port_bases_append(LIST, BAR);
    BAR->REFERENCES++;
  }
  return BAR;
}

V8029C270::~V8029C270() {
  port_release_elements(&ELEMENTS);
}

void *V8029DCD8::operator new(PORT_SIZE_T SIZE) throw() {
  return __nw__FUl(SIZE);
}

void V8029DCD8::operator delete(void *OBJECT) throw() {
  __dl__FPv(OBJECT);
}

#include "game/unit/unit_record.h"

void V8029DCD8::set_unit(Unit802BB9C4 *UNIT) {
  this->UNIT = UNIT;
  SELECTED = -1;
  for (s16 i = 0; i < 8; ++i) {
    if (has_slot(i)) {
      SELECTED = i;
      return;
    }
  }
}

bool V8029DCD8::has_slot(s16 INDEX) const {
  return UNIT != nullptr && (HALVES & (1 << (INDEX / 4))) &&
    (UNIT->ITEMS[INDEX].ITEM != nullptr ||
      (TAKES_EMPTY == 1 && (INDEX % 4 == 0 || UNIT->ITEMS[INDEX - 1].ITEM != nullptr)));
}

s16 V8029DCD8::row_y(s16 INDEX) const {
  switch (style()) {
  case UNIT_PANEL: return MARGIN_Y + ROW_HEIGHT * INDEX + (INDEX >= 4 ? 0x10 : 0);
  case OUTFIT_PANEL: return MARGIN_Y + ROW_HEIGHT * INDEX + (INDEX >= 4 ? 0x18 : 0);
  case SHOP_PANEL: return MARGIN_Y + ROW_HEIGHT * (INDEX - (HALVES == 2 ? 4 : 0));
  }
  return MARGIN_Y;
}

void V8029DCD8::V4(BasesListProc *OWNER) {
  const Style STYLE = style();
  V2(OWNER);
  if (STYLE == UNIT_PANEL) {
    BagFrameDraw(0, 0, RIGHT - LEFT, BOTTOM - TOP, 0xB3, 0x10);
    if (UNIT != nullptr) {
      char *NAME = static_cast<char *>(PersonGetName(UNIT->PERSON));
      Gfx2DStateBegin();
      Gfx2DStateMoveDepth(-1.0f);
      Gfx2DStateTexture(nullptr, DRAW_FLAGS | 0x13);
      Gfx2DStateEnd();
      Gfx2DBeginDraw(6);
      Gfx2DSetTextPosition((RIGHT - LEFT - TextWidth(NAME, -1, 1.0f)) >> 1, (0x1A - TextLineHeight(-1, 1.0f)) >> 1);
      Gfx2DSetGXColor(*TextColorGet(2));
      Gfx2DSetText(NAME);
      Gfx2DEndDraw();
    }
  } else {
    DrawArmyItemsPanel(0, 0, RIGHT - LEFT, BOTTOM - TOP, 0, 0xFF);
    if (STYLE == OUTFIT_PANEL && UNIT != nullptr) {
      switch (static_cast<Ctor8017B830 *>(this)->TITLE) {
      case 1: DrawUnitPanel(UNIT, 0, -0x62); break;
      case 2: DrawNamePlate(static_cast<Unit802BB9C4 *>(UNIT), 0, -0x26, 1); break;
      }
    }
  }
  V3(OWNER);
  const s16 WIDTH = CLIENT_RIGHT - CLIENT_LEFT;
  const s16 HEIGHT = CLIENT_BOTTOM - CLIENT_TOP;
  const CtorSize CORNER = client_position(CtorSize{0, 0});
  const CtorSize END = client_position(CtorSize{WIDTH, HEIGHT});
  CLIP = Rect16{CORNER.x, CORNER.y, END.x, END.y};
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(-1.0f);
  port_gfx2d_clip(&CLIP);
  Gfx2DStateEnd();

  if (UNIT != nullptr) {
    const s16 CENTER = (ROW_HEIGHT - 0x18) >> 1;
    s16 SHOP_Y = MARGIN_Y + CENTER;
    for (s16 i = 0; i < 8; ++i) {
      ItemSlot &SLOT = UNIT->ITEMS[i];
      if (SLOT.ITEM == nullptr || (STYLE == SHOP_PANEL && !has_slot(i))) continue;
      // the callback gets the slot itself, whose first word is the item. OutfitIsEquipped also reads its equipped flag
      const u8 ACTIVE = ALLOWS != nullptr ? ALLOWS(reinterpret_cast<void **>(&SLOT), ALLOWS_ARGUMENT) != 0 : UnitCanUseOrConsume(UNIT, SLOT.ITEM);
      DrawItem(&SLOT, ACTIVE, MARGIN_X, STYLE == SHOP_PANEL ? SHOP_Y : row_y(i) + CENTER);
      SHOP_Y += ROW_HEIGHT;
    }
    if (SHOW_FACE) {
      Gfx2DStateBegin();
      Gfx2DStateMoveDepth(STYLE == UNIT_PANEL ? 3.0f : 0.5f);
      Gfx2DStateEnd();
      const char *NAME = STYLE == SHOP_PANEL ? UnitGetSmallPortrait(UNIT) : UnitGetLargePortrait(UNIT);
      // the loader returns the face process as a generic process, its work area is the face record
      FaceProc *PROCESS = view_of<FaceProc>(StillFaceOpen(NAME, 0x100));
      if (PROCESS != nullptr) {
        FaceWork &FACE = PROCESS->W;
        FACE.FLAGS = (FACE.FLAGS & ~1) | (LEFT + ((s16)(RIGHT - LEFT) >> 1) < 0x130);
        StillFaceDraw(WIDTH >> 1, HEIGHT + PORT_RD16(s16, FACE.INFO->LOWER),
          STYLE == UNIT_PANEL ? 0xFF : 0x7F, PROCESS);
        StillFaceClose(PROCESS);
      }
    }
  }
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateEnd();

  if (STYLE == OUTFIT_PANEL && SHADES_HALF && HALVES != 3) {
    V2(OWNER);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(-2.5f);
    Gfx2DStateEnd();
    const s16 HALF = (s16)(BOTTOM - TOP) >> 1;
    const s16 Y = HALVES == 1 ? HALF : 0;
    Gfx2DStateBegin();
    Gfx2DStateTexture(nullptr, 0x12);
    Gfx2DStateEnd();
    Gfx2DBeginDraw(1);
    Gfx2DSetRect(0, Y, RIGHT - LEFT, HALF);
    Gfx2DSetColor(0, 0, 0, 0x80);
    Gfx2DEndDraw();
  }
}

void V8029DCD8::V6() {
  if ((lbl_803753B0 & 0x10) && !(lbl_803753B0 & 0x20)) return;
  const Pad802F9918 &PAD = *PLAYER_PAD;
  const u32 PRESSED = PAD.held & (PAD.prev ^ PAD.held);
  const u32 UP = 0x08000008;
  const u32 DOWN = 0x04000004;
  const s16 STEP = PAD.trig & UP ? -1 : (PAD.trig & DOWN ? 1 : 0);
  if (STEP == 0) return;
  const bool WRAP = PRESSED & (STEP < 0 ? UP : DOWN);
  s16 NEXT = SELECTED + STEP;
  while (NEXT >= 0 && NEXT < 8 && !has_slot(NEXT)) NEXT += STEP;
  if ((NEXT < 0 || NEXT >= 8) && WRAP) {
    NEXT = STEP < 0 ? 7 : 0;
    while (NEXT >= 0 && NEXT < 8 && !has_slot(NEXT)) NEXT += STEP;
  }
  if (NEXT < 0 || NEXT >= 8) NEXT = WRAP ? -1 : SELECTED;
  if (NEXT != SELECTED) {
    SELECTED = NEXT;
    SFXPlay("SFX_SYS_CURSOR_WINDOW_MOVE1", 100);
  }
}

void V8029DCD8::V7(BasesListProc *) { V6(); }

void V8029DCD8::V5(BasesListProc *CONTEXT) {
  V3(CONTEXT);
  const s16 TEXT_OFFSET = (ROW_HEIGHT - TextLineHeight(-1, 1.0f)) >> 1;
  if (SELECTED >= 0) {
    const s16 Y = row_y(SELECTED);
    CURSOR_X = CURSOR_Y < 0 ? MARGIN_X : (CURSOR_X + MARGIN_X + 1) >> 1;
    CURSOR_Y = CURSOR_Y < 0 ? Y : (CURSOR_Y + Y + 1) >> 1;
    if (SHOW_CURSOR) {
      // the context views process storage and the list nodes contain window pointers
      const Proc802B0BB8 *PROCESS = reinterpret_cast<const Proc802B0BB8 *>(CONTEXT);
      const bool FOCUS = PROCESS != nullptr && !PROCESS->HOLD && !PROCESS->FREEZE &&
        CONTEXT->W.LIST.COUNT != 0 && reinterpret_cast<const LinkPtr *>(CONTEXT->W.LIST.END.PREV)->VAL == this;
      Gfx2DStateBegin();
      Gfx2DStateMoveDepth(-2.0f);
      Gfx2DStateEnd();
      DrawMovingHand(CURSOR_X, CURSOR_Y + TEXT_OFFSET, FOCUS);
      Gfx2DStateBegin();
      Gfx2DStateMoveDepth(1.0f);
      Gfx2DStateEnd();
      const s16 WIDTH = CLIENT_RIGHT - CLIENT_LEFT;
      DrawMenuGlow(WIDTH >> 1, Y + (ROW_HEIGHT >> 1), WIDTH, 0x18, 0x19, 0x4C, FOCUS);
    }
  }
  if (SHOW_MARKED) {
    V3(CONTEXT);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(-1.0f);
    Gfx2DStateEnd();
    Gfx2DStateBegin();
    Gfx2DStateBrightness(0x40);
    Gfx2DStateEnd();
    DrawMovingHand(MARGIN_X, row_y(MARKED) + TEXT_OFFSET, 0);
    Gfx2DStateBegin();
    Gfx2DStateBrightness(0x80);
    Gfx2DStateEnd();
  }
}

V8029DCD8::~V8029DCD8() = default;
Ctor8017B830::~Ctor8017B830() = default;
V8029B874::~V8029B874() = default;
V8029B990::~V8029B990() = default;
V8029B9B8::~V8029B9B8() = default;
V8029BA14::~V8029BA14() = default;
V8029B9E4::~V8029B9E4() = default;
V8029C1E0::~V8029C1E0() = default;
V8029DD20::~V8029DD20() = default;
V8029DD4C::~V8029DD4C() = default;

V8029BA44::~V8029BA44() {
  if (MODEL) {
    ActorDelete(MODEL);
  }
}

PORT_C_ENTRY MenuObject80139C78 *UnitSummaryDestroy(MenuObject80139C78 *WINDOW, s16 FLAGS) {
  if (WINDOW) {
    WINDOW->V8029BA44::~V8029BA44();
    if (FLAGS > 0) {
      __dl__FPv(WINDOW);
    }
  }
  return WINDOW;
}

V8029DDA4::~V8029DDA4() {
  if (LABEL.data) {
    __dl__FPv(LABEL.data);
  }
}
V8029F56C::~V8029F56C() = default;
V802A031C::~V802A031C() = default;
V802A0384::~V802A0384() = default;
V802A0278::~V802A0278() = default;
V802A02EC::~V802A02EC() = default;
V802A02BC::~V802A02BC() = default;

static void set_client(V8029C298 &WINDOW, s16 LEFT, s16 TOP) {
  WINDOW.CLIENT_LEFT = LEFT;
  WINDOW.CLIENT_TOP = TOP;
  WINDOW.CLIENT_RIGHT = (s16)(WINDOW.RIGHT - WINDOW.LEFT) - LEFT;
  WINDOW.CLIENT_BOTTOM = (s16)(WINDOW.BOTTOM - WINDOW.TOP) - TOP;
}

void V8029B874::V8() { set_client(*this, 5, 0xC); }
void V8029B9B8::V8() { set_client(*this, 0, 0); }
void V8029B9E4::V8() { set_client(*this, 3, 5); }

void V8029B990::V4(BasesListProc *OWNER) {
  UnitPanelDraw(this, OWNER);
}

void V8029B874::V4(BasesListProc *OWNER) {
  SkillInfoDraw(this, OWNER);
}

void V8029B874::V9(s16 X, s16 Y, void *ITEM) {
  SkillInfoDrawSkill(this, X, Y, static_cast<Tbl80375488 *>(ITEM));
}

void V8029B874::V10(BasesListProc *OWNER) {
  SkillInfoDrawFrame(this, OWNER);
}
void V8029BA14::V8() { set_client(*this, 3, 5); }
void V8029F56C::V8() { set_client(*this, 3, 5); }
void V8029C1E0::V8() { set_client(*this, 0, 0); }

extern "C" void TextLineWindowDrawText(V8029C1E0 *WINDOW, BasesListProc *OWNER) {
  WINDOW->V3(OWNER);
  const s16 HEIGHT = (WINDOW->TEXT_Y + 0x40 - TextLineHeight(-1, lbl_80378A88)) >> 1;
  char *TEXT = WINDOW->TEXT ? MessageGet(WINDOW->TEXT) : lbl_802800F8;
  if (TEXT == nullptr) {
    return;
  }
  const s16 CLIENT_WIDTH = WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT;
  const s16 TEXT_WIDTH = TextWidth(TEXT, -1, lbl_80378A88);
  const s16 X = WINDOW->TEXT_X + ((CLIENT_WIDTH - TEXT_WIDTH) >> 1);
  const CtorSize TOP = WINDOW->client_position(CtorSize{0, 0});
  const CtorSize BOTTOM = WINDOW->client_position(CtorSize{CLIENT_WIDTH, (s16)(WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP)});
  WINDOW->CLIP = Rect16{TOP.x, TOP.y, BOTTOM.x, BOTTOM.y};

  Gfx2DStateBegin();
  port_gfx2d_clip(&WINDOW->CLIP);
  Gfx2DStateMoveDepth(lbl_80378A8C);
  Gfx2DStateTexture(nullptr, WINDOW->DRAW_FLAGS | 3);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(6);
  Gfx2DSetTextPosition(X, HEIGHT);
  const GXColor COLOR{WINDOW->TEXT_COLOR.r, WINDOW->TEXT_COLOR.g, WINDOW->TEXT_COLOR.b, WINDOW->TEXT_COLOR.a};
  Gfx2DSetGXColor(COLOR);
  Gfx2DSetText(TEXT);
  Gfx2DEndDraw();
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateEnd();
}

void V8029C1E0::V4(BasesListProc *OWNER) {
  TextLineWindowDraw(this, OWNER);
}

void V8029C1E0::V9(BasesListProc *OWNER) {
  TextLineWindowDrawBox(this, OWNER);
}

void V8029C1E0::V10(BasesListProc *OWNER) {
  TextLineWindowDrawText(this, OWNER);
}

void V8029BA44::V8() {
  RIGHT = LEFT + 0x108;
  BOTTOM = TOP + 0x55;
  CLIENT_LEFT = 0;
  CLIENT_TOP = 7;
  CLIENT_RIGHT = 0x108;
  CLIENT_BOTTOM = 0x4F;
}

void V8029DCD8::V8() {
  CLIENT_LEFT = 2;
  CLIENT_TOP = 0x1A;
  CLIENT_RIGHT = 0x106;
  CLIENT_BOTTOM = 0x12A;
}

void Ctor8017B830::V8() {
  CLIENT_LEFT = 2;
  CLIENT_TOP = 2;
  CLIENT_RIGHT = 0x106;
  CLIENT_BOTTOM = 0x10E;
}

void V802A0278::V8() {
  TEXT_X = 8;
  TEXT_Y = 0;
  set_client(*this, 0x1C, 0x14);
}

void V802A0278::V4(BasesListProc *OWNER) {
  ConvoyWindowDraw(this, OWNER);
}

void V802A0278::V9(s16 Y) {
  ConvoyWindowDrawTitle(this, Y);
}

void V802A0278::V10(s16 Y) {
  ConvoyWindowDrawCapacity(this, Y);
}

void V802A0278::V11(s16 Y, s32 SHOW) {
  ConvoyWindowDrawCount(this, Y, SHOW);
}

void V802A0278::V12(s16 Y) {
  ConvoyWindowDrawItem(this, Y);
}

void V802A0278::V13(BasesListProc *OWNER) {
  ConvoyWindowDrawFrame(this, OWNER);
}

void V802A0278::V14(BasesListProc *OWNER) {
  ConvoyWindowDrawLines(this, OWNER);
}

void V802A02EC::V8() {
  TEXT_X = 0x18;
  TEXT_Y = 0;
  set_client(*this, 2, 2);
}

void V802A02EC::V4(BasesListProc *OWNER) {
  PriceWindowDraw(this, OWNER);
}

void V802A02EC::V9(BasesListProc *OWNER) {
  PriceWindowDrawFrame(this, OWNER);
}

void V802A02BC::V8() {
  TEXT_X = 0x18;
  TEXT_Y = 0;
  set_client(*this, 2, 2);
}

void V802A02BC::V4(BasesListProc *OWNER) {
  SkillItemWindowDraw(this, OWNER);
}

void V802A02BC::V9(BasesListProc *OWNER) {
  SkillItemWindowDrawFrame(this, OWNER);
}

void V802A031C::V8() {
  TEXT_X = 0x18;
  TEXT_Y = 0;
  set_client(*this, 2, 2);
}

void V802A031C::V4(BasesListProc *OWNER) {
  ShopGoldWindowDraw(this, OWNER);
}

void V802A031C::V9(BasesListProc *OWNER) {
  ShopGoldWindowDrawFrame(this, OWNER);
}

void V802A031C::V10(BasesListProc *OWNER) {
  ShopGoldWindowDrawLines(this, OWNER);
}

void V802A0384::V8() {
  BOTTOM = TOP + (s16)(LINE_HEIGHT + (MARGIN_Y * 2 + 0x10));
  set_client(*this, 2, 8);
}

void V802A0384::V4(BasesListProc *OWNER) {
  ItemWindowDraw(this, OWNER);
}

s32 V802A0384::V9(const ItemSlot *SLOT) {
  return ItemWindowItemStyle(this, SLOT);
}

void V802A0384::V10(BasesListProc *OWNER) {
  ItemWindowDrawFrame(this, OWNER);
}

void V802A0384::V11(BasesListProc *OWNER) {
  ItemWindowDrawItem(this, OWNER);
}
