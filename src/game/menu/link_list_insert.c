#include "m2c/m2c_prelude.h"
#include "game/game_new.h"
#include "game/list_link.h"
#pragma force_active off

#pragma push
#pragma cplusplus on
#include "game/widget/actor_widget_str.h"
#pragma use_lmw_stmw on
extern "C" {
#ifdef __MWERKS__
void *__nw__FUl(u32);
void __dl__FPv(void *);
#endif
extern char lbl_80280180[];
}
inline void *operator new(PORT_SIZE_T, void *STORAGE) {
  return STORAGE;
}
struct Node {
  Node *prev;
  Node *next;
  s32 val;
  void link_before(Node *POSITION) {
    POSITION->prev->next = this;
    prev = POSITION->prev;
    POSITION->prev = this;
    next = POSITION;
  }
};
struct Iter {
  Node *n;
};
struct List {
  s32 size;
  u8 alloc[4];
};
// frees the node when it doesn't get as far as the list
struct Holder {
  void *ALLOCATOR;
  Node *NODE;
  Holder(void *FROM, Node *HELD) : ALLOCATOR(FROM), NODE(HELD) {}
  ~Holder() {
    if (NODE != 0) {
      __dl__FPv(NODE);
    }
  }
  Node *release() {
    Node *HELD = NODE;
    NODE = 0;
    return HELD;
  }
};
extern "C" {
#pragma push
#pragma force_active on
// puts a value into a list before POSITION
void LinkListInsert(Iter *INSERTED, List *LIST, Iter *POSITION, const s32 *VALUE) {
  void *ALLOCATOR = LIST->alloc;
  Node *NODE = (Node *)__nw__FUl(sizeof(Node));
  if (NODE == 0) {
    fprintf(STDERR_FILE, lbl_80280180);
    abort();
  }
  {
    Holder HOLDER(ALLOCATOR, NODE);
    new (&HOLDER.NODE->val) s32(*VALUE);
    {
      Node *ADDED;
      (ADDED = HOLDER.release())->link_before(POSITION->n);
      LIST->size++;
      INSERTED->n = ADDED;
    }
  }
}
#pragma pop
}
#pragma pop

#ifndef __MWERKS__
PORT_DISC_CHECK(PORT_OFFSET(Node, val) == PORT_OFFSET(LinkS32, VAL))
extern "C" void port_support_insert(LinkList *LIST, Link *POSITION, s32 WORD) {
  Iter POS = { (Node *)POSITION };
  Iter RET;
  LinkListInsert(&RET, (List *)LIST, &POS, &WORD);
}
#endif
