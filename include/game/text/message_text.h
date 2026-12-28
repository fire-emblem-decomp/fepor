#ifndef GAME_MESSAGE_TEXT_H
#define GAME_MESSAGE_TEXT_H
#include "game/text/message_variables.h"
#include "game/text/message_buffer.h"
#include "game/text/wide_letter.h"

static inline Var802B91F0 *message_variable(s32 NUMBER) {
  return &lbl_802B91F0[NUMBER];
}

// the text of a message key, the key itself when there is none. a text that starts with @ has variables in it: @{0} to @{3} are
// replaced, and @@ is a plain @
static inline char *message_text(const char *KEY) {
  char *AT;
  char *CURSOR;
  char *OUT;
  char *TEXT;
  char *START;
  Var802B91F0 *VARIABLE;
  u32 LENGTH;
  TEXT = IdentFind(KEY);
  if (TEXT == NULL) {
    return (char *)KEY;
  }
  if (*TEXT == '@') {
    // how long it gets
    AT = TEXT + 1;
    LENGTH = 0;
    CURSOR = AT;
    while (*CURSOR) {
      if (*CURSOR == '@') {
        switch (*++CURSOR) {
        case '@':
          CURSOR++;
          LENGTH++;
          continue;
        case '{':
          // rule: bytes the next character is the number of the variable
          LENGTH += message_variable(CURSOR[1] - '0')->LENGTH;
          CURSOR += 3;
          continue;
        default:
          LENGTH++;
          break;
        }
      }
      if (is_wide_letter((u8 *)CURSOR)) {
        LENGTH += 2;
        CURSOR += 2;
      } else {
        LENGTH++;
        CURSOR++;
      }
    }
    if (MESSAGE_BUFFER - (lbl_80375048 - lbl_802B8FF0) <= LENGTH) {
      lbl_80375048 = lbl_802B8FF0;
    }
    START = OUT = lbl_80375048;
    while (*AT) {
      if (*AT == '@') {
        switch (*++AT) {
        case '@':
          *OUT++ = '@';
          AT++;
          continue;
        case '{':
          // rule: bytes the next character is the number of the variable
          VARIABLE = message_variable(AT[1] - '0');
          AT += 3;
          strcpy(OUT, VARIABLE->TEXT);
          OUT += VARIABLE->LENGTH;
          continue;
        default:
          *OUT++ = '@';
          break;
        }
      }
      if (is_wide_letter((u8 *)AT)) {
        // rule: bytes begin copy the shift-jis lead and trail bytes
        OUT[0] = AT[0];
        OUT[1] = AT[1];
        // rule: bytes end
        AT += 2;
        OUT += 2;
      } else {
        *OUT++ = *AT++;
      }
    }
    *OUT++ = 0;
    lbl_80375048 = OUT;
    TEXT = START;
  }
  return TEXT;
}

#endif
