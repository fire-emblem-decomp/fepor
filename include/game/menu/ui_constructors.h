#ifndef GAME_UI_CONSTRUCTORS_H
#define GAME_UI_CONSTRUCTORS_H

#include "m2c/m2c_prelude.h"
#include "game/strraw.h"
#include "game/vec3s.h"
#include "game/rect16.h"
#include "game/strraw.h"
#include "game/list_link.h"
#ifndef __MWERKS__
struct BasesListProc;
struct ItemRec;
#endif
struct BasesListProc;
struct Unit802BB9C4;
struct SkillAnimEntry;
struct GNode;
struct ItemRec;
struct ItemSlot;

extern "C" {
extern const f32 lbl_80378F1C;
void WindowListMakeEmpty(void *OBJECT);
}

#include "game/rgba8.h"
#include "game/pos_10.h"
#include "game/menu/window_point.h"
#include "game/bases/bag_ids.h"
#include "game/port_wide.h"

struct V8029F5E0 {
  virtual ~V8029F5E0();
  virtual void V1();
#ifdef __MWERKS__
  virtual void V2();
  virtual s32 V3();
  virtual s16 V4() const;
  virtual s16 V5() const;
  virtual s16 V6() const;
  virtual s16 V7() const;
  virtual s32 V8();
  virtual void draw_arrow(s32 FLAGS);
#endif
  struct ResFixHdr *PICTURES;
  s32 DIRECTION;
  u8 SHOWN, JUMPS;
  Vec3s POSITION;
#ifndef __MWERKS__
  s16 arrow_width(bool NARROW) const;
  s16 arrow_height(bool NARROW) const;
  void draw_arrow(u16 FLAGS, bool NARROW);
  void draw_arrow(s32 FLAGS) { draw_arrow(FLAGS, false); }
#endif
  void set_position(s16 X, s16 Y, s16 Z) {
    POSITION.x = X;
    POSITION.y = Y;
    POSITION.z = Z;
  }
  s16 TICK, JUMP_TICK;
  f32 SCALE, F1C;
  Rgba8 TINT;
  f32 DEPTH;
  V8029F5E0(s32 INDEX, const f32 &ZERO, const f32 &ONE) {
    PICTURES = 0;
    DIRECTION = INDEX;
    SHOWN = 1;
    JUMPS = 1;
    TICK = 0;
    JUMP_TICK = 0;
    SCALE = ZERO;
    F1C = ZERO;
    TINT.r = 0xFF;
    TINT.g = 0xFF;
    TINT.b = 0xFF;
    TINT.a = 0xFF;
    DEPTH = ONE;
    V1();
  }
};

#ifndef __MWERKS__
struct V8029C298;
PORT_C_BEGIN
// the state dump counts what each window class draws in V4 and in V5 (port_state.cpp)
void port_window_drawn(const V8029C298 *WINDOW, s32 DRAW_NODES, s32 UPDATE_NODES);
PORT_C_END
#endif

struct V80299D84 {
  virtual ~V80299D84();
  // how many hold it. who takes the last one away deletes it
  s32 REFERENCES;
  V80299D84() { REFERENCES = 0; }
};

struct CtorSize {
  s16 x, y;
};

extern "C" void PromptListInit(void *OBJECT);

// the 0xC-byte member at 0x70 of Ctor8016A5D8, initialised by PromptListInit
struct Member70 {
  u32 COUNT;
  Link END;
  Member70() { PromptListInit(this); }
};

// a window of the bases, shops and unit screens. OWNER is the process that holds the windows, bases_work.h
struct V8029C298 : V80299D84 {
  virtual ~V8029C298();
  virtual V8029C298 *find_child(s16 ID, u8 DEEP);
  virtual void V2(BasesListProc *OWNER);  // moves the 2d matrix to the window
  virtual void V3(BasesListProc *OWNER);  // moves it to the client area
  virtual void V4(BasesListProc *OWNER);  // draws it
  virtual void V5(BasesListProc *OWNER);  // draws what goes on top
  virtual void V6();
  virtual void V7(BasesListProc *OWNER);  // input, for the window on top only
#ifndef __MWERKS__
  virtual void input_with_flags(s32) { V7(NULL); }
  virtual void input_with_context(BasesListProc *) { input_with_flags(0); }
  CtorSize client_position(CtorSize POSITION) const;
#endif
  // the id, the edges (left, top, right, bottom, inside the parent when there is one), the edges of the client area
  // counted from the window's own corner, and the corner of the outermost window
  s16 ID, LEFT, TOP, RIGHT, BOTTOM, CLIENT_LEFT, CLIENT_TOP, CLIENT_RIGHT, CLIENT_BOTTOM, ROOT_X, ROOT_Y;
  // the colour
  u8 F1E, F1F, F20, F21;
  // the depth, and the ticks it takes to open, to close or to move
  s16 DEPTH, MOVE_TICKS;
  // the scale, the alpha and the brightness. each counts for the children too
  f32 ZOOM, OPACITY, BRIGHTNESS;
  // the flags for Gfx2DStateTexture
  s32 DRAW_FLAGS;
  // the parent
  V8029C298 *PARENT;
  // F12 to F18 as the one rect they are, for callers that copy it whole (the layout is checked after the class)
  const Rect16 &client_rect() const { return reinterpret_cast<const Rect16 &>(CLIENT_LEFT); }
  V8029C298(s16 POSITION_X, s16 POSITION_Y, s16 WIDTH, s16 HEIGHT, s16 LAYER, const f32 &ZERO) {
    ID = -1;
    LEFT = PORT_WINDOW_X(POSITION_X, WIDTH);
    TOP = POSITION_Y;
    RIGHT = PORT_WINDOW_X(POSITION_X, WIDTH) + WIDTH;
    BOTTOM = POSITION_Y + HEIGHT;
    CLIENT_LEFT = 0;
    CLIENT_TOP = 0;
    CLIENT_RIGHT = WIDTH;
    CLIENT_BOTTOM = HEIGHT;
    ROOT_X = 0;
    ROOT_Y = 0;
    F1E = 0xFF;
    F1F = 0xFF;
    F20 = 0xFF;
    F21 = 0xFF;
    DEPTH = LAYER;
    MOVE_TICKS = 0;
    ZOOM = ZERO;
    OPACITY = ZERO;
    BRIGHTNESS = ZERO;
    DRAW_FLAGS = 0;
    PARENT = 0;
  }
  V8029C298(s16 POSITION_X, s16 POSITION_Y, s16 WIDTH, s16 HEIGHT, s16 LAYER) {
    ID = -1;
    LEFT = PORT_WINDOW_X(POSITION_X, WIDTH);
    TOP = POSITION_Y;
    RIGHT = PORT_WINDOW_X(POSITION_X, WIDTH) + WIDTH;
    BOTTOM = POSITION_Y + HEIGHT;
    CLIENT_LEFT = 0;
    CLIENT_TOP = 0;
    CLIENT_RIGHT = WIDTH;
    CLIENT_BOTTOM = HEIGHT;
    ROOT_X = 0;
    ROOT_Y = 0;
    F1E = 0xFF;
    F1F = 0xFF;
    F20 = 0xFF;
    F21 = 0xFF;
    DEPTH = LAYER;
    MOVE_TICKS = 0;
    ZOOM = lbl_80378F1C;
    OPACITY = lbl_80378F1C;
    BRIGHTNESS = lbl_80378F1C;
    DRAW_FLAGS = 0;
    PARENT = 0;
  }
  V8029C298(s16 POSITION_X, s16 POSITION_Y, s16 LAYER) {
    ID = -1;
    LEFT = PORT_WINDOW_X(POSITION_X, 0x108);
    TOP = POSITION_Y;
    RIGHT = PORT_WINDOW_X(POSITION_X, 0x108) + 0x108;
    BOTTOM = POSITION_Y + 0x110;
    CLIENT_LEFT = 0;
    CLIENT_TOP = 0;
    CLIENT_RIGHT = 0x108;
    CLIENT_BOTTOM = 0x110;
    ROOT_X = 0;
    ROOT_Y = 0;
    F1E = 0xFF;
    F1F = 0xFF;
    F20 = 0xFF;
    F21 = 0xFF;
    DEPTH = LAYER;
    MOVE_TICKS = 0;
    ZOOM = lbl_80378F1C;
    OPACITY = lbl_80378F1C;
    BRIGHTNESS = lbl_80378F1C;
    DRAW_FLAGS = 0;
    PARENT = 0;
  }
  void SET_END(s16 X, s16 Y) { RIGHT = X; BOTTOM = Y; }
  V8029C298(const s32 &POSITION_X, const s32 &POSITION_Y, const CtorSize &SIZE, s16 LAYER, const f32 &ZERO) {
    ID = -1;
    LEFT = PORT_WINDOW_X(POSITION_X, SIZE.x);
    TOP = POSITION_Y;
    SET_END(PORT_WINDOW_X(POSITION_X, SIZE.x) + SIZE.x, POSITION_Y + SIZE.y);
    CLIENT_LEFT = 0;
    CLIENT_TOP = 0;
    CLIENT_RIGHT = SIZE.x;
    CLIENT_BOTTOM = SIZE.y;
    ROOT_X = 0;
    ROOT_Y = 0;
    F1E = 0xFF;
    F1F = 0xFF;
    F20 = 0xFF;
    F21 = 0xFF;
    DEPTH = LAYER;
    MOVE_TICKS = 0;
    ZOOM = ZERO;
    OPACITY = ZERO;
    BRIGHTNESS = ZERO;
    DRAW_FLAGS = 0;
    PARENT = 0;
  }
};

PORT_LAYOUT(V8029C298ClientRect, sizeof(Rect16) == 8 && PORT_OFFSET(V8029C298, CLIENT_TOP) == PORT_OFFSET(V8029C298, CLIENT_LEFT) + 2 &&
  PORT_OFFSET(V8029C298, CLIENT_RIGHT) == PORT_OFFSET(V8029C298, CLIENT_LEFT) + 4 && PORT_OFFSET(V8029C298, CLIENT_BOTTOM) == PORT_OFFSET(V8029C298, CLIENT_LEFT) + 6)

// a box with one line of text in the middle
struct V8029C1E0 : V8029C298 {
  virtual ~V8029C1E0();
  virtual void V8();  // sets the client area
  virtual void V9(BasesListProc *OWNER);  // draws the box
  virtual void V10(BasesListProc *OWNER);  // draws the line
#ifdef __MWERKS__
  virtual void V11();
#else
  void V4(BasesListProc *) override;
#endif
  // the colour of the line, its message id and where it goes
  Rgba8 TEXT_COLOR;
#ifdef __MWERKS__
  void *TEXT;
#else
  const char *TEXT;
#endif
  s16 TEXT_X, TEXT_Y;
#ifdef __MWERKS__
  Pt8014071C P48, P4C;
#else
  Rect16 CLIP;
#endif
  V8029C1E0() : V8029C298(0x130, 0x94, 0x118, 0x40, 0x1FE) {
    TEXT_COLOR.r = 0xFF;
    TEXT_COLOR.g = 0xFF;
    TEXT_COLOR.b = 0xFF;
    TEXT_COLOR.a = 0xFF;
    TEXT = 0;
    TEXT_X = 0;
    TEXT_Y = 0;
    V8();
  }  // EducateSkillsMakeWindows: other position and its own pool zero
  V8029C1E0(s16 X, s16 Y, const f32 &ZERO) : V8029C298(X, Y, 0x118, 0x40, 0x1FE, ZERO) {
    TEXT_COLOR.r = 0xFF;
    TEXT_COLOR.g = 0xFF;
    TEXT_COLOR.b = 0xFF;
    TEXT_COLOR.a = 0xFF;
    TEXT = 0;
    TEXT_X = 0;
    TEXT_Y = 0;
    V8();
  }
};

// what the window below shows of a unit, its SHOWS
#define SUMMARY_NAME 0x2
#define SUMMARY_CLASS 0x4
#define SUMMARY_LEVEL 0x8
#define SUMMARY_EXP 0x10
#define SUMMARY_HP 0x20
// how much of its capacity for skills is used
#define SUMMARY_SKILLS 0x40
#define SUMMARY_MODEL 0x10000

// the summary of a unit in the base, with its map model at one side
struct V8029BA44 : V8029C298 {
  virtual ~V8029BA44();
  virtual void V8();
  Unit802BB9C4 *UNIT;
  s32 SHOWS;
#ifndef __MWERKS__
  void V4(BasesListProc *) override;
#endif
  Pt8014071C CLIP_START, CLIP_END;
  s32 MODEL_LEFT;  // else the model is at the right and the text at the left
  GNode *MODEL;  // the model
  V8029BA44() : V8029C298(0x138, 0x12C, 0x108, 0x55, 0x1F4) {
    UNIT = 0;
    SHOWS = 0x1003C;
    MODEL_LEFT = 0;
    MODEL = 0;
    V8();
  }  // ShopConfirmUnit, ForgeConfirmUnit: geometry, flags and their own pool zero
  V8029BA44(s16 X, s16 Y, s16 W, s16 H, s16 L, s32 K, const f32 &ZERO) : V8029C298(X, Y, W, H, L, ZERO) {
    UNIT = 0;
    SHOWS = K;
    MODEL_LEFT = 0;
    MODEL = 0;
    V8();
  }
};
#ifdef __MWERKS__
PORT_LAYOUT(V8029BA44_layout_check, sizeof(V8029BA44) == 0x54 &&
  PORT_OFFSET(V8029BA44, UNIT) == 0x3C && PORT_OFFSET(V8029BA44, SHOWS) == 0x40 &&
  PORT_OFFSET(V8029BA44, MODEL_LEFT) == 0x4C && PORT_OFFSET(V8029BA44, MODEL) == 0x50)
#else
PORT_LAYOUT(V8029BA44_layout_check, sizeof(V8029BA44) == 0x54 &&
  PORT_OFFSET(V8029BA44, UNIT) == 0x3C && PORT_OFFSET(V8029BA44, SHOWS) == 0x40 &&
  PORT_OFFSET(V8029BA44, CLIP_START) == 0x44 &&
  PORT_OFFSET(V8029BA44, MODEL_LEFT) == 0x4C && PORT_OFFSET(V8029BA44, MODEL) == 0x50)
#endif

// a window with children
struct V8029C270 : V8029C298 {
  virtual ~V8029C270();
#ifdef __MWERKS__
  u8 F3C[0xC];
#else
  V8029C298 *find_child(s16 ID, u8 DEEP);
  LinkList ELEMENTS;
#endif
  V8029C270(s16 POSITION_X, s16 POSITION_Y, s16 WIDTH, s16 HEIGHT, s16 LAYER, const f32 &ZERO) : V8029C298(POSITION_X, POSITION_Y, WIDTH, HEIGHT, LAYER, ZERO) {
#ifdef __MWERKS__
    WindowListMakeEmpty(F3C);
#else
    WindowListMakeEmpty(&ELEMENTS);
#endif
  }
  V8029C270(s16 POSITION_X, s16 POSITION_Y, s16 LAYER) : V8029C298(POSITION_X, POSITION_Y, LAYER) {
#ifdef __MWERKS__
    WindowListMakeEmpty(F3C);
#else
    WindowListMakeEmpty(&ELEMENTS);
#endif
  }
  V8029C270(const s32 &POSITION_X, const s32 &POSITION_Y, const CtorSize &SIZE, s16 LAYER, const f32 &ZERO) : V8029C298(POSITION_X, POSITION_Y, SIZE, LAYER, ZERO) {
#ifdef __MWERKS__
    WindowListMakeEmpty(F3C);
#else
    WindowListMakeEmpty(&ELEMENTS);
#endif
  }
};

// the eight item slots of a unit
struct V8029DCD8 : V8029C270 {
  virtual ~V8029DCD8();
  virtual void V8();
#ifdef __MWERKS__
  virtual s16 items_gap() const;  // the space between the two halves
  virtual Pos__10 cursor_position() const;  // where the help window points to
#endif
  virtual void set_unit(Unit802BB9C4 *UNIT);
#ifdef __MWERKS__
  virtual s32 can_pick(ItemSlot *ITEM);  // whether an item can be picked
  virtual void draw_item(s16 X, s16 Y, s32 Z, ItemSlot *ITEM, s32 CAN_PICK);
  virtual void draw_row_panel(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, s32 HAS_INPUT);  // behind the item the hand is on
#endif
#ifndef __MWERKS__
  static void *operator new(PORT_SIZE_T SIZE) throw();
  static void operator delete(void *OBJECT) throw();
  void V4(BasesListProc *) override;
  void V6() override;
  void V7(BasesListProc *) override;
  void V5(BasesListProc *CONTEXT) override;
#endif
  // shows its hand, that of MARKED, the unit's face, and the half that can't be picked dark
  u8 SHOW_CURSOR, SHOW_MARKED, SHOW_FACE, SHADES_HALF;
  // the slot the hand is on, -1 for none, and the one that was picked first
  s16 SELECTED, MARKED;
  // the hand as it is drawn, below 0 before the first time, and the height of a row
  s16 CURSOR_X, CURSOR_Y, ROW_HEIGHT;
  Unit802BB9C4 *UNIT;
  // 1 lets the hand on the first empty slot of a half too. HALVES is BAG_WEAPONS, BAG_ITEMS or both
  s32 TAKES_EMPTY, HALVES;
  s16 MARGIN_X, MARGIN_Y;
#ifdef __MWERKS__
  Pt8014071C CLIP_START, CLIP_END;
#else
  Rect16 CLIP;
#endif
  // whether an item can be picked, and what it is asked with
  union {
    u8 (*ALLOWS)(void **, void *);
#ifdef __MWERKS__
    s32 (*ALLOWS_WORD)(void **, void *);
#endif
  };
  void *ALLOWS_ARGUMENT;
  V8029DCD8(s16 POSITION_X, s16 POSITION_Y, s16 WIDTH, s16 HEIGHT, s16 LAYER, const f32 &ZERO) : V8029C270(POSITION_X, POSITION_Y, WIDTH, HEIGHT, LAYER, ZERO) {
    SHOW_CURSOR = 1;
    SHOW_MARKED = 0;
    SHOW_FACE = 1;
    SHADES_HALF = 0;
#ifndef __MWERKS__
    SELECTED = -1;
    MARKED = 0;
#endif
    CURSOR_X = -1;
    CURSOR_Y = -1;
    ROW_HEIGHT = 0x20;
    UNIT = 0;
    TAKES_EMPTY = 0;
    HALVES = 3;
    MARGIN_X = 0x14;
    MARGIN_Y = 0;
    ALLOWS = 0;
#ifndef __MWERKS__
    ALLOWS_ARGUMENT = 0;
#endif
    V8();
  }
  V8029DCD8(s16 POSITION_X, s16 POSITION_Y, s16 LAYER) : V8029C270(POSITION_X, POSITION_Y, LAYER) {
    SHOW_CURSOR = 1;
    SHOW_MARKED = 0;
    SHOW_FACE = 1;
    SHADES_HALF = 0;
#ifndef __MWERKS__
    SELECTED = -1;
    MARKED = 0;
#endif
    CURSOR_X = -1;
    CURSOR_Y = -1;
    ROW_HEIGHT = 0x20;
    UNIT = 0;
    TAKES_EMPTY = 0;
    HALVES = 3;
    MARGIN_X = 0x14;
    MARGIN_Y = 0;
    ALLOWS = 0;
#ifndef __MWERKS__
    ALLOWS_ARGUMENT = 0;
#endif
    V8();
  }
#ifndef __MWERKS__
protected:
  enum Style { UNIT_PANEL, OUTFIT_PANEL, SHOP_PANEL };
  virtual Style style() const { return UNIT_PANEL; }
  bool has_slot(s16 INDEX) const;
  s16 row_y(s16 INDEX) const;
#endif
};

struct Ctor8017B830 : V8029DCD8 {
  virtual ~Ctor8017B830();
  virtual void V8();
  u8 TITLE;
  Ctor8017B830(s32 POSITION_X, s32 POSITION_Y, s32 LAYER);
#ifndef __MWERKS__
protected:
  Style style() const override { return OUTFIT_PANEL; }
#endif
};

#ifdef __MWERKS__
PORT_LAYOUT(Ctor8017B830_layout_check, sizeof(Ctor8017B830) == 0x7C &&
  PORT_OFFSET(Ctor8017B830, SHOW_CURSOR) == 0x48 && PORT_OFFSET(Ctor8017B830, SELECTED) == 0x4C &&
  PORT_OFFSET(Ctor8017B830, UNIT) == 0x58 && PORT_OFFSET(Ctor8017B830, ALLOWS) == 0x70 &&
  PORT_OFFSET(Ctor8017B830, ALLOWS_ARGUMENT) == 0x74 && PORT_OFFSET(Ctor8017B830, TITLE) == 0x78)
#else
PORT_LAYOUT(Ctor8017B830_layout_check, sizeof(Ctor8017B830) == 0x7C &&
  PORT_OFFSET(Ctor8017B830, SHOW_CURSOR) == 0x48 && PORT_OFFSET(Ctor8017B830, SELECTED) == 0x4C &&
  PORT_OFFSET(Ctor8017B830, UNIT) == 0x58 && PORT_OFFSET(Ctor8017B830, ALLOWS) == 0x70 &&
  PORT_OFFSET(Ctor8017B830, ALLOWS_ARGUMENT) == 0x74 && PORT_OFFSET(Ctor8017B830, TITLE) == 0x78)
#endif

struct Ctor80195C0C : V8029DCD8 {
  Ctor80195C0C(s32 X, s32 Y, s32 LAYER);
  virtual ~Ctor80195C0C();
  virtual void V8();
#ifndef __MWERKS__
protected:
  Style style() const override { return SHOP_PANEL; }
#endif
};

#ifndef __MWERKS__
struct ShopItemWindow : Ctor80195C0C {
  ShopItemWindow(s32 X, s32 Y, s32 LAYER);
};
#endif

// the window with the name and the description of a skill
struct V8029B874 : V8029C298 {
  virtual ~V8029B874();
  virtual void V8();
  // SkillInfoDrawSkill, the name row with the icon
  virtual void V9(s16 X, s16 Y, void *ITEM);
  // SkillInfoDrawFrame, the frame
  virtual void V10(BasesListProc *OWNER);
#ifndef __MWERKS__
  void V4(BasesListProc *OWNER) override;
#endif
  void *SKILL;
  s16 MARGIN_X, MARGIN_Y;
  // the content on the screen, what is drawn is cut off there
  Pt8014071C CLIP_START, CLIP_END;
  V8029B874(s16 X, s16 Y, s16 W, s16 H, s16 L, const f32 &ZERO) : V8029C298(X, Y, W, H, L, ZERO) {
    SKILL = 0;
    MARGIN_X = 0x14;
    MARGIN_Y = 8;
    V8();
  }
};

#ifndef __MWERKS__
PORT_C_BEGIN
void SkillInfoDraw(V8029B874 *WINDOW, BasesListProc *OWNER);
void SkillInfoDrawSkill(V8029B874 *WINDOW, s32 X, s32 Y, struct Tbl80375488 *SKILL);
void SkillInfoDrawFrame(V8029C298 *WINDOW, BasesListProc *OWNER);
PORT_C_END
#endif

struct V8029B990 : V8029C298 {
  virtual ~V8029B990();
#ifndef __MWERKS__
  void V4(BasesListProc *OWNER) override;
#endif
  Unit802BB9C4 *UNIT;
  V8029B990(s16 X, s16 Y, s16 W, s16 H, s16 L, const f32 &ZERO) : V8029C298(X, Y, W, H, L, ZERO) {
    UNIT = 0;
  }
};
PORT_LAYOUT(V8029B990_layout_check, sizeof(V8029B990) == 0x40 &&
  PORT_OFFSET(V8029B990, UNIT) == 0x3C)
#ifndef __MWERKS__
PORT_C_BEGIN
void UnitPanelDraw(V8029B990 *WINDOW, BasesListProc *OWNER);
PORT_C_END
#endif

// the weapon ranks of a unit with its movement, weight and build
struct V8029B9B8 : V8029C298 {
  virtual ~V8029B9B8();
#ifndef __MWERKS__
  void V4(BasesListProc *) override;
#endif
  virtual void V8();
  Unit802BB9C4 *UNIT;
  V8029B9B8(s16 X, s16 Y, s16 W, s16 H, s16 L, const f32 &ZERO) : V8029C298(X, Y, W, H, L, ZERO) {
    UNIT = 0;
    V8();
  }
};
PORT_LAYOUT(V8029B9B8_layout_check, sizeof(V8029B9B8) == 0x40 &&
  PORT_OFFSET(V8029B9B8, UNIT) == 0x3C)

// the stats of a unit without the hp and the movement, over its face
struct V8029BA14 : V8029C298 {
  virtual ~V8029BA14();
  virtual void V8();
  virtual void V9(s32 X, s32 Y, const char *LABEL, s32 PLAIN, s32 NOW, s32 LIMIT);  // draws a stat
#ifndef __MWERKS__
  void V4(BasesListProc *) override;
#endif
  Pt8014071C CLIP_START, CLIP_END;
  Unit802BB9C4 *UNIT;
  u8 SHOW_FACE;
  V8029BA14(s16 X, s16 Y, s16 W, s16 H, s16 L, const f32 &ZERO) : V8029C298(X, Y, W, H, L, ZERO) {
    UNIT = 0;
    SHOW_FACE = 1;
    V8();
  }
};
PORT_LAYOUT(V8029BA14_layout_check, sizeof(V8029BA14) == 0x4C &&
  PORT_OFFSET(V8029BA14, UNIT) == 0x44 && PORT_OFFSET(V8029BA14, SHOW_FACE) == 0x48)
#ifndef __MWERKS__
PORT_LAYOUT(V8029BA14_clip_layout_check, PORT_OFFSET(V8029BA14, CLIP_START) == 0x3C)
#endif

struct V8029F56C : V8029C298 {
  virtual ~V8029F56C();
  virtual void V8();
  virtual Pos__10 V9() const;
#ifdef __MWERKS__
  virtual s32 V10(SkillAnimEntry *SKILL);
  virtual void V11(s32 X, s32 Y, s32 ALPHA, SkillAnimEntry *SKILL, u8 SELECTED, s32 COLOR);
  virtual void V12(s32 X, s16 Y, s32 ALPHA, SkillAnimEntry *SKILL, u8 SELECTED, s32 COLOR);
  virtual void V13(s32 X, s16 Y, s32 ALPHA, SkillAnimEntry *SKILL, u8 SELECTED, s32 COLOR);
  virtual void V14();
#else
  void V4(BasesListProc *OWNER) override;
  void V5(BasesListProc *OWNER) override;
  void V6() override;
  void V7(BasesListProc *) override;
  s32 V10(SkillAnimEntry *SKILL);
  void V11(s32 X, s32 Y, s32 ALPHA, SkillAnimEntry *SKILL, u8 SELECTED, s32 COLOR);
  void V12(s32 X, s16 Y, s32 ALPHA, SkillAnimEntry *SKILL, u8 SELECTED, s32 COLOR);
  void V13(s32 X, s16 Y, s32 ALPHA, SkillAnimEntry *SKILL, u8 SELECTED, s32 COLOR);
  void V14();
#endif
  u8 HAS_CURSOR;
  // the skill the cursor is on, -1 without one, and where the hand is drawn
  s16 ROW, CURSOR_X, CURSOR_Y;
  s16 selected_row() const { return ROW; }
#ifdef __MWERKS__
  Pt8014071C CLIP_START, CLIP_END;
#else
  Rect16 CLIP;
#endif
  Unit802BB9C4 *UNIT;
  // what the frame shows as taken, on its way to the real value
  f32 CAPACITY;
  // a SkillsHeader and a SkillsMotion (base_skill_list_anim_work.h)
  u8 HEADER;
  s32 MOTION;
  // the skill that comes or goes, and how far that is, from 0 to 1
  SkillAnimEntry *CHANGED;
  f32 PROGRESS;
  V8029F56C(s16 X, s16 Y, s16 W, s16 H, s16 L, const f32 &ZERO, const f32 &ONE) : V8029C298(X, Y, W, H, L, ZERO) {
    HAS_CURSOR = 0;
    ROW = 0;
    CURSOR_X = -1;
    CURSOR_Y = -1;
    UNIT = 0;
    CAPACITY = ONE;
    HEADER = 0;
    MOTION = 0;
    CHANGED = 0;
    PROGRESS = ONE;
    V8();
  }
};
PORT_LAYOUT(V8029F56C_layout_check, sizeof(V8029F56C) == 0x64 &&
  PORT_OFFSET(V8029F56C, UNIT) == 0x4C &&
  PORT_OFFSET(V8029F56C, CAPACITY) == 0x50)

// windows built by OutfitUseReopen, OutfitUseMakeWindows, SecondhandShopShowItems, EducateLearnOpen and ShopMakeBuyers

// all stats of a unit over its face
struct V8029B9E4 : V8029C298 {
  virtual ~V8029B9E4();
  virtual void V8();
  virtual void V9(s32 X, s32 Y, const char *LABEL, s32 PLAIN, s32 NOW, s32 LIMIT);  // draws a stat
#ifndef __MWERKS__
  void V4(BasesListProc *) override;
#endif
  Pt8014071C CLIP_START, CLIP_END;
  Unit802BB9C4 *UNIT;
  u8 SHOW_FACE;
  V8029B9E4(s16 POSITION_X) : V8029C298(POSITION_X, 0x6C, 0x108, 0xD0, 0x1F4) {
    UNIT = 0;
    SHOW_FACE = 1;
    V8();
  }
};
PORT_LAYOUT(V8029B9E4_layout_check, sizeof(V8029B9E4) == 0x4C &&
  PORT_OFFSET(V8029B9E4, UNIT) == 0x44 && PORT_OFFSET(V8029B9E4, SHOW_FACE) == 0x48)
PORT_LAYOUT(V8029B9E4_clip_layout_check, PORT_OFFSET(V8029B9E4, CLIP_START) == 0x3C &&
  PORT_OFFSET(V8029B9E4, CLIP_END) == PORT_OFFSET(V8029B9E4, CLIP_START) + 4)

// where the text of the windows below goes, their ALIGN
#define LABEL_LEFT 0
#define LABEL_CENTER 1
#define LABEL_RIGHT 2

// a line of text in a box. COLOR is its TextColor
// the classes built on it only have other boxes: V8029DD4C the title of a screen, V8029DD20 a title with a picture, V8029DD78 the
// help line at the bottom
struct V8029DDA4 : V8029C298 {
  virtual ~V8029DDA4();
  // the box behind the label, empty in this class (null in the native table)
  virtual void V8(BasesListProc *OWNER);
#ifndef __MWERKS__
  void V4(BasesListProc *OWNER) override;
  void draw_label(BasesListProc *OWNER, const char *TEXT);
#endif
#ifdef __MWERKS__
  union {
    StrRaw LABEL;
    s32 F3C;
  };
#else
  StrRaw LABEL;
#endif
  s32 ALIGN;
  u8 COLOR;
  s16 MARGIN_LEFT, MARGIN_TOP, MARGIN_RIGHT, F54;
  V8029DDA4(s16 POSITION_X, s16 POSITION_Y, s16 WIDTH, s16 HEIGHT, s16 LAYER) : V8029C298(POSITION_X, POSITION_Y, WIDTH, HEIGHT, LAYER) {
    LABEL.size = 0;
    LABEL.cap = 0;
    LABEL.data = 0;
    LABEL.cap = 0;
    ALIGN = 0;
    COLOR = 1;
    MARGIN_LEFT = 0;
    MARGIN_TOP = 0;
    MARGIN_RIGHT = 0;
    F54 = 0;
  }
  V8029DDA4(s16 POSITION_X, s16 POSITION_Y, s16 WIDTH, s16 HEIGHT, s16 LAYER, const f32 &ZERO) : V8029C298(POSITION_X, POSITION_Y, WIDTH, HEIGHT, LAYER, ZERO) {
    LABEL.size = 0;
    LABEL.cap = 0;
    LABEL.data = 0;
    LABEL.cap = 0;
    ALIGN = 0;
    COLOR = 1;
    MARGIN_LEFT = 0;
    MARGIN_TOP = 0;
    MARGIN_RIGHT = 0;
    F54 = 0;
  }
};

struct V8029DD4C : V8029DDA4 {
  virtual ~V8029DD4C();
  // TitleDrawBox, the plain box
  virtual void V8(BasesListProc *OWNER);
  V8029DD4C(s16 POSITION_X, s16 POSITION_Y, s16 WIDTH, s16 HEIGHT, s16 LAYER) : V8029DDA4(POSITION_X, POSITION_Y, WIDTH, HEIGHT, LAYER) {}
  V8029DD4C(s16 POSITION_X, s16 POSITION_Y, s16 WIDTH, s16 HEIGHT, s16 LAYER, const f32 &ZERO) : V8029DDA4(POSITION_X, POSITION_Y, WIDTH, HEIGHT, LAYER, ZERO) {}
};

extern "C" {
extern const f32 lbl_803791E0;
}

// SecondhandShopShowItems: 0x44-byte window, vtable __vt__9V802A031C
struct V802A031C : V8029C298 {
  virtual ~V802A031C();
  virtual void V8();
  // ShopGoldWindowDrawFrame, the frame
  virtual void V9(BasesListProc *OWNER);
  // ShopGoldWindowDrawLines, the price, the gold and the number in stock
  virtual void V10(BasesListProc *OWNER);
#ifndef __MWERKS__
  void V4(BasesListProc *OWNER) override;
#endif
  union {
    s32 F3C;
    ItemRec *SELECTED;
  };
  s16 TEXT_X, TEXT_Y;
  V802A031C() : V8029C298(0x260, 0x14C, 0xE9, 0x47, 0x1F4, lbl_803791E0) {
    F3C = 0;
#ifndef __MWERKS__
    SELECTED = NULL;
#endif
    V8();
  }
  // ShopShowItems
  V802A031C(s16 POSITION_X, s16 POSITION_Y, s16 WIDTH, s16 HEIGHT, s16 LAYER, const f32 &ZERO) : V8029C298(POSITION_X, POSITION_Y, WIDTH, HEIGHT, LAYER, ZERO) {
    F3C = 0;
#ifndef __MWERKS__
    SELECTED = NULL;
#endif
    V8();
  }
};

extern "C" {
extern const f32 lbl_80379480;
}

// ShopMakeBuyers: general forms of the classes ForgeShowWeapon and ForgeMakeBuyers define locally
// the default ctors are those files' fixed geometry, so their local copies can go
struct V802A0384 : V8029C298 {
  virtual ~V802A0384();
  virtual void V8();
  // ItemWindowItemStyle, the style of the item icon
  virtual s32 V9(const ItemSlot *SLOT);
  // ItemWindowDrawFrame, the frame with the page arrow
  virtual void V10(BasesListProc *OWNER);
  // ItemWindowDrawItem, the item icon and name
  virtual void V11(BasesListProc *OWNER);
#ifndef __MWERKS__
  void V4(BasesListProc *OWNER) override;
#endif
  void *ITEM;
  Unit802BB9C4 *UNIT;
  // an arrow at the frame, 1 at the upper edge, 2 at the lower one, 0 none
  u8 ARROW;
  s16 LINE_HEIGHT;
  u8 SHOW_FRAME;
  s16 MARGIN_X, MARGIN_Y;
  V802A0384(s16 POSITION_X, s16 POSITION_Y, s16 WIDTH, s16 HEIGHT, s16 LAYER, const f32 &ZERO) : V8029C298(POSITION_X, POSITION_Y, WIDTH, HEIGHT, LAYER, ZERO) {
    ITEM = 0;
    UNIT = 0;
    ARROW = 0;
    LINE_HEIGHT = 0x20;
    SHOW_FRAME = 0;
    MARGIN_X = 0x14;
    MARGIN_Y = 0;
    V8();
  }
  V802A0384() : V8029C298(0x260, 0x74, 0x108, 0, 0xBE, lbl_80379480) {
    ITEM = 0;
    UNIT = 0;
    ARROW = 0;
    LINE_HEIGHT = 0x20;
    SHOW_FRAME = 0;
    MARGIN_X = 0x14;
    MARGIN_Y = 0;
    V8();
  }
};

#ifndef __MWERKS__
PORT_C_BEGIN
void ItemWindowDraw(V802A0384 *WINDOW, BasesListProc *OWNER);
s32 ItemWindowItemStyle(V802A0384 *WINDOW, const ItemSlot *SLOT);
void ItemWindowDrawFrame(V802A0384 *WINDOW, BasesListProc *OWNER);
void ItemWindowDrawItem(V802A0384 *WINDOW, BasesListProc *OWNER);
PORT_C_END
#endif

struct V802A0278 : V8029C298 {
  virtual ~V802A0278();
  virtual void V8();
  // ConvoyWindowDrawTitle, the title line
  virtual void V9(s16 Y);
  // ConvoyWindowDrawCapacity, the convoy count line
  virtual void V10(s16 Y);
  // ConvoyWindowDrawCount, the number of the selected item in the convoy
  virtual void V11(s16 Y, s32 SHOW);
  // ConvoyWindowDrawItem, the selected item
  virtual void V12(s16 Y);
  // ConvoyWindowDrawFrame, the frame
  virtual void V13(BasesListProc *OWNER);
  // ConvoyWindowDrawLines, the lines of the selected mode
  virtual void V14(BasesListProc *OWNER);
#ifndef __MWERKS__
  void V4(BasesListProc *OWNER) override;
#endif
  s32 MODE;
  ItemRec *SELECTED;
  s16 TEXT_X, TEXT_Y;
  V802A0278(s16 POSITION_X, s16 POSITION_Y, s16 WIDTH, s16 HEIGHT, s16 LAYER, const f32 &ZERO) : V8029C298(POSITION_X, POSITION_Y, WIDTH, HEIGHT, LAYER, ZERO) {
    MODE = 0;
    SELECTED = 0;
    V8();
  }
  V802A0278() : V8029C298(0x260, 0x108, 0x110, 0x80, 0x1F4, lbl_80379480) {
    MODE = 0;
    SELECTED = 0;
    V8();
  }
};

#ifndef __MWERKS__
PORT_C_BEGIN
void ConvoyWindowDraw(V802A0278 *WINDOW, BasesListProc *OWNER);
void ConvoyWindowDrawTitle(V802A0278 *WINDOW, s32 Y);
void ConvoyWindowDrawCapacity(V802A0278 *WINDOW, s16 Y);
void ConvoyWindowDrawCount(V802A0278 *WINDOW, s32 TOP, u8 SHOW);
void ConvoyWindowDrawItem(const V802A0278 *WINDOW, s16 Y);
void ConvoyWindowDrawFrame(V802A0278 *WINDOW, BasesListProc *OWNER);
void ConvoyWindowDrawLines(V802A0278 *WINDOW, BasesListProc *OWNER);
PORT_C_END
#endif

#ifndef __MWERKS__
PORT_C_BEGIN
void ShopGoldWindowDraw(V802A031C *WINDOW, BasesListProc *OWNER);
void ShopGoldWindowDrawFrame(V802A031C *WINDOW, BasesListProc *OWNER);
void ShopGoldWindowDrawLines(V802A031C *WINDOW, BasesListProc *OWNER);
PORT_C_END
#endif

// the price and gold window of the shops and the Forge, 0x44 bytes, vtable __vt__9V802A02EC
struct V802A02EC : V8029C298 {
  virtual ~V802A02EC();
  virtual void V8();
  // PriceWindowDrawFrame, the frame
  virtual void V9(BasesListProc *OWNER);
#ifndef __MWERKS__
  void V4(BasesListProc *OWNER) override;
#endif
  s32 PRICE;
  s16 TEXT_X, TEXT_Y;
  V802A02EC() : V8029C298(0x260, 0x148, 0xE9, 0x47, 0x226, lbl_80379480) {
    PRICE = -1;
    V8();
  }
};

#ifndef __MWERKS__
PORT_C_BEGIN
void PriceWindowDraw(V802A02EC *WINDOW, BasesListProc *OWNER);
void PriceWindowDrawFrame(V802A02EC *WINDOW, BasesListProc *OWNER);
PORT_C_END
#endif

// the line at the bottom that says what to do, its table is lbl_8029DD78. STYLE 0 is a dark band that fades out at the top and at
// the bottom, 1 is dark down to its lower edge
struct V8029DD78 : V8029DDA4 {
  virtual ~V8029DD78();
#ifndef __MWERKS__
  void V4(BasesListProc *) override;
#endif
  s32 STYLE;
  V8029DD78(s16 POSITION_X, s16 POSITION_Y, s16 WIDTH, s16 HEIGHT, s16 LAYER, const f32 &ZERO) : V8029DDA4(POSITION_X, POSITION_Y, WIDTH, HEIGHT, LAYER, ZERO) {
    STYLE = 1;
    MARGIN_LEFT = 0x30;
    MARGIN_RIGHT = 0x30;
  }
};

extern "C" {
extern const f32 lbl_803796D8;
}

// EducateLearnOpen: 0x44-byte window, vtable __vt__9V802A02BC
struct V802A02BC : V8029C298 {
  virtual ~V802A02BC();
  virtual void V8();
  // SkillItemWindowDrawFrame, the frame
  virtual void V9(BasesListProc *OWNER);
#ifndef __MWERKS__
  void V4(BasesListProc *OWNER) override;
#endif
  SkillAnimEntry *SKILL;
  s16 TEXT_X, TEXT_Y;
  V802A02BC() : V8029C298(0x260, 0x14E, 0xE9, 0x47, 0x1F4, lbl_803796D8) {
    SKILL = 0;
    V8();
  }
};

#ifndef __MWERKS__
PORT_C_BEGIN
void SkillItemWindowDraw(V802A02BC *WINDOW, BasesListProc *OWNER);
void SkillItemWindowDrawFrame(V802A02BC *WINDOW, BasesListProc *OWNER);
PORT_C_END
#endif

struct V8029DD20 : V8029DD4C {
  virtual ~V8029DD20();
  // TitlePictureDrawBox, the box with the tab
  virtual void V8(BasesListProc *OWNER);
  // which of two plates, the picture on it, and how far from the left it is
  s32 PLATE;
  s16 PICTURE, PLATE_X;
  V8029DD20(s16 X, s16 Y, s16 W, s16 H, s16 L, const f32 &ZERO, s16 MARGIN = 0xB) : V8029DD4C(X, Y, W, H, L, ZERO) {
    PLATE = 0;
    PICTURE = MARGIN;
    PLATE_X = 0x10;
  }
};

#ifndef __MWERKS__
PORT_C_BEGIN
void LabelDraw(V8029DDA4 *WINDOW, BasesListProc *OWNER);
void TitleDrawBox(V8029DD4C *WINDOW, BasesListProc *OWNER);
void TitlePictureDrawBox(V8029DD20 *WINDOW, BasesListProc *OWNER);
PORT_C_END
#endif

#endif
