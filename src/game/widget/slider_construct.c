#include "game/byte_pointer_vtbl.h"
#include "m2c/m2c_prelude.h"
#ifndef __MWERKS__
#pragma cplusplus on
#include "game/widget/layout_items.h"
#include "game/widget/tex_db_record.h"
#include "game/widget/res_iface.h"
#ifdef PORT_AURORA
#include <new>
#else
inline void *operator new(PORT_SIZE_T, void *STORAGE) { return STORAGE; }
#endif
#endif

#include "game/proto/widget_functions.h"
void *ChildWindowConstruct(void *STORAGE, void *SOURCE, void *CONFIG);
#ifdef __MWERKS__
#include "game/widget/layout_items.h"

// the constructor of the slider, 0 to 100
void *SliderConstruct(void *STORAGE, void *SOURCE, void *CONFIG) {
  Slider800EE8FC *SLIDER = STORAGE;
  ChildWindowConstruct(STORAGE, SOURCE, CONFIG);
  SLIDER->BASE.BASE.BASE.VT = STATIC_VTABLE(lbl_802984A8);
  if (SLIDER->BASE.W == 0) {
    SLIDER->BASE.W = 0x40;
  }
  if (SLIDER->BASE.H == 0) {
    SLIDER->BASE.H = 0x10;
  }
  SLIDER->MAXIMUM = 0x64;
  SLIDER->VALUE = 0;
  return STORAGE;
}
#else
Slider800EE8FC::Slider800EE8FC(ResIface *SOURCE, Rec800C9A50 *CONFIG)
  : Win800E4ED4(SOURCE, CONFIG), MINIMUM(0), MAXIMUM(0x64), VALUE(0) {
  if (W == 0) W = 0x40;
  if (H == 0) H = 0x10;
}

PORT_C_ENTRY void *SliderConstruct(void *STORAGE, void *SOURCE, void *CONFIG) {
  return ::new (STORAGE) Slider800EE8FC(static_cast<ResIface *>(SOURCE), static_cast<Rec800C9A50 *>(CONFIG));
}
#endif
