#include "m2c/m2c_prelude.h"
#include "game/proto/screen_functions.h"
#pragma cplusplus on
#include "game/proto/screen_functions.h"

// moves all rows of a list in front of a row of another one
extern "C" void UnitRecordListSplice(IndividualWarRecordList *LIST, WarRecordPlace POSITION, IndividualWarRecordList *OTHER) {
  if (OTHER->COUNT != 0) {
    WarRecordNode *END = war_record_end(OTHER);
    WarRecordNode *FIRST = END->NEXT;
    WarRecordNode *LAST = END->PREV;
    END->NEXT = END;
    END->PREV = END;
    POSITION.NODE->PREV->NEXT = FIRST;
    FIRST->PREV = POSITION.NODE->PREV;
    POSITION.NODE->PREV = LAST;
    LAST->NEXT = POSITION.NODE;
    LIST->COUNT += OTHER->COUNT;
    OTHER->COUNT = 0;
  }
}
