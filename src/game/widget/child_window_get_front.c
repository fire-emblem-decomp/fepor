#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/proto/widget_functions_apart.h"
#include "game/widget/desktop_widget.h"
#ifdef __MWERKS__
#pragma use_lmw_stmw on

#include "game/widget/widget_list.h"

static inline s32 count(List800E0A14 *LIST) {
  return LIST ? LIST->COUNT : 0;
}

static inline Win800E4ED4 *at(List800E0A14 *LIST, s32 i) {
  if (i < count(LIST)) {
    return (Win800E4ED4 *)LIST->v4(i);
  }
  return 0;
}

extern "C" {

static inline u8 is_at(Win800E4ED4 *CHILD, s32 X, s32 Y) {
  if (!WidgetIsShown(CHILD)) {
    return 0;
  }
  if ((X == CHILD->PLACE_X || CHILD->PLACE_X == -1) && (Y == CHILD->PLACE_Y || CHILD->PLACE_Y == -1)) {
    return 1;
  }
  return 0;
}

// the child that is shown in front, the window itself when it has none
Win800E4ED4 *ChildWindowGetFront(Win800E4ED4 *WINDOW) {
  s32 i;
  Win800E4ED4 *CHILD;

  if (!WidgetIsShown(WINDOW)) {
    return 0;
  }
  if (WINDOW->CHILDREN != NULL) {
    for (i = 0; i < count(WINDOW->CHILDREN); i++) {
      CHILD = at(WINDOW->CHILDREN, i);
      if (is_at(CHILD, WINDOW->SHOWN_X, WINDOW->SHOWN_Y)) {
        return CHILD;
      }
    }
  }
  return WINDOW;
}
}

#else

PORT_C_ENTRY Win800E4ED4 *ChildWindowGetFront(Win800E4ED4 *WINDOW) {
  return WINDOW->Win800E4ED4::v19();
}
#endif
