#include "m2c/m2c_prelude.h"
#include "game/proto/text_functions.h"
#include "game/proto/ident_base.h"

#ifdef PORT_GAME_SDK
int snprintf(char *, u32, const char *, ...);
char *strcpy(char *d, const char *s);
#endif
#include "game/text/message_text.h"

// "%s_FM"
extern char lbl_80270B38[];

// the text of a message key about somebody. for a woman the key with _FM behind it goes first, if there is such a message
char *MessageGetFor(char *KEY, u8 FEMALE) {
  char FEMALE_KEY[0x80];
  if (!FEMALE) {
    return message_text(KEY);
  }
  snprintf(FEMALE_KEY, sizeof(FEMALE_KEY), lbl_80270B38, KEY);
  if (IdentFind(FEMALE_KEY) == NULL) {
    return message_text(KEY);
  }
  return message_text(FEMALE_KEY);
}
