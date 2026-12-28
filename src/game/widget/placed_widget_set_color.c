#include "m2c/m2c_prelude.h"
#include "game/widget/placed_widget.h"

void PlacedWidgetSetColor(Widget800E3540 *WIDGET, s8 RED, s8 GREEN, s8 BLUE, s8 ALPHA) {
    WIDGET->R = RED;
    WIDGET->G = GREEN;
    WIDGET->B = BLUE;
    WIDGET->A = ALPHA;
}
