// sorting the rows of the guide's menu: what the three sorts of the c++ library's list and their merges share. each
// order says with comes_first whether a row belongs in front of another one
#ifndef GAME_LESSON_SORT_H
#define GAME_LESSON_SORT_H
#include "game/screen/tutorial_menu_work.h"

extern "C" {
void LessonListMergeByOrder(TutorialList *LIST, TutorialList *OTHER, ByOrder);
void LessonListMergeByCategory(TutorialList *LIST, TutorialList *OTHER, ByCategory);
void LessonListMergeByNumber(TutorialList *LIST, TutorialList *OTHER, ByLesson);
#ifdef __MWERKS__
void __dl__FPv(void *NODE);
#endif
}

static inline bool comes_first(const TutorialEntry *ENTRY, const TutorialEntry *OTHER, ByOrder) {
  return ENTRY->ORDER < OTHER->ORDER;
}

static inline bool comes_first(const TutorialEntry *ENTRY, const TutorialEntry *OTHER, ByCategory) {
  if (ENTRY->CATEGORY == OTHER->CATEGORY) {
    return ENTRY->ORDER < OTHER->ORDER;
  }
  return ENTRY->CATEGORY < OTHER->CATEGORY;
}

static inline bool comes_first(const TutorialEntry *ENTRY, const TutorialEntry *OTHER, ByLesson) {
  return ENTRY->LESSON < OTHER->LESSON;
}

#define LESSON_OF(LINK) (((TutorialNode *)(LINK))->val)

// a list of two changes their places by swapping the links of both and of the end
static inline void swap_two(TutorialList *LIST, Link *FIRST, Link *SECOND) {
  Link *LINK;
  LINK = FIRST->PREV;
  FIRST->PREV = FIRST->NEXT;
  FIRST->NEXT = LINK;
  LINK = SECOND->PREV;
  SECOND->PREV = SECOND->NEXT;
  SECOND->NEXT = LINK;
  LINK = LIST->END.PREV;
  LIST->END.PREV = LIST->END.NEXT;
  LIST->END.NEXT = LINK;
}
#endif
