#include "m2c/m2c_prelude.h"
#include "game/proto/bases_functions.h"
#include "game/list_link.h"

// moves everything that is in OTHER into LIST, in front of a node
void ListSpliceAll(LinkList *LIST, Link **BEFORE, LinkList *OTHER, void *OTHER_FIRST, void *UP_TO) {
  Link *POSITION;
  Link *END;
  Link *FIRST;
  Link *LAST;
  if (OTHER->COUNT == 0) {
    return;
  }
  END = &OTHER->END;
  POSITION = *BEFORE;
  FIRST = END->NEXT;
  LAST = END->PREV;
  END->NEXT = END;
  END->PREV = END;
  POSITION->PREV->NEXT = FIRST;
  FIRST->PREV = POSITION->PREV;
  POSITION->PREV = LAST;
  LAST->NEXT = POSITION;
  LIST->COUNT += OTHER->COUNT;
  OTHER->COUNT = 0;
}
