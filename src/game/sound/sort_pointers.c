#include "m2c/m2c_prelude.h"
#include "game/sound/sort_state.h"
#include "game/proto/sound_functions.h"
#pragma use_lmw_stmw on

// the sort keeps its state in globals: what is compared next from both ends, the first entry that is known to be greater than
// the pivot, and the last one
#define COMPARE SORT_COMPARE
#define LEFT lbl_80375AD4
#define RIGHT lbl_80375AD8
#define GREATER lbl_80375ADC
#define LAST lbl_80375AE0
#define SPARE lbl_80375AE4

#define SWAP(A, B) \
  { \
    SPARE = *(A); \
    *(A) = *(B); \
    *(B) = SPARE; \
  }

// from this many entries on the pivot comes from a sample
#define SAMPLE_FROM 40

// about the square root of N, by halving its number of binary digits
static inline u32 rough_root(u32 N) {
  u32 MASK;
  s32 STEP;
  s32 LEADING;
  u32 FOUND;
  s32 HALF;
  s32 DIGITS;

  MASK = -1;
  STEP = 32;
  LEADING = 63;
  while (MASK != 0) {
    HALF = STEP >> 1;
    FOUND = MASK & N;
    MASK &= MASK << (HALF ? HALF : 1);
    if (FOUND != 0) {
      LEADING -= STEP;
    }
    if (FOUND == 0) {
      MASK >>= STEP;
    }
    STEP = HALF;
  }
  DIGITS = (u32)LEADING > 32 ? 0 : 32 - LEADING;
  return (DIGITS & 1) ? 1 << (DIGITS >> 1) : N >> (DIGITS >> 1);
}

// a quick sort of pointers. the pivot is the middle one of three entries, or of about sqrt(COUNT) for a long list
void SortPointers(u8 **ENTRIES, u32 COUNT) {
  u8 **END;
  u8 **PIVOT;
  u8 **FIRST;
  u8 **SAMPLE_PIVOT;
  u32 STRIDE;
  s32 ORDER;
  u32 SAMPLES;

  do {
    LAST = END = &ENTRIES[COUNT - 1];
    if (COUNT == 2) {
      if (COMPARE(*ENTRIES, *END) > 0) {
        SWAP(ENTRIES, LAST)
      }
      return;
    }
    if (COUNT == 4) {
      LEFT = ENTRIES;
      PIVOT = END;
      GREATER = END;
      RIGHT = END - 1;
      goto partition;
    }
    if (COUNT < SAMPLE_FROM) {
      // the first, the middle and the last one in order
      PIVOT = &ENTRIES[COUNT / 2];
      if (COMPARE(*ENTRIES, *END) > 0) {
        if (COMPARE(*ENTRIES, *PIVOT) < 0) {
          SPARE = *LAST;
          *LAST = *PIVOT;
          *PIVOT = *ENTRIES;
          *ENTRIES = SPARE;
        } else if (COMPARE(*PIVOT, *LAST) < 0) {
          SPARE = *ENTRIES;
          *ENTRIES = *PIVOT;
          *PIVOT = *LAST;
          *LAST = SPARE;
        } else {
          SWAP(ENTRIES, LAST)
        }
      } else if (COMPARE(*ENTRIES, *PIVOT) > 0) {
        SWAP(ENTRIES, PIVOT)
      } else if (COMPARE(*PIVOT, *LAST) > 0) {
        SWAP(PIVOT, LAST)
      }
      if (COUNT == 3) {
        return;
      }
      LEFT = ENTRIES + 1;
      GREATER = LAST;
      RIGHT = LAST - 1;
      goto partition;
    }
    // every STRIDE-th entry is a sample. they are parted again and again until their middle one is in its place
    SAMPLES = rough_root(COUNT);
    COUNT = COUNT / SAMPLES;
    STRIDE = COUNT;
    FIRST = ENTRIES;
    PIVOT = ENTRIES + ((s32)SAMPLES / 2) * COUNT;
    LAST = ENTRIES + (SAMPLES - 1) * COUNT;
    do {
      LEFT = FIRST;
      GREATER = LAST;
      RIGHT = LAST;
      SAMPLE_PIVOT = FIRST + COUNT * ((u32)((LAST - FIRST) / 2) / COUNT);
      for (;;) {
        while (RIGHT >= LEFT) {
          ORDER = COMPARE(*RIGHT, *SAMPLE_PIVOT);
          if (ORDER > 0) {
            GREATER = RIGHT;
          } else if (ORDER < 0) {
            goto sample_from_left;
          }
          RIGHT -= STRIDE;
        }
        goto samples_parted;
      sample_from_left:
        while (LEFT < RIGHT) {
          ORDER = COMPARE(*LEFT, *SAMPLE_PIVOT);
          if (ORDER >= 0) {
            SWAP(LEFT, RIGHT)
            if (ORDER > 0) {
              GREATER = RIGHT;
            }
            if (!(ORDER > 0)) {
              SAMPLE_PIVOT = RIGHT;
            }
            LEFT += STRIDE;
            RIGHT -= STRIDE;
            goto next_samples;
          }
          LEFT += STRIDE;
        }
        goto samples_parted;
      next_samples:;
      }
    samples_parted:
      if (GREATER < SAMPLE_PIVOT) {
        SWAP(GREATER, SAMPLE_PIVOT)
        GREATER += STRIDE;
      }
      if (GREATER <= PIVOT) {
        FIRST = GREATER;
      } else if (RIGHT >= PIVOT) {
        LAST = RIGHT;
      } else {
        break;
      }
    } while (FIRST < LAST);
    LEFT = ENTRIES;
    LAST = END;
    GREATER = END;
    RIGHT = END;
  partition:
    for (;;) {
      while (RIGHT >= LEFT) {
        ORDER = COMPARE(*RIGHT, *PIVOT);
        if (ORDER > 0) {
          GREATER = RIGHT;
        } else if (ORDER < 0) {
          goto from_left;
        }
        RIGHT--;
      }
      goto parted;
    from_left:
      while (LEFT < RIGHT) {
        ORDER = COMPARE(*LEFT, *PIVOT);
        if (ORDER >= 0) {
          SWAP(LEFT, RIGHT)
          if (ORDER > 0) {
            GREATER = RIGHT;
          }
          if (!(ORDER > 0)) {
            PIVOT = RIGHT;
          }
          LEFT++;
          RIGHT--;
          goto next;
        }
        LEFT++;
      }
      goto parted;
    next:;
    }
  parted:
    if (GREATER < PIVOT) {
      SPARE = *GREATER;
      *GREATER++ = *PIVOT;
      *PIVOT = SPARE;
    }
    // the shorter part goes through a call, the longer one through the loop
    if (RIGHT - ENTRIES < LAST - GREATER) {
      FIRST = RIGHT;
      RIGHT = ENTRIES;
      ENTRIES = GREATER;
      LEFT = FIRST;
    } else {
      LEFT = LAST;
      LAST = RIGHT;
      RIGHT = GREATER;
    }
    COUNT = LAST - ENTRIES + 1;
    if (LEFT > RIGHT) {
      SortPointers(RIGHT, LEFT - RIGHT + 1);
    }
  } while (COUNT > 1);
}
