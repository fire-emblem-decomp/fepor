#include "m2c/m2c_prelude.h"
#include "game/unit/class_attribute.h"
#include "game/proto/attribute_get_icon.h"

// the icon of a class attribute, a picture of lbl_802FA830
u8 AttributeGetIcon(u8 *ATTRIBUTE) {
  switch (*ATTRIBUTE) {
  case ATTRIBUTE_NONE:
    return 0;
  case ATTRIBUTE_ARMOR:
    return 0x4E;
  case ATTRIBUTE_HORSE:
    return 0x47;
  case ATTRIBUTE_PEGASUS:
    return 0x48;
  case ATTRIBUTE_WYVERN:
    return 0x49;
  case ATTRIBUTE_LOAD:
    return 0x4A;
  case ATTRIBUTE_BEAST:
    return 0x4B;
  case ATTRIBUTE_DRAGON:
    return 0x4C;
  case ATTRIBUTE_BIRD:
    return 0x4D;
  }
  return 0;
}
