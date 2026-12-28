// array list searched by WidgetListFindLast (last to first) and WidgetListFindFirst (first to last): a count and a pointer array,
// each entry tested with WidgetIsOfClass and WidgetHasName (address-based name, nothing else is known about the owner)
#ifndef GAME_POINTER_LIST_H
#define GAME_POINTER_LIST_H

typedef struct PtrList800E086C {
  u8 pad[4];
  s32 n;
#ifdef __MWERKS__
  void **arr;
#else
  struct Widget800DFFEC **arr;
#endif
} PtrList800E086C;
PORT_LAYOUT(WidgetPointerListLayout, sizeof(PtrList800E086C) == 0xC &&
  PORT_OFFSET(PtrList800E086C, n) == 4 && PORT_OFFSET(PtrList800E086C, arr) == 8)

#endif
