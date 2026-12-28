#ifndef GAME_SKILL_LIST_WINDOW_H
#define GAME_SKILL_LIST_WINDOW_H

#ifdef __MWERKS__
#include "game/list_link.h"
#include "game/menu/ui_constructors.h"

struct Pos;

struct CtorList {
  u32 COUNT;
  Link END;
  CtorList() { WindowListMakeEmpty(this); }
};

// a window with a list that scrolls, row by row in slides of four ticks. this one is the list of all skills
struct Ctor801C189C : V8029C270 {
  virtual ~Ctor801C189C();
  virtual void V8();
  virtual Pos__10 V9();  // where the help window points to
  virtual s16 visible_rows() const;
  virtual s32 can_pick(void *ENTRY);
  virtual void draw_item(s16 X, s16 Y, s32 Z, void *ENTRY, s32 CAN_PICK);
  virtual void draw_frame();
  struct V8029B91C *SCROLLBAR;
  u8 SHOW_CURSOR;
  s16 SELECTED;  // the entry the cursor is on
  // the cursor as it is drawn, -1 before the first time
  s16 CURSOR_X, CURSOR_Y;
  s16 TOP_ROW;  // the first row shown
  s16 COLUMNS;
  f32 SLIDE;  // the pixels a slide still has to go, below 0 for one upwards
  s16 MARGIN_X, MARGIN_Y;
  s16 CLIP[4];  // the content on the screen, the rows are cut off there
  CtorList ENTRIES;
  // whether an entry can be picked, and what it is asked with. without one the class decides
  u8 (*ALLOWS)(void *, s32);
  s32 ALLOWS_ARGUMENT;
  V8029F5E0 UP_ARROW, DOWN_ARROW;
  Ctor801C189C(const Pos &POSITION, const Pos &SIZE, s16 LAYER, s32 PX, s32 PY);
};

// the skills a unit can learn or give up in the base
struct EducationItemList : Ctor801C189C {
  virtual ~EducationItemList();
  Unit802BB9C4 *UNIT;
};

PORT_LAYOUT(Ctor801C189CFilterLayout, PORT_OFFSET(Ctor801C189C, ALLOWS) == 0x74 &&
  PORT_OFFSET(Ctor801C189C, ALLOWS_ARGUMENT) == 0x78 && PORT_OFFSET(EducationItemList, UNIT) == 0xCC)
#else
#include "game/rect16.h"
#include "game/menu/window_scrollbar.h"

struct Unit802BB9C4;

struct CtorList : LinkList {
  CtorList() { WindowListMakeEmpty(this); }
  ~CtorList() { ListEraseRange(this, END.NEXT, &END); }
};

// a window with a list that scrolls, row by row in slides of four ticks. this one is the list of all skills
struct Ctor801C189C : V8029C270 {
  virtual ~Ctor801C189C();
  void V6() override;
  void V7(BasesListProc *) override { input_with_flags(0); }
  virtual void V8();
  void V4(BasesListProc *CONTEXT) override;
  void V5(BasesListProc *CONTEXT) override;
  void input_with_flags(s32 FLAGS) override;
  virtual void draw_frame(BasesListProc *OWNER);
  virtual void draw_item(s16 X, s16 Y, u8 *ENTRY);
  virtual s16 visible_rows() const;
  WindowScrollBar *SCROLLBAR;
  u8 SHOW_CURSOR;
  s16 SELECTED;  // the entry the cursor is on
  // the cursor as it is drawn, -1 before the first time
  s16 CURSOR_X, CURSOR_Y;
  s16 TOP_ROW;  // the first row shown
  s16 COLUMNS;
  f32 SLIDE;  // the pixels a slide still has to go, below 0 for one upwards
  s16 MARGIN_X, MARGIN_Y;
  Rect16 CLIP;
  CtorList ENTRIES;
  // whether an entry can be picked, and what it is asked with. without one the class decides
  u8 (*ALLOWS)(void *, s32);
  s32 ALLOWS_ARGUMENT;
  V8029F5E0 UP_ARROW, DOWN_ARROW;
  Ctor801C189C(const CtorSize &POSITION, const CtorSize &SIZE, s16 LAYER);
};

// the skills a unit can learn or give up in the base
struct EducationItemList : Ctor801C189C {
  EducationItemList(s16 X, s16 Y, s16 HEIGHT, s16 LAYER);
  void V8() override;
  CtorSize selection_position() const {
    const s16 WIDTH = (s16)(CLIENT_RIGHT - CLIENT_LEFT) / COLUMNS;
    const CtorSize POSITION = {(s16)(WIDTH * (SELECTED % COLUMNS) + MARGIN_X),
      (s16)((SELECTED / COLUMNS - TOP_ROW) * 32 + MARGIN_Y)};
    return client_position(POSITION);
  }
  void draw_frame(BasesListProc *OWNER) override;
  void draw_item(s16 X, s16 Y, u8 *ENTRY) override;
  s16 visible_rows() const override;
  Unit802BB9C4 *UNIT;
};
#endif

#endif
