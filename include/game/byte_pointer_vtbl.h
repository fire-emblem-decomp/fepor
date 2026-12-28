#ifndef GAME_BYTE_POINTER_VTBL_H
#define GAME_BYTE_POINTER_VTBL_H

#include "m2c/m2c_prelude.h"

#ifdef __MWERKS__
PORT_C_BEGIN
extern u8 SCENE_WIDGET_VTABLE[];
extern u8 WIDGET_VTABLE[];
extern u8 lbl_802984A8[];
extern u8 lbl_80298098[];
extern u8 lbl_802A01A0[];
PORT_C_END

#define STATIC_VTABLE(NAME) (NAME)
#else

#define STATIC_VTABLE(NAME) ((u8 *)&(NAME))

typedef void (*StaticVtableMethod8028E1D0)(void);

typedef struct StaticVtable8028E1D0_1 {
  void *TYPE_INFO;
  sptr ADJUSTMENT;
  StaticVtableMethod8028E1D0 METHODS[1];
} StaticVtable8028E1D0_1;

typedef struct StaticVtable8028E1D0_2 {
  void *TYPE_INFO;
  sptr ADJUSTMENT;
  StaticVtableMethod8028E1D0 METHODS[2];
} StaticVtable8028E1D0_2;

typedef struct StaticVtable8028E1D0_4 {
  void *TYPE_INFO;
  sptr ADJUSTMENT;
  StaticVtableMethod8028E1D0 METHODS[4];
} StaticVtable8028E1D0_4;

typedef struct StaticVtable8028E1D0_6 {
  void *TYPE_INFO;
  sptr ADJUSTMENT;
  StaticVtableMethod8028E1D0 METHODS[6];
} StaticVtable8028E1D0_6;

typedef struct StaticVtable8028E1D0_8 {
  void *TYPE_INFO;
  sptr ADJUSTMENT;
  StaticVtableMethod8028E1D0 METHODS[8];
} StaticVtable8028E1D0_8;

typedef struct StaticVtable8028E1D0_10 {
  void *TYPE_INFO;
  sptr ADJUSTMENT;
  StaticVtableMethod8028E1D0 METHODS[10];
} StaticVtable8028E1D0_10;

typedef struct StaticVtable8028E1D0_11 {
  void *TYPE_INFO;
  sptr ADJUSTMENT;
  StaticVtableMethod8028E1D0 METHODS[11];
} StaticVtable8028E1D0_11;

typedef struct StaticVtable8028E1D0_18 {
  void *TYPE_INFO;
  sptr ADJUSTMENT;
  StaticVtableMethod8028E1D0 METHODS[18];
} StaticVtable8028E1D0_18;

typedef struct StaticVtable8028E1D0_19 {
  void *TYPE_INFO;
  sptr ADJUSTMENT;
  StaticVtableMethod8028E1D0 METHODS[19];
} StaticVtable8028E1D0_19;

typedef struct StaticVtable8028E1D0_20 {
  void *TYPE_INFO;
  sptr ADJUSTMENT;
  StaticVtableMethod8028E1D0 METHODS[20];
} StaticVtable8028E1D0_20;

typedef struct StaticVtable8028E1D0_21 {
  void *TYPE_INFO;
  sptr ADJUSTMENT;
  StaticVtableMethod8028E1D0 METHODS[21];
} StaticVtable8028E1D0_21;

typedef struct StaticVtable8028E1D0_22 {
  void *TYPE_INFO;
  sptr ADJUSTMENT;
  StaticVtableMethod8028E1D0 METHODS[22];
} StaticVtable8028E1D0_22;

typedef struct StaticVtable8028E1D0_33 {
  void *TYPE_INFO;
  sptr ADJUSTMENT;
  StaticVtableMethod8028E1D0 METHODS[33];
} StaticVtable8028E1D0_33;

PORT_C_BEGIN
extern StaticVtable8028E1D0_11 __vt__9V8029B8E8;
#ifdef __MWERKS__
extern StaticVtable8028E1D0_19 lbl_8029BAD0;
#endif
extern StaticVtable8028E1D0_4 __vt__9V8028E1D0;
#ifdef __MWERKS__
extern StaticVtable8028E1D0_10 __vt__9V8029B91C;
#endif
extern StaticVtable8028E1D0_8 __vt__9V8029B990;
extern StaticVtable8028E1D0_11 __vt__9V802A031C;
extern StaticVtable8028E1D0_8 __vt__9V802A25C0;
extern StaticVtable8028E1D0_2 TOOL_WIN_VTABLE;
extern StaticVtable8028E1D0_18 SCENE_WIDGET_VTABLE;
extern StaticVtable8028E1D0_6 WIDGET_VTABLE;
extern StaticVtable8028E1D0_22 lbl_80298098;
extern StaticVtable8028E1D0_22 lbl_80298200;
extern StaticVtable8028E1D0_22 lbl_802984A8;
extern StaticVtable8028E1D0_2 lbl_80298A48;
#ifdef __MWERKS__
extern StaticVtable8028E1D0_10 lbl_8029C218;
#endif
extern StaticVtable8028E1D0_2 lbl_8029DB98;
extern StaticVtable8028E1D0_18 lbl_8029DDF0;
extern void **lbl_8029F888[6];
extern StaticVtable8028E1D0_33 lbl_8029F8E0;
extern StaticVtable8028E1D0_20 lbl_8029F96C;
extern StaticVtable8028E1D0_20 lbl_8029F9C4;
extern StaticVtable8028E1D0_20 lbl_8029FA1C;
extern StaticVtable8028E1D0_20 lbl_8029FA74;
extern StaticVtable8028E1D0_21 lbl_8029FACC;
extern StaticVtable8028E1D0_2 lbl_802A01A0;
extern StaticVtable8028E1D0_1 lbl_802A1FA0;
extern StaticVtable8028E1D0_18 lbl_802A1FAC;
extern StaticVtable8028E1D0_19 lbl_802A1FFC;
PORT_C_END
#endif

#endif
