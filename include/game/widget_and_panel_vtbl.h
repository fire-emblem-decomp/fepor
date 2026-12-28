#ifndef GAME_WIDGET_AND_PANEL_VTBL_H
#define GAME_WIDGET_AND_PANEL_VTBL_H

#ifdef __MWERKS__
PORT_C_BEGIN
extern u8 lbl_80297F98[];
extern u8 PICTURE_VTABLE[];
extern u8 lbl_80298040[];
PORT_C_END

#define VTABLE_ADDRESS8028EBB8(NAME) (NAME)
#else
#define VTABLE_ADDRESS8028EBB8(NAME) (&(NAME))

typedef void (*VTableSlot8028EBB8)(void);

typedef struct VTable8028EBB8_2 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028EBB8 METHODS[2];
} VTable8028EBB8_2;

typedef struct VTable8028EBB8_7 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028EBB8 METHODS[7];
} VTable8028EBB8_7;

typedef struct VTable8028EBB8_8 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028EBB8 METHODS[8];
} VTable8028EBB8_8;

typedef struct VTable8028EBB8_9 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028EBB8 METHODS[9];
} VTable8028EBB8_9;

typedef struct VTable8028EBB8_10 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028EBB8 METHODS[10];
} VTable8028EBB8_10;

typedef struct VTable8028EBB8_11 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028EBB8 METHODS[11];
} VTable8028EBB8_11;

typedef struct VTable8028EBB8_12 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028EBB8 METHODS[12];
} VTable8028EBB8_12;

typedef struct VTable8028EBB8_13 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028EBB8 METHODS[13];
} VTable8028EBB8_13;

typedef struct VTable8028EBB8_15 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028EBB8 METHODS[15];
} VTable8028EBB8_15;

typedef struct VTable8028EBB8_18 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028EBB8 METHODS[18];
} VTable8028EBB8_18;

typedef struct VTable8028EBB8_19 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028EBB8 METHODS[19];
} VTable8028EBB8_19;

typedef struct VTable8028EBB8_3 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028EBB8 METHODS[3];
} VTable8028EBB8_3;

typedef struct VTable8028EBB8_21 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028EBB8 METHODS[21];
} VTable8028EBB8_21;

PORT_C_BEGIN
#ifdef __MWERKS__
extern VTable8028EBB8_8 __vt__12Ctor8017B370;
#endif
#ifdef __MWERKS__
extern VTable8028EBB8_19 __vt__12Ctor8017B60C;
#endif
#ifdef __MWERKS__
extern VTable8028EBB8_15 __vt__12Ctor8017B830;
#endif
extern VTable8028EBB8_9 __vt__9V8029B9B8;
extern VTable8028EBB8_10 __vt__9V8029B9E4;
extern VTable8028EBB8_10 __vt__9V8029BA14;
extern VTable8028EBB8_15 __vt__9V802A0278;
extern VTable8028EBB8_11 __vt__9V802A0350;
extern VTable8028EBB8_9 __vt__12Menu801D05F0;
extern VTable8028EBB8_2 PREVIEW_WIN_VTABLE;
extern VTable8028EBB8_7 LAYER_VTABLE;
extern VTable8028EBB8_11 lbl_80297F98;
extern VTable8028EBB8_12 PICTURE_VTABLE;
extern VTable8028EBB8_2 lbl_80298A58;
extern VTable8028EBB8_13 lbl_8029A2B8;
extern VTable8028EBB8_12 lbl_802A08A0;
extern VTable8028EBB8_3 __vt__9V8028EBB8;
extern VTable8028EBB8_12 lbl_80298040;
extern VTable8028EBB8_21 lbl_802980F8;
extern VTable8028EBB8_19 lbl_80298260;
extern VTable8028EBB8_18 lbl_8029DBA8;
PORT_C_END

#endif

#endif
