#include "m2c/m2c_prelude.h"
#ifndef __MWERKS__
#ifdef PORT_AURORA
#include <new>
#else
inline void *operator new(PORT_SIZE_T, void *STORAGE) { return STORAGE; }
#endif
#endif

#include "game/widget_and_panel_vtbl.h"
#include "game/game_new.h"
#include "game/proto/child_window.h"
#include "game/proto/tex_db.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_lbl_8027B268(const char **P) {
  P[0] = "Layer";
  P[1] = "parentClass";
  P[2] = "parent";
  P[3] = "";
  P[4] = "Window";
  P[5] = "size";
  P[6] = "string compare: pos > len\012";
  P[7] = "basic_string::assign pos out of range";
  P[8] = "string constructor: n > max_size\012";
  P[9] = "basic_string::length error.  Resizing out of range\012";
  P[10] = "Memory allocation failure";
  P[11] = "basic_string::replace pos out of range\012";
  P[12] = "basic_string::length error\012";
}

/* tu file ChildWindowDrawIfShown */
#pragma push
#pragma cplusplus on
#include "game/proto/widget_functions.h"
#include "game/proto/child_window.h"

#include "game/widget/res_iface.h"
#include "game/widget/desktop_widget.h"
#include "game/widget/widget_list.h"
#include "game/widget/layout_record.h"
#include "game/port_wide.h"

extern "C" {
u8 WidgetIsShown(void *WIDGET);

#pragma push
#pragma force_active on
// draws the window when it, its layer and its parent are shown
#ifdef __MWERKS__
void ChildWindowDrawIfShown(Win800E4ED4 *WINDOW, s32 CONTEXT) {
  void *LAYER;
  if (WINDOW->BASE.BASE.F3C == 0) {
    return;
  }
  LAYER = WINDOW->BASE.BASE.RES->v2("Layer", StrChars(&WINDOW->BASE.BASE.LAYERNAME));
  if (LAYER != NULL && WidgetIsShown(LAYER) && WINDOW->BASE.BASE.SHOW != 0 &&
      (WINDOW->PARENT == NULL || WidgetIsShown(WINDOW->PARENT))) {
    ((Win800E4ED4Input *)WINDOW)->v3(CONTEXT);
  }
}
#else
void ChildWindowDrawIfShown(Win800E4ED4 *WINDOW, void *CONTEXT) {
  WINDOW->v5(CONTEXT);
}
#endif
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file ChildWindowDrawNop */
#pragma push
#pragma force_active on
// the draw slot, a plain window shows nothing itself
PORT_C_ENTRY void ChildWindowDrawNop(void) {

}
#pragma pop

/* tu file ChildWindowUpdate */
#pragma push
#pragma cplusplus on
#ifdef __MWERKS__
struct Pt { s32 x; s32 y; Pt() {} Pt(const Pt &o) { x = o.x; y = o.y; } };
// slot 10 with a point that has a copy constructor, which shows in the code
struct ParentSlots {
  u8 PREFIX[0x40];
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual Pt v10();
};
#endif

#pragma force_active on
// follows its parent
#ifdef __MWERKS__
extern "C" void ChildWindowUpdate(Win800E4ED4 *WINDOW) {
  if (WINDOW->PARENT != NULL) {
    Pt PARENT = ((ParentSlots *)WINDOW->PARENT)->v10();
    WINDOW->BASE.X = WINDOW->HOMEX + PARENT.x;
    WINDOW->BASE.Y = WINDOW->HOMEY + PARENT.y;
  }
}
#else
PORT_C_ENTRY void ChildWindowUpdate(Win800E4ED4 *WINDOW) {
  const Widget800E3540 *PARENT = (const Widget800E3540 *)WINDOW->PARENT;
  if (PARENT != NULL) {
    WINDOW->X = WINDOW->HOMEX + PARENT->X;
    WINDOW->Y = WINDOW->HOMEY + PARENT->Y;
  }
}
#endif
#pragma pop

/* tu file ChildWindowFindChild */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on
struct Str;
extern "C" void __dt__3StrFv(Str *STRING, s16 FLAGS);
struct Str {
    u32 size;
    u32 cap;
    char *data;
#ifdef __MWERKS__
    ~Str() { __dt__3StrFv(this, -1); }
#else
    ~Str();
#endif
};
#include "game/widget/widget_record.h"
#ifndef __MWERKS__
#include "game/widget/tex_db_record.h"
#endif
extern "C" Str WidgetGetName(Widget800DFFEC *WIDGET);

static inline bool operator==(const Str &LEFT, const Str &RIGHT) {
    return LEFT.size == RIGHT.size && StrCompare(&LEFT, 0, LEFT.size, RIGHT.data, RIGHT.size) == 0;
}

static inline s32 count(List800E0A14 *LIST) {
    if (LIST != 0) {
        return LIST->COUNT;
    }
    return 0;
}

static inline Widget800DFFEC *at(List800E0A14 *LIST, s32 i) {
    if (i < count(LIST)) {
        return (Widget800DFFEC *)LIST->v4(i);
    }
    return 0;
}

#pragma force_active on
// a child by its name
extern "C" Widget800DFFEC *ChildWindowFindChild(Win800E4ED4 *WINDOW, Str *NAME) {
    s32 i;
    Widget800DFFEC *CHILD;

    if (WINDOW->CHILDREN != 0) {
        for (i = 0; i < count(WINDOW->CHILDREN); i++) {
            CHILD = at(WINDOW->CHILDREN, i);
            if (WidgetGetName(CHILD) == *NAME) {
                return CHILD;
            }
        }
    }
    return 0;
}
#pragma pop

/* tu file ChildWindowAddChild */
#pragma push
#pragma cplusplus on

extern "C" {
#ifdef __MWERKS__
void *__nw__FUl(u32);
#endif

#pragma push
#pragma force_active on
// adds a child
#ifdef __MWERKS__
void ChildWindowAddChild(void *OBJECT, void *CHILD) {
  Win800E4ED4 *WINDOW = (Win800E4ED4 *)OBJECT;
  if (WINDOW->CHILDREN == NULL) {
    void *LIST = __nw__FUl(sizeof(List800E0A14));
    if (LIST != NULL) {
      LIST = WidgetListConstruct((void **)LIST);
    }
    WINDOW->CHILDREN = (List800E0A14 *)LIST;
  }
  if (CHILD != NULL) {
    WINDOW->CHILDREN->v5(CHILD);
  }
}
#else
void ChildWindowAddChild(void *OBJECT, void *CHILD) {
  static_cast<Win800E4ED4 *>(OBJECT)->add_child(static_cast<Win800E4ED4 *>(CHILD));
}
#endif
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file ChildWindowSetPosition */
#pragma push
#pragma force_active on
// sets its place, counted from the parent when it has one
PORT_C_ENTRY void ChildWindowSetPosition(void *WINDOW, s32 X, s32 Y) {
    ((Win800E4ED4 *)WINDOW)->HOMEX = X;
    ((Win800E4ED4 *)WINDOW)->HOMEY = Y;
}
#pragma pop

/* tu file ChildWindowSetPositionPoint */
#pragma push
typedef struct Pair800E4E24 { s32 a; s32 b; } PAIR;
#pragma force_active on
#ifdef __MWERKS__
PORT_C_ENTRY void ChildWindowSetPositionPoint(u8 *OBJECT, PAIR *POSITION) { *(PAIR *)&((Win800E4ED4 *)OBJECT)->HOMEX = *POSITION; }
#else
PORT_C_ENTRY void ChildWindowSetPositionPoint(u8 *OBJECT, PAIR *POSITION) {
  static_cast<Win800E4ED4 *>(static_cast<void *>(OBJECT))->Win800E4ED4::v9(POSITION->a, POSITION->b);
}
#endif
#pragma pop

/* tu file ChildWindowDestroy */
#pragma push
#pragma cplusplus on
extern "C" {
#ifdef __MWERKS__
extern u8 lbl_802980F8[];
#endif
void *WidgetDestroy(void *WIDGET, s16 FLAGS);
#ifdef __MWERKS__
void __dl__FPv(void *BLOCK);
#endif

#pragma push
#pragma force_active on
#ifdef __MWERKS__
void *ChildWindowDestroy(void *OBJECT, s16 FLAGS) {
  Win800E4ED4 *WINDOW = (Win800E4ED4 *)OBJECT;
  if (OBJECT != NULL) {
    WINDOW->BASE.BASE.VT = VTABLE_ADDRESS8028EBB8(lbl_802980F8);
    List800E0A14 *CHILDREN = WINDOW->CHILDREN;
    if (CHILDREN != NULL) {
      delete CHILDREN;
    }
    if (OBJECT != NULL) {
      WINDOW->BASE.BASE.VT = VTABLE_ADDRESS8028EBB8(lbl_80298040);
      WidgetDestroy(OBJECT, 0);
    }
    if (FLAGS > 0) {
      __dl__FPv(OBJECT);
    }
  }
  return OBJECT;
}
#else
void *ChildWindowDestroy(void *OBJECT, s16 FLAGS) {
  Win800E4ED4 *WINDOW = static_cast<Win800E4ED4 *>(OBJECT);
  if (FLAGS > 0) {
    delete WINDOW;
  } else if (WINDOW != NULL) {
    WINDOW->Win800E4ED4::~Win800E4ED4();
  }
  return OBJECT;
}
#endif
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file ChildWindowConstruct */
#pragma push
#pragma cplusplus on

extern "C" {
#include "game/strraw.h"
#include "game/val8.h"
void WidgetGetLayerName(StrRaw *RESULT, void *WIDGET);
StrRaw *__ct__3StrFPCcRC5Alloc(StrRaw *STRING, const char *TEXT, void *ALLOCATOR);
#ifdef PORT_GAME_SDK
u32 strlen(const char *);
#endif

static inline StrRaw *assign(StrRaw *STRING, const char *WORD) {
  return (StrRaw *)StrAssignChars(STRING, (sptr)WORD, strlen(WORD));
}

static inline void clear(StrRaw *STRING) {
  STRING->cap = 0;
  STRING->size = 0;
  STRING->data = 0;
  STRING->cap = 0;
}

static inline s32 compare(StrRaw *STRING, const char *WORD, u32 LENGTH) {
  return StrCompare(STRING, 0, STRING->size, WORD, LENGTH);
}
}

#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_lifetimes off
extern "C" {
#pragma push
#pragma force_active on
// the constructor. the parent is another widget of the layout that was made before it
#ifdef __MWERKS__
Win800E4ED4 *ChildWindowConstruct(Win800E4ED4 *OBJECT, ResIface *LAYOUT, void *ENTRY) {
  Win800E4ED4 *WINDOW;
  void *CONFIG;
  // the layout first, then the parent window
  ResIface *SOURCE;
  WINDOW = OBJECT;
  SOURCE = LAYOUT;
  CONFIG = ENTRY;
  Val SIZE;
  StrRaw PARENT_CLASS;
  StrRaw PARENT_NAME;

  PlacedWidgetConstruct((Widget800E3540 *)WINDOW, SOURCE, CONFIG);
  WINDOW->BASE.BASE.VT = VTABLE_ADDRESS8028EBB8(lbl_802980F8);
  clear(&PARENT_CLASS);
  clear(&PARENT_NAME);
  {
    StrRaw KEY;
    u8 ALLOCATOR[4];
    __ct__3StrFPCcRC5Alloc(&KEY, "parentClass", ALLOCATOR);
    assign(&PARENT_CLASS, TexDbFind((Rec800C9A50 *)CONFIG, (u32 *)&KEY).s);
    (*(void (*)(StrRaw *, s32))&__dt__3StrFv)(&KEY, -1);
  }
  {
    StrRaw KEY;
    u8 ALLOCATOR[4];
    __ct__3StrFPCcRC5Alloc(&KEY, "parent", ALLOCATOR);
    assign(&PARENT_NAME, TexDbFind((Rec800C9A50 *)CONFIG, (u32 *)&KEY).s);
    (*(void (*)(StrRaw *, s32))&__dt__3StrFv)(&KEY, -1);
  }
  if (compare(&PARENT_CLASS, "", strlen("")) == 0) {
    assign(&PARENT_CLASS, "Window");
  }
  // a child is on the layer of its parent
  if (compare(&PARENT_NAME, "", strlen("")) != 0) {
    StrRaw LAYER;
    WINDOW->PARENT = (Win800E4ED4 *)SOURCE->v2(StrChars(&PARENT_CLASS), StrChars(&PARENT_NAME));
    SOURCE = (ResIface *)WINDOW->PARENT;
    if (((Win800E4ED4 *)SOURCE)->CHILDREN == NULL) {
      void *LIST = __nw__FUl(sizeof(List800E0A14));
      if (LIST != NULL) LIST = WidgetListConstruct((void **)LIST);
      ((Win800E4ED4 *)SOURCE)->CHILDREN = (List800E0A14 *)LIST;
    }
    if (WINDOW != NULL) ((Win800E4ED4 *)SOURCE)->CHILDREN->v5(WINDOW);
    WidgetGetLayerName(&LAYER, WINDOW->PARENT);
    StrAssign((StrBytes *)&WINDOW->BASE.BASE.LAYERNAME, (const StrBytes *)&LAYER, 0, -1);
    (*(void (*)(StrRaw *, s32))&__dt__3StrFv)(&LAYER, -1);
  } else {
    WINDOW->PARENT = 0;
  }
  WINDOW->HOMEX = WINDOW->BASE.X;
  WINDOW->HOMEY = WINDOW->BASE.Y;
  {
    StrRaw KEY;
    u8 ALLOCATOR[4];
    __ct__3StrFPCcRC5Alloc(&KEY, "size", ALLOCATOR);
    SIZE = ((Val (*)(void *, StrRaw *))TexDbFind)(CONFIG, &KEY);
    (*(void (*)(StrRaw *, s32))&__dt__3StrFv)(&KEY, -1);
  }
  WINDOW->W = SIZE.v[0];
  WINDOW->H = SIZE.v[1];
  WINDOW->TEXTY = 4;
  WINDOW->TEXTX = 4;
  WINDOW->CHILDREN = 0;
  WINDOW->PRESSED = 0;
  WINDOW->RELEASED = 0;
  WINDOW->OVER = 0;
  WINDOW->FOCUSED = 0;
  WINDOW->ON_CLICK = 0;
  WINDOW->ON_HOLD = 0;
  (*(void (*)(StrRaw *, s32))&__dt__3StrFv)(&PARENT_NAME, -1);
  (*(void (*)(StrRaw *, s32))&__dt__3StrFv)(&PARENT_CLASS, -1);
  return WINDOW;
}
#else
Win800E4ED4 *ChildWindowConstruct(Win800E4ED4 *WINDOW, ResIface *SOURCE, void *CONFIG) {
  return ::new (WINDOW) Win800E4ED4(SOURCE, static_cast<Rec800C9A50 *>(CONFIG));
}
#endif
#pragma pop
#pragma force_active off
}
#pragma pop

#include "game/proto/desktop_widget_slots.h"

#ifndef __MWERKS__
#include "game/widget/str_assign.h"
Win800E4ED4::Win800E4ED4(ResIface *SOURCE, Rec800C9A50 *CONFIG)
  : Widget800E3540(SOURCE, CONFIG), PARENT(NULL), HOMEX(X), HOMEY(Y), W(0), H(0),
    TEXTX(4), TEXTY(4), PRESSED(0), RELEASED(0), OVER(0), PRESS_Y(0), PRESS_SCROLL_Y(0),
    PLACE_X(0), PLACE_Y(0), SHOWN_X(0), SHOWN_Y(0), FOCUSED(0), CHILDREN(NULL), ON_CLICK(NULL), ON_HOLD(0) {
  const CfgVal SIZE = port_texdb_value(CONFIG, "size");
  W = SIZE.w[0];
  H = SIZE.w[1];
  const CfgVal LABEL = port_texdb_value(CONFIG, "parent");
  if (LABEL.s[0] && RES != NULL) {
    const CfgVal KIND = port_texdb_value(CONFIG, "parentClass");
    Win800E4ED4 *PARENT_WINDOW = static_cast<Win800E4ED4 *>(RES->v2(KIND.s[0] ? KIND.s : "Window", LABEL.s));
    if (PARENT_WINDOW != NULL) {
      PARENT_WINDOW->add_child(this);
      port_str_assign(&LAYERNAME, &PARENT_WINDOW->LAYERNAME);
    }
  }
}

Win800E4ED4::~Win800E4ED4() {
  if (PARENT != NULL && PARENT->CHILDREN != NULL) PARENT->CHILDREN->detach(this);
  if (CHILDREN != NULL) {
    for (s32 i = 0; i < CHILDREN->COUNT; ++i) {
      static_cast<Win800E4ED4 *>(CHILDREN->v4(i))->PARENT = NULL;
    }
    delete CHILDREN;
  }
}

void Win800E4ED4::add_child(Win800E4ED4 *CHILD) {
  if (CHILD == NULL || CHILD->PARENT == this) return;
  if (CHILDREN == NULL) CHILDREN = new List800E0A14();
  const s32 BEFORE = CHILDREN->COUNT;
  CHILDREN->v5(CHILD);
  if (CHILDREN->COUNT != BEFORE) {
    if (CHILD->PARENT != NULL) CHILD->PARENT->CHILDREN->detach(CHILD);
    CHILD->PARENT = this;
  }
}

void Win800E4ED4::v0() {
  ChildWindowUpdate(this);
}

void Win800E4ED4::v5(void *CONTEXT) {
  if (!F3C || !SHOW || RES == NULL) return;
  Widget800DFFEC *LAYER_WIDGET = RES->v2("Layer", LAYERNAME.data != NULL ? LAYERNAME.data : "");
  if (LAYER_WIDGET != NULL && LAYER_WIDGET->SHOW && (PARENT == NULL || PARENT->SHOW)) {
    // the captions of the battle HP plates move out with the plates (graphics.widescreen_hud)
    const Layout800E8D50 *LAYOUT = static_cast<const Layout800E8D50 *>(RES);
    const s32 SHIFT = PORT_HUD_WIDGET_SHIFT(LAYOUT != NULL ? LAYOUT->PATH.data : NULL, NAME.data, SHOW);
    X += SHIFT;
    v3(CONTEXT);
    X -= SHIFT;
  }
}

void Win800E4ED4::v8(const Point800E3540 *POSITION) {
  v9(POSITION->X, POSITION->Y);
}

void Win800E4ED4::v9(s32 LEFT, s32 TOP) {
  HOMEX = LEFT;
  HOMEY = TOP;
}

void Win800E4ED4::v12(s32, s32) {}
void Win800E4ED4::v13(s32, s32) {}
void Win800E4ED4::v14(s32, s32) {}
void Win800E4ED4::v15(s32, s32) {}
void Win800E4ED4::v16(s32, s32) {}

Win800E4ED4 *Win800E4ED4::v17(s32 LEFT, s32 TOP) {
  if (!SHOW) return NULL;
  if (LEFT > X && LEFT < X + W && TOP > Y && TOP < Y + H) {
    if (CHILDREN != NULL) {
      for (s32 i = CHILDREN->COUNT; i > 0; --i) {
        Win800E4ED4 *HIT = static_cast<Win800E4ED4 *>(CHILDREN->v4(i - 1))->v17(LEFT, TOP);
        if (HIT != NULL) return HIT;
      }
    }
    OVER = 1;
    v15(LEFT, TOP);
    return this;
  }
  PRESSED = RELEASED = OVER = 0;
  v16(LEFT, TOP);
  return NULL;
}

void Win800E4ED4::v18(const Point800E3540 *POSITION) {
  v17(POSITION->X, POSITION->Y);
}

Win800E4ED4 *Win800E4ED4::v19() {
  if (!SHOW) return NULL;
  if (CHILDREN != NULL) {
    for (s32 i = 0; i < CHILDREN->COUNT; ++i) {
      Win800E4ED4 *CHILD = static_cast<Win800E4ED4 *>(CHILDREN->v4(i));
      if (CHILD->SHOW && (CHILD->PLACE_X == SHOWN_X || CHILD->PLACE_X == -1) && (CHILD->PLACE_Y == SHOWN_Y || CHILD->PLACE_Y == -1)) return CHILD;
    }
  }
  return this;
}

void Win800E4ED4::v20(s32 X, s32 Y, u32 KEY) {}
#endif
