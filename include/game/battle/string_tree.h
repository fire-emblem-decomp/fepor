#ifndef GAME_STRING_TREE_H
#define GAME_STRING_TREE_H

#include "game/rbnode.h"
#include "game/strraw.h"

typedef struct StrPair800D6218 {
  StrRaw KEY;
  StrRaw VALUE;
} StrPair800D6218;

typedef struct StrNode800D6218 {
  RbNode LINK;
  StrPair800D6218 PAIR;
} StrNode800D6218;

typedef struct StrTree800D6218 {
  u32 SIZE;
  RbNode HEAD;
#ifndef __MWERKS__
  RbNode *FIRST;
#endif
} StrTree800D6218;

#ifndef __MWERKS__
PORT_C_BEGIN
StrPair800D6218 *StrTreeGetEntry(StrTree800D6218 *TREE, const StrRaw *KEY);
void StrTreeDeleteNodes(RbNode *LINK);
void StrTreeInit(StrTree800D6218 *TREE);
void RbTreeBalance(RbNode *NODE, RbNode *ROOT);
void port_str_tree_destroy(StrTree800D6218 *TREE);
PORT_C_END

#endif

#endif
