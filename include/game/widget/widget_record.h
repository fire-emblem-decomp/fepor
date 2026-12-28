// the ui widget base that WidgetCreateFromConfig constructs (address-based name). every widget class (the layer, window,
// caption and button kinds the factory in layout.c names) starts with these 0x44 bytes and lays its own
// fields after them, the vtable pointer at 0x40 is rewritten by each class constructor
#ifndef GAME_WIDGET_RECORD_H
#define GAME_WIDGET_RECORD_H
#include "game/strraw.h"

#ifdef __MWERKS__
#ifdef __cplusplus
struct ResIface;
#endif

// the members of the base, one list for the struct and for the flattened views of the records built on it. the two
// mode dependent types are arguments: c mode has no ResIface (a c tag would clash with the c++ class) and no bool
#define WIDGET800DFFEC_MEMBERS(RES_T, SHOW_T) \
  RES_T RES;                 /* 0x00 resource source, slot 2 looks the layer up */ \
  StrRaw CLASS;              /* 0x04 "class" key of the layout entry */ \
  StrRaw NAME;               /* 0x10 "name" key */ \
  StrRaw LAYERNAME;          /* 0x1C "layer" key, "default" when empty */ \
  s32 LAYER;                 /* 0x28 result of LayerGetIndex on LAYERRES, -1 until set */ \
  SHOW_T SHOW;               /* 0x2C "show" key */ \
  u8 PAD2D[3]; \
  s32 F30;                   /* 0x30 cleared by the constructor */ \
  s32 F34;                   /* 0x34 cleared by the constructor */ \
  void *LAYERRES;            /* 0x38 layer resource found through RES */ \
  u8 F3C;                    /* 0x3C set to 1 by the constructor, LayoutSetShakes writes it */ \
  u8 PAD3D[3]; \
  void *VT;                  /* 0x40 */
// the c mode list, what the flattened views of the records name
#define WIDGET800DFFEC_OWN WIDGET800DFFEC_MEMBERS(void *, u8)

typedef struct Widget800DFFEC {
#ifdef __cplusplus
  WIDGET800DFFEC_MEMBERS(struct ResIface *, bool)
#else
  WIDGET800DFFEC_OWN
#endif
} Widget800DFFEC;

PORT_LAYOUT(Widget800DFFECSizeCheck, sizeof(Widget800DFFEC) == 0x44)
#else
struct ResIface;
struct Rec800C9A50;

#define PORT_WIDGET_MEMBERS \
  struct ResIface *RES; \
  StrRaw CLASS; \
  StrRaw NAME; \
  StrRaw LAYERNAME; \
  s32 LAYER; \
  u8 SHOW; \
  u8 F3D; \
  u8 PAD2E[2]; \
  s32 F30; \
  s32 F34; \
  void *LAYERRES; \
  u8 F3C; \
  u8 PAD3D[sizeof(void *) - 1];

#ifdef __cplusplus
PORT_CPP_BEGIN
struct Widget800DFFEC {
  Widget800DFFEC(ResIface *SOURCE, Rec800C9A50 *CONFIG);
  Widget800DFFEC(ResIface *SOURCE, const StrRaw &KIND, const StrRaw &LABEL, const StrRaw &LAYER_LABEL);
  virtual void v0();  // update, one tick
  virtual void v1();  // puts what it shows in place, after all updates
  virtual void v2();  // once more after the draw
  virtual void v3(void *CONTEXT);  // draws
  virtual ~Widget800DFFEC();
  virtual void v5(void *CONTEXT);  // draws when it and its layer are shown

  static void *operator new(PORT_SIZE_T SIZE) throw();
  static void operator delete(void *OBJECT) throw();

  PORT_WIDGET_MEMBERS

private:
  void find_layer();
};
PORT_CPP_END

typedef struct {
  const void *VPTR;
  PORT_WIDGET_MEMBERS
} Widget800DFFECView;

PORT_DISC_CHECK(sizeof(Widget800DFFEC) == sizeof(Widget800DFFECView))
#define PORT_WIDGET_CHECK(MEMBER) \
  PORT_DISC_CHECK(PORT_OFFSET(Widget800DFFEC, MEMBER) == PORT_OFFSET(Widget800DFFECView, MEMBER))
PORT_WIDGET_CHECK(RES)
PORT_WIDGET_CHECK(CLASS)
PORT_WIDGET_CHECK(NAME)
PORT_WIDGET_CHECK(LAYERNAME)
PORT_WIDGET_CHECK(LAYER)
PORT_WIDGET_CHECK(SHOW)
PORT_WIDGET_CHECK(F3D)
PORT_WIDGET_CHECK(PAD2E)
PORT_WIDGET_CHECK(F30)
PORT_WIDGET_CHECK(F34)
PORT_WIDGET_CHECK(LAYERRES)
PORT_WIDGET_CHECK(F3C)
PORT_WIDGET_CHECK(PAD3D)
#undef PORT_WIDGET_CHECK
#else
#define WIDGET800DFFEC_OWN const void *VPTR; PORT_WIDGET_MEMBERS
typedef struct Widget800DFFEC {
  WIDGET800DFFEC_OWN
} Widget800DFFEC;
#endif
#endif
#ifdef __MWERKS__
PORT_LAYOUT(Widget800DFFECMemberOffsets,
  PORT_OFFSET(Widget800DFFEC, RES) == 0x0 &&
  PORT_OFFSET(Widget800DFFEC, CLASS) == 0x4 &&
  PORT_OFFSET(Widget800DFFEC, NAME) == 0x10 &&
  PORT_OFFSET(Widget800DFFEC, LAYERNAME) == 0x1c &&
  PORT_OFFSET(Widget800DFFEC, SHOW) == 0x2c &&
  PORT_OFFSET(Widget800DFFEC, VT) == 0x40)
#endif

#endif
