#ifndef GAME_DESTRUCTOR_CHAIN_H
#define GAME_DESTRUCTOR_CHAIN_H

typedef struct DtorChain802BB9B8 {
  struct DtorChain802BB9B8 *NEXT;
  void (*DESTROY)(void *, int);
  void *OBJECT;
} DtorChain802BB9B8;

PORT_C_BEGIN
extern DtorChain802BB9B8 lbl_802BB9B8;
extern DtorChain802BB9B8 lbl_80335B38;
extern DtorChain802BB9B8 lbl_80335DDC;
PORT_C_END

#endif
