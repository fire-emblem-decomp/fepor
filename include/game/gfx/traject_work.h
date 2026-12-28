#ifndef GAME_TRAJECT_WORK_H
#define GAME_TRAJECT_WORK_H

#include "game/gfx/traject_evaluate_work.h"
#include "game/gxcolor.h"

struct GNode;
typedef struct TrajectPoint {
  Vec POSITIONS[3];
  GXColor COLOR;
} TrajectPoint;
PORT_LAYOUT(TrajectPointLayout, sizeof(TrajectPoint) == 0x28)

typedef struct TrajectWork {
  TrajectEvaluateProc *EVALUATOR;
  struct GNode *MODEL;
  GXColor COLOR;
  GXColor START_COLOR;
  TrajectPoint *CONTROL;
  TrajectPoint *OUTPUT;
  u16 HEAD;
  u16 SAMPLES;
  u16 COUNT;
  u16 CAPACITY;
  u8 PAD50;
  u8 SUBDIV;
  u8 PAD52;
  u8 FADE_TICKS;
  u16 FLAGS;
  char FROM[8];
  char TO[8];
} TrajectWork;

PROC_VIEW(TrajectProc, TrajectWork)
PORT_LAYOUT(TrajectWorkLayout,
  PORT_OFFSET(TrajectProc, W.EVALUATOR) == 0x30 &&
  PORT_OFFSET(TrajectProc, W.MODEL) == 0x34 &&
  PORT_OFFSET(TrajectProc, W.COLOR) == 0x38 &&
  PORT_OFFSET(TrajectProc, W.START_COLOR) == 0x3c &&
  PORT_OFFSET(TrajectProc, W.CONTROL) == 0x40 &&
  PORT_OFFSET(TrajectProc, W.OUTPUT) == 0x44 &&
  PORT_OFFSET(TrajectProc, W.HEAD) == 0x48 &&
  PORT_OFFSET(TrajectProc, W.SAMPLES) == 0x4a &&
  PORT_OFFSET(TrajectProc, W.COUNT) == 0x4c &&
  PORT_OFFSET(TrajectProc, W.CAPACITY) == 0x4e &&
  PORT_OFFSET(TrajectProc, W.SUBDIV) == 0x51 &&
  PORT_OFFSET(TrajectProc, W.FADE_TICKS) == 0x53 &&
  PORT_OFFSET(TrajectProc, W.FLAGS) == 0x54 &&
  PORT_OFFSET(TrajectProc, W.FROM) == 0x56 &&
  PORT_OFFSET(TrajectProc, W.TO) == 0x5e)

#endif
