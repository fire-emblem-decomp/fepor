#include "m2c/m2c_prelude.h"
#include "game/item/convoy_strings.h"
#include "game/proto/forge_record_get_name.h"
#include "game/proto/text_draw.h"

#ifdef PORT_GAME_SDK
int sprintf(char *, const char *, ...);
#endif
extern char lbl_8032AB6C[];
extern const f32 lbl_803780D8;
extern const f32 lbl_803780DC;
extern const f32 lbl_803780E0;

// the widest name that fits a list, in pixels
#define NAME_WIDTH_LIMIT 0x70

// the name the player gave a weapon. a name that is too wide gets narrower letters, 64 is their usual width
char *ForgeRecordGetName(ForgeRecord *RECORDS, s32 NUMBER) {
  char *NAME = RECORDS[NUMBER - 1].NAME;
  s16 WIDTH = TextWidth(NAME, -1, lbl_803780D8);
  if (WIDTH < NAME_WIDTH_LIMIT) {
    return NAME;
  }
  sprintf(lbl_8032AB6C, STR_NARROW_TEXT, (u8)(s32)(lbl_803780DC * (lbl_803780E0 / WIDTH)), NAME);
  return lbl_8032AB6C;
}
