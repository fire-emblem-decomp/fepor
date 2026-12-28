#include "m2c/m2c_prelude.h"
#include "game/proto/id_get_kind.h"
#include "game/system/id_kinds.h"

// what an id or the key of a text stands for (IdKind)
u8 IdGetKind(const char *ID) {
  if (ID == NULL) {
    return ID_UNKNOWN;
  }
  // rule: bytes classify the text key by its prefix
  if (*(ID + 1) == 'I' && *(ID + 2) == 'D' && *(ID + 3) == '_') {
    switch (*ID) {
    case 'P':
      return ID_PERSON;
    case 'J':
      return ID_CLASS;
    case 'I':
      return ID_ITEM;
    case 'F':
      return ID_FACE;
    case 'E':
      return ID_EFFECT;
    case 'A':
      return ID_ANIMATION;
    case 'S':
      return ID_SKILL;
    case 'R':
      return ID_PICTURE;
    }
  }
  if (*ID == 'M') {
    // rule: bytes check the message key prefix delimiters
    if (*(ID + 2) == '_' || *(ID + 4) == '_') {
      return ID_MESSAGE;
    }
    if (*(ID + 1) == 'Y') {
      return ID_MESSAGE;
    }
  }
  return ID_UNKNOWN;
}
