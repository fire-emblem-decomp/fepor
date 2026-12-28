#include "m2c/m2c_prelude.h"
#include "game/list_link.h"
#include "game/proto/bases_functions.h"

// makes the empty list of the base conversations
void InfoEntriesInit(void *OBJECT) {
  LinkList *LIST = (LinkList *)OBJECT;
  Link *END = &LIST->END;

  LIST->COUNT = 0;
  END->NEXT = END;
  END->PREV = END;
}
