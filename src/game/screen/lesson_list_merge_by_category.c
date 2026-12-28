#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/proto/bases_functions.h"
#include "game/screen/lesson_sort.h"

// the merge of LessonListSortByCategory: puts the rows of one sorted list into another one
extern "C" void LessonListMergeByCategory(TutorialList *LIST, TutorialList *OTHER, ByCategory ORDER) {
  if (LIST != OTHER) {
    TutorialNode *PLACE;
    TutorialNode *FIRST;
    TutorialNode *END;
    TutorialNode *OTHER_END;
    TutorialNode *LAST;
    TutorialNode *TAIL;
    TutorialEntry *ENTRY;
    u32 COUNT;
    PLACE = (TutorialNode *)LIST->END.NEXT;
    END = (TutorialNode *)&LIST->END;
    FIRST = (TutorialNode *)OTHER->END.NEXT;
    OTHER_END = (TutorialNode *)&OTHER->END;
    while (PLACE != END && FIRST != OTHER_END) {
      ENTRY = PLACE->val;
      if (comes_first(FIRST->val, ENTRY, ORDER)) {
        // all that belong in front of this one go there together
        LAST = FIRST->next;
        COUNT = 1;
        for (; LAST != OTHER_END; LAST = LAST->next, ++COUNT) {
          if (!comes_first(LAST->val, ENTRY, ORDER)) break;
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
