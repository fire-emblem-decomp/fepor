#include "m2c/m2c_prelude.h"
#include "game/game_new.h"
#include "game/list_link.h"
#include "game/proto/bases_info_list.h"

typedef struct TalkPosition {
  LinkData *NODE;
} TalkPosition;

#ifdef __MWERKS__
void __dl__FPv(void *BLOCK);
#endif

// takes the base conversations from FIRST up to LAST out of their list, with their models
void InfoEntriesErase(TalkPosition *NEXT, u32 *COUNT, TalkPosition FIRST, TalkPosition LAST) {
  LinkData *NODE;

  if (FIRST.NODE == LAST.NODE) {
    *NEXT = LAST;
    return;
  }
  NODE = LAST.NODE->PREV;
  FIRST.NODE->PREV->NEXT = NODE->NEXT;
  NODE->NEXT->PREV = FIRST.NODE->PREV;
  while (FIRST.NODE != LAST.NODE) {
    InfoEntryDestroy(FIRST.NODE->DATA, -1);
    NODE = FIRST.NODE;
    FIRST.NODE = NODE->NEXT;
    __dl__FPv(NODE);
    *COUNT -= 1;
  }
  *NEXT = LAST;
}
