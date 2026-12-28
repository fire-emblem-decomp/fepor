#ifndef GAME_ROSTER_WINDOW_H
#define GAME_ROSTER_WINDOW_H
// the roster of the base, the shops and the support screen: names in columns that scroll row by row, a hand on one of them, and an
// arrow at the top or the bottom while there is more that way
//   Ctor8016A5D8        the roster itself
//   V8029BAD0           with a row for the convoy below the units, for who gets what was bought or forged
//   Ctor8017B9D0        with a thinner frame, in the outfit and the skill screens
//   SupportUnitWindow   with the units' map models, in the support screen

// SELECTED when the hand is on the convoy row
#define ROSTER_CONVOY 0x7FFF

#ifdef __MWERKS__
#include "game/menu/list_window_record.h"
#include "game/list_link.h"

struct Unit802BB9C4;
typedef s32 (*ModelMenuFilterNative)(uptr, uptr);

// the c view of the class below
typedef struct ModelMenuNative {
  Win8029C270 BASE;
  struct TutorialScrollBar *SCROLLBAR;
  u8 SHOW_CURSOR, SHOW_MARKED;
  s16 SELECTED, MARKED, CURSOR_X, CURSOR_Y, TOP_ROW, COLUMNS, ROW_HEIGHT;
  f32 SLIDE;
  s16 DRAWN_SLIDE, MARGIN_X, MARGIN_Y;
  u8 CLIP[0xA];
  LinkList ENTRIES;
  ModelMenuFilterNative CALLBACK;
  struct Unit802BB9C4 *CONTEXT;
  u8 ARROWS[2][0x28];
} ModelMenuNative;

PORT_LAYOUT(ModelMenuNativeSize, sizeof(ModelMenuNative) == 0xD4)
PORT_LAYOUT(ModelMenuNativeScroll, PORT_OFFSET(ModelMenuNative, SCROLLBAR) == 0x48)
PORT_LAYOUT(ModelMenuNativeSelection, PORT_OFFSET(ModelMenuNative, SELECTED) == 0x4E)
PORT_LAYOUT(ModelMenuNativeMode, PORT_OFFSET(ModelMenuNative, COLUMNS) == 0x58)
PORT_LAYOUT(ModelMenuNativeEntries, PORT_OFFSET(ModelMenuNative, ENTRIES) == 0x70)
PORT_LAYOUT(ModelMenuNativeCallback, PORT_OFFSET(ModelMenuNative, CALLBACK) == 0x7C)
PORT_LAYOUT(ModelMenuNativeContext, PORT_OFFSET(ModelMenuNative, CONTEXT) == 0x80)
#else
#include "game/menu/ui_constructors.h"

struct WindowScrollBar;
struct Unit802BB9C4;

// a unit of the roster, MODEL is the node that draws its map model a second time
struct ModelMenuEntry {
  static void *operator new(PORT_SIZE_T SIZE) throw();
  static void operator delete(void *OBJECT) throw();

  Link LINKS;
  union { s32 INDEX; Unit802BB9C4 *UNIT; };
  GNode *MODEL;

  static const ModelMenuEntry *from_link(const Link *LINK) {
    // the link is the first member of the standard layout entry
    return reinterpret_cast<const ModelMenuEntry *>(LINK);
  }
};

struct ModelMenuEntries : LinkList {
  ModelMenuEntries();
  ~ModelMenuEntries();
};

struct Ctor8016A5D8 : V8029C270 {
  static void *operator new(PORT_SIZE_T SIZE) throw();
  static void operator delete(void *OBJECT) throw();

  virtual ~Ctor8016A5D8();
  virtual void V8();  // lays it out
  void V4(BasesListProc *CONTEXT) override;
  void V5(BasesListProc *CONTEXT) override;
  void V6() override;
  void V7(BasesListProc *CONTEXT) override;
  virtual s16 visible_rows() const;
  // ends with a unit, or with all units of a list
  void append(Unit802BB9C4 *UNIT);
  void append_group(s32 GROUP);
  Unit802BB9C4 *selected_unit() const;
  CtorSize selection_position() const {
    const CtorSize POSITION = {(s16)(column_width() * (SELECTED % COLUMNS) + MARGIN_X),
      (s16)(ROW_HEIGHT * (SELECTED / COLUMNS - TOP_ROW) + MARGIN_Y)};
    return client_position(POSITION);
  }
  void select_unit(const Unit802BB9C4 *UNIT);
  WindowScrollBar *SCROLLBAR;
  // shows its hand, and that of MARKED
  u8 SHOW_CURSOR, SHOW_MARKED;
  // the entry the hand is on
  s16 SELECTED;
  // the entry that was picked first, for a trade
  s16 MARKED;
  // the hand as it is drawn, -1 before the first time
  s16 CURSOR_X, CURSOR_Y;
  // the first row shown
  s16 TOP_ROW;
  // how many names are in a row, and how high it is
  s16 COLUMNS, ROW_HEIGHT;
  // the pixels a slide still has to go, below 0 for one upwards, and what the last frame was drawn with
  f32 SLIDE;
  s16 DRAWN_SLIDE;
  // where the first name is in the content
  s16 MARGIN_X, MARGIN_Y;
  Rect16 CLIP;
  ModelMenuEntries ENTRIES;
  // whether a unit can be picked, and what it is asked with. without one every unit can
  s32 (*ALLOWS)(void *, void *);
  void *ALLOWS_ARGUMENT;
  V8029F5E0 UP_ARROW, DOWN_ARROW;
  Ctor8016A5D8(s32 X, s32 Y, s32 HEIGHT, s32 LAYER);
  Ctor8016A5D8(const CtorSize &POSITION, const CtorSize &SIZE, s32 LAYER);

protected:
  void draw_rows(BasesListProc *CONTEXT);
  virtual void draw_panel(BasesListProc *CONTEXT);
  void draw_cursor(BasesListProc *CONTEXT, s16 X, s16 Y, s16 ROW_X, f32 FRONT_Z, f32 ROW_Z, s16 SHIFT = 0, f32 Z_SHIFT = 0.0f);
  s16 column_width() const { return (s16)(CLIENT_RIGHT - CLIENT_LEFT) / COLUMNS; }
};

struct V8029BAD0 : Ctor8016A5D8 {
  V8029BAD0(s32 X, s32 Y, s32 HEIGHT, s32 LAYER);
  V8029BAD0(const CtorSize &POSITION, const CtorSize &SIZE, s32 LAYER);
  virtual void V8();
  s16 visible_rows() const override { return SHOWN_ROWS; }
  void V5(BasesListProc *CONTEXT) override;
  void V6() override;
  s16 SHOWN_ROWS;

protected:
  void draw_panel(BasesListProc *CONTEXT) override;
};

struct Ctor8017B9D0 : Ctor8016A5D8 {
  Ctor8017B9D0(s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER);
  virtual void V8();
  s16 visible_rows() const override { return SHOWN_ROWS; }
  void V5(BasesListProc *CONTEXT) override;
  s16 SHOWN_ROWS;

protected:
  void draw_panel(BasesListProc *CONTEXT) override;
};
#endif
#endif

#if defined(__MWERKS__) && defined(__cplusplus) && !defined(GAME_MENU8016A5D8_CPP_H)
#define GAME_MENU8016A5D8_CPP_H
#include "game/menu/ui_constructors.h"

struct Pos;
struct Ctor8016A5D8 : V8029C270 {
  virtual ~Ctor8016A5D8();
  virtual void V8();  // lays it out
  virtual Pos__10 V9() const;  // where the help window points to
  virtual void set_column_width(s16 WIDTH);  // does nothing in every table
  virtual s16 column_width() const;
  virtual void set_visible_rows(s16 ROWS);
  virtual s16 visible_rows() const;
  virtual s32 can_pick(Unit802BB9C4 *UNIT);
  virtual void draw_unit(s16 X, s32 Y, s32 Z, Unit802BB9C4 *UNIT, s32 CAN_PICK);
  virtual void draw_row_panel(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 HAS_INPUT);  // behind the unit the hand is on
  virtual void draw_frame(BasesListProc *OWNER);
  virtual void draw_marked(BasesListProc *OWNER);  // the hand that stays on the first pick
  struct V8029B91C *SCROLLBAR;
  // shows its hand, and that of MARKED
  u8 SHOW_CURSOR, SHOW_MARKED;
  // the entry the hand is on
  s16 SELECTED;
  // the entry that was picked first, for a trade
  s16 MARKED;
  // the hand as it is drawn, -1 before the first time
  s16 CURSOR_X, CURSOR_Y;
  // the first row shown
  s16 TOP_ROW;
  // how many names are in a row, and how high it is
  s16 COLUMNS, ROW_HEIGHT;
  // the pixels a slide still has to go, below 0 for one upwards, and what the last frame was drawn with
  f32 SLIDE;
  s16 DRAWN_SLIDE;
  // where the first name is in the content
  s16 MARGIN_X, MARGIN_Y;
  Pt8014071C CLIP_START, CLIP_END;
  Member70 ENTRIES;
  // whether a unit can be picked, and what it is asked with. without one every unit can
  s32 (*ALLOWS)(void *, void *);
  void *ALLOWS_ARGUMENT;
  V8029F5E0 UP_ARROW, DOWN_ARROW;
  Ctor8016A5D8(s32 X, s32 Y, s32 HEIGHT, s32 LAYER);
  Ctor8016A5D8(const Pos &POSITION, const Pos &SIZE, s32 LAYER, s32 PX, s32 PY);
};
PORT_LAYOUT(OutfitModelFields, PORT_OFFSET(Ctor8016A5D8, SHOW_MARKED) == 0x4D &&
  PORT_OFFSET(Ctor8016A5D8, MARKED) == 0x50 && PORT_OFFSET(Ctor8016A5D8, ALLOWS) == 0x7C &&
  PORT_OFFSET(Ctor8016A5D8, ALLOWS_ARGUMENT) == 0x80 && sizeof(Ctor8016A5D8) == 0xD4)

struct V8029BAD0 : Ctor8016A5D8 {
  V8029BAD0(const Pos &POSITION, const Pos &SIZE, s32 LAYER);
  virtual void V8();
  // how many rows are shown
  s16 SHOWN_ROWS;
};

PORT_LAYOUT(V8029BAD0Fields, sizeof(V8029BAD0) == 0xD8 &&
  PORT_OFFSET(V8029BAD0, SHOWN_ROWS) == 0xD4)

struct Ctor8017B9D0 : Ctor8016A5D8 {
  Ctor8017B9D0(s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER);
  virtual void V8();
  // how many rows are shown
  s16 SHOWN_ROWS;
};

PORT_LAYOUT(Ctor8017B9D0Layout, sizeof(Ctor8017B9D0) == 0xD8 &&
  PORT_OFFSET(Ctor8017B9D0, SHOWN_ROWS) == 0xD4)
#endif
