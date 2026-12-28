#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions_apart.h"
#pragma cplusplus on
#include "game/proto/ai_functions_apart.h"
#include "game/ai/ai_sort.h"

#pragma use_lmw_stmw on
// puts three entries in order so that the middle one ends up in C
extern "C" void AiSortMedian(SortEntry *A, SortEntry *B, SortEntry *C, SortCompare COMPARE) {
  bool A_FITS = !COMPARE(*C, *A);
  bool B_FITS = !COMPARE(*B, *C);

  if (A_FITS && B_FITS) {
    return;
  }
  if (!A_FITS && !B_FITS) {
    swap_entries(A, B);
    return;
  }
  if (COMPARE(*B, *A)) {
    swap_entries(A, B);
  }
  if (A_FITS) {
    swap_entries(B, C);
    return;
  }
  swap_entries(A, C);
}
