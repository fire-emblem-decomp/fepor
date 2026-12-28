#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#pragma force_active off
#include "game/screen/lesson_sort.h"
#pragma force_active on

// sorts the rows of the guide by their category, and within one by the alphabet, the sort of the c++ library's list: it halves the
// list, sorts both parts and merges them
extern "C" void LessonListSortByCategory(TutorialList *LIST, ByCategory ORDER) {
  switch ((s32)LIST->COUNT) {
  case 0:
  case 1:
    break;
  case 2: {
    Link *SECOND = LIST->END.NEXT->NEXT;
    Link *FIRST = LIST->END.NEXT;
    if (comes_first(LESSON_OF(SECOND), LESSON_OF(FIRST), ORDER)) {
      swap_two(LIST, FIRST, SECOND);
    }
    break;
  }
  default: {
    Link *MIDDLE = LIST->END.NEXT;
    u32 HALF = LIST->COUNT >> 1;
    Link *LAST;
    LinkList REST;
    u32 i;
    for (i = HALF; i != 0; i--) {
      MIDDLE = MIDDLE->NEXT;
    }
    REST.COUNT = 0;
    REST.END.NEXT = &REST.END;
    REST.END.PREV = &REST.END;
    LAST = LIST->END.PREV;
    MIDDLE->PREV->NEXT = LAST->NEXT;
    LAST->NEXT->PREV = MIDDLE->PREV;
    REST.END.PREV->NEXT = MIDDLE;
    MIDDLE->PREV = REST.END.PREV;
    REST.END.PREV = LAST;
    LAST->NEXT = &REST.END;
    REST.COUNT = LIST->COUNT - HALF;
    LIST->COUNT = HALF;
    LessonListSortByCategory(LIST, ORDER);
    LessonListSortByCategory((TutorialList *)&REST, ORDER);
    LessonListMergeByCategory(LIST, (TutorialList *)&REST, ORDER);
    // the destructor of the second half, which is empty by now
    {
      Link *NODE = REST.END.NEXT;
      if (NODE != &REST.END) {
        Link *TAIL = REST.END.PREV;
        NODE->PREV->NEXT = TAIL->NEXT;
        TAIL->NEXT->PREV = NODE->PREV;
        while (NODE != &REST.END) {
          Link *GONE = NODE;
          NODE = NODE->NEXT;
          __dl__FPv(GONE);
          REST.COUNT--;
        }
      }
    }
  }
  }
}
