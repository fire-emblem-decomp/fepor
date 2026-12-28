#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/proto/list_box.h"

#include "game/debug/class_window.h"
#include "game/strraw.h"
#include "game/str.h"
#ifdef __MWERKS__
void __dt__3StrFv(StrBytes *, s32);
#endif
#include "game/proto/tool_win_create.h"
#ifndef __MWERKS__
#include "game/str_lifecycle.h"
#include "game/debug/preview_controls.h"
#endif
StrBytes *StrCopy(StrBytes *DEST, const StrBytes *SOURCE);

// adds a name to the list of models
void ClassWinAdd(G80375B40 *SCREEN, const StrBytes *NAME) {
  StrBytes COPY;

  StrCopy(&COPY, NAME);
#ifdef __MWERKS__
  ListBoxAdd((char *)SCREEN->LIST, &COPY, 0);
  __dt__3StrFv(&COPY, -1);
#else
  StrRaw VALUE = {COPY.size, COPY.cap, (char *)COPY.data};
  port_preview_list_append(SCREEN->LIST, &VALUE, 0);
  __dt__3StrFv(&VALUE, -1);
#endif
}
