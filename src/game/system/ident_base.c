#include "m2c/m2c_prelude.h"
#include "game/proto/ident_base.h"
#include "game/proto/debug_functions.h"
#include "game/proto/arena.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_lbl_80270AB8(const char **P) {
  P[0] = "#%4d:%08X %08X %s\012";
  P[1] = "\012";
  P[2] = "%2d ";
  P[3] = "\012\012";
  P[4] = "%d\214\302\202\314\216\257\225\312\216q\202\252\223o\230^\202\263\202\352\202\304\202\242\202\334\202\267\012";
  P[5] = "\216\257\225\312\216q\202\314\215\207\214v\203T\203C\203Y\202\315%dbyte\012";
  P[6] = "IdentBase\202\314\216g\227p\203\201\203\202\203\212\202\315%dbyte\012";
}

/* tu file IdentBasePrint */
#pragma push
#include "game/system/ident_base_table.h"

/* tu file IdentBasePrint */
#pragma push
#pragma opt_loop_invariants off

#pragma use_lmw_stmw on

#pragma force_active on
// prints the table, how many names it has and how much memory they take
void IdentBasePrint(void) {
  s32 BYTES = 0;
  HNode *NODE;
  s32 i;
  const char *LETTER;

  NODE = lbl_802B8000.NODES;
  for (i = 0; i < NAME_NODES; i++, NODE++) {
    if (NODE->NAME != NULL) {
      DebugPrint(("#%4d:%08X %08X %s\012"), i, NODE->VALUE, NODE->KEY, NODE->NAME);
      LETTER = NODE->NAME;
      while (*LETTER++ != 0) {
        BYTES++;
      }
    }
  }
  for (i = 0; i < NAME_LISTS; i++) {
    if (i % 18 == 0) {
      DebugPrint(("\012"));
    }
    DebugPrint(("%2d "), lbl_802B8000.COUNTS[i]);
  }
  DebugPrint(("\012\012"));
  // "%d names are registered", "the names together have %d bytes", "IdentBase uses %d bytes"
  DebugPrint(("%d\214\302\202\314\216\257\225\312\216q\202\252\223o\230^\202\263\202\352\202\304\202\242\202\334\202\267\012"), lbl_802B8000.SEARCH_FROM);
  DebugPrint(("\216\257\225\312\216q\202\314\215\207\214v\203T\203C\203Y\202\315%dbyte\012"), BYTES);
  DebugPrint(("IdentBase\202\314\216g\227p\203\201\203\202\203\212\202\315%dbyte\012"), 0x28FF0);
  DebugPrint(("\012"));
}
#pragma pop
#pragma pop

/* tu file IdentGetName */
#pragma push
#pragma force_active on
void *IdentGetName(s32 NUMBER) {
  return (void *)lbl_802B8000.NODES[NUMBER].NAME;
}
#pragma pop

/* tu file IdentRemove */
#pragma push
// the two hashes of a name
static inline void hash(const char *NAME, u32 *HASH_OUT, u32 *KEY_OUT) {
  u32 HASH = 0;
  u32 KEY = HASH;
  while (*NAME) {
    HASH = *NAME + HASH * 37;
    KEY = *NAME + KEY * 31;
    NAME++;
  }
  *HASH_OUT = HASH;
  *KEY_OUT = KEY;
}

#pragma force_active on
// takes a name out of the table
s32 IdentRemove(const char *NAME) {
  u32 KEY;
  u32 HASH;
  u32 LIST;
  HNode *NODE;
  HNode *BEFORE;
  hash(NAME, &HASH, &KEY);
  LIST = HASH % NAME_LISTS;
  for (NODE = lbl_802B8000.LISTS[LIST]; NODE != NULL; NODE = NODE->NEXT) {
    if (KEY == NODE->KEY) {
      lbl_802B8000.COUNTS[LIST]--;
      if (lbl_802B8000.LISTS[LIST] == NODE) {
        lbl_802B8000.LISTS[LIST] = NODE->NEXT;
        NODE->NAME = NULL;
        return 1;
      }
      for (BEFORE = lbl_802B8000.LISTS[LIST]; BEFORE->NEXT != NODE; BEFORE = BEFORE->NEXT) {
      }
      BEFORE->NEXT = NODE->NEXT;
      NODE->NAME = NULL;
      return 1;
    }
  }
  return 0;
}
#pragma pop

/* tu file IdentFind2 */
#pragma push
static inline void hash_name(const char *NAME, u32 *HASH_OUT, u32 *KEY_OUT) {
  u32 HASH = 0;
  u32 KEY = 0;
  while (*NAME != 0) {
    HASH = HASH * 37 + *NAME;
    KEY = KEY * 31 + *NAME;
    NAME++;
  }
  *HASH_OUT = HASH;
  *KEY_OUT = KEY;
}

#pragma force_active on
// the value of a name, 0 when it is not in the table. both functions are the same
void *IdentFind2(const char *NAME) {
  u32 HASH;
  u32 KEY;
  HNode *NODE;

  if (NAME == NULL) {
    return 0;
  }
  hash_name(NAME, &HASH, &KEY);
  for (NODE = lbl_802B8000.LISTS[HASH % NAME_LISTS]; NODE != NULL; NODE = NODE->NEXT) {
    if (KEY == NODE->KEY) {
      return (void *)NODE->VALUE;
    }
  }
  return 0;
}
#pragma pop

/* tu file IdentFind */
#pragma push
#pragma force_active on
void *IdentFind(const char *NAME) {
  u32 HASH;
  u32 KEY;
  HNode *NODE;

  if (NAME == NULL) {
    return 0;
  }
  hash_name(NAME, &HASH, &KEY);
  for (NODE = lbl_802B8000.LISTS[HASH % NAME_LISTS]; NODE != NULL; NODE = NODE->NEXT) {
    if (KEY == NODE->KEY) {
      return (void *)NODE->VALUE;
    }
  }
  return 0;
}
#pragma pop

/* tu file IdentAdd */
#pragma push
static inline u32 key_of(const char *NAME) {
  u32 KEY = 0;
  while (*NAME != 0) {
    KEY = *NAME++ + KEY * 31;
  }
  return KEY;
}

static inline HNode *new_node(const char *NAME, sptr VALUE) {
  HNode *NODE;
  do {
    NODE = &lbl_802B8000.NODES[lbl_802B8000.SEARCH_FROM++];
    lbl_802B8000.SEARCH_FROM %= NAME_NODES;
  } while (NODE->NAME != NULL);
  NODE->NEXT = NULL;
  NODE->KEY = key_of(NAME);
  NODE->NAME = NAME;
  NODE->VALUE = VALUE;
  return NODE;
}

#pragma force_active on
// puts a name into the table, at the end of its list. the table keeps the pointer, not a copy
void IdentAdd(const char *NAME, void *VALUE) {
  u32 HASH;
  u32 KEY;
  HNode *NODE;
  HNode *LAST;

  hash_name(NAME, &HASH, &KEY);
  NODE = lbl_802B8000.LISTS[HASH % NAME_LISTS];
  lbl_802B8000.COUNTS[HASH % NAME_LISTS]++;
  if (NODE == NULL) {
    lbl_802B8000.LISTS[HASH % NAME_LISTS] = new_node(NAME, (sptr)VALUE);
    return;
  }
  for (; NODE != NULL; NODE = NODE->NEXT) {
    LAST = NODE;
  }
  LAST->NEXT = new_node(NAME, (sptr)VALUE);
}
#pragma pop

/* tu file IdentHash */
#pragma push
#pragma force_active on
// the first hash alone, for the files in the second memory
u32 IdentHash(char *NAME) {
  unsigned int HASH = 0;
  while (*NAME != 0) {
    HASH = (s8)*NAME++ + HASH * 37u;
  }
  return HASH;
}
#pragma pop

/* tu file IdentInit */
#pragma push
#pragma use_lmw_stmw on

#pragma force_active on
// makes the empty table
void IdentInit(void) {
  int i;
  for (i = 0; i < NAME_LISTS; i++) {
    lbl_802B8000.LISTS[i] = 0;
    lbl_802B8000.COUNTS[i] = 0;
  }
  lbl_802B8000.SEARCH_FROM = 0;
  lbl_802B8000.NODES = (HNode *)ArenaAlloc(NAME_NODES * sizeof(HNode), "", 0);
  for (i = 0; i < NAME_NODES; i++) {
    lbl_802B8000.NODES[i].NEXT = NULL;
    lbl_802B8000.NODES[i].KEY = 0;
    lbl_802B8000.NODES[i].NAME = NULL;
    lbl_802B8000.NODES[i].VALUE = 0;
  }
}
#pragma pop
