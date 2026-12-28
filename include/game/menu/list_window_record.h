// flat c view of the V8029C270 object of ui_constructors.h (address-based name): the V8029C298 window fields to 0x3C,
// then the 12 byte element list that WindowListMakeEmpty initialises at 0x3C (count, then the PREV and NEXT links, each link
// points at a node with a payload pointer at 8). the units that destroy or build these objects store the vtable
// pointer by hand, so this is not the class
#ifndef GAME_LIST_WINDOW_RECORD_H
#define GAME_LIST_WINDOW_RECORD_H
#include "game/menu/window_record.h"

typedef struct Win8029C270Node {
  struct Win8029C270Node *PREV;
  struct Win8029C270Node *NEXT;
  void *VAL;
} Win8029C270Node;

typedef struct Win8029C270 {
  Win8029C298 BASE;
  u32 COUNT;
  Win8029C270Node *PREV;
  Win8029C270Node *NEXT;
} Win8029C270;

PORT_LAYOUT(Win8029C270SizeCheck, sizeof(Win8029C270) == 0x48)
#endif
