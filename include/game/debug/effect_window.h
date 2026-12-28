// shared view of the screen object at lbl_80375E50 (0x430 bytes, built by EffectWinCreate)
// the 0x424 bytes before f424 belong to the common screen base class
// f424 is passed to ListBoxGetSelected
#ifndef GAME_EFFECT_WINDOW_H
#define GAME_EFFECT_WINDOW_H

#include "game/debug/tool_window_lists.h"

typedef MenuList800D7E98 G80375E50;

PORT_C_BEGIN
extern G80375E50 *lbl_80375E50;
PORT_C_END

#endif
