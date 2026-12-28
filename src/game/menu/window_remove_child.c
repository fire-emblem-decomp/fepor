#include "m2c/m2c_prelude.h"
#pragma cplusplus on

#ifdef __MWERKS__
#include "game/list_link.h"

struct Child {
  virtual void destroy(s32 FLAGS);
  s32 REFERENCES;
  u8 PAD8[0x30];
  s32 PARENT;
};

typedef LinkVal<Child *> Node;
typedef LinkIt<Node> Iter;

struct List;
PORT_MW_C Iter LinkListErase(List *LIST, Iter POSITION);

struct List : LinkValList<Child *> {
  void erase(Iter POSITION) { LinkListErase(this, POSITION); }
};

struct Parent {
  u8 PAD0[0x3C];
  List CHILDREN;
};

// takes a child out of its window and lets it go
extern "C" void WindowRemoveChild(Parent *OWNER, Child *WINDOW) {
  if (WINDOW) {
    Node *END = &OWNER->CHILDREN.END;
    Node *NODE = END->NEXT;
    while (NODE != END && NODE->VAL != WINDOW) {
      NODE = NODE->NEXT;
    }
    Iter IT(NODE);
    if (NODE != END) {
      WINDOW->PARENT = 0;
      OWNER->CHILDREN.erase(IT);
      if (WINDOW) {
        if (--WINDOW->REFERENCES == 0 && WINDOW) {
          WINDOW->destroy(1);
        }
      }
    }
  }
}
#else
#include "game/menu/ui_constructors.h"
#include "game/bases/bases_work.h"

PORT_C_ENTRY void WindowRemoveChild(V8029C270 *OWNER, V8029C298 *WINDOW) {
  if (WINDOW == NULL) {
    return;
  }
  LinkList *LIST = &OWNER->ELEMENTS;
  Link *END = &LIST->END;
  for (Link *NODE = END->NEXT; NODE != END; NODE = NODE->NEXT) {
    if (((LinkPtr *)NODE)->VAL == WINDOW) {
      WINDOW->PARENT = NULL;
      port_bases_erase(LIST, NODE);
      if (--WINDOW->REFERENCES == 0) {
        delete WINDOW;
      }
      return;
    }
  }
}
#endif
