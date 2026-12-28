#include "m2c/m2c_prelude.h"
#include "game/proto/screen_functions.h"

// makes an empty list
void UnitRecordListInit(IndividualWarRecordList *LIST) {
  WarRecordNode *END = war_record_end(LIST);

  LIST->COUNT = 0;
  END->NEXT = END;
  END->PREV = END;
}
