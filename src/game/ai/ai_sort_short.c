#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions_apart.h"
#include "game/ai/ai_sort.h"

#pragma use_lmw_stmw on
// sorts a short list: puts the first of what is left in its place, one place after the other
void AiSortShort(SortEntry *FIRST, SortEntry *LAST, SortCompare COMPARE) {
  SortEntry *LOWEST;
  SortEntry *i;
  SortEntry *END;

  if (FIRST != LAST) {
    END = LAST - 1;
    for (; FIRST < END; FIRST++) {
      LOWEST = FIRST;
      if (FIRST != LAST) {
        for (i = FIRST + 1; i != LAST; i++) {
          if (COMPARE(*i, *LOWEST)) {
            LOWEST = i;
          }
        }
      }
      if (LOWEST != FIRST) {
        swap_entries(LOWEST, FIRST);
      }
    }
  }
}
