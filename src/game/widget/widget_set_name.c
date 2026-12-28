#include "m2c/m2c_prelude.h"
#include "game/proto/widget_functions.h"
#include "game/proto/tex_db.h"

// gives a widget another name
void WidgetSetName(Widget800DFFEC *WIDGET, const StrRaw *NAME) {
  StrAssign((StrBytes *)&WIDGET->NAME, (const StrBytes *)NAME, 0, -1);
}
