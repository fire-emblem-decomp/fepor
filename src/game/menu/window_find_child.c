#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#pragma use_lmw_stmw on

#include "game/menu/obj_list.h"

// a window with children, V8029C270 of ui_constructors.h
struct Obj {
  virtual void v0();
  virtual Obj *find_child(s16 ID, u8 DEEP);
  s32 REFERENCES;
  s16 ID;
  u8 PAD0A[0x32];
  ObjList CHILDREN;
};

static inline Obj *find_between(ObjRIter LAST, ObjRIter FIRST, s16 ID, u8 DEEP) {
  Obj *FOUND = 0;
  ObjRIter IT = FIRST;
  ObjRIter END = LAST;
  while (IT != END) {
    Obj *CHILD = *IT;
    if (ID == CHILD->ID) {
      FOUND = CHILD;
      break;
    }
    if (DEEP) {
      if ((FOUND = CHILD->find_child(ID, DEEP)) != 0) {
        break;
      }
    }
    ++IT;
  }
  return FOUND;
}

static inline Obj *find_in(Obj *WINDOW, s16 ID, u8 DEEP) {
  return find_between(ObjRIter(WINDOW->CHILDREN.begin()), ObjRIter(WINDOW->CHILDREN.end()), ID, DEEP);
}

// the child with this id, the last one first. DEEP also looks into the children
extern "C" Obj *WindowFindChild(Obj *WINDOW, s16 ID, u8 DEEP) { return find_in(WINDOW, ID, DEEP); }
