#include "m2c/m2c_prelude.h"
#include "game/widget/desktop_widget.h"
#include "game/proto/widget_functions.h"

// takes the focus from the window
void ChildWindowLoseFocus(void *OBJECT) {
    ((Win800E4ED4 *)OBJECT)->FOCUSED = 0;
}
