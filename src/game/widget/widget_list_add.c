#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/proto/widget_functions.h"
#include "game/widget/widget_list.h"
#include "game/proto/tex_db.h"

#ifdef __MWERKS__
PORT_LAYOUT(List800E0A14VectorLayout,
  PORT_OFFSET(List800E0A14, CAPACITY) == PORT_OFFSET(VecU800CA428, CAP) &&
  PORT_OFFSET(List800E0A14, COUNT) == PORT_OFFSET(VecU800CA428, SIZE) &&
  PORT_OFFSET(List800E0A14, ITEMS) == PORT_OFFSET(VecU800CA428, DATA) &&
  sizeof(Widget800DFFEC *) == sizeof(u32))

inline void List800E0A14::append(Widget800DFFEC *WIDGET) {
  u32 VALUE = (u32)WIDGET;
  WordVectorInsert((VecU800CA428 *)this, (u32 *)(ITEMS + COUNT), 1U, &VALUE);
}
#endif

#pragma force_active on
// slot 5: adds a widget
extern "C" void WidgetListAdd(void *OBJECT, void *CHILD) {
  static_cast<List800E0A14 *>(OBJECT)->append(static_cast<Widget800DFFEC *>(CHILD));
}
