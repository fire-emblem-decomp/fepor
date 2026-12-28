#include "m2c/m2c_prelude.h"
#include "game/native_vtbl.h"
#include "game/menu/ref_window_vtbl.h"
#include "game/window_and_item_vtbl.h"
#pragma cplusplus on
#include "game/menu/ui_constructors.h"

extern "C" {
extern const f32 lbl_80378D4C;
extern const f32 lbl_80378D50;
}
#define K_1 lbl_80378D4C
#define K_0 lbl_80378D50
#include "game/bases/roster_window.h"
#include "game/proto/GActor.h"
#ifndef __MWERKS__
#include "game/menu/window_scrollbar.h"
#include "game/game_new.h"

void *ModelMenuEntry::operator new(PORT_SIZE_T SIZE) throw() {
  return __nw__FUl(SIZE);
}

void ModelMenuEntry::operator delete(void *OBJECT) throw() {
  __dl__FPv(OBJECT);
}

void *Ctor8016A5D8::operator new(PORT_SIZE_T SIZE) throw() {
  return __nw__FUl(SIZE);
}

void Ctor8016A5D8::operator delete(void *OBJECT) throw() {
  __dl__FPv(OBJECT);
}

ModelMenuEntries::ModelMenuEntries() {
  COUNT = 0;
  END.PREV = &END;
  END.NEXT = &END;
}

// frees the entries with the nodes of their models
ModelMenuEntries::~ModelMenuEntries() {
  Link *NODE = END.NEXT;
  while (NODE != &END) {
    ModelMenuEntry *ENTRY = (ModelMenuEntry *)NODE;
    NODE = NODE->NEXT;
    if (ENTRY->MODEL != NULL) {
      ActorDelete(ENTRY->MODEL);
    }
    delete ENTRY;
  }
}

Ctor8016A5D8::~Ctor8016A5D8() {
  remove_window_scrollbar(*this, SCROLLBAR);
}

s16 Ctor8016A5D8::visible_rows() const {
  return ((s16)(CLIENT_BOTTOM - CLIENT_TOP) - MARGIN_Y * 2) / ROW_HEIGHT;
}

V8029BAD0::V8029BAD0(s32 X, s32 Y, s32 HEIGHT, s32 LAYER)
  : Ctor8016A5D8(X, Y, HEIGHT, LAYER), SHOWN_ROWS(1) {
  V8();
}

// the content ends 0x26 above the bottom, so the convoy row fits below it
void V8029BAD0::V8() {
  CLIENT_LEFT = 2;
  CLIENT_TOP = 8;
  CLIENT_RIGHT = (s16)(RIGHT - LEFT) - 2;
  CLIENT_BOTTOM = (s16)(BOTTOM - TOP) - 0x26;
  const s16 WIDTH = CLIENT_RIGHT - CLIENT_LEFT;
  const s16 HEIGHT = CLIENT_BOTTOM - CLIENT_TOP;
  UP_ARROW.set_position(WIDTH >> 1, 0, 0);
  DOWN_ARROW.set_position(WIDTH >> 1, HEIGHT, 0);
  SCROLLBAR = replace_window_scrollbar(*this, SCROLLBAR, WIDTH - 0xB, HEIGHT, 1);
}

void Ctor8016A5D8::V8() {
  CLIENT_LEFT = 2;
  CLIENT_TOP = 8;
  CLIENT_RIGHT = (s16)(RIGHT - LEFT) - CLIENT_LEFT;
  CLIENT_BOTTOM = (s16)(BOTTOM - TOP) - CLIENT_TOP;
  const s16 WIDTH = CLIENT_RIGHT - CLIENT_LEFT;
  const s16 HEIGHT = CLIENT_BOTTOM - CLIENT_TOP;
  UP_ARROW.set_position(WIDTH >> 1, 0, 0);
  DOWN_ARROW.set_position(WIDTH >> 1, HEIGHT, 0);
  SCROLLBAR = replace_window_scrollbar(*this, SCROLLBAR, WIDTH - 0xB, HEIGHT, 1);
}
#endif

// the roster at a place of the screen, 0x108 wide. V8 lays it out
Ctor8016A5D8::Ctor8016A5D8(s32 X, s32 Y, s32 HEIGHT, s32 LAYER) : V8029C270(X, Y, 0x108, HEIGHT, LAYER, K_1),
    SCROLLBAR(0), SHOW_CURSOR(1), SHOW_MARKED(0), SELECTED(0), CURSOR_X(-1), CURSOR_Y(-1), TOP_ROW(0), COLUMNS(1), ROW_HEIGHT(0x20), SLIDE(K_0), DRAWN_SLIDE(0), MARGIN_X(0x10), MARGIN_Y(0), ALLOWS(0),
    UP_ARROW(2, K_1, K_0), DOWN_ARROW(3, K_1, K_0) {
#ifndef __MWERKS__
  MARKED = 0;
  ALLOWS_ARGUMENT = 0;
#endif
  V8();
}
