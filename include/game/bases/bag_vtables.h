#ifndef GAME_BAG_VTABLES_H
#define GAME_BAG_VTABLES_H

#include "m2c/m2c_prelude.h"
#include "game/widget_and_panel_vtbl.h"

#ifndef __MWERKS__
typedef struct VTable8029DCD8 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028EBB8 METHODS[16];
} VTable8029DCD8;

PORT_C_BEGIN
extern VTable8028EBB8_15 __vt__12Ctor801C189C;
#ifdef __MWERKS__
extern VTable8029DCD8 __vt__9V8029DCD8;
#endif
PORT_C_END
#endif

#endif
