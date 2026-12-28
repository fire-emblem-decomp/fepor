#include "m2c/m2c_prelude.h"
#include "game/game_new.h"
#include "game/proto/menu_functions_apart.h"
#include "game/bases/bases_work.h"
#ifdef __MWERKS__
#include "game/item/item_record.h"
#include "game/unit/unit_record.h"
#endif
#pragma cplusplus on
#include "game/proto/menu_functions_apart.h"

#ifdef __MWERKS__
extern "C" void LinkListInsert(void *INSERTED, void *LIST, LinkPtr **POSITION, const s32 *VALUE);
#else
PORT_C_BEGIN
void abort(void);

void port_bases_append(LinkList *LIST, void *VALUE) {
  LinkPtr *NODE = (LinkPtr *)__nw__FUl(sizeof(LinkPtr));
  Link *END = &LIST->END;

  if (NODE == NULL) {
    abort();
  }
  NODE->VAL = VALUE;
  NODE->PREV = (LinkPtr *)END->PREV;
  NODE->NEXT = (LinkPtr *)END;
  END->PREV->NEXT = (Link *)NODE;
  END->PREV = (Link *)NODE;
  LIST->COUNT++;
}
PORT_C_END
#endif

static inline LinkPtr *find(LinkPtr *FIRST, LinkPtr *LAST, void *WINDOW) {
  while (FIRST != LAST && FIRST->VAL != WINDOW) {
    FIRST = FIRST->NEXT;
  }
  return FIRST;
}

// gives a window to a process, on top of the others and only once
extern "C" void WindowAdd(BasesListProc *OWNER, V80299D84 *WINDOW) {
#ifdef __MWERKS__
  LinkPtr *POSITION;
  u8 INSERTED[4];
#endif

  if (WINDOW != NULL) {
    LinkPtr *END = (LinkPtr *)&OWNER->W.LIST.END;
    LinkPtr *NODE = find(END->NEXT, END, WINDOW);
    if (NODE == END) {
#ifdef __MWERKS__
      POSITION = END;
      LinkListInsert((void *)INSERTED, &OWNER->W.LIST, (LinkPtr **)&POSITION, (const s32 *)&WINDOW);
      if (WINDOW != NULL) {
        WINDOW->REFERENCES++;
      }
#else
      port_bases_append(&OWNER->W.LIST, WINDOW);
      WINDOW->REFERENCES++;
#endif
    }
  }
}
