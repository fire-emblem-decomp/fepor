#include "m2c/m2c_prelude.h"
#include "game/proto/widget_get_class.h"
#include "game/proto/tex_db.h"
#include "game/widget/widget_record.h"

// a copy of the class of a widget, as "Window"
void WidgetGetClass(void *RESULT, u8 *OBJECT) {
  StrCopy(RESULT, (const StrBytes *)&((const Widget800DFFEC *)OBJECT)->CLASS);
}
