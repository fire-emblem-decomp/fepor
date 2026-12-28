#include "m2c/m2c_prelude.h"

#pragma cplusplus on
#include "game/ai/ai_sort.h"

#pragma use_lmw_stmw on
// a list up to this long is sorted by looking for the first entry again and again
#define SHORT_LIST 20

extern "C" {
#ifdef __MWERKS__
void AiSortMedian(s32 *A, s32 *B, s32 *C, bool (*COMPARE)(s32, s32));
void AiSortShort(s32 *FIRST, s32 *LAST, SortCompare COMPARE);
#endif
extern s32 AI_SORT_OFFSET; // runs from -4 to 4 and moves the entries that are compared for the middle
extern s8 AI_SORT_OFFSET_SET; // set once AI_SORT_OFFSET has its first value
}

static inline void next_offset(void) {
  if (++AI_SORT_OFFSET >= 5) {
    AI_SORT_OFFSET = -4;
  }
}

// sorts the entries from FIRST up to LAST. COMPARE says whether its first entry comes before its second
extern "C" void AiSort(SortEntry *FIRST, SortEntry *LAST, SortCompare COMPARE) {
  SortEntry *LOW;
  SortEntry *HIGH;
  SortEntry *PIVOT;
  s32 COUNT;
  SortEntry *A;
  SortEntry *B;

  for (;;) {
    COUNT = LAST - FIRST;
    if (COUNT <= 1) {
      return;
    }
    if (COUNT <= SHORT_LIST) {
      AiSortShort(FIRST, LAST, COMPARE);
      return;
    }
    // the middle of three entries, one near the first quarter, one near the third and the last one, is the pivot
    if (AI_SORT_OFFSET_SET == 0) {
      AI_SORT_OFFSET = -4;
      AI_SORT_OFFSET_SET = 1;
    }
    A = FIRST + (COUNT / 4 + AI_SORT_OFFSET % 5);
    next_offset();
    COUNT = COUNT * 3 / 4;
    B = FIRST + (COUNT + AI_SORT_OFFSET % 5);
    next_offset();
    AiSortMedian(A, B, PIVOT = LAST - 1, COMPARE);
    LOW = FIRST;
    HIGH = PIVOT;
    while (COMPARE(*LOW, *PIVOT)) {
      LOW++;
    }
    for (;;) {
      --HIGH;
      if (LOW == HIGH || COMPARE(*HIGH, *PIVOT)) {
        break;
      }
    }
    if (LOW < HIGH) {
      swap_entries(LOW, HIGH);
      LOW++;
      for (;;) {
        while (COMPARE(*LOW, *PIVOT)) {
          LOW++;
        }
        while (!COMPARE(*--HIGH, *PIVOT)) {
        }
        if (LOW >= HIGH) {
          break;
        }
        swap_entries(LOW, HIGH);
        LOW++;
      }
    }
    if (LOW == FIRST) {
      // nothing comes before the pivot: gathers all that are equal to it at the front and goes on behind them
      swap_entries(LOW, PIVOT);
      LOW++;
      PIVOT = LAST;
      PIVOT = PIVOT - 1;
      if (!COMPARE(*FIRST, LAST[-1])) {
        while (LOW != LAST && !COMPARE(*FIRST, *LOW)) {
          LOW++;
        }
        if (LOW < PIVOT) {
          swap_entries(LOW, PIVOT);
        }
      }
      if (LOW < PIVOT) {
        for (;;) {
          while (!COMPARE(*FIRST, *LOW)) {
            LOW++;
          }
          while (COMPARE(*FIRST, *--PIVOT)) {
          }
          if (LOW >= PIVOT) {
            break;
          }
          swap_entries(LOW, PIVOT);
          LOW++;
        }
      }
      FIRST = LOW;
    } else if (LOW - FIRST < LAST - LOW) {
      // the shorter part by a call, the longer one in the next round
      AiSort(FIRST, LOW, COMPARE);
      FIRST = LOW;
    } else {
      AiSort(LOW, LAST, COMPARE);
      LAST = LOW;
    }
  }
}
