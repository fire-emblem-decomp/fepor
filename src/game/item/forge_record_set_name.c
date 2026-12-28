#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/proto/item_functions.h"
#include "game/proto/text_draw.h"

#pragma use_lmw_stmw on

#ifdef PORT_GAME_SDK
extern "C" void *memset(void *, int, u32);
#endif

static inline u8 is_two_byte_letter(const u8 *TEXT) {
  if (((TEXT[0] >= 0x81 && TEXT[0] <= 0x9F) || (TEXT[0] >= 0xE0 && TEXT[0] <= 0xFC)) &&
      ((TEXT[1] >= 0x40 && TEXT[1] <= 0x7E) || (TEXT[1] >= 0x80 && TEXT[1] <= 0xFC))) {
    return 1;
  }
  return 0;
}

static inline char *forge_name(ForgeRecord *RECORDS, s32 NUMBER) {
  return RECORDS[NUMBER - 1].NAME;
}

// names a forged weapon. the control codes of the text are left out, and no more than 14 letters are taken
s32 ForgeRecordSetName(ForgeRecord *RECORDS, s32 NUMBER, char *TEXT) {
  char *FROM;
  char *TO;
  u32 i;

  FROM = TEXT;
  TO = forge_name(RECORDS, NUMBER);
  memset(TO, 0, FORGE_NAME_SIZE);
  for (i = 0; *FROM != 0 && i < FORGE_NAME_SIZE - 1; i++) {
    FROM += TextCodeLength(FROM);
    if (*FROM == 0) {
      break;
    }
    if (is_two_byte_letter((const u8 *)FROM)) {
      s8 FIRST = ((const s8 *)FROM)[0];
      s8 SECOND = ((const s8 *)FROM)[1];
      FROM += 2;
      TO[0] = FIRST;
      TO[1] = SECOND;
      TO += 2;
    } else {
      *TO++ = *FROM++;
    }
  }
  return forge_number_after_change(RECORDS, NUMBER);
}
