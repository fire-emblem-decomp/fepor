#ifndef GAME_LAYOUT_FUNCTIONS_H
#define GAME_LAYOUT_FUNCTIONS_H

#include "game/strraw.h"

typedef struct Layout800E8D50 Layout800E8D50;

PORT_C_BEGIN
void LayoutSetShakes(Layout800E8D50 *LAYOUT, u8 ENABLED);
void LayoutGetMotionPrefix(StrRaw *DEST, const Layout800E8D50 *LAYOUT);
void LayoutSetMotionPrefix(Layout800E8D50 *LAYOUT, const StrRaw *NAME);
PORT_C_END

#endif
