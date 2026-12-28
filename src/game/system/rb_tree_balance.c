#include "m2c/m2c_prelude.h"
#pragma opt_propagation off
#pragma cplusplus on
#include "game/rbnode.h"
#include "game/proto/system_functions.h"

extern "C" {

// balances the tree again after NODE went in as a leaf: no red node may have a red child, so a red parent passes its colour up while
// its sibling is red too, and otherwise a turn or two ends it
void RbTreeBalance(RbNode *NODE, RbNode *ROOT) {
  NODE->setRed();
  while (NODE != ROOT && NODE->parent()->isRed()) {
    if (NODE->parent() == NODE->parent()->parent()->l) {
      RbNode *UNCLE = NODE->parent()->parent()->r;
      if (UNCLE != NULL && UNCLE->isRed()) {
        NODE->parent()->setBlack();
        UNCLE->setBlack();
        NODE = NODE->parent()->parent();
        NODE->setRed();
      } else {
        if (NODE == NODE->parent()->r) {
          NODE = NODE->parent();
          RbTreeRotateLeft(NODE, &ROOT);
        }
        NODE->parent()->setBlack();
        NODE->parent()->parent()->setRed();
        RbTreeRotateRight(NODE->parent()->parent(), &ROOT);
      }
    } else {
      RbNode *UNCLE = NODE->parent()->parent()->l;
      if (UNCLE != NULL && UNCLE->isRed()) {
        NODE->parent()->setBlack();
        UNCLE->setBlack();
        NODE = NODE->parent()->parent();
        NODE->setRed();
      } else {
        if (NODE == NODE->parent()->l) {
          NODE = NODE->parent();
          RbTreeRotateRight(NODE, &ROOT);
        }
        NODE->parent()->setBlack();
        NODE->parent()->parent()->setRed();
        RbTreeRotateLeft(NODE->parent()->parent(), &ROOT);
      }
    }
  }
  ROOT->setBlack();
}

}
