#include "m2c/m2c_prelude.h"
#include "game/proto/menu_functions_apart.h"
#include "game/menu/window_corners.h"

// the corner of the window
Pt8014071C *WindowCorner(const Rec8014071C *WINDOW) {
    return (Pt8014071C *)&WINDOW->CORNER;
}
