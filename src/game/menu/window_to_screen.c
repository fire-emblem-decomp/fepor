#include "m2c/m2c_prelude.h"
#pragma use_lmw_stmw on

#include "game/menu/window_corners.h"

Rec8014071C *WindowParent(const Rec8014071C *WINDOW);
Pt8014071C *WindowClientCorner(const Rec8014071C *WINDOW);
Pt8014071C *WindowPointCopy(Pt8014071C *DEST, const Pt8014071C *SOURCE);
Pt8014071C *WindowCorner(const Rec8014071C *WINDOW);
// mwcc passes a Pt8014071C by reference, the host passes the value the definitions take
#ifdef __MWERKS__
Pt8014071C *WindowPointAdd(Pt8014071C *POINT, const Pt8014071C *OTHER);
void WindowPointAssign(Pt8014071C *DEST, const Pt8014071C *SOURCE);
void WindowPointAssignInner(Pt8014071C *DEST, const Pt8014071C *SOURCE);
#define PT_ARG(P) (P)
#else
Pt8014071C *WindowPointAdd(Pt8014071C *POINT, Pt8014071C OTHER);
void WindowPointAssign(Pt8014071C *DEST, Pt8014071C SOURCE);
void WindowPointAssignInner(Pt8014071C *DEST, Pt8014071C SOURCE);
#define PT_ARG(P) (*(P))
#endif
void WindowPointSum(Pt8014071C *SUM, const Pt8014071C *LEFT, const Pt8014071C *RIGHT);
const Pt8014071C *WindowPointPass(const Pt8014071C *POINT);

static inline Pt8014071C *sum_of(Pt8014071C *SUM, const Pt8014071C *LEFT, const Pt8014071C *RIGHT) {
  WindowPointSum(SUM, LEFT, RIGHT);
  return SUM;
}

static inline Pt8014071C *add_to_copy(Pt8014071C *COPY, const Pt8014071C *LEFT, const Pt8014071C *RIGHT) {
  return WindowPointAdd(WindowPointCopy(COPY, LEFT), PT_ARG(RIGHT));
}

#pragma opt_propagation off
// a point of the client area of a window as a point of the screen. the corner of each window counts from the client
// area of the one around it. it is the recursion below unrolled three windows deep, as the inline functions of the
// original left it
Pt8014071C *WindowToScreen(const Rec8014071C *WINDOW, Pt8014071C *OUT, const Pt8014071C *IN) {
  Pt8014071C CORNER;
  Pt8014071C RESULT;
  Pt8014071C POINT;
  Pt8014071C CLIENT;
  Pt8014071C PARENT_CLIENT;
  Pt8014071C MOVED;
  Pt8014071C PARENT_CORNER;
  Pt8014071C SECOND_CLIENT;
  Pt8014071C PARENT_MOVED;
  Pt8014071C SECOND_CORNER;
  Pt8014071C THIRD_CLIENT;
  Pt8014071C SECOND_MOVED;
  Pt8014071C THIRD_CORNER;
  Pt8014071C COPY;
  const Rec8014071C *THIRD;
  const Rec8014071C *PARENT;
  const Rec8014071C *SECOND;

  CORNER = WINDOW->CORNER;
  PARENT = WINDOW->PARENT;
  if (PARENT != NULL) {
    PARENT_CORNER = *WindowPointPass(&PARENT->CORNER);
    SECOND = PARENT->PARENT;
    if (SECOND != NULL) {
      SECOND_CORNER = *WindowCorner(SECOND);
      if (SECOND->PARENT != NULL) {
        THIRD = WindowParent(SECOND);
        WindowPointCopy(&THIRD_CORNER, WindowCorner(THIRD));
        if (WindowParent(THIRD) != NULL) {
          WindowToScreen(WindowParent(THIRD), &THIRD_CORNER, &THIRD_CORNER);
        }
        WindowPointSum(&THIRD_CLIENT, &THIRD_CORNER, WindowClientCorner(THIRD));
        WindowPointSum(&SECOND_MOVED, &THIRD_CLIENT, &SECOND_CORNER);
        WindowPointAssignInner(&SECOND_CORNER, PT_ARG(&SECOND_MOVED));
      }
      WindowPointSum(&SECOND_CLIENT, &SECOND_CORNER, WindowClientCorner(SECOND));
      WindowPointSum(&PARENT_MOVED, &SECOND_CLIENT, &PARENT_CORNER);
      WindowPointAssign(&PARENT_CORNER, PT_ARG(&PARENT_MOVED));
    }
    WindowPointCopy(&MOVED, add_to_copy(&COPY, sum_of(&PARENT_CLIENT, &PARENT_CORNER, WindowClientCorner(PARENT)), &CORNER));
    CORNER.X = MOVED.X;
    CORNER.Y = MOVED.Y;
  }
  CLIENT = CORNER;
  CLIENT.X += WINDOW->CLIENT.X;
  CLIENT.Y += WINDOW->CLIENT.Y;
  POINT = CLIENT;
  POINT.X += IN->X;
  POINT.Y += IN->Y;
  RESULT = POINT;
  OUT->X = RESULT.X;
  OUT->Y = RESULT.Y;
  return OUT;
}
