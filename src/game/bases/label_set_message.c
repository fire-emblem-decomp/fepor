#include "m2c/m2c_prelude.h"
#include "game/proto/bases_functions.h"
#include "game/proto/text_functions.h"
#include "game/proto/tex_db.h"

#ifdef PORT_GAME_SDK
s32 strlen(const char *);
#endif

// gives a label (V8029DDA4) the text of a message
void LabelSetMessage(sptr WINDOW, sptr KEY) {
  sptr TEXT = (sptr)MessageGet((char *)KEY);
  StrAssignChars((void *)(WINDOW + 0x3C), TEXT, strlen((const char *)TEXT));
}

#ifndef __MWERKS__
#pragma cplusplus on
#include "game/bases/bases_help_window.h"

extern "C" void port_window_message(sptr OBJECT, sptr KEY) {
  V8029DDA4 *WINDOW = reinterpret_cast<V8029DDA4 *>(OBJECT);
  const char *TEXT = MessageGet(reinterpret_cast<const char *>(KEY));
  StrAssignChars(&WINDOW->LABEL, (sptr)TEXT, strlen(TEXT));
}
#endif
