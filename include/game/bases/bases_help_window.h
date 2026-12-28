#ifndef GAME_BASES_HELP_WINDOW_H
#define GAME_BASES_HELP_WINDOW_H

// the id of the line at the bottom of a screen of the base that says what to do
#define HELP_LINE_ID (-0x1000)

#ifndef __MWERKS__
#include "game/menu/ui_constructors.h"
#include "game/bases/bases_work.h"

extern "C" void port_window_message(sptr OBJECT, sptr KEY);

struct BasesHelpWindow : V8029DD78 {
  explicit BasesHelpWindow(s16 LAYER, const f32 &ZERO);
  void set_label(const char *KEY);
};

#endif

#ifdef __MWERKS__
#ifdef __cplusplus
extern "C" {
#endif
void LabelSetMessage(sptr WINDOW, sptr KEY);
#ifdef __cplusplus
}
#endif
#endif

struct V8029C298;

static inline void set_window_message(struct V8029C298 *WINDOW, const char *KEY) {
#ifdef __MWERKS__
  LabelSetMessage((sptr)WINDOW, (sptr)KEY);
#else
  port_window_message((sptr)WINDOW, (sptr)KEY);
#endif
}

#endif

// add a reference counted window to a process list, same declaration as menu_functions_apart.h. repeated here because
// that header cannot be included where the files declare their neighbours locally
#if defined(__cplusplus) && !defined(GAME_BASES_HELP_WINDOW_CPP_H)
#define GAME_BASES_HELP_WINDOW_CPP_H
#include "game/bases/bases_work.h"
struct V80299D84;
extern "C" void WindowAdd(BasesListProc *OWNER, V80299D84 *WINDOW);

static inline BasesListProc *port_bases_list_view(void *PROCESS) {
  // these process kinds start their work area with baseslistwork
  return static_cast<BasesListProc *>(PROCESS);
}
#endif
