#ifndef GAME_DIALOG_ANSWERS_H
#define GAME_DIALOG_ANSWERS_H

#ifdef __MWERKS__
typedef struct Pair80375618 {
  uptr A;
  uptr B;
} Pair80375618;
PORT_LAYOUT(Pair80375618Layout, sizeof(Pair80375618) == 8)

PORT_C_BEGIN
extern Pair80375618 lbl_80375618;
extern Pair80375618 lbl_80375620;
PORT_C_END
#define ITEM_TEXT_SET(OBJ, VALUE) ((OBJ).B = (VALUE))
#else
#include "game/menu/menu_model.h"

// the two answer items of the tutorial dialogs are objects of their native table's classes
extern Item80290768 lbl_80375618;
extern Item80290714 lbl_80375620;
#define ITEM_TEXT_SET(OBJ, VALUE) ((OBJ).TEXT = reinterpret_cast<char *>(VALUE))
#endif
#endif
