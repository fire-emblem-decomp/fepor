#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/list_link.h"

struct Pt {
  s16 x;
  s16 y;
  Pt operator+(const Pt &OTHER) const { Pt SUM = *this; SUM.x += OTHER.x; SUM.y += OTHER.y; return SUM; }
  Pt operator-(const Pt &OTHER) const { Pt REST = *this; REST.x -= OTHER.x; REST.y -= OTHER.y; return REST; }
};

struct Child;
typedef LinkVal<Child *> Node;

struct It {
  Node *n;
  It() {}
  It(Node *NODE) : n(NODE) {}
#if !defined(__MWERKS__) && !defined(_MSC_VER)
  // msvc returns a record with any constructor through a pointer and sysv only one with its own copy, so gcc needs one
  // for the cast calls that pass an out pointer
  It(const It &O) : n(O.n) {}
#endif
};

typedef LinkValList<Child *> List;
extern "C" It LinkListInsert(List *LIST, const It &POSITION, Child *const &VALUE);

struct Parent;

// two views of the same window, V8029C298 and V8029C270 of ui_constructors.h
struct Child {
  u8 PAD0[4];
  s32 REFERENCES;
  u8 PAD8[2];
  Pt CORNER;
  u8 PADE[0xC];
  Pt ROOT;
  u8 PAD1E[0x1A];
  Parent *PARENT;
};

struct Parent {
  u8 PAD0[0xA];
  Pt CORNER;
  u8 PADE[0xC];
  Pt ROOT;
  u8 PAD1E[0x1E];
  List CHILDREN;
};

inline void push_back(List *LIST, Node *END, Child *const &VALUE) { LinkListInsert(LIST, It(END), VALUE); }
extern "C" {

// puts a window into another one, once. its corner counts from there from now on
void WindowAddChild(Parent *OWNER, Child *WINDOW) {
  if (WINDOW) {
    Node *END = &OWNER->CHILDREN.END;
    Node *NODE = END->NEXT;
    while (NODE != END && NODE->VAL != WINDOW) {
      NODE = NODE->NEXT;
    }
    if (NODE == END) {
      WINDOW->PARENT = OWNER;
      push_back(&OWNER->CHILDREN, END, WINDOW);
      if (WINDOW) {
        WINDOW->REFERENCES++;
      }
      if (WINDOW->PARENT) {
        WINDOW->ROOT = WINDOW->PARENT->CORNER + WINDOW->PARENT->ROOT - WINDOW->CORNER;
      }
    }
  }
}
}
