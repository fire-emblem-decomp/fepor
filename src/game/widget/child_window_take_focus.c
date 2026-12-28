#include "m2c/m2c_prelude.h"
#include "game/widget/desktop_widget.h"
#include "game/proto/widget_functions.h"

// gives the window the focus, it is drawn in another colour then
void ChildWindowTakeFocus(void *OBJECT) {
    ((Win800E4ED4 *)OBJECT)->FOCUSED = 1;
}
