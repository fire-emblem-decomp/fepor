// the keys of the keyboard on which the player enters a text (Ctor801D00F4), row after row. a tab is the gap between the two halves,
// a line feed ends a row, and a null pointer ends the table
#ifndef GAME_KEYBOARD_KEYS_H
#define GAME_KEYBOARD_KEYS_H

PORT_C_BEGIN
extern char *KEYBOARD_KEYS[];
PORT_C_END

// there is only the one table, a null pointer for any other number
static inline char **key_table(s32 KEY_SET) {
  char **TABLE = NULL;
  switch (KEY_SET) {
  case 0:
    TABLE = KEYBOARD_KEYS;
    break;
  }
  return TABLE;
}

// how many keys come before the end of a row
static inline s32 keys_in_row(s32 KEY_SET) {
  s32 COUNT = 0;
  char **KEY = key_table(KEY_SET);
  while (**KEY != '\n') {
    KEY++;
    COUNT++;
  }
  return COUNT;
}

#endif
