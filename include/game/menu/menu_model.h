// host classes for the menu model and the menu item tables
#ifndef GAME_MENU_MODEL_H
#define GAME_MENU_MODEL_H

#include "game/menu/menu_work.h"
#include "game/menu/menu_item_work.h"
#include "game/item/item_slot.h"

#ifdef __cplusplus
// the classes are used from C++ regions only. objects are hand built under mwcc, the host builds them from these classes
#ifdef __MWERKS__
#define MENU_OVERRIDE
#else
#define MENU_OVERRIDE override
#endif

class Item8028E4B4;

#ifndef __MWERKS__
// the live menu model objects. MenuOpen takes any pointer and asks this table whether it is one. open addressing over a
// constant-initialised table with no library call, because the script walk tests link the units without the C++ runtime
#ifdef _MSC_VER
extern "C" long _InterlockedExchange(long volatile *, long);
#pragma intrinsic(_InterlockedExchange)
#define MENU_MODELS_EXCHANGE(LOCK, VALUE) _InterlockedExchange(LOCK, VALUE)
#else
#define MENU_MODELS_EXCHANGE(LOCK, VALUE) __atomic_exchange_n(LOCK, VALUE, __ATOMIC_ACQUIRE)
#endif
struct MenuModelTable {
  static const unsigned SIZE = 4096;
  const void *SLOT[SIZE];
  long LOCK;
  static const void *menu_model_removed() { return reinterpret_cast<const void *>(1); }
  static unsigned menu_model_start(const void *P) {
    return static_cast<unsigned>((reinterpret_cast<uptr>(P) >> 4) * 2654435761u) % SIZE;
  }
  void menu_model_lock() { while (MENU_MODELS_EXCHANGE(&LOCK, 1)) {} }
  void menu_model_unlock() { MENU_MODELS_EXCHANGE(&LOCK, 0); }
  void menu_model_add(const void *P) {
    menu_model_lock();
    unsigned I = menu_model_start(P);
    for (unsigned N = 0; N < SIZE; ++N, I = (I + 1) % SIZE) {
      if (!SLOT[I] || SLOT[I] == menu_model_removed()) {
        SLOT[I] = P;
        break;
      }
    }
    menu_model_unlock();
  }
  void menu_model_remove(const void *P) {
    menu_model_lock();
    unsigned I = menu_model_start(P);
    for (unsigned N = 0; N < SIZE && SLOT[I]; ++N, I = (I + 1) % SIZE) {
      if (SLOT[I] == P) {
        SLOT[I] = menu_model_removed();
        break;
      }
    }
    menu_model_unlock();
  }
  bool menu_model_has(const void *P) {
    menu_model_lock();
    bool FOUND = false;
    unsigned I = menu_model_start(P);
    for (unsigned N = 0; N < SIZE && SLOT[I]; ++N, I = (I + 1) % SIZE) {
      if (SLOT[I] == P) {
        FOUND = true;
        break;
      }
    }
    menu_model_unlock();
    return FOUND;
  }
};
// a function-local constant-initialised object, since inline variables need c++17 and the msvc survey compiles c++14
inline MenuModelTable &menu_models() {
  static MenuModelTable TABLE = {};
  return TABLE;
}
#endif

// native struct result of the item kind slot
struct ItemKind {
  s8 f;
};

// a menu: the process E_Menu (MenuProc) runs it and asks the slots for everything it shows and does. the button slots answer
// with MENU_CLOSE and the other bits in menu_work.h
class Menu8028E500 {
public:
  // the items, ends with NULL
  Item8028E4B4 *const *LIST;
#ifndef __MWERKS__
  // every menu model object is recorded while it lives, so MenuOpen can tell one from a native record
  Menu8028E500() { menu_models().menu_model_add(this); }
  Menu8028E500(const Menu8028E500 &OTHER) : LIST(OTHER.LIST) { menu_models().menu_model_add(this); }
  ~Menu8028E500() { menu_models().menu_model_remove(this); }
#endif
  virtual char * v0();  // title
  virtual s32 v1();  // opens without a cursor (nonzero)
  virtual void v2(MenuProc *CTL);  // draws the window
  virtual void v3(MenuProc *CTL);  // opens, before its first refresh
  virtual void v4(MenuProc *CTL);  // closed
  virtual void v5(MenuProc *CTL);  // refresh, the items were made
  virtual s32 v6(MenuProc *CTL, MenuItemProc *ITEM);  // b pressed. closes the help window or the menu
  virtual s32 v7(MenuProc *CTL, MenuItemProc *ITEM);  // y pressed. opens or closes the help window
  virtual s32 v8(MenuProc *CTL, MenuItemProc *ITEM);  // z pressed
  virtual s32 v9(MenuProc *CTL, MenuItemProc *ITEM);  // start pressed
  virtual void v10(MenuProc *CTL);  // draws the cursor
  virtual void v11(MenuProc *CTL);  // moves the cursor with the pad
  virtual void v12(MenuProc *CTL);  // left or right held, the item gets it
  virtual void v13(MenuProc *CTL);  // up or down while there is no cursor
  virtual u8 v14(MenuProc *CTL);  // buttons, answers with MENU_CLOSE and the others
  virtual Item8028E4B4 * v15(s32 INDEX);  // item, NULL after the last
  virtual s32 v16();  // x of the items
  virtual s16 v17();  // y of the first item
  virtual s16 v18();  // width
  virtual s16 v19();  // height, 0 for as many rows as there are items
  virtual s32 v20();  // height of a row
  virtual s16 v21();  // x
  virtual s16 v22();  // y
  virtual s32 v23();  // ticks to open
  virtual s32 v24();  // ticks to close
  virtual f32 v25();  // depth
  virtual char * v26();  // sound when it opens
  virtual char * v27();  // sound when it closes
  virtual char * v28();  // cancel sound
  virtual char * v29();  // error sound
  virtual char * v30();  // select sound
  virtual char * v31();  // cursor sound
};

// a menu in a window of its own, like the command menu
class Menu802905FC : public Menu8028E500 {
public:
  void v2(MenuProc *CTL) MENU_OVERRIDE;
  void v3(MenuProc *CTL) MENU_OVERRIDE;
  void v4(MenuProc *CTL) MENU_OVERRIDE;
  void v5(MenuProc *CTL) MENU_OVERRIDE;
  void v10(MenuProc *CTL) MENU_OVERRIDE;
  s32 v16() MENU_OVERRIDE;
  s16 v17() MENU_OVERRIDE;
  s16 v18() MENU_OVERRIDE;
  s32 v20() MENU_OVERRIDE;
  s16 v21() MENU_OVERRIDE;
  s16 v22() MENU_OVERRIDE;
  s32 v23() MENU_OVERRIDE;
  s32 v24() MENU_OVERRIDE;
  virtual void v32(MenuProc *CTL);  // moves the 2d matrix for the zoom and fade in and out
};

// a question with its answers in a row under it
class Menu80290324 : public Menu802905FC {
public:
  // of the widest answer
  s16 ANSWER_WIDTH;
  void v2(MenuProc *CTL) MENU_OVERRIDE;
  void v4(MenuProc *CTL) MENU_OVERRIDE;
  void v5(MenuProc *CTL) MENU_OVERRIDE;
  s32 v6(MenuProc *CTL, MenuItemProc *ITEM) MENU_OVERRIDE;
  s32 v7(MenuProc *CTL, MenuItemProc *ITEM) MENU_OVERRIDE;
  void v10(MenuProc *CTL) MENU_OVERRIDE;
  void v11(MenuProc *CTL) MENU_OVERRIDE;
  s32 v16() MENU_OVERRIDE;
  s16 v17() MENU_OVERRIDE;
  s16 v18() MENU_OVERRIDE;
  s16 v19() MENU_OVERRIDE;
  s16 v21() MENU_OVERRIDE;
  s16 v22() MENU_OVERRIDE;
  f32 v25() MENU_OVERRIDE;
  char * v26() MENU_OVERRIDE;
  char * v27() MENU_OVERRIDE;
  char * v30() MENU_OVERRIDE;
};

// the same with a message of its own
class Menu80290688 : public Menu80290324 {
public:
  char *TEXT;
  char * v0() MENU_OVERRIDE;
};

// a message of several lines, the longest one is centred and the others start where it does. only the first LINE_X is used
class Menu8031C378 : public Menu80290688 {
public:
  s16 LINE_X[8];
  void v2(MenuProc *CTL) MENU_OVERRIDE;
  void v5(MenuProc *CTL) MENU_OVERRIDE;
  s32 v16() MENU_OVERRIDE;
  s16 v17() MENU_OVERRIDE;
};

// a message of several lines, each one centred
class Menu80290128 : public Menu80290688 {
public:
  s16 LINE_X[8];
  void v2(MenuProc *CTL) MENU_OVERRIDE;
  void v5(MenuProc *CTL) MENU_OVERRIDE;
  s32 v16() MENU_OVERRIDE;
  s16 v17() MENU_OVERRIDE;
  s16 v18() MENU_OVERRIDE;
  s16 v21() MENU_OVERRIDE;
  s16 v22() MENU_OVERRIDE;
};

// the dialogs of the tutorial
class Menu8031C3A0 : public Menu80290128 {
public:
  s32 v23() MENU_OVERRIDE;
  s32 v24() MENU_OVERRIDE;
  void v32(MenuProc *CTL) MENU_OVERRIDE;
};

// two or three choices one below the other, centred in the window
class Menu80290010 : public Menu80290324 {
public:
  s16 CHOICE_WIDTH;
  s16 CHOICES_X;
  s16 CHOICES_Y;
  void v2(MenuProc *CTL) MENU_OVERRIDE;
  void v5(MenuProc *CTL) MENU_OVERRIDE;
  s32 v6(MenuProc *CTL, MenuItemProc *ITEM) MENU_OVERRIDE;
  void v10(MenuProc *CTL) MENU_OVERRIDE;
  void v11(MenuProc *CTL) MENU_OVERRIDE;
  s32 v16() MENU_OVERRIDE;
  s16 v17() MENU_OVERRIDE;
};

// the same for four choices
class Menu8028FF84 : public Menu80290010 {
public:
  void v2(MenuProc *CTL) MENU_OVERRIDE;
  s16 v19() MENU_OVERRIDE;
  s16 v22() MENU_OVERRIDE;
};

class Menu8029051C : public Menu802905FC {
public:
  void v2(MenuProc *CTL) MENU_OVERRIDE;
  void v3(MenuProc *CTL) MENU_OVERRIDE;
  void v4(MenuProc *CTL) MENU_OVERRIDE;
  s16 v18() MENU_OVERRIDE;
  char * v26() MENU_OVERRIDE;
  char * v27() MENU_OVERRIDE;
};

class Menu80292014 : public Menu802905FC {
public:
  s32 v6(MenuProc *CTL, MenuItemProc *ITEM) MENU_OVERRIDE;
};

class Menu80291B0C : public Menu80290324 {
public:
  char * v0() MENU_OVERRIDE;
  s32 v6(MenuProc *CTL, MenuItemProc *ITEM) MENU_OVERRIDE;
};

// a question of two lines
class Menu80290294 : public Menu80290324 {
public:
  void v2(MenuProc *CTL) MENU_OVERRIDE;
  s16 v17() MENU_OVERRIDE;
  virtual char * v33();  // the second line
};

class Menu80291980 : public Menu80290294 {
public:
  char * v0() MENU_OVERRIDE;
  s32 v6(MenuProc *CTL, MenuItemProc *ITEM) MENU_OVERRIDE;
  char * v33() MENU_OVERRIDE;
};

// an entry of a menu, one object for each kind of entry. ENT is the process of the item in the menu that is open
class Item8028E4B4 {
public:
  virtual char * v0();  // message id
  virtual char * v1();  // label
  virtual char * v2();  // help text, NULL to show the help of the item in v16
  virtual char * v3();  // message id as v0 gives it
  virtual char * v4(MenuItemProc *ENT);  // text to draw
  virtual s32 v5();  // icon before the label, 0 for none
  virtual s32 v6();  // state, a MENU_ITEM value
  virtual s32 v7(Item8028E4B4 *SELF, u8 INDEX);  // state for its place in the list, v6 unless a class needs INDEX
  virtual void v8(MenuProc *CTL, MenuItemProc *ENT);  // draws itself
  virtual s32 v9(MenuProc *CTL, MenuItemProc *ENT);  // a pressed
  virtual s32 v10(MenuProc *CTL, MenuItemProc *ENT);  // x pressed
  virtual s32 v11(MenuProc *CTL, MenuItemProc *ENT);  // z pressed
  virtual s32 v12(MenuProc *CTL, MenuItemProc *ENT);  // left or right held
  virtual s32 v13(MenuProc *CTL, MenuItemProc *ENT);  // every tick without a button
  virtual s32 v14(MenuProc *CTL, MenuItemProc *ENT);  // the cursor comes to it
  virtual s32 v15(MenuProc *CTL, MenuItemProc *ENT);  // the cursor leaves it, or the menu closes
  virtual ItemSlot *v16(MenuItemProc *ITEM);  // the slot whose help shows when v2 is NULL
};

class Item802905A8 : public Item8028E4B4 {
public:
  void v8(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
  virtual void v17(MenuProc *CTL);  // before its text is drawn
  virtual void v18(MenuItemProc *ENT);  // the text colour, grey for MENU_ITEM_GREY
};

class Item80290240 : public Item802905A8 {
public:
  char *TEXT;
  s32 v7(Item8028E4B4 *SELF, u8 INDEX) MENU_OVERRIDE;
  void v8(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item802907BC : public Item80290240 {
public:
  char * v1() MENU_OVERRIDE;
};

class Item80290768 : public Item802907BC {
public:
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80290714 : public Item802907BC {
public:
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item8028FF14 : public Item80290240 {
public:
  char * v1() MENU_OVERRIDE;
  void v8(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
  s32 v11(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item8029116C : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80291118 : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item802910C4 : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80291070 : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item8029101C : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80290F74 : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v5() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80290F20 : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80292A90 : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80292A3C : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item802929E8 : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80292994 : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80292940 : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item802928EC : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
  s32 v14(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
  s32 v15(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80292898 : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
  s32 v14(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
  s32 v15(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80292844 : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
  s32 v14(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
  s32 v15(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item802927F0 : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
  s32 v14(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
  s32 v15(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item8029279C : public Item802905A8 {
public:
  char * v0() MENU_OVERRIDE;
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80292748 : public Item802905A8 {
public:
  char * v0() MENU_OVERRIDE;
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v5() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item802926F4 : public Item802905A8 {
public:
  char * v0() MENU_OVERRIDE;
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v5() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item802926A0 : public Item802905A8 {
public:
  char * v0() MENU_OVERRIDE;
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v5() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item8029264C : public Item802905A8 {
public:
  char * v0() MENU_OVERRIDE;
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v5() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item802925F8 : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v5() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item802925A4 : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v5() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80292550 : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80292490 : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
  virtual char * v19();  // what it says when it is grey
  virtual s32 v20();  // the mind it sets
  virtual ItemKind v21();  // the OPENS bit it needs
};

class Item8029243C : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item802923E8 : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80292394 : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80292340 : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
  void v18(MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item802922EC : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
  void v18(MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80292298 : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80292244 : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item802921F0 : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item8029219C : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80292148 : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item802920F4 : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
  s32 v14(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
  s32 v15(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item802920A0 : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item802924F0 : public Item80292490 {
public:
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  char * v19() MENU_OVERRIDE;
  s32 v20() MENU_OVERRIDE;
  ItemKind v21() MENU_OVERRIDE;
};

class Item80291BEC : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  s32 v7(Item8028E4B4 *SELF, u8 INDEX) MENU_OVERRIDE;
  void v8(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80291B98 : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  s32 v7(Item8028E4B4 *SELF, u8 INDEX) MENU_OVERRIDE;
  void v8(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80291AB8 : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  s32 v7(Item8028E4B4 *SELF, u8 INDEX) MENU_OVERRIDE;
  void v8(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80291A64 : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  s32 v7(Item8028E4B4 *SELF, u8 INDEX) MENU_OVERRIDE;
  void v8(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80291A10 : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  s32 v7(Item8028E4B4 *SELF, u8 INDEX) MENU_OVERRIDE;
  void v8(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80291E38 : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80291DE4 : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80291D90 : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80291D3C : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item80291CE8 : public Item802905A8 {
public:
  char * v1() MENU_OVERRIDE;
  char * v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

#ifdef __MWERKS__
PORT_LAYOUT(Menu8028E500Layout, PORT_OFFSET(Menu8028E500, LIST) == 0 && sizeof(Menu8028E500) == 8)
PORT_LAYOUT(Menu80290688Layout, PORT_OFFSET(Menu80290324, ANSWER_WIDTH) == 8 &&
  PORT_OFFSET(Menu80290688, TEXT) == 0xc && sizeof(Menu80290688) == 0x10)
PORT_LAYOUT(MenuScriptItemLayout, PORT_OFFSET(Item80290240, TEXT) == 4 &&
  PORT_OFFSET(Item8028FF14, TEXT) == 4 && sizeof(Item8028FF14) == 8)
#endif
#endif

#ifndef __MWERKS__
PORT_C_ENTRY void MenuMoveCursor(Menu8028E500 *MODEL, MenuProc *MENU);
#endif

#endif
