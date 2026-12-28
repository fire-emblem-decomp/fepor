#ifndef GAME_GLOBAL_DESTRUCTORS_H
#define GAME_GLOBAL_DESTRUCTORS_H

typedef struct GlobalObjectRegistration802B9314 {
  struct GlobalObjectRegistration802B9314 *NEXT;
  void (*DESTRUCTOR)(void *, s32);
  void *OBJECT;
} GlobalObjectRegistration802B9314;

PORT_C_BEGIN
extern GlobalObjectRegistration802B9314 lbl_802B9314;
extern GlobalObjectRegistration802B9314 lbl_8031CA88;
PORT_C_END
#endif
