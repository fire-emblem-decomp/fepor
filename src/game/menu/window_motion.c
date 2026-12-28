#include "m2c/m2c_prelude.h"
#include "game/port_wide.h"
#include "game/menu/window_motion_scripts.h"
#include "game/proto/menu_functions.h"
#include "game/proto/proc.h"
#pragma force_active off
// the four processes that change a window of an information screen over a few ticks: its size, its alpha, its place or
// its scale. each holds the one window it works on, whose F24 says how long it takes
extern const f32 lbl_80378AD8;

/* tu file WindowSizeProcEnd */
#pragma push
#pragma cplusplus on
#include "game/proto/system_functions.h"
#include "game/menu/window_size_work.h"
#include "game/menu/ui_constructors.h"
#include "game/menu/elem_list.h"

struct Point {
  s16 x, y;
  Point &operator-=(const Point &OTHER) { x -= OTHER.x; y -= OTHER.y; return *this; }
  Point operator-(const Point &OTHER) const { Point REST = *this; REST -= OTHER; return REST; }
  Point &operator+=(const Point &OTHER) { x += OTHER.x; y += OTHER.y; return *this; }
  Point &operator*=(f32 FACTOR) { x = x * FACTOR; y = y * FACTOR; return *this; }
};
typedef LinkVal<V8029C298 *> WindowNode;

struct WindowIt {
  WindowNode *n;
  WindowIt() {}
  WindowIt(WindowNode *NODE) : n(NODE) {}
#if !defined(__MWERKS__) && !defined(_MSC_VER)
  // msvc returns a record with any constructor through a pointer and sysv only one with its own copy, so gcc needs one
  // for the cast calls that pass an out pointer
  WindowIt(const WindowIt &O) : n(O.n) {}
#endif
};

struct WindowList : LinkValHead<V8029C298 *> {
  WindowNode *end() { return (WindowNode *)&PREV; }
};

extern "C" WindowIt LinkListInsert(WindowList *LIST, const WindowIt &POSITION, V8029C298 *const &WINDOW);
extern "C" WindowNode *WindowListGetEnd(WindowList *LIST);
// through its address, else mwcc inlines it in the functions behind it
#define LIST_END(LIST) ((*(WindowNode *(*)(WindowList *))&WindowListGetEnd)(LIST))

static inline WindowNode *find(WindowNode *FIRST, WindowNode *LAST, V8029C298 *const &WINDOW) {
  while (FIRST != LAST && FIRST->VAL != WINDOW) {
    FIRST = FIRST->NEXT;
  }
  return FIRST;
}

inline void push_back(WindowList *LIST, WindowNode *END, V8029C298 *const &WINDOW) { LinkListInsert(LIST, WindowIt(END), WINDOW); }

inline void erase(WindowList *LIST, WindowNode *NODE) { ((ElemList *)LIST)->erase(ElemIt((ElemNode *)NODE)); }

// what the four processes start with
PROC_VIEW(WindowHolderProc, BasesListWork)
struct WindowChange : WindowHolderProc {
  WindowList &windows() { return *(WindowList *)&W.LIST; }
  void init() {
    W.HIDDEN = 0;
    WindowListMakeEmpty(&W.LIST);
  }
  // holds a window, once
  void add(V8029C298 *WINDOW) {
    if (WINDOW) {
#ifdef __MWERKS__
      WindowNode *NODE = find(LIST_END(&windows())->NEXT, LIST_END(&windows()), WINDOW);
      if (NODE == windows().end()) {
        push_back(&windows(), windows().end(), WINDOW);
        if (WINDOW) {
          WINDOW->REFERENCES++;
        }
      }
#else
      LinkList *LIST = &W.LIST;
      Link *END = &LIST->END;
      Link *NODE = END->NEXT;
      while (NODE != END && ((LinkPtr *)NODE)->VAL != WINDOW) {
        NODE = NODE->NEXT;
      }
      if (NODE == END) {
        port_bases_append(LIST, WINDOW);
        WINDOW->REFERENCES++;
      }
#endif
    }
  }
  // lets go of it
  void remove(V8029C298 *WINDOW) {
    if (WINDOW) {
#ifdef __MWERKS__
      WindowNode *NODE = find(LIST_END(&windows())->NEXT, LIST_END(&windows()), WINDOW);
      if (NODE != windows().end()) {
        erase(&windows(), NODE);
        if (WINDOW) {
          if (--WINDOW->REFERENCES == 0) {
            delete WINDOW;
          }
        }
      }
#else
      LinkList *LIST = &W.LIST;
      Link *END = &LIST->END;
      Link *NODE = END->NEXT;
      while (NODE != END && ((LinkPtr *)NODE)->VAL != WINDOW) {
        NODE = NODE->NEXT;
      }
      if (NODE != END) {
        port_bases_erase(LIST, NODE);
        if (--WINDOW->REFERENCES == 0) {
          delete WINDOW;
        }
      }
#endif
    }
  }
  V8029C298 *window() { return windows().COUNT ? windows().PREV->VAL : 0; }
};

typedef void (V8029C298::*SizeSetter)(const Point &SIZE);

// BasesWindowSizeProc, lbl_8029C320
struct SizeChange : WindowChange {
  Point START;
  Point END;
#ifdef __MWERKS__
  SizeSetter SET;
#define SET_SIZE(PROCESS, SIZE) ((PROCESS)->window()->*(PROCESS)->SET)(SIZE)
#else
  void (*SET)(V8029C298 *WINDOW, const Point &SIZE);
#define SET_SIZE(PROCESS, SIZE) (PROCESS)->SET((PROCESS)->window(), SIZE)
#endif
};
PORT_LAYOUT(SizeChangeLayout, PORT_OFFSET(SizeChange, START) == 0x40 && PORT_OFFSET(SizeChange, SET) == 0x48)

typedef enum FadeMode { FADE_IN, FADE_OUT } FadeMode;

// BasesWindowFadeProc, lbl_8029C300
struct FadeChange : WindowChange {
  // a FadeMode
  s32 MODE;
};

// in and out also fade the window
typedef enum SlideMode { SLIDE_PLAIN, SLIDE_IN, SLIDE_OUT } SlideMode;

// BasesWindowSlideProc, lbl_8029C2E0
struct SlideChange : WindowChange {
  Point START;
  Point END;
  // a SlideMode
  s32 MODE;
};

typedef enum ScaleMode { SCALE_OPEN, SCALE_CLOSE } ScaleMode;

// BasesWindowOpenCloseProc, lbl_8029C2C0
struct ScaleChange : WindowChange {
  // a ScaleMode
  s32 MODE;
  // the alpha goes with the scale
  u8 FADE;
};

// the work area of a process
PORT_DISC_CHECK(sizeof(SizeChange) <= sizeof(Proc802B0BB8) && sizeof(SlideChange) <= sizeof(Proc802B0BB8) &&
  sizeof(ScaleChange) <= sizeof(Proc802B0BB8))

extern "C" void WindowSizeProcDestroy(void *PROCESS);

#pragma force_active on
// the window has its new size, the process ends
extern "C" void WindowSizeProcEnd(SizeChange *PROCESS) {
  f32 SHARE;
  Point *END = &PROCESS->END;
  SET_SIZE(PROCESS, *END);
  f32 STEPS = PROCESS->window()->MOVE_TICKS + 1;
  f32 PROGRESS = (1.0f / STEPS) * (STEPS - (f32)(PROC_OF(PROCESS)->TIMER + 1));
  SHARE = Ease(5, lbl_80378AD8, 1.0f, PROGRESS, 1.0f);
  Point SIZE = PROCESS->END - PROCESS->START;
  SIZE *= SHARE;
  SIZE += PROCESS->START;
  SET_SIZE(PROCESS, SIZE);
  WindowSizeProcDestroy(PROCESS);
}
#pragma pop

/* tu file WindowSizeProcDestroy */
#pragma push
#pragma cplusplus on

// the destructors of the list classes, each with its own null check
inline void clear_nodes(ElemList *LIST) {
  if (LIST != NULL) {
    ElemNode *END = &LIST->END;
#ifdef __MWERKS__
    ListEraseRange(LIST, ElemIt(END->NEXT), ElemIt(END));
#else
    LIST->erase(ElemIt(END->NEXT), ElemIt(END));
#endif
  }
}
inline void destroy_base(ElemList *LIST) { if (LIST != NULL) clear_nodes(LIST); }
inline void destroy_list(ElemList *LIST) { if (LIST != NULL) destroy_base(LIST); }

// a process of this file ends, its window goes when nothing else holds it. one copy for each kind
extern "C" void WindowSizeProcDestroy(void *PROCESS) {
#ifdef __MWERKS__
  ElemListObj *HOLDER = (ElemListObj *)PROCESS;
  if (HOLDER) {
    if (HOLDER) {
      while (HOLDER->WINDOWS.COUNT != 0) {
        Elem *WINDOW = HOLDER->WINDOWS.END.PREV->VAL;
        if (WINDOW) {
          if (--WINDOW->REFERENCES == 0) delete WINDOW;
        }
        HOLDER->WINDOWS.erase(ElemIt(HOLDER->WINDOWS.END.PREV));
      }
      destroy_list(&HOLDER->WINDOWS);
    }
  }
#else
  port_bases_release(PROCESS, 0);
#endif
}
#pragma pop

/* tu file WindowSizeProcUpdate */
#pragma push
#pragma cplusplus on

#pragma force_active on
// the size of this tick
extern "C" void WindowSizeProcUpdate(SizeChange *PROCESS) {
  f32 SHARE;
  f32 STEPS = PROCESS->window()->MOVE_TICKS + 1;
  SHARE = Ease(5, lbl_80378AD8, 1.0f, (1.0f / STEPS) * (STEPS - (f32)(PROC_OF(PROCESS)->TIMER + 1)), 1.0f);
  Point SIZE = PROCESS->END - PROCESS->START;
  SIZE *= SHARE;
  SIZE += PROCESS->START;
  SET_SIZE(PROCESS, SIZE);
}
#pragma pop

/* tu file WindowSizeProcStart */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

// the size comes back through a pointer, its class has a copy constructor
struct SizeResult : Point {
  SizeResult(const SizeResult &OTHER) { x = OTHER.x; y = OTHER.y; }
};

typedef SizeResult (V8029C298::*SizeGetter)();

// no setter
extern "C" const SizeSetter lbl_8028C9A8;

// a struct assignment here would make mwcc emit this function after the next one (implicit operator=)
static inline void copy(Point *DEST, const Point &SOURCE) { DEST->x = SOURCE.x; DEST->y = SOURCE.y; }

struct NewSizeChange : SizeChange {
  void init() {
    SizeChange::init();
#ifdef __MWERKS__
    SET = lbl_8028C9A8;
#endif
  }
  void update() {
    f32 STEPS = window()->MOVE_TICKS + 1;
    f32 PROGRESS = (1.0f / STEPS) * (STEPS - (f32)(PROC_OF(this)->TIMER + 1));
    f32 SHARE = Ease(5, lbl_80378AD8, 1.0f, PROGRESS, 1.0f);
    Point SIZE = END - START;
    SIZE *= SHARE;
    SIZE += START;
    SET_SIZE(this, SIZE);
  }
};

#pragma force_active on
// starts to give a window another size. BLOCKING holds the owner until it is done
#ifdef __MWERKS__
extern "C" NewSizeChange *WindowSizeProcStart(Proc802B0BB8 *OWNER, V8029C298 *WINDOW, const Point &END, const SizeSetter &SET, SizeGetter GET, u8 BLOCKING) {
  NewSizeChange *CHANGE;
  NewSizeChange *PROCESS;
  if (BLOCKING) {
    PROCESS = (NewSizeChange *)ProcStartBlocking(lbl_8029C320, OWNER);
  } else {
    PROCESS = (NewSizeChange *)ProcStart(lbl_8029C320, OWNER);
  }
  CHANGE = PROCESS;
  if (PROCESS) {
    PROCESS->init();
  }
  CHANGE->add(WINDOW);
  PROC_OF(CHANGE)->TIMER = WINDOW->MOVE_TICKS;
  copy(&CHANGE->START, (WINDOW->*GET)());
  copy(&CHANGE->END, END);
  CHANGE->SET = SET;
  CHANGE->update();
  return CHANGE;
}

#else
static void set_window_size(V8029C298 *WINDOW, const Point &SIZE) {
  WINDOW->RIGHT = WINDOW->LEFT + SIZE.x;
  WINDOW->BOTTOM = WINDOW->TOP + SIZE.y;
}

PORT_C_ENTRY void WindowSizeProcStart(Proc802B0BB8 *OWNER, V8029C298 *WINDOW, const BasesWindowSizePoint &END, u8 BLOCKING) {
  NewSizeChange *PROCESS = (NewSizeChange *)(BLOCKING ? ProcStartBlocking(lbl_8029C320, OWNER) : ProcStart(lbl_8029C320, OWNER));

  PROCESS->init();
  PROCESS->add(WINDOW);
  PROC_OF(PROCESS)->TIMER = WINDOW->MOVE_TICKS;
  PROCESS->START.x = WINDOW->RIGHT - WINDOW->LEFT;
  PROCESS->START.y = WINDOW->BOTTOM - WINDOW->TOP;
  PROCESS->END.x = END.X;
  PROCESS->END.y = END.Y;
  PROCESS->SET = set_window_size;
  PROCESS->update();
}
#endif
#pragma pop

/* tu file WindowListGetEnd */
#pragma push
#pragma cplusplus on

// the end of a list, out of line
#pragma force_active on
extern "C" WindowNode *WindowListGetEnd(WindowList *LIST) {
  return LIST->end();
}
#pragma pop

/* tu file WindowFadeProcEnd */
#pragma push
#pragma cplusplus on

#ifndef _MSC_VER
typedef unsigned long size_t;
#endif

struct Fade : FadeChange {
  void update() {
    f32 STEPS = window()->MOVE_TICKS + 1;
    f32 LEFT = PROC_OF(this)->TIMER + 1;
    f32 ALPHA;
    switch (MODE) {
    case FADE_IN:
      ALPHA = (1.0f / STEPS) * (STEPS - LEFT);
      break;
    case FADE_OUT:
      ALPHA = (1.0f / STEPS) * LEFT;
      break;
    }
    window()->OPACITY = ALPHA;
  }
};

extern "C" void WindowFadeProcDestroy(void *PROCESS);

#pragma force_active on
// the fade is over. a window that has faded out also leaves the process that showed it
extern "C" void WindowFadeProcEnd(Fade *PROCESS) {
  Fade *OWNER = (Fade *)PROC_OF(PROCESS)->PARENT;
  PROCESS->update();
  if (PROCESS->MODE == FADE_OUT) {
    OWNER->remove(PROCESS->window());
  }
  WindowFadeProcDestroy(PROCESS);
}
#pragma pop

/* tu file WindowFadeProcDestroy */
#pragma push
#pragma cplusplus on

#pragma force_active on
// the same for a fade
extern "C" void WindowFadeProcDestroy(void *PROCESS) {
#ifdef __MWERKS__
  ElemListObj *HOLDER = (ElemListObj *)PROCESS;
  if (HOLDER) {
    if (HOLDER) {
      while (HOLDER->WINDOWS.COUNT != 0) {
        Elem *WINDOW = HOLDER->WINDOWS.END.PREV->VAL;
        if (WINDOW) {
          if (--WINDOW->REFERENCES == 0) delete WINDOW;
        }
        HOLDER->WINDOWS.erase(ElemIt(HOLDER->WINDOWS.END.PREV));
      }
      destroy_list(&HOLDER->WINDOWS);
    }
  }
#else
  port_bases_release(PROCESS, 0);
#endif
}
#pragma pop

/* tu file WindowFadeProcUpdate */
#pragma push
#pragma cplusplus on

#pragma force_active on
// the alpha of this tick
extern "C" void WindowFadeProcUpdate(Fade *PROCESS) {
  f32 ALPHA;
  f32 LEFT;
  f32 STEPS;
  f32 STEP;

  STEPS = PROCESS->window()->MOVE_TICKS + 1;
  LEFT = PROC_OF(PROCESS)->TIMER + 1;
  switch (PROCESS->MODE) {
  case FADE_IN:
    ALPHA = (1.0f / STEPS) * (STEPS - LEFT);
    break;
  case FADE_OUT:
    STEP = 1.0f / STEPS;
    ALPHA = STEP * LEFT;
    break;
  }
  PROCESS->window()->OPACITY = ALPHA;
}
#pragma pop

/* tu file WindowFadeProcStart */
#pragma push
#pragma cplusplus on

#pragma force_active on
// starts to fade a window, MODE is a FadeMode
extern "C" Fade *WindowFadeProcStart(Proc802B0BB8 *OWNER, V8029C298 *WINDOW, u8 BLOCKING, s32 MODE) {
  Fade *PROCESS;
  void *CREATED;
  if (BLOCKING) {
    CREATED = ProcStartBlocking(lbl_8029C300, OWNER);
  } else {
    CREATED = ProcStart(lbl_8029C300, OWNER);
  }
  PROCESS = (Fade *)CREATED;
  if (CREATED) {
    ((Fade *)CREATED)->init();
  }
  PROCESS->add(WINDOW);
  PROC_OF(PROCESS)->TIMER = WINDOW->MOVE_TICKS;
  PROCESS->MODE = MODE;
  PROCESS->update();
  return PROCESS;
}
#pragma pop

/* tu file WindowSlideProcEnd */
#pragma push
#pragma cplusplus on

// moves a window, its size stays
static inline void move_slide_window(V8029C298 *WINDOW, const Point &POSITION) {
  s16 X = POSITION.x;
  WINDOW->RIGHT = X + (s16)(WINDOW->RIGHT - WINDOW->LEFT);
  WINDOW->LEFT = X;
  s16 Y = POSITION.y;
  WINDOW->BOTTOM = Y + (s16)(WINDOW->BOTTOM - WINDOW->TOP);
  WINDOW->TOP = Y;
}

extern "C" void WindowSlideProcUpdate(void *PROCESS);
extern "C" void WindowSlideProcDestroy(void *PROCESS);

#pragma force_active on
// the window has arrived. one that slid out also leaves the process that showed it
extern "C" void WindowSlideProcEnd(SlideChange *PROCESS) {
  SlideChange *OWNER = (SlideChange *)PROC_OF(PROCESS)->PARENT;
  move_slide_window(PROCESS->window(), PROCESS->END);
  WindowSlideProcUpdate(PROCESS);
  if (PROCESS->MODE == SLIDE_OUT) {
    OWNER->remove(PROCESS->window());
  }
  WindowSlideProcDestroy(PROCESS);
}
#pragma pop

/* tu file WindowSlideProcDestroy */
#pragma push
#pragma cplusplus on

#pragma force_active on
// the same for a slide
extern "C" void WindowSlideProcDestroy(void *PROCESS) {
#ifdef __MWERKS__
  ElemListObj *HOLDER = (ElemListObj *)PROCESS;
  if (HOLDER) {
    if (HOLDER) {
      while (HOLDER->WINDOWS.COUNT != 0) {
        Elem *WINDOW = HOLDER->WINDOWS.END.PREV->VAL;
        if (WINDOW) {
          if (--WINDOW->REFERENCES == 0) delete WINDOW;
        }
        HOLDER->WINDOWS.erase(ElemIt(HOLDER->WINDOWS.END.PREV));
      }
      destroy_list(&HOLDER->WINDOWS);
    }
  }
#else
  port_bases_release(PROCESS, 0);
#endif
}
#pragma pop

/* tu file WindowSlideProcUpdate */
#pragma push
#pragma cplusplus on
#pragma opt_common_subs off

struct Slide : SlideChange {
  V8029C298 *window_of(u32 COUNT) { return COUNT ? windows().PREV->VAL : 0; }
  f32 alpha(u32 COUNT, s32 TICKS_LEFT) {
    f32 STEPS = window_of(COUNT)->MOVE_TICKS + 1;
    f32 LEFT = TICKS_LEFT;
    f32 ALPHA;
    switch (MODE) {
    case SLIDE_PLAIN:
      ALPHA = 1.0f;
      break;
    case SLIDE_IN:
      ALPHA = (1.0f / STEPS) * (STEPS - LEFT);
      break;
    case SLIDE_OUT:
      ALPHA = (1.0f / STEPS) * LEFT;
      break;
    }
    return ALPHA;
  }
  void update() {
    u32 COUNT = windows().COUNT;
    f32 STEPS = window_of(COUNT)->MOVE_TICKS + 1;
    s32 TICKS_LEFT = PROC_OF(this)->TIMER + 1;
    f32 PROGRESS = (1.0f / STEPS) * (STEPS - (f32)TICKS_LEFT);
    f32 ALPHA = alpha(COUNT, TICKS_LEFT);
    f32 SHARE = Ease(5, lbl_80378AD8, 1.0f, PROGRESS, 1.0f);
    Point PLACE = END - START;
    PLACE *= SHARE;
    PLACE += START;
    move_slide_window(window(), PLACE);
    window()->OPACITY = ALPHA;
  }
};

#pragma force_active on
// the place and the alpha of this tick
extern "C" void WindowSlideProcUpdate(void *PROCESS) {
  Slide *SLIDE = (Slide *)PROCESS;
  SLIDE->update();
}
#pragma pop

/* tu file WindowSlideProcStart */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma opt_common_subs off

struct NewSlide : SlideChange {
  static void *operator new(size_t SIZE, uptr OWNER, u8 BLOCKING) {
    if (BLOCKING) return ProcStartBlocking(lbl_8029C2E0, (Proc802B0BB8 *)OWNER);
    return ProcStart(lbl_8029C2E0, (Proc802B0BB8 *)OWNER);
  }
};

#pragma force_active on
// starts to slide a window from where it is to END, MODE is a SlideMode
extern "C" NewSlide *WindowSlideProcStart(void *OWNER, V8029C298 *WINDOW, const Point &END, u8 BLOCKING, s32 MODE) {
  NewSlide *PROCESS = (NewSlide *)NewSlide::operator new(sizeof(NewSlide), (uptr)OWNER, BLOCKING); if (PROCESS) PROCESS->init();
  PROCESS->add(WINDOW);
  PROC_OF(PROCESS)->TIMER = WINDOW->MOVE_TICKS;
  PROCESS->START.x = WINDOW->LEFT;
  PROCESS->START.y = WINDOW->TOP;
  PROCESS->END = END;
  PORT_WIDE_SLIDE(&WINDOW->LEFT, &WINDOW->RIGHT, &PROCESS->START.x, &PROCESS->END.x, WINDOW->CLIENT_RIGHT);
  PROCESS->MODE = MODE;
  // through its address, else mwcc inlines it
  (*(void (*)(void *))&WindowSlideProcUpdate)(PROCESS);
  return PROCESS;
}
#pragma pop

/* tu file WindowScaleProcEnd */
#pragma push
#pragma cplusplus on

struct Scale : ScaleChange {
  void update() {
    f32 PROGRESS = 1.0f;
    s32 LEFT = PROC_OF(this)->TIMER + 1;
    switch (MODE) {
    case SCALE_OPEN: {
      s32 STEPS = window()->MOVE_TICKS + 1;
      PROGRESS = (1.0f / STEPS) * (STEPS - LEFT);
      break;
    }
    case SCALE_CLOSE: {
      s32 STEPS = window()->MOVE_TICKS + 1;
      PROGRESS = (1.0f / STEPS) * LEFT;
      break;
    }
    }
    f32 SCALE = Ease(5, lbl_80378AD8, 1.0f, PROGRESS, 1.0f);
    PROGRESS = FADE ? PROGRESS : 1.0f;
    window()->OPACITY = PROGRESS;
    window()->ZOOM = SCALE;
  }
};

extern "C" void WindowScaleProcDestroy(void *PROCESS);

#pragma force_active on
// the window is open or closed. a closed one also leaves the process that showed it
extern "C" void WindowScaleProcEnd(Scale *PROCESS) {
  Scale *OWNER = (Scale *)PROC_OF(PROCESS)->PARENT;
  PROCESS->update();
  if (PROCESS->MODE == SCALE_CLOSE) {
    OWNER->remove(PROCESS->window());
  }
  WindowScaleProcDestroy(PROCESS);
}
#pragma pop

/* tu file WindowScaleProcDestroy */
#pragma push
#pragma cplusplus on

#pragma force_active on
// the same for an opening or closing
extern "C" void WindowScaleProcDestroy(void *PROCESS) {
#ifdef __MWERKS__
  ElemListObj *HOLDER = (ElemListObj *)PROCESS;
  if (HOLDER) {
    if (HOLDER) {
      while (HOLDER->WINDOWS.COUNT != 0) {
        Elem *WINDOW = HOLDER->WINDOWS.END.PREV->VAL;
        if (WINDOW) {
          if (--WINDOW->REFERENCES == 0) delete WINDOW;
        }
        HOLDER->WINDOWS.erase(ElemIt(HOLDER->WINDOWS.END.PREV));
      }
      destroy_list(&HOLDER->WINDOWS);
    }
  }
#else
  port_bases_release(PROCESS, 0);
#endif
}
#pragma pop

/* tu file WindowScaleProcUpdate */
#pragma push
#pragma cplusplus on

#pragma force_active on
// the scale of this tick
extern "C" void WindowScaleProcUpdate(Scale *PROCESS) {
  PROCESS->update();
}
#pragma pop

/* tu file WindowScaleProcStartClose */
#pragma push
#pragma cplusplus on

#pragma force_active on
// starts to close a window. FADE also takes its alpha down
extern "C" Scale *WindowScaleProcStartClose(Proc802B0BB8 *OWNER, V8029C298 *WINDOW, u8 BLOCKING, u8 FADE) {
  Scale *PROCESS;
  void *CREATED;
  if (BLOCKING) {
    CREATED = ProcStartBlocking(lbl_8029C2C0, OWNER);
  } else {
    CREATED = ProcStart(lbl_8029C2C0, OWNER);
  }
  PROCESS = (Scale *)CREATED;
  if (CREATED) {
    ((Scale *)CREATED)->init();
  }
  PROCESS->add(WINDOW);
  PROC_OF(PROCESS)->TIMER = WINDOW->MOVE_TICKS;
  PROCESS->MODE = SCALE_CLOSE;
  PROCESS->FADE = FADE;
  PROCESS->update();
  return PROCESS;
}
#pragma pop

/* tu file WindowScaleProcStartOpen */
#pragma push
#pragma cplusplus on

#pragma force_active on
// starts to open a window. FADE also brings its alpha up
extern "C" Scale *WindowScaleProcStartOpen(Proc802B0BB8 *OWNER, V8029C298 *WINDOW, u8 BLOCKING, u8 FADE) {
  Scale *PROCESS;
  void *CREATED;
  if (BLOCKING) {
    CREATED = ProcStartBlocking(lbl_8029C2C0, OWNER);
  } else {
    CREATED = ProcStart(lbl_8029C2C0, OWNER);
  }
  PROCESS = (Scale *)CREATED;
  if (CREATED) {
    ((Scale *)CREATED)->init();
  }
  PROCESS->add(WINDOW);
  PROC_OF(PROCESS)->TIMER = WINDOW->MOVE_TICKS;
  PROCESS->MODE = SCALE_OPEN;
  PROCESS->FADE = FADE;
  PROCESS->update();
  return PROCESS;
}
#pragma pop

PORT_SECTION(".sdata2") const f32 lbl_80378AD8 = 0.0f;
