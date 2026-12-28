#ifndef GAME_WINDOW_AND_ITEM_VTBL_H
#define GAME_WINDOW_AND_ITEM_VTBL_H

#ifdef __MWERKS__
PORT_C_BEGIN
extern u8 lbl_80298078[];
extern u8 CAPTION_VTABLE[];
extern u8 DROP_BOX_VTABLE[];
PORT_C_END

#define VTABLE_ADDRESS_8028E1BC(NAME) (NAME)
#else
#define VTABLE_ADDRESS_8028E1BC(NAME) (&(NAME))

typedef void (*VTableSlot8028E1BC)(void);

typedef struct VTable8028E1BC_2 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028E1BC METHODS[2];
} VTable8028E1BC_2;

typedef struct VTable8028E1BC_3 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028E1BC METHODS[3];
} VTable8028E1BC_3;

typedef struct VTable8028E1BC_6 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028E1BC METHODS[6];
} VTable8028E1BC_6;

typedef struct VTable8028E1BC_8 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028E1BC METHODS[8];
} VTable8028E1BC_8;

typedef struct VTable8028E1BC_10 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028E1BC METHODS[10];
} VTable8028E1BC_10;

typedef struct VTable8028E1BC_11 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028E1BC METHODS[11];
} VTable8028E1BC_11;

typedef struct VTable8028E1BC_13 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028E1BC METHODS[13];
} VTable8028E1BC_13;

typedef struct VTable8028E1BC_17 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028E1BC METHODS[17];
} VTable8028E1BC_17;

typedef struct VTable8028E1BC_18 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028E1BC METHODS[18];
} VTable8028E1BC_18;

typedef struct VTable8028E1BC_19 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028E1BC METHODS[19];
} VTable8028E1BC_19;

typedef struct VTable8028E1BC_21 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028E1BC METHODS[21];
} VTable8028E1BC_21;

typedef struct VTable8028E1BC_23 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028E1BC METHODS[23];
} VTable8028E1BC_23;

typedef struct VTable8028E1BC_32 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028E1BC METHODS[32];
} VTable8028E1BC_32;

typedef struct VTable8028E1BC_39 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028E1BC METHODS[39];
} VTable8028E1BC_39;

typedef struct VTable8028E1BC_45 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028E1BC METHODS[45];
} VTable8028E1BC_45;

PORT_C_BEGIN
#ifdef __MWERKS__
extern VTable8028E1BC_19 __vt__12Ctor8016A5D8;
#endif
extern VTable8028E1BC_3 __vt__9V8028E1BC;
extern VTable8028E1BC_2 __vt__9V80298668;
extern VTable8028E1BC_2 __vt__9V80298678;
extern VTable8028E1BC_2 __vt__9V80298688;
extern VTable8028E1BC_13 __vt__9V8029B814;
extern VTable8028E1BC_45 __vt__9V8029BDD0;
extern VTable8028E1BC_11 __vt__9V8029C1E0;
extern VTable8028E1BC_8 __vt__9V8029C270;
extern VTable8028E1BC_10 __vt__9V802A02EC;
extern VTable8028E1BC_11 __vt__9V802A16C4;
extern VTable8028E1BC_19 lbl_80290F20;
extern VTable8028E1BC_19 lbl_80290F74;
extern VTable8028E1BC_19 lbl_8029101C;
extern VTable8028E1BC_19 lbl_80291070;
extern VTable8028E1BC_19 lbl_802910C4;
extern VTable8028E1BC_19 lbl_80291118;
extern VTable8028E1BC_19 lbl_8029116C;
extern VTable8028E1BC_17 lbl_80292D00;
extern VTable8028E1BC_32 lbl_80292D4C;
extern VTable8028E1BC_17 lbl_80292DD4;
extern VTable8028E1BC_17 lbl_80292E20;
extern VTable8028E1BC_17 lbl_80292E6C;
extern VTable8028E1BC_17 lbl_80292EB8;
extern VTable8028E1BC_17 lbl_80292F04;
extern VTable8028E1BC_17 lbl_80292F50;
extern VTable8028E1BC_17 lbl_80292F9C;
extern VTable8028E1BC_17 lbl_80292FE8;
extern VTable8028E1BC_21 CAPTION_VTABLE;
extern VTable8028E1BC_6 MODEL_VTABLE;
extern VTable8028E1BC_6 lbl_80298078;
extern VTable8028E1BC_18 lbl_802981B0;
extern VTable8028E1BC_2 ANIME_CONTROL_VTABLE;
extern VTable8028E1BC_2 lbl_80298A38;
extern VTable8028E1BC_2 lbl_80298A78;
extern VTable8028E1BC_2 TEXTURE_WIN_VTABLE;
extern VTable8028E1BC_21 DROP_BOX_VTABLE;
#ifdef __MWERKS__
extern VTable8028E1BC_19 lbl_8029BA7C;
#endif
extern VTable8028E1BC_23 lbl_8029BBF4;
extern VTable8028E1BC_45 lbl_8029BC58;
extern VTable8028E1BC_45 lbl_8029BD14;
extern VTable8028E1BC_23 lbl_8029BE8C;
extern VTable8028E1BC_23 lbl_8029BEF0;
extern VTable8028E1BC_18 lbl_8029BF54;
extern VTable8028E1BC_39 lbl_8029BFA4;
extern VTable8028E1BC_3 lbl_8029C848;
extern VTable8028E1BC_6 lbl_8029DDD0;
extern VTable8028E1BC_6 lbl_802A2550;
extern VTable8028E1BC_10 __vt__12Ctor801C1AC4;
extern VTable8028E1BC_8 __vt__9V8029C298;
extern VTable8028E1BC_11 __vt__9V8029F5E0;
extern VTable8028E1BC_18 lbl_8029C0EC;
PORT_C_END
#endif

#endif
