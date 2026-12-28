// the head of the dolphin ARQRequest as the stream code sees it: the next pointer, then the owner word that
// the stream passes to ARQPostRequest (its stream pointer). the real struct is 0x20 bytes
#ifndef GAME_ARQ_REQ_H
#define GAME_ARQ_REQ_H
typedef struct ARQReq {
  u8 pad[4];
  u32 owner;
} ARQReq;
#endif
