#ifndef GAME_INFO_LIST_WINDOW_H
#define GAME_INFO_LIST_WINDOW_H

#include "game/menu/ui_constructors.h"
#include "game/bases/info_list_entry.h"
#include "game/list_link.h"
#ifdef __MWERKS__
extern "C" void InfoEntriesInit(void *OBJECT);

struct Member6C {
  u32 COUNT;
  Link END;
  Member6C() { InfoEntriesInit(this); }
};
#else
struct WindowScrollBar;
struct Unit802BB9C4;

struct Member6C : LinkList {
  Member6C() { COUNT = 0; END.PREV = END.NEXT = &END; }
  ~Member6C();
  void clear();
  void append(InformationEntry *ENTRY);
  const InformationEntry *at(s16 INDEX) const;
};
#endif

union InformationSelectionPoint {
  s16 v[2];
  u32 w;
  InformationSelectionPoint() {}
  InformationSelectionPoint &operator=(const Pt8014071C &P) { w = *(const u32 *)&P; return *this; }
};

// the list of the base conversations, a row for each that is there now: the name of the unit or a title, its map model at the left
// and the stars for how important it is. one that was heard is grey
struct Ctor801C41B4 : V8029C270 {
  virtual ~Ctor801C41B4();
#ifndef __MWERKS__
  void V6() override;
  void V4(BasesListProc *CONTEXT) override;
  void V5(BasesListProc *CONTEXT) override;
  void V7(BasesListProc *CONTEXT) override;
#endif
  virtual void V8();  // lays it out
#ifdef __MWERKS__
  virtual InformationSelectionPoint V9() const;  // where the help window points to
  virtual s16 V10() const;  // the width of a row
  virtual void V11();  // sets SHOWN_ROWS
  virtual s16 V12();  // how many rows are shown
  virtual void V13(s16 X, s16 Y, InformationEntryData *ENTRY);  // draws a row
  virtual void V14(BasesListProc *OWNER);  // draws the frame
#else
  virtual CtorSize V9() const;
  virtual s16 V10() const;
  virtual void V11(s16 VALUE);
  virtual s16 V12();
  virtual void V13(s16 X, s16 Y, InformationEntryData *ENTRY);
  virtual void V14(BasesListProc *OWNER);
#endif
#ifdef __MWERKS__
  struct V8029B91C *SCROLLBAR;
#else
  WindowScrollBar *SCROLLBAR;
#endif
  u8 SHOW_CURSOR;
  // the row the hand is on
  s16 SELECTED;
  // the hand as it is drawn, -1 before the first time
  s16 CURSOR_X, CURSOR_Y;
  // the first row shown
  s16 TOP_ROW;
  s16 ROW_HEIGHT, SHOWN_ROWS;
  // the pixels a slide still has to go, below 0 for one upwards
  f32 SLIDE;
  // where the first row is in the content
  s16 MARGIN_X, MARGIN_Y;
  // the content on the screen, the rows are cut off there
  Pt8014071C CLIP_START, CLIP_END;
  // the rows, InformationEntry
  Member6C ENTRIES;
  V8029F5E0 UP_ARROW, DOWN_ARROW;
  Ctor801C41B4(s32 X, s32 Y, s32 LAYER);
};

PORT_LAYOUT(InformationWindowFields, PORT_OFFSET(Ctor801C41B4, ENTRIES) == 0x6C &&
  PORT_OFFSET(Ctor801C41B4, SELECTED) == 0x4E && PORT_OFFSET(Ctor801C41B4, SLIDE) == 0x5C &&
  PORT_OFFSET(Ctor801C41B4, CLIP_END) == PORT_OFFSET(Ctor801C41B4, CLIP_START) + 4)

#endif
