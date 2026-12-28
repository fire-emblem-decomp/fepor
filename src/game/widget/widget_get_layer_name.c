#include "m2c/m2c_prelude.h"
#include "game/proto/widget_functions_apart.h"
#include "game/proto/tex_db.h"
#include "game/widget/widget_record.h"

// a copy of the name of a widget's layer
void WidgetGetLayerName(void *RESULT, u8 *OBJECT) {
  StrCopy(RESULT, (const StrBytes *)&((const Widget800DFFEC *)OBJECT)->LAYERNAME);
}
