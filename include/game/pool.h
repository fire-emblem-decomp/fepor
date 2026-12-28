// object pools of the effect system: arr is the storage, ptrs and free the pointer lists, count the live entries.
// each file defines its own Elem and Part as tagged structs (the two files see different parts of them)
#ifndef GAME_POOL_H
#define GAME_POOL_H
struct Elem;
struct Part;

typedef struct ElemPool {
  struct Elem *arr;
  struct Elem **ptrs;
  struct Elem **free;
  s32 fC;
  s32 f10;
  s32 f14;
  s32 count;
} ElemPool;

typedef struct PartPool {
  struct Part *arr;
  struct Part **ptrs;
  struct Part **free;
  struct Part *head;
  struct Part *tail;
  s32 count;
  s32 capacity;
} PartPool;
#endif
