#include "m2c/m2c_prelude.h"
#include "game/proto/screen_functions.h"
#pragma use_lmw_stmw on
#pragma cplusplus on

struct Place {
  WarRecordNode *NODE;

  Place(WarRecordNode *AT) : NODE(AT) {}
};
#ifdef __MWERKS__
extern "C" void UnitRecordListSplice(IndividualWarRecordList *LIST, const Place &POSITION, IndividualWarRecordList *OTHER);
#endif

// merges the rows of a sorted list into another one. a run of rows that belong in front of the same row moves at once
extern "C" void UnitRecordListMerge(IndividualWarRecordList *LIST, IndividualWarRecordList *OTHER, WarRecordLess LESS) {
  WarRecordNode *FIRST;
  WarRecordNode *LAST;
  WarRecordNode *OTHER_FIRST;
  WarRecordNode *OTHER_LAST;
  WarRecordNode *AFTER;
  s32 COUNT;
  WarRecordNode *RUN_END;

  if (LIST != OTHER) {
    FIRST = LIST->END.NEXT;
    LAST = (WarRecordNode *)&LIST->END;
    OTHER_FIRST = OTHER->END.NEXT;
    OTHER_LAST = (WarRecordNode *)&OTHER->END;
    while (FIRST != LAST && OTHER_FIRST != OTHER_LAST) {
      if (LESS(&OTHER_FIRST->VALUE, &FIRST->VALUE)) {
        AFTER = OTHER_FIRST->NEXT;
        COUNT = 1;
        while (AFTER != OTHER_LAST) {
          if (!LESS(&AFTER->VALUE, &FIRST->VALUE)) {
            break;
          }
          AFTER = AFTER->NEXT;
          COUNT++;
        }
        RUN_END = AFTER->PREV;
        OTHER_FIRST->PREV->NEXT = RUN_END->NEXT;
        RUN_END->NEXT->PREV = OTHER_FIRST->PREV;
        FIRST->PREV->NEXT = OTHER_FIRST;
        OTHER_FIRST->PREV = FIRST->PREV;
        OTHER_FIRST = AFTER;
        FIRST->PREV = RUN_END;
        RUN_END->NEXT = FIRST;
        OTHER->COUNT -= COUNT;
        LIST->COUNT += COUNT;
      }
      FIRST = FIRST->NEXT;
    }
    if (OTHER_FIRST != OTHER_LAST) {
#ifdef __MWERKS__
      UnitRecordListSplice(LIST, Place(FIRST), OTHER);
#else
      WarRecordPlace POSITION = {FIRST};
      UnitRecordListSplice(LIST, POSITION, OTHER);
#endif
    }
  }
}
