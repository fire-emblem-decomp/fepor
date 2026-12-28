#ifndef GAME_LIST_BOX_RECORD_H
#define GAME_LIST_BOX_RECORD_H

#include "game/widget/desktop_widget.h"
#include "game/widget/msl_vectors.h"
#include "game/rect32.h"

typedef struct {
  u32 CAPACITY;
  u32 COUNT;
  uptr *DATA;
} ListBoxValues800DDC34;

// a list of text rows, 16 pixels each, with a scroll bar at its right. the rectangles count from the box's own corner
#define LISTBOX800DDC34_OWN \
  VecStr800CA9F0 NAMES;         /* the text of each row */ \
  ListBoxValues800DDC34 VALUES; /* a value the caller gives each row */ \
  Rect32 LIST;                  /* the rows, then the two arrows and the part of the bar that can be dragged */ \
  Rect32 UP; \
  Rect32 DOWN; \
  Rect32 THUMB; \
  s32 THUMB_Y;                  /* below the upper arrow */ \
  s32 TOP;                      /* the first row in sight */ \
  s32 VISIBLE;                  /* how many are in sight */ \
  s32 SELECTED;                 /* -1 for none */ \
  u8 PRESS_UP;                  /* the arrow is held */ \
  u8 PRESS_DOWN; \
  void (*ON_SELECT)(struct ListBox800DDC34 *, s32, s32);

#if !defined(__MWERKS__) && defined(__cplusplus)
PORT_CPP_BEGIN
struct ListBox800DDC34 : Win800E4ED4 {
  ListBox800DDC34(ResIface *SOURCE, Rec800C9A50 *CONFIG);
  virtual ~ListBox800DDC34();
  virtual void v0();
  virtual void v3(void *CONTEXT);
  virtual void v12(s32 X, s32 Y);
  virtual void v13(s32 X, s32 Y);
  virtual void v14(s32 X, s32 Y);
  virtual void v20(s32 X, s32 Y, u32 KEY);
  LISTBOX800DDC34_OWN
};
PORT_CPP_END
#else
// the inherited members are also named directly, the union overlays them on BASE
typedef struct ListBox800DDC34 {
#ifdef __cplusplus
  Win800E4ED4 BASE;
#else
  union {
    Win800E4ED4 BASE;
    struct { WIN800E4ED4_ALL };
  };
#endif
  LISTBOX800DDC34_OWN
} ListBox800DDC34;
#endif

#ifdef __MWERKS__
PORT_LAYOUT(ListBox800DDC34Members, PORT_OFFSET(ListBox800DDC34, NAMES) == 0xac &&
  PORT_OFFSET(ListBox800DDC34, VALUES) == 0xb8 && PORT_OFFSET(ListBox800DDC34, LIST) == 0xc4 &&
  PORT_OFFSET(ListBox800DDC34, ON_SELECT) == 0x118 && sizeof(ListBox800DDC34) == 0x11c)
// the inherited members named directly sit on the base (mwcc c++ mode has no anonymous structs, so c mode only)
#ifndef __cplusplus
PORT_LAYOUT(ListBox800DDC34FlatOffsets,
  PORT_OFFSET(ListBox800DDC34, RES) == 0x0 &&
  PORT_OFFSET(ListBox800DDC34, X) == 0x48 &&
  PORT_OFFSET(ListBox800DDC34, Y) == 0x4c &&
  PORT_OFFSET(ListBox800DDC34, H) == 0x64 &&
  PORT_OFFSET(ListBox800DDC34, OVER) == 0x73)
#endif
#endif
#if !defined(__MWERKS__) && !defined(__cplusplus)
PORT_LAYOUT(ListBox800DDC34FlatBase,
  PORT_OFFSET(ListBox800DDC34, H) == PORT_OFFSET(ListBox800DDC34, BASE.H) &&
  PORT_OFFSET(ListBox800DDC34, X) == PORT_OFFSET(ListBox800DDC34, BASE.BASE.X))
#endif

#ifdef __cplusplus
extern "C" {
#endif
char *ListBoxGetSelectedText(ListBox800DDC34 *LIST);
#ifdef __cplusplus
}
#endif

#ifndef __MWERKS__
PORT_C_BEGIN
void ListBoxRemove(ListBox800DDC34 *LIST, sptr INDEX);
ListBox800DDC34 *ListBoxConstruct(ListBox800DDC34 *LIST, struct ResIface *SOURCE, void *CONFIG);
PORT_C_END
#endif

#endif
