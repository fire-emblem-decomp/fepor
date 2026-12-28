#include "m2c/m2c_prelude.h"
#include "game/list_link.h"

// the constructor of a list, empty
void PromptListInit(void *OBJECT) {
  LinkList *LIST = (LinkList *)OBJECT;
  Link *END = &LIST->END;

  LIST->COUNT = 0;
  END->NEXT = END;
  END->PREV = END;
}
