#include "m2c/m2c_prelude.h"
#include "game/proto/bases_functions.h"
#include "game/list_link.h"

// moves everything on another list into this one, in front of a place
void ListSplice(LinkList *LIST, Link **PLACE, LinkList *OTHER) {
  Link *BEFORE;
  Link *END;
  Link *FIRST;
  Link *LAST;
  if (OTHER->COUNT == 0) {
    return;
  }
  END = &OTHER->END;
  BEFORE = *PLACE;
  FIRST = END->NEXT;
  LAST = END->PREV;
  END->NEXT = END;
  END->PREV = END;
  BEFORE->PREV->NEXT = FIRST;
  FIRST->PREV = BEFORE->PREV;
  BEFORE->PREV = LAST;
  LAST->NEXT = BEFORE;
  LIST->COUNT += OTHER->COUNT;
  OTHER->COUNT = 0;
}
