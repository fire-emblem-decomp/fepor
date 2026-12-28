// the list of widgets a scene draws, sorted by layer
#include "m2c/m2c_prelude.h"
#include "game/widget/widget_record.h"
#include "game/widget/widget_list.h"
#include "game/game_new.h"

#ifdef PORT_GAME_SDK
PORT_C_ENTRY int strcmp(const char *, const char *);
#endif

static bool matches(const StrRaw &VALUE, const char *KEY) {
  return KEY == NULL || strcmp(VALUE.data != NULL ? VALUE.data : "", KEY) == 0;
}

List800E0A14::List800E0A14() : COUNT(0), ITEMS(NULL), CAPACITY(0) {}

void *List800E0A14::operator new(PORT_SIZE_T SIZE) throw() {
  return __nw__FUl(SIZE);
}

void List800E0A14::operator delete(void *OBJECT) throw() {
  __dl__FPv(OBJECT);
}

List800E0A14::~List800E0A14() {
  v9();
  __dl__FPv(ITEMS);
}

void List800E0A14::v0() {
  for (s32 i = 1; i < COUNT; ++i) {
    Widget800DFFEC *ITEM = ITEMS[i];
    s32 j = i;
    while (j > 0 && ITEMS[j - 1]->LAYER > ITEM->LAYER) {
      ITEMS[j] = ITEMS[j - 1];
      --j;
    }
    ITEMS[j] = ITEM;
  }
}

Widget800DFFEC *List800E0A14::v2(const char *KIND, const char *NAME) {
  for (s32 i = 0; i < COUNT; ++i) {
    Widget800DFFEC *ITEM = ITEMS[i];
    if (matches(ITEM->CLASS, KIND) && matches(ITEM->NAME, NAME)) return ITEM;
  }
  return NULL;
}

Widget800DFFEC *List800E0A14::v3(const char *KIND, const char *NAME) {
  for (s32 i = COUNT; i > 0; --i) {
    Widget800DFFEC *ITEM = ITEMS[i - 1];
    if (matches(ITEM->CLASS, KIND) && matches(ITEM->NAME, NAME)) return ITEM;
  }
  return NULL;
}

Widget800DFFEC *List800E0A14::v4(s32 INDEX) {
  return INDEX >= 0 && INDEX < COUNT ? ITEMS[INDEX] : NULL;
}

void List800E0A14::v5(Widget800DFFEC *WIDGET) {
  if (WIDGET == NULL) return;
  append(WIDGET);
}

void List800E0A14::append(Widget800DFFEC *WIDGET) {
  if (COUNT == CAPACITY) {
    const u32 MAX_ITEMS = 0x7FFFFFFFu / sizeof(*ITEMS);
    const u32 NEXT = CAPACITY ? (u32)CAPACITY * 2 : 4;
    if (NEXT > MAX_ITEMS) return;
    Widget800DFFEC **DATA = static_cast<Widget800DFFEC **>(__nw__FUl(NEXT * sizeof(*ITEMS)));
    if (DATA == NULL) return;
    for (s32 i = 0; i < COUNT; ++i) DATA[i] = ITEMS[i];
    __dl__FPv(ITEMS);
    ITEMS = DATA;
    CAPACITY = NEXT;
  }
  ITEMS[COUNT++] = WIDGET;
}

void List800E0A14::v6(const char *KIND, const char *NAME) {
  // forward walk like the native slot, so the item that slides into a removed slot is skipped
  for (s32 i = 0; i < COUNT; ++i) {
    Widget800DFFEC *ITEM = ITEMS[i];
    if (matches(ITEM->CLASS, KIND) && matches(ITEM->NAME, NAME)) v7(i);
  }
}

void List800E0A14::v7(s32 INDEX) {
  Widget800DFFEC *ITEM = v4(INDEX);
  if (ITEM == NULL) return;
  --COUNT;
  for (s32 i = INDEX; i < COUNT; ++i) ITEMS[i] = ITEMS[i + 1];
  for (s32 i = 0; i < COUNT; ++i) {
    if (ITEMS[i] == ITEM) return;
  }
  delete ITEM;
}

void List800E0A14::v8(Widget800DFFEC *WIDGET) {
  for (s32 i = 0; i < COUNT; ++i) {
    if (ITEMS[i] == WIDGET) {
      v7(i);
      return;
    }
  }
}

void List800E0A14::v9() {
  while (COUNT > 0) {
    if (ITEMS[COUNT - 1]->RES == this) {
      List800E0A14::v7(COUNT - 1);
    } else {
      --COUNT;
    }
  }
}

void List800E0A14::detach(Widget800DFFEC *WIDGET) {
  for (s32 i = 0; i < COUNT; ++i) {
    if (ITEMS[i] == WIDGET) {
      --COUNT;
      for (s32 j = i; j < COUNT; ++j) ITEMS[j] = ITEMS[j + 1];
      return;
    }
  }
}
