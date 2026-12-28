#include "m2c/m2c_prelude.h"
#include "game/proto/text_functions.h"
#include "game/proto/ident_base.h"

#ifdef PORT_GAME_SDK
char *strcpy(char *d, const char *s);
#endif
#include "game/text/message_text.h"

// the text of a message key in the language that is loaded, with its variables put in
char *MessageGet(const char *KEY) {
  return message_text(KEY);
}
