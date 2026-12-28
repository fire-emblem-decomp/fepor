// the bytes of a card are the bytes the game writes, big-endian. a save routine that writes a field wider than a byte
// goes through these calls. mwcc keeps the raw copy of the native bytes, the host converts each word and halfword at the
// stream, so a card from either build loads in the other. tools/save_scan.py fails on a raw block call that copies a wider field
#ifndef GAME_SAVE_WIRE_H
#define GAME_SAVE_WIRE_H

#include "game/map/game_state.h"
#include "game/map/map_objects_list.h"
#include "game/save/stream_name.h"

#ifdef __MWERKS__
#define save_put_u32s(W, P, N) StreamPutBytes((void *)(W), 4 * (N), (void *)(P))
#define save_get_u32s(W, P, N) StreamGetBytes((void *)(W), 4 * (N), (void *)(P))
#define save_put_s16s(W, P, N) StreamPutBytes((void *)(W), 2 * (N), (void *)(P))
#define save_get_s16s(W, P, N) StreamGetBytes((void *)(W), 2 * (N), (void *)(P))
#define save_put_log(W, P, N) StreamPutBytes((void *)(W), sizeof(Glb8033A708Log) * (N), (void *)(P))
#define save_get_log(W, P, N) StreamGetBytes((void *)(W), sizeof(Glb8033A708Log) * (N), (void *)(P))
#define save_put_evlist(W, P) StreamPutBytes((void *)(W), sizeof(EvList80335B58), (void *)(P))
#define save_get_evlist(W, P) StreamGetBytes((void *)(W), sizeof(EvList80335B58), (void *)(P))
#else
#include "game/proto/save_functions.h"
#include "game/proto/stream_write.h"

static inline void save_put_u32s(void *W, const u32 *P, s32 N) {
  s32 I;
  for (I = 0; I < N; I++) {
    StreamPutU32((Stream8017C2A4 *)W, P[I]);
  }
}

static inline void save_get_u32s(void *W, u32 *P, s32 N) {
  s32 I;
  for (I = 0; I < N; I++) {
    P[I] = (u32)StreamGetU32((Stream8017C2A4 *)W);
  }
}

static inline void save_put_s16s(void *W, const s16 *P, s32 N) {
  s32 I;
  for (I = 0; I < N; I++) {
    StreamPutU16(W, (u16)P[I]);
  }
}

static inline void save_get_s16s(void *W, s16 *P, s32 N) {
  s32 I;
  for (I = 0; I < N; I++) {
    P[I] = (s16)StreamGetU16((Stream8017C2A4 *)W);
  }
}

// the event log records: chapter, kind, turn and the tick count
static inline void save_put_log(void *W, const Glb8033A708Log *P, s32 N) {
  s32 I;
  for (I = 0; I < N; I++) {
    StreamPutU8(W, P[I].CHAPTER);
    StreamPutU8(W, (u8)P[I].KIND);
    StreamPutU16(W, P[I].TURN);
    StreamPutU32((Stream8017C2A4 *)W, P[I].TIME);
  }
}

static inline void save_get_log(void *W, Glb8033A708Log *P, s32 N) {
  s32 I;
  for (I = 0; I < N; I++) {
    P[I].CHAPTER = StreamGetU8(W);
    P[I].KIND = (s8)StreamGetU8(W);
    P[I].TURN = (u16)StreamGetU16((Stream8017C2A4 *)W);
    P[I].TIME = (u32)StreamGetU32((Stream8017C2A4 *)W);
  }
}

// the map event list: the entries are bytes, the count is a word
static inline void save_put_evlist(void *W, const EvList80335B58 *P) {
  StreamPutBytes(W, sizeof(P->entries), (void *)P->entries);
  StreamPutU32((Stream8017C2A4 *)W, (u32)P->count);
}

static inline void save_get_evlist(void *W, EvList80335B58 *P) {
  StreamGetBytes(W, sizeof(P->entries), P->entries);
  P->count = StreamGetU32((Stream8017C2A4 *)W);
}
#endif

#endif
