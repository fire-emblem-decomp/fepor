#include "m2c/m2c_prelude.h"
#include "game/proto/interpolation.h"
#pragma opt_strength_reduction off
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" {

#ifdef PORT_GAME_SDK
s32 strcmp(const char *, const char *);
#endif
extern char lbl_8027ADF8[];
}

struct Out {
  u8 pad[0x10];
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5(void *);
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
};

struct List {
  u8 pad[4];
  s32 count;
#ifdef __MWERKS__
  void **items;
#else
  Widget800DFFEC **items;
#endif
};

static inline u8 is_any(const char *NAME) {
  u8 ANY = 0;
  if (NAME == NULL || strcmp(NAME, lbl_8027ADF8) == 0) {
    ANY = 1;
  }
  return ANY;
}

// slot 10: puts all widgets of a class into RESULT and returns how many there are. NAME may be NULL
extern "C" s32 WidgetListFindAll(List *LIST, Out *RESULT, const char *KIND, const char *NAME) {
  bool ANY_NAME;
  u32 ANY;
#ifdef __MWERKS__
  void *WIDGET;
#else
  Widget800DFFEC *WIDGET;
#endif
  s32 i;
  s32 COUNT;

  RESULT->v9();
  ANY = is_any(NAME);
  ANY_NAME = ANY != 0;
  COUNT = 0;
  for (i = 0; i < LIST->count; i++) {
    WIDGET = LIST->items[i];
    if ((u8)WidgetIsOfClass(WIDGET, KIND) && (ANY_NAME || (u8)WidgetHasName(WIDGET, NAME))) {
      RESULT->v5(WIDGET);
      COUNT++;
    }
  }
  return COUNT;
}
