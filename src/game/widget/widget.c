#include "game/byte_pointer_vtbl.h"
#include "m2c/m2c_prelude.h"
#include "game/game_new.h"
#include "game/proto/layer.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
// the strings of this file in the original's order. the function itself is stripped
static void tu_pool_lbl_8027ACD8(const char **P) {
  P[0] = "";
  P[1] = "class";
  P[2] = "name";
  P[3] = "layer";
  P[4] = "show";
  P[5] = "default";
  P[6] = "Layer";
  P[7] = "string compare: pos > len\012";
  P[8] = "basic_string::assign pos out of range";
  P[9] = "string constructor: n > max_size\012";
  P[10] = "basic_string::length error.  Resizing out of range\012";
  P[11] = "Memory allocation failure";
  P[12] = "basic_string::replace pos out of range\012";
  P[13] = "basic_string::length error\012";
}

#pragma cplusplus on
#include "game/widget/res_iface.h"
#include "game/widget/widget_record.h"
#include "game/widget/texdb_class_views.h"
#include "game/proto/widget.h"
#ifndef __MWERKS__
#include "game/widget/layer_functions.h"
#ifdef PORT_AURORA
#include <new>
#else
inline void *operator new(PORT_SIZE_T, void *STORAGE) { return STORAGE; }
#endif
#endif

// the widget, the base of all that a layout file describes: a class, a name and the layer it lies in

#ifdef __MWERKS__
#pragma force_active on
extern "C" {
#ifdef PORT_GAME_SDK
u32 strlen(const char *TEXT);
#endif
void *StrAssignChars(void *TEXT, sptr FROM, u32 LENGTH);
StrBytes *StrAssign(StrBytes *TEXT, const StrBytes *FROM, u32 START, u32 LENGTH);
s32 StrCompare(const void *TEXT, u32 START, u32 LENGTH, const char *WITH, u32 WITH_LENGTH);

static inline void zero_text(StrRaw *TEXT) {
  TEXT->size = 0;
  TEXT->cap = 0;
  TEXT->data = 0;
  TEXT->cap = 0;
}

static inline void set_text(void *TEXT, const char *FROM) {
  u32 LENGTH = strlen(FROM);
  StrAssignChars(TEXT, (sptr)FROM, LENGTH);
}

static inline void copy_text(StrRaw *TEXT, const void *FROM) {
  StrAssign((StrBytes *)TEXT, (const StrBytes *)FROM, 0, -1);
}

#pragma push
#pragma optimization_level 2
// makes a widget from its entry in a layout file. without "layer" it lies in "default"
Widget800DFFEC *WidgetCreateFromConfig(Widget800DFFEC *WIDGET, ResIface *SOURCE, void *CONFIG) {
  WIDGET->VT = STATIC_VTABLE(WIDGET_VTABLE);
  zero_text(&WIDGET->CLASS);
  zero_text(&WIDGET->NAME);
  zero_text(&WIDGET->LAYERNAME);
  {
    Str CLASS;
    Str NAME;
    Str LAYER;
    s32 SHOW;
    set_text(&CLASS, TexDbFind(CONFIG, Str("class")).s);
    set_text(&NAME, TexDbFind(CONFIG, Str("name")).s);
    set_text(&LAYER, TexDbFind(CONFIG, Str("layer")).s);
    SHOW = TexDbFind(CONFIG, Str("show")).w[0];
    WIDGET->RES = SOURCE;
    copy_text(&WIDGET->CLASS, &CLASS);
    copy_text(&WIDGET->NAME, &NAME);
    u32 LENGTH = strlen("");
    if (StrCompare(&LAYER, 0, LAYER.a, "", LENGTH) == 0) {
      set_text(&WIDGET->LAYERNAME, "default");
    } else {
      copy_text(&WIDGET->LAYERNAME, &LAYER);
    }
    WIDGET->LAYER = -1;
    WIDGET->SHOW = SHOW != 0;
    WIDGET->F34 = 0;
    WIDGET->F30 = 0;
    WIDGET->F3C = 1;
    WIDGET->LAYERRES = WIDGET->RES->v2("Layer", StrChars(&WIDGET->LAYERNAME));
    if (WIDGET->LAYERRES != NULL) {
      WIDGET->LAYER = LayerGetIndex(WIDGET->LAYERRES);
    } else {
      set_text(&WIDGET->LAYERNAME, "");
      WIDGET->LAYER = 0;
    }
  }
  return WIDGET;
}
#pragma pop

// makes a widget without an entry
Widget800DFFEC *WidgetCreate(Widget800DFFEC *WIDGET, ResIface *SOURCE, const StrRaw *CLASS, const StrRaw *NAME, const StrRaw *LAYER) {
  WIDGET->VT = STATIC_VTABLE(WIDGET_VTABLE);
  zero_text(&WIDGET->CLASS);
  zero_text(&WIDGET->NAME);
  zero_text(&WIDGET->LAYERNAME);
  WIDGET->RES = SOURCE;
  copy_text(&WIDGET->CLASS, CLASS);
  copy_text(&WIDGET->NAME, NAME);
  copy_text(&WIDGET->LAYERNAME, LAYER);
  WIDGET->LAYER = 0;
  WIDGET->SHOW = 1;
  WIDGET->F3C = 1;
  WIDGET->LAYERRES = WIDGET->RES->v2("Layer", StrChars(&WIDGET->LAYERNAME));
  if (WIDGET->LAYERRES != NULL) {
    WIDGET->LAYER = LayerGetIndex(WIDGET->LAYERRES);
  } else {
    set_text(&WIDGET->LAYERNAME, "");
    WIDGET->LAYER = 0;
  }
  return WIDGET;
}
}
#pragma force_active off
#else
Widget800DFFEC *WidgetCreateFromConfig(Widget800DFFEC *WIDGET, ResIface *SOURCE, void *CONFIG) {
  return ::new (WIDGET) Widget800DFFEC(SOURCE, static_cast<Rec800C9A50 *>(CONFIG));
}

PORT_C_ENTRY Widget800DFFEC *WidgetCreate(Widget800DFFEC *WIDGET, ResIface *SOURCE, const StrRaw *CLASS, const StrRaw *NAME, const StrRaw *LAYER) {
  return ::new (WIDGET) Widget800DFFEC(SOURCE, *CLASS, *NAME, *LAYER);
}

Widget800DFFEC::Widget800DFFEC(ResIface *SOURCE, Rec800C9A50 *CONFIG)
  : RES(SOURCE), CLASS(), NAME(), LAYERNAME(), LAYER(0), SHOW(false), F3D(0),
    F30(0), F34(0), LAYERRES(NULL), F3C(1) {
  port_str_init(&CLASS, port_texdb_value(CONFIG, "class").s);
  port_str_init(&NAME, port_texdb_value(CONFIG, "name").s);
  const CfgVal LAYER_VALUE = port_texdb_value(CONFIG, "layer");
  port_str_init(&LAYERNAME, LAYER_VALUE.s[0] ? LAYER_VALUE.s : "default");
  SHOW = port_texdb_value(CONFIG, "show").i != 0;
  find_layer();
}

Widget800DFFEC::Widget800DFFEC(ResIface *SOURCE, const StrRaw &KIND, const StrRaw &LABEL, const StrRaw &LAYER_LABEL)
  : RES(SOURCE), CLASS(), NAME(), LAYERNAME(), LAYER(0), SHOW(true), F3D(0),
    F30(0), F34(0), LAYERRES(NULL), F3C(1) {
  StrAppend(&CLASS, &KIND, 0, -1);
  StrAppend(&NAME, &LABEL, 0, -1);
  StrAppend(&LAYERNAME, &LAYER_LABEL, 0, -1);
  find_layer();
}

void Widget800DFFEC::find_layer() {
  if (RES != NULL) {
    LAYERRES = RES->v2("Layer", LAYERNAME.data != NULL ? LAYERNAME.data : "");
  }
  if (LAYERRES != NULL) {
    LAYER = LayerGetIndex(LAYERRES);
  } else {
    port_str_destroy(&LAYERNAME, -1);
    LAYERNAME = {};
  }
}

Widget800DFFEC::~Widget800DFFEC() {
  port_str_destroy(&LAYERNAME, -1);
  port_str_destroy(&NAME, -1);
  port_str_destroy(&CLASS, -1);
}

void *Widget800DFFEC::operator new(PORT_SIZE_T SIZE) throw() {
  return __nw__FUl(SIZE);
}

void Widget800DFFEC::operator delete(void *OBJECT) throw() {
  __dl__FPv(OBJECT);
}

void Widget800DFFEC::v0() {}
void Widget800DFFEC::v1() {}
void Widget800DFFEC::v2() {}
void Widget800DFFEC::v3(void *) {}

void Widget800DFFEC::v5(void *CONTEXT) {
  const Widget800DFFEC *LAYER_WIDGET = static_cast<const Widget800DFFEC *>(LAYERRES);
  if (F3C && LAYER_WIDGET != NULL && LAYER_WIDGET->SHOW && SHOW) {
    v3(CONTEXT);
  }
}
#endif
