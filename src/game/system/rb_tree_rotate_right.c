#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"

#include "game/rbnode.h"

// turns the tree to the right at NODE, its left child takes its place
void RbTreeRotateRight(RbNode *NODE, RbNode **ROOT) {
  RbNode *CHILD = NODE->l;

  if (*ROOT == NODE) {
    *ROOT = CHILD;
  }
  NODE->l = CHILD->r;
  if (CHILD->r != NULL) {
    rbSetParent(CHILD->r, NODE);
  }
  rbSetParent(CHILD, rbGetParent(NODE));
  if (NODE == rbGetParent(NODE)->l) {
    rbGetParent(NODE)->l = CHILD;
  } else {
    rbGetParent(NODE)->r = CHILD;
  }
  CHILD->r = NODE;
  rbSetParent(NODE, CHILD);
}
