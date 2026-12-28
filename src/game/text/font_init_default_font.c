#include "m2c/m2c_prelude.h"
#include "game/proto/text_functions.h"
#include "game/map/game_state.h"
#include "game/text/font_file.h"
#include "game/system/destructor_chain.h"

#ifdef __MWERKS__
void __register_global_object(void *, void *, void *);
#else
#include "m2c/port_runtime.h"

static void destroy_font(void *OBJECT) {
  FontDestroy((FontCtx *)OBJECT, -1);
}
#endif

// makes the default font empty when the program starts
void FontInitDefaultFont(void) {
  DEFAULT_FONT.OWNED = 0;
  DEFAULT_FONT.HEADER = NULL;
  DEFAULT_FONT.COUNT = 0;
  DEFAULT_FONT.LETTER = NULL;
#ifdef __MWERKS__
  __register_global_object(&DEFAULT_FONT, FontDestroy, &lbl_80335B38);
#else
  port_rt_register_global_object(&DEFAULT_FONT, destroy_font);
#endif
}

// its .ctors entry belongs to this unit
PORT_CTOR_ENTRY static void *const FontInitDefaultFont__ctor = (void *)FontInitDefaultFont;
