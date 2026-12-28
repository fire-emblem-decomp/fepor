// virtual-slot views of the ui handler objects whose slots take the event and owner types of ui_event.h.
// same conventions as vslots.h. needs c++ mode: include after #pragma cplusplus on
#ifndef GAME_VSLOTS_UI_H
#define GAME_VSLOTS_UI_H
#include "game/menu/ui_event.h"
#include "game/vslots.h"

// a 4-byte header, then 33 slots (slot 18 returns s16, slot 32 takes the event)
#ifndef __MWERKS__
struct MenuProc;
#endif
struct VSlots33E {
  u8 pad[4];
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
  virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
  virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
  virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
  virtual void v16(); virtual void v17();
  virtual s16 v18();
  virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22();
  virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26();
  virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30();
  virtual void v31();
#ifdef __MWERKS__
  virtual void v32(UiEvent *);
#else
  virtual void v32(MenuProc *);
#endif
};

// 19 slots, slot 17 takes the owner and slot 18 the event (the menu object that dispatches ui events)
struct VSlots19M {
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
  virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
  virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
  virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
  virtual void v16();
  virtual void v17(UiOwner *);
  virtual void v18(UiEvent *);
};

// the owner object of ui_event.h with its font slot at 0x3C typed as the 23-slot VSlots23
struct UiOwner23 {
  u8 pad0[0x3C];
  VSlots23 *f3C;
};

#endif
