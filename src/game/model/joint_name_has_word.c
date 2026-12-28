#include "m2c/m2c_prelude.h"
#include "game/proto/model_functions.h"

// whether the name of a joint has a word in it that starts with an underscore and is followed by another one. without a word
// it asks whether the whole name starts and ends with an underscore
u8 JointNameHasWord(char *NAME, char *WORD) {
  char *NEXT;

  if (NAME == NULL) {
    return 0;
  }
  if (WORD != NULL) {
    NEXT = NULL;
    while (1) {
      if (*NAME == 0) {
        return 0;
      }
      if (NEXT != NULL) {
        if (*NAME == *NEXT) {
          // rule: bytes match the string terminator and label separator
          if (*(NEXT + 1) == 0 && *(NAME + 1) == '_') {
            return 1;
          }
          NAME++;
          NEXT++;
        } else {
          NEXT = NULL;
        }
      } else {
        if (*NAME++ == '_') {
          NEXT = WORD;
        }
      }
    }
  }
  if (*NAME++ != '_') {
    return 0;
  }
  while (*NAME != 0) {
    NAME++;
  }
  return NAME[-1] == '_';
}
