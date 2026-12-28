#ifndef GAME_VISITOR_AND_PREVIEW_VTBL_H
#define GAME_VISITOR_AND_PREVIEW_VTBL_H

#ifdef __MWERKS__
PORT_C_BEGIN
extern u8 __vt__9V8028ED40[];
extern u8 lbl_80298008[];
extern u8 lbl_8029B7D8[];
PORT_C_END

#define VTABLE_ADDRESS_8028EBE0(NAME) (NAME)
PORT_C_BEGIN
extern u8 lbl_8029C660[];
extern u8 lbl_8029C7C4[];
extern u8 lbl_8029C834[];
extern u8 lbl_8029C85C[];
extern u8 __vt__11Win801D2650[];
PORT_C_END
#else
#define VTABLE_ADDRESS_8028EBE0(NAME) (&(NAME))

typedef void (*VTableSlot8028EBE0)(void);

typedef struct VTable8028EBE0_2 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028EBE0 METHODS[2];
} VTable8028EBE0_2;

typedef struct VTable8028EBE0_3 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028EBE0 METHODS[3];
} VTable8028EBE0_3;

typedef struct VTable8028EBE0_9 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028EBE0 METHODS[9];
} VTable8028EBE0_9;

typedef struct VTable8028EBE0_11 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028EBE0 METHODS[11];
} VTable8028EBE0_11;

typedef struct VTable8028EBE0_12 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028EBE0 METHODS[12];
} VTable8028EBE0_12;

typedef struct VTable8028EBE0_13 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028EBE0 METHODS[13];
} VTable8028EBE0_13;

typedef struct VTable8028EBE0_15 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028EBE0 METHODS[15];
} VTable8028EBE0_15;

typedef struct VTable8028EBE0_17 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028EBE0 METHODS[17];
} VTable8028EBE0_17;

typedef struct VTable8028EBE0_19 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028EBE0 METHODS[19];
} VTable8028EBE0_19;

typedef struct VTable8028EBE0_21 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028EBE0 METHODS[21];
} VTable8028EBE0_21;

typedef struct VTable8028EBE0_26 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028EBE0 METHODS[26];
} VTable8028EBE0_26;

typedef struct VTable8028EBE0_33 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028EBE0 METHODS[33];
} VTable8028EBE0_33;

typedef struct VTable8028EBE0_39 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028EBE0 METHODS[39];
} VTable8028EBE0_39;

typedef struct VTable8028EBE0_8 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028EBE0 METHODS[8];
} VTable8028EBE0_8;

typedef struct VTable8028EBE0_10 {
  void *TYPE_INFO;
  sptr OFFSET;
  VTableSlot8028EBE0 METHODS[10];
} VTable8028EBE0_10;
PORT_C_BEGIN
#ifdef __MWERKS__
extern VTable8028EBE0_15 __vt__12Ctor80195C0C;
#endif
extern VTable8028EBE0_11 __vt__12Ctor801D6884;
extern VTable8028EBE0_2 __vt__9V8028ED40;
extern VTable8028EBE0_9 __vt__9V8029BA44;
extern VTable8028EBE0_12 __vt__9V802A0384;
extern VTable8028EBE0_2 lbl_8028EBE0;
extern VTable8028EBE0_33 lbl_80290688;
extern VTable8028EBE0_19 lbl_80290714;
extern VTable8028EBE0_19 lbl_80290768;
extern VTable8028EBE0_19 lbl_802907BC;
extern VTable8028EBE0_17 lbl_80296518;
extern VTable8028EBE0_19 lbl_80296568;
extern VTable8028EBE0_17 lbl_802965BC;
extern VTable8028EBE0_2 ANIME_WIN_VTABLE;
extern VTable8028EBE0_21 LIST_BOX_VTABLE;
extern VTable8028EBE0_12 lbl_80298008;
extern VTable8028EBE0_19 ACTOR_WIDGET_VTABLE;
extern VTable8028EBE0_2 BATTLE_WIN_VTABLE;
extern VTable8028EBE0_2 lbl_80298A68;
extern VTable8028EBE0_2 WEAPON_WIN_VTABLE;
extern VTable8028EBE0_2 SCENERY_WIN_VTABLE;
extern VTable8028EBE0_13 lbl_8029B7D8;
extern VTable8028EBE0_39 lbl_8029C048;
extern VTable8028EBE0_3 lbl_8029C660;
extern VTable8028EBE0_26 lbl_8029C7C4;
extern VTable8028EBE0_3 lbl_8029C834;
extern VTable8028EBE0_2 lbl_8029C85C;
extern VTable8028EBE0_2 lbl_802A2540;
extern VTable8028EBE0_11 __vt__11Win801D2650;
extern VTable8028EBE0_39 __vt__9V8029C13C;
extern VTable8028EBE0_9 __vt__9V8029DD20;
extern VTable8028EBE0_9 __vt__9V8029DD4C;
extern VTable8028EBE0_8 __vt__9V8029DDA4;
extern VTable8028EBE0_10 __vt__9V802A02BC;
extern VTable8028EBE0_9 lbl_8029DD78;
PORT_C_END
#endif

#endif
