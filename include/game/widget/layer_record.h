// the layer widget LayerCreateFromConfig constructs (the functions that take it are in layer_functions.h). every other widget lies in one: it is
// drawn in the order of INDEX, moves with SIZE and WAVE and fades with OPACITY
#ifndef GAME_LAYER_RECORD_H
#define GAME_LAYER_RECORD_H

#include "game/widget/widget_record.h"

#if !defined(__MWERKS__) && defined(__cplusplus)
PORT_CPP_BEGIN
struct Layer800DC908 : Widget800DFFEC {
  Layer800DC908(ResIface *SOURCE, Rec800C9A50 *CONFIG, s32 INDEX);
  Layer800DC908(ResIface *SOURCE, const StrRaw &LABEL, s32 INDEX);
  virtual void v0();
  virtual void v6();
#else
typedef struct Layer800DC908 {
  Widget800DFFEC BASE;
#endif
  u8 PAD44[4];
  s32 INDEX;
  f32 AMPLITUDE;        // a shake from side to side, a sine that dies away
  f32 PHASE_DELTA;
  f32 AMPLITUDE_DELTA;
  f32 PHASE;
  s32 TIMER;            // what is left of it
  s32 SIZE[2];          // the "pos" of the layer
  f32 WAVE;             // where the shake is now
  f32 OPACITY;
  f32 OPACITY_DELTA;
  s32 OPACITY_TIMER;    // ticks before a fade begins, 1 while it runs, 0 without one
#if !defined(__MWERKS__) && defined(__cplusplus)
};
PORT_CPP_END
#else
} Layer800DC908;
#endif

#ifdef __MWERKS__
PORT_C_BEGIN
extern u8 LAYER_VTABLE[];
PORT_C_END
PORT_LAYOUT(Layer800DC908MemberOffsets,
  PORT_OFFSET(Layer800DC908, INDEX) == 0x48 &&
  PORT_OFFSET(Layer800DC908, AMPLITUDE) == 0x4c &&
  PORT_OFFSET(Layer800DC908, PHASE_DELTA) == 0x50 &&
  PORT_OFFSET(Layer800DC908, AMPLITUDE_DELTA) == 0x54 &&
  PORT_OFFSET(Layer800DC908, PHASE) == 0x58 &&
  PORT_OFFSET(Layer800DC908, TIMER) == 0x5c)
#endif

#endif
