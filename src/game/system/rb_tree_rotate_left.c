#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"

#include "game/rbnode.h"

// turns the tree to the left at NODE, its right child takes its place
void RbTreeRotateLeft(RbNode *NODE, RbNode **ROOT) {
  RbNode *CHILD = NODE->r;

  if (*ROOT == NODE) {
    *ROOT = CHILD;
  }
  NODE->r = CHILD->l;
  if (CHILD->l != NULL) {
    rbSetParent(CHILD->l, NODE);
  }
  rbSetParent(CHILD, rbGetParent(NODE));
  if (NODE == rbGetParent(NODE)->l) {
    rbGetParent(NODE)->l = CHILD;
  } else {
    rbGetParent(NODE)->r = CHILD;
  }
  CHILD->l = NODE;
  rbSetParent(NODE, CHILD);
}
