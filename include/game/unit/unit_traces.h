#ifndef GAME_UNIT_TRACES_H
#define GAME_UNIT_TRACES_H

// the traces units leave on the map: footprints for 180 ticks, and rings on water for 60
typedef enum TraceKind {
  TRACE_FOOT,
  TRACE_RING
} TraceKind;

typedef struct TraceData {
  u8 KIND;
  u8 AGE;
  // degrees
  s16 ANGLE;
  f32 X;
  f32 Y;
} TraceData;

typedef struct PoolNode8037556C {
  struct PoolNode8037556C *next;
  struct PoolNode8037556C *prev;
  TraceData DATA;
} PoolNode8037556C;
typedef struct {
  PoolNode8037556C *NODES;
  PoolNode8037556C **SLOTS;
  PoolNode8037556C **free;
  PoolNode8037556C *head;
  PoolNode8037556C *tail;
  s32 count;
  s32 SIZE;
} Pool8037556C;

PORT_C_BEGIN
extern Pool8037556C *lbl_8037556C;
PORT_C_END

#endif
