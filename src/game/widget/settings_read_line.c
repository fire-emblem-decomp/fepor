#include "m2c/m2c_prelude.h"
#include "game/proto/widget_functions.h"
#include "game/strraw.h"

#pragma use_lmw_stmw on

#ifdef PORT_GAME_SDK
char *strcpy(char *, const char *);
#endif

// the longest word that is read, and the room for each value
#define WORD_LIMIT 0x100
#define VALUE_SIZE 0x20

static inline u8 begins_comment(char LETTER) {
  return LETTER == '#';
}

static inline u8 is_brace(char LETTER) {
  if (LETTER == '{' || LETTER == '}') {
    return 1;
  }
  return 0;
}

// copies the next word of a line. returns where it ends, 0 when there is none
static inline s32 first_word(const StrRaw *LINE, char *WORD) {
  s32 COUNT;
  s32 AT;
  char LETTER;
  s32 LENGTH;
  char *TO;

  COUNT = 0;
  LENGTH = LINE->size;
  AT = 0;
  while (AT <= LENGTH && (LINE->data[AT] == ' ' || LINE->data[AT] == '\t' || LINE->data[AT] == ',')) {
    AT++;
  }
  TO = WORD;
  while (AT <= LENGTH && COUNT < WORD_LIMIT && !((LETTER = LINE->data[AT]) == ' ' || LETTER == '\t' || LETTER == ',')) {
    *TO = LETTER;
    AT++;
    COUNT++;
    TO++;
  }
  WORD[COUNT] = 0;
  if (COUNT == 0) {
    AT = 0;
  }
  return AT;
}

static inline s32 next_word(const StrRaw *LINE, s32 FROM, char *WORD) {
  s32 COUNT;
  s32 AT;
  char LETTER;
  s32 LENGTH;
  char *TO;
  char *TEXT;

  COUNT = 0;
  TEXT = LINE->data;
  LENGTH = LINE->size;
  AT = FROM;
  while (AT <= LENGTH && (LINE->data[AT] == ' ' || LINE->data[AT] == '\t' || LINE->data[AT] == ',')) {
    AT++;
  }
  TO = WORD;
  while (AT <= LENGTH && COUNT < WORD_LIMIT && !((LETTER = TEXT[AT]) == ' ' || LETTER == '\t' || LETTER == ',')) {
    *TO = LETTER;
    AT++;
    COUNT++;
    TO++;
  }
  WORD[COUNT] = 0;
  if (COUNT == 0) {
    AT = 0;
  }
  return AT;
}

// reads a line of a text file with settings: a name and its values, with blanks, tabs or commas between them, up to a #. returns 0
// for a line that has none, or only a comment or a brace
u8 SettingsReadLine(void *READER, const StrRaw *LINE, char *NAME, char (*VALUES)[VALUE_SIZE], s32 *VALUE_COUNT) {
  char WORD[WORD_LIMIT + 4];
  char (*VALUE)[VALUE_SIZE];
  s32 AT;
  s32 COUNT;
  u8 IS_COMMENT;

  COUNT = 0;
  AT = first_word(LINE, WORD);
  if (AT == 0) {
    return 0;
  }
  IS_COMMENT = begins_comment(WORD[0]);
  if (IS_COMMENT || is_brace(WORD[0])) {
    return 0;
  }
  strcpy(NAME, WORD);
  VALUE = VALUES;
  while ((AT = next_word(LINE, AT, WORD)) != 0 && WORD[0] != '#') {
    strcpy(*VALUE, WORD);
    VALUE++;
    COUNT++;
  }
  if (VALUE_COUNT != NULL) {
    *VALUE_COUNT = COUNT;
  }
  return 1;
}
