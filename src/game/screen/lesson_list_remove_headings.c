#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/screen/tutorial_menu_work.h"

#ifdef __MWERKS__
extern "C" void __dl__FPv(void *NODE);
#endif

static inline TutorialNode *erase(TutorialList *LIST, TutorialNode *&FIRST, TutorialNode *END) {
  TutorialNode *LAST;
  if (FIRST == END) {
    return END;
  }
  LAST = END->prev;
  FIRST->prev->next = LAST->next;
  LAST->next->prev = FIRST->prev;
  while (FIRST != END) {
    TutorialNode *GONE = FIRST;
    FIRST = FIRST->next;
    __dl__FPv(GONE);
    LIST->COUNT--;
  }
  return END;
}

static inline TutorialNode *next_lesson(TutorialNode *NODE, TutorialNode *END) {
  for (; NODE != END; NODE = NODE->next) {
    if (NODE->val->LESSON >= 0) {
      break;
    }
  }
  return NODE;
}

// takes the headings out of the rows of the guide, the remove_if of the c++ library's list
extern "C" void LessonListRemoveHeadings(TutorialList *LIST, RemoveHeadings) {
  TutorialNode *END;
  TutorialNode *NODE;
  TutorialNode *LESSON;
  END = LIST->end().n;
  NODE = END->next;
  while (NODE != END) {
    if (NODE->val->LESSON < 0) {
      LESSON = next_lesson(NODE->next, END);
      NODE = erase(LIST, NODE, LESSON);
      if (NODE == END) {
        break;
      }
    }
    NODE = NODE->next;
  }
}
