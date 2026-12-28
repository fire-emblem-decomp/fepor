// a drop box, a box with one name that opens to a list of names. its first names come from the file of the layout
#ifndef GAME_DROP_BOX_RECORD_H
#define GAME_DROP_BOX_RECORD_H
#include "game/widget/desktop_widget.h"
#ifdef __MWERKS__
#include "game/strvec.h"
#else
#include "game/widget/msl_vectors.h"

typedef struct {
  u32 CAP;
  u32 SIZE;
  uptr *DATA;
} ComboValues8011DB70;
#endif

typedef struct Rect8011DB70 {
  s32 LEFT;
  s32 TOP;
  s32 RIGHT;
  s32 BOTTOM;
} Rect8011DB70;

#if !defined(__MWERKS__) && defined(__cplusplus)
PORT_CPP_BEGIN
struct Widget8011DB70 : Win800E4ED4 {
  Widget8011DB70(ResIface *SOURCE, Rec800C9A50 *CONFIG);
  virtual ~Widget8011DB70();
  virtual void v0();
  virtual void v3(void *CONTEXT);
  virtual void v12(s32 X, s32 Y);
  virtual void v13(s32 X, s32 Y);
  virtual void v14(s32 X, s32 Y);
  virtual void v16(s32 X, s32 Y);
#else
typedef struct Widget8011DB70 {
  Win800E4ED4 BASE;
#endif
#ifdef __MWERKS__
  StrVec NAMES;  // 0xAC
  IntVec VALS;   // 0xB8
#else
  VecStr800CA9F0 NAMES;
  ComboValues8011DB70 VALS;
#endif
  // the size of the box while it is closed
  s32 CLOSED_W;
  s32 CLOSED_H;
  // where the list opens and where the button is, both from the corner of the box
  Rect8011DB70 LIST_AREA;
  Rect8011DB70 BUTTON_AREA;
  s32 SELECTED;
  u8 OPEN;
  u8 PADF1[3];
  // the first row that shows, and how many do at most
  s32 FIRST;
  s32 ROWS;
  // called when a row was picked
  s32 (*ON_PICK)(void);
#if !defined(__MWERKS__) && defined(__cplusplus)
};
PORT_CPP_END
#else
} Widget8011DB70;
#endif

// the pixel height of one name row and the padding below the last row, the height of the open box is CLOSED_H + rows * COMBO_ROW_HEIGHT + COMBO_PAD
#define COMBO_ROW_HEIGHT 16
#define COMBO_PAD 2

// the desktop widget base of a combobox: a member in the C layout, an implicit upcast in the C++ class
#if !defined(__MWERKS__) && defined(__cplusplus)
#define COMBO_WIN(W) (W)
#else
#define COMBO_WIN(W) (&(W)->BASE)
#endif

#ifdef __MWERKS__
PORT_LAYOUT(Widget8011DB70SizeCheck, sizeof(Widget8011DB70) == 0x100)
#endif
#ifdef __MWERKS__
PORT_LAYOUT(Widget8011DB70MemberOffsets,
  PORT_OFFSET(Widget8011DB70, NAMES) == 0xac &&
  PORT_OFFSET(Widget8011DB70, VALS) == 0xb8)
#endif

#endif
