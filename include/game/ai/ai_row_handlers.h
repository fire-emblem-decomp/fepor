#ifndef GAME_AI_ROW_HANDLERS_H
#define GAME_AI_ROW_HANDLERS_H

// dispatch table at 0x8027C2C0 (address-based name): 52 sorted entries of key and handler, searched by AiFindRowHandler.
// the dtk symbol also covers the following string pool
typedef struct Handler8027C2C0 {
  s32 key;
  void (*fn)(void *);
} Handler8027C2C0;

#define HANDLER_8027C2C0_COUNT 52

#ifdef __cplusplus
extern "C" {
#endif
extern Handler8027C2C0 lbl_8027C2C0[HANDLER_8027C2C0_COUNT];
#ifndef __MWERKS__
Handler8027C2C0 *AiFindRowHandler(Handler8027C2C0 *FIRST, Handler8027C2C0 *LAST, const s32 *TARGET);
#endif
#ifdef __cplusplus
}
#endif

#endif
