#include "m2c/m2c_prelude.h"
#include "game/game_new.h"
#include "game/bases/bases_work.h"
PORT_C_BEGIN
typedef struct { Link *n; } Iter;
#ifdef __MWERKS__
void __dl__FPv(void *);
// takes a node out of a list and frees it, the result is the one behind it
void LinkListErase(Iter *NEXT, s32 *COUNT, Iter POSITION) {
  Link *NODE = POSITION.n;
  POSITION.n = NODE->NEXT;
  NODE->PREV->NEXT = NODE->NEXT;
  NODE->NEXT->PREV = NODE->PREV;
  __dl__FPv(NODE);
  (*COUNT)--;
  *NEXT = POSITION;
}
#else
void port_bases_erase(LinkList *LIST, Link *NODE) {
  NODE->PREV->NEXT = NODE->NEXT;
  NODE->NEXT->PREV = NODE->PREV;
  __dl__FPv(NODE);
  LIST->COUNT--;
}

void LinkListErase(Iter *NEXT, LinkList *LIST, const Iter *POSITION) {
  NEXT->n = POSITION->n->NEXT;
  port_bases_erase(LIST, POSITION->n);
}
#endif
PORT_C_END
