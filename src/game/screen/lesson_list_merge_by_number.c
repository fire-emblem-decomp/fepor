#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/proto/bases_functions.h"
#include "game/screen/lesson_sort.h"

// the merge of LessonListSortByNumber: puts the rows of one sorted list into another one
extern "C" void LessonListMergeByNumber(TutorialList *LIST, TutorialList *OTHER, ByLesson ORDER) {
  if (LIST != OTHER) {
    TutorialNode *PLACE = (TutorialNode *)LIST->END.NEXT;
    TutorialNode *END = (TutorialNode *)&LIST->END;
    TutorialNode *FIRST = (TutorialNode *)OTHER->END.NEXT;
    TutorialNode *OTHER_END = (TutorialNode *)&OTHER->END;
    while (PLACE != END && FIRST != OTHER_END) {
      if (comes_first(FIRST->val, PLACE->val, ORDER)) {
        // all that belong in front of this one go there together
        TutorialNode *LAST = FIRST->next;
        s32 COUNT = 1;
        TutorialNode *TAIL;
        for (; LAST != OTHER_END; LAST = LAST->next, ++COUNT) {
          if (!comes_first(LAST->val, PLACE->val, ORDER)) break;
        }
        TAIL = LAST->prev;
        FIRST->prev->next = TAIL->next;
        TAIL->next->prev = FIRST->prev;
        PLACE->prev->next = FIRST;
        FIRST->prev = PLACE->prev;
        FIRST = LAST;
        PLACE->prev = TAIL;
        TAIL->next = PLACE;
        OTHER->COUNT -= COUNT;
        LIST->COUNT += COUNT;
      }
      PLACE = PLACE->next;
    }
    if (FIRST != OTHER_END) {
      TutorialIt AT(PLACE);
      ListSplice(LIST, (Link **)&AT.n, OTHER);
    }
  }
}
