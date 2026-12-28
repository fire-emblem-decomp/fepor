#include "m2c/m2c_prelude.h"
#include "game/proto/chapter_files.h"
#include "game/system/database_tables.h"
#include "game/system/cache_flags.h"
#include "game/proto/text_functions.h"
#include "game/proto/script_functions.h"
#include "game/proto/chapter_get.h"
#include "game/proto/system_functions_apart.h"
#include "game/proto/file_cache.h"
#include "game/save/system_record.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_lbl_80281130(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\202\310\202\265";
  P[5] = "\203v\203\214\203C\203\204\201[";
  P[6] = "\202b\202o";
  P[7] = "Terminate";
  P[8] = "Skip";
  P[9] = "Opened";
  P[10] = "Mine";
  P[11] = "Fragile";
  P[12] = "Unused";
  P[13] = "Torch";
  P[14] = "Shooter";
  P[15] = "Unused2";
  P[16] = "Pit";
  P[17] = "Rock";
  P[18] = "Tmp";
  P[19] = "DoorOpened";
  P[20] = "RoofOpened";
  P[21] = "TBoxOpened";
  P[22] = "VillageVisited";
  P[23] = "VillageDestroyed";
  P[24] = "FalledPit";
  P[25] = "FalledRock";
  P[26] = "Animated";
  P[27] = "Hide";
  P[28] = "\223\372\226{\214\352";
  P[29] = "English";
  P[30] = "German";
  P[31] = "French";
  P[32] = "Spanish";
  P[33] = "Italian";
  P[34] = "Dutch";
  P[35] = "";
  P[36] = "D_";
  P[37] = "F_";
  P[38] = "S_";
  P[39] = "I_";
  P[40] = "_D";
  P[41] = "_F";
  P[42] = "_S";
  P[43] = "_I";
  P[44] = "Scripts/%s.cmb";
  P[45] = "mess/%s%s.m";
}

/* tu file ChapterLoadFiles */
#pragma push
#ifdef PORT_GAME_SDK
int snprintf(char *, u32, const char *, ...);
int sprintf(char *, const char *, ...);
#endif

#include "game/system/language_names.h"
#include "game/map/chapter_message_file.h"

#pragma force_active on
// loads the event script of a chapter and its messages in the player's language
void ChapterLoadFiles(void *ID) {
  char PATH[0x40];
  const Tbl803754A4 *CHAPTER = (const Tbl803754A4 *)ChapterGet((sptr)ID);

  snprintf(PATH, 0x40, "Scripts/%s.cmb", PORT_BPTR(char, CHAPTER->SCRIPT));
  vm_CmLoadScript(PATH);
  if (PORT_BPTR(char, CHAPTER->MESSAGES) == NULL) {
    lbl_80376398 = NULL;
  } else {
    sprintf(PATH, "mess/%s%s.m", lbl_8028D1FC[(u8)SYSTEM_RECORD.langS], PORT_BPTR(char, CHAPTER->MESSAGES));
    lbl_80376398 = (void *)ModuleLoad(PATH);
    CacheAddFlags(PATH, CACHE_FREE_AT_ONCE);
  }
}
#pragma pop

/* tu file ChapterTitle */
#pragma push
#pragma force_active on
// the title of a chapter
#ifdef __MWERKS__
char *ChapterTitle(void **CHAPTER) {
  // the name is the first slot of the record
  if (PORT_BPTR(char, *(PORT_BP32(char) *)CHAPTER) == NULL) {
    return "";
  }
  return MessageGet(PORT_BPTR(char, *(PORT_BP32(char) *)CHAPTER));
}
#else
char *ChapterTitle(const Tbl803754A4 *CHAPTER) {
  char *NAME = PORT_BPTR(char, CHAPTER->NAME);
  return NAME != NULL ? MessageGet(NAME) : (char *)"";
}
#endif
#pragma pop
