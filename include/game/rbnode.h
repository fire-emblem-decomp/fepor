// a node of a red-black tree, the msl map and set. pc is the parent with the colour of the node in bit 0, 1 is red
#ifndef GAME_RBNODE_H
#define GAME_RBNODE_H
typedef struct RbNode {
  struct RbNode *l;
  struct RbNode *r;
  uptr pc;
#ifdef __cplusplus
  RbNode *parent() const { return (RbNode *)(pc & ~1); }
  bool isRed() const { return (pc & 1) == 1; }
  void setRed() { pc |= 1; }
  void setBlack() { pc &= ~1; }
#endif
} RbNode;

static inline RbNode *rbGetParent(RbNode *n) {
  return (RbNode *)(n->pc & ~1);
}

static inline void rbSetParent(RbNode *n, RbNode *p) {
  n->pc = (uptr)p | (n->pc & 1);
}
#endif
