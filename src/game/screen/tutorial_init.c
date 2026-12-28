#include "m2c/m2c_prelude.h"
#include "game/proto/screen_functions.h"
#include "game/rect16.h"
#include "game/screen/tutorial_entries.h"

#ifdef __MWERKS__
void __construct_array(void *OBJECTS, void *CONSTRUCTOR, void *DESTRUCTOR, u32 SIZE, u32 COUNT);
#else
#include "m2c/port_runtime.h"

static void construct_entry(void *OBJECT) {
  TutorialHeadingConstruct((TutorialEntry *)OBJECT);
}
#endif

static inline void set_rect(Rect16 *RECT, s16 LEFT, s16 TOP, s16 RIGHT, s16 BOTTOM) {
  RECT->x0 = LEFT;
  RECT->y0 = TOP;
  RECT->x1 = RIGHT;
  RECT->y1 = BOTTOM;
}

#pragma use_lmw_stmw on
// the static objects of the guide: the size of each picture in window/tutmenu.tpl, and the headings between the groups of lessons
void TutorialInit(void) {
  // the title
  set_rect(&lbl_803765AC, 0, 0, 216, 48);
  // the words above the columns
  set_rect(&lbl_803765B4, 0, 0, 544, 26);
  // the plate of a group
  set_rect(&lbl_803765BC, 0, 0, 100, 34);
  // nothing reads this one
  set_rect(&lbl_803765C4, 0, 0, 96, 32);
  // the back of the rows
  set_rect(&lbl_803765CC, 0, 0, 544, 32);
  // a line between two columns: the top, the middle and the bottom
  set_rect(&lbl_803765D4, 0, 0, 2, 8);
  set_rect(&lbl_803765DC, 0, 0, 2, 8);
  set_rect(&lbl_803765E4, 0, 0, 2, 8);
  // the ornament beside a heading
  set_rect(&lbl_803765EC, 0, 0, 56, 24);
  // the bottom of the frame: the left corner, the middle and the right corner
  set_rect(&lbl_803765F4, 0, 0, 16, 8);
  set_rect(&lbl_803765FC, 0, 0, 8, 8);
  set_rect(&lbl_80376604, 0, 0, 16, 8);
#ifdef __MWERKS__
  __construct_array(TUTORIAL_HEADINGS, TutorialHeadingConstruct, NULL, sizeof(TUTORIAL_HEADINGS[0]), 24);
#else
  port_rt_construct_array(TUTORIAL_HEADINGS, construct_entry, NULL, sizeof(TUTORIAL_HEADINGS[0]), 24);
#endif
}

// its .ctors entry belongs to this unit
PORT_CTOR_ENTRY static void *const TutorialInit__ctor = (void *)TutorialInit;
