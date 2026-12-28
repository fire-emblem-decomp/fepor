#include "m2c/m2c_prelude.h"
#include "game/save/card_manager.h"
#include "game/system/proc_record.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/text/text_colors.h"
#include "game/proto/Prim2D.h"
#include "game/proto/text_draw.h"
#include "game/proto/arena.h"
#include "game/proto/card_jobs.h"
#include "game/proto/memory_card.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
// the strings of this file in the original's order. the function itself is stripped
static void tu_pool_lbl_8028BE08(const char **P) {
  P[0] = "\223\372\226{\214\352";
  P[1] = "English";
  P[2] = "German";
  P[3] = "French";
  P[4] = "Spanish";
  P[5] = "Italian";
  P[6] = "Dutch";
  P[7] = "";
  P[8] = "D_";
  P[9] = "F_";
  P[10] = "S_";
  P[11] = "I_";
  P[12] = "_D";
  P[13] = "_F";
  P[14] = "_S";
  P[15] = "_I";
  P[16] = "#F02%d\214\302\202\314\203f\201[\203^\202\360\203A\203b\203v\203f\201[\203g\222\206\202\305\202\267";
  P[17] = "#F02\203X\203\215\203b\203g\202`\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\342\223d\214\271\202\311\220G\202\347\202\310\202\242\202\305\202\255\202\276\202\263\202\242";
}

// converts saves from december 2004 to the format of the finished game. the programmers start it from their title menu, and its
// script (SAVE_UPDATE_SCRIPT) opens the card, converts all its saves in memory and writes them back

#ifdef PORT_GAME_SDK
void *memcpy(void *TARGET, const void *SOURCE, u32 SIZE);
void *memset(void *TARGET, s32 VALUE, u32 SIZE);
#endif

// how many saves were converted
extern s32 SAVE_UPDATE_COUNT;

#pragma force_active on

// darkens the screen and says how many saves are being updated, and to leave the memory card in slot a and the power alone
void SaveUpdateDraw(void) {
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 10.0f, 1.0f);
  Gfx2DStateTexture(NULL, 0x10);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(0.0f, 0.0f, 608.0f, 448.0f);
  Gfx2DSetColor(0, 0, 0, 0xC0);
  Gfx2DEndDraw();
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 0.0f, 1.0f);
  Gfx2DStateTexture(NULL, 0x13);
  Gfx2DStateEnd();
  TextQueue(64, 64, TEXT_WHITE, "#F02%d\214\302\202\314\203f\201[\203^\202\360\203A\203b\203v\203f\201[\203g\222\206\202\305\202\267", SAVE_UPDATE_COUNT);
  TextQueue(64, 96, TEXT_WHITE, "#F02\203X\203\215\203b\203g\202`\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\342\223d\214\271\202\311\220G\202\347\202\310\202\242\202\305\202\255\202\276\202\263\202\242");
}

void SaveUpdateCloseCard(void) {
  CardClose(&MEMORY_CARD);
}

// writes all saves back, but not the picture in front of them
void SaveUpdateWriteCard(sptr PROC) {
  if ((s32)SAVE_UPDATE_COUNT != 0) {
    MCWrite(CardGetSaveBlock(&MEMORY_CARD, 0), 0x24000, 0x2000, 0x2000, PROC);
  }
}

void SaveUpdateReadCard(Proc802B0BB8 *PROC) {
  CardRawOpen(&MEMORY_CARD, (sptr)PROC);
}

// the version of the old saves
#define SAVE_VERSION_DECEMBER 0x20041216

// rule: bytes begin the converter reads two legacy save layouts
#define STARTS_WITH_MDST(SAVE, OFFSET) \
  ((s32)((u8 *)SAVE)[OFFSET] == 'M' && (s32)((u8 *)SAVE)[OFFSET + 1] == 'D' && (s32)((u8 *)SAVE)[OFFSET + 2] == 'S' && \
   (s32)((u8 *)SAVE)[OFFSET + 3] == 'T')

// two layouts have the same number. in the first the 0xA0 bytes at 0x170 become 0x140, all of them zero
static inline u8 convert(SaveSlot801E4640 *SAVE, s32 SIZE) {
  u8 CONVERTED;
  u8 *BUFFER;

  switch (PORT_RD32(u32, SAVE->SAVE_VERSION)) {
  case SAVE_VERSION_DECEMBER:
    CONVERTED = 0;
    BUFFER = ArenaAlloc(SIZE, "", 0);
    if (STARTS_WITH_MDST(SAVE, 0x230)) {
      memcpy(BUFFER, SAVE, 0x170);
      memset(BUFFER + 0x170, 0, 0x140);
      memcpy(BUFFER + 0x2B0, (u8 *)SAVE + 0x210, SIZE - 0x2B0);
      memcpy(SAVE, BUFFER, SIZE);
      SaveConvertVersion(SAVE);
      CONVERTED = 1;
    } else if (STARTS_WITH_MDST(SAVE, 0x2D0)) {
      SaveConvertVersion(SAVE);
      CONVERTED = 1;
    }
    ArenaFreeTagged(BUFFER);
    break;
  default:
    CONVERTED = 0;
    break;
  }
  return CONVERTED;
}
// rule: bytes end

#pragma push
#pragma opt_loop_invariants off
#pragma use_lmw_stmw on
// goes over the saves and the suspends until none is left to convert
void SaveUpdateConvert(void) {
  s32 COUNT;
  s32 i;
  SaveSlot801E4640 *SAVE;
  s32 j;
  SaveSlot801E4640 *SUSPEND;

  SAVE_UPDATE_COUNT = 0;
  do {
    COUNT = 0;
    for (i = 0; i < SAVE_BLOCKS; i++) {
      SAVE = CardGetSaveBlock(&MEMORY_CARD, i);
      if (SAVE != NULL && (u8)SaveIsIntact(SAVE)) {
        if (convert(SAVE, 0x4000)) {
          COUNT++;
          SAVE_UPDATE_COUNT++;
        }
      }
    }
    for (j = 0; j < SUSPEND_BLOCKS; j++) {
      SUSPEND = CardGetSuspendBlock(&MEMORY_CARD, j);
      if (SUSPEND != NULL && (u8)SaveIsIntact(SUSPEND)) {
        if (convert(SUSPEND, 0x6000)) {
          COUNT++;
          SAVE_UPDATE_COUNT++;
        }
      }
    }
  } while (COUNT != 0);
}
#pragma pop
#pragma force_active off
