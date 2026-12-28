#include "m2c/m2c_prelude.h"
#include "game/proto/tex_db.h"
#include "game/proto/child_window.h"

#pragma push
#pragma cplusplus on
#include "game/proto/child_window.h"
#include "game/proto/tool_win_find.h"
#ifdef __MWERKS__
#include "game/debug/tool_window_menu.h"
extern "C" {
void __dt__3StrFv(void *, s32);
}
struct Str {
  s32 V;
  Str(const Str &A) { StrCopy((StrBytes *)this, (const StrBytes *)&A); }
  ~Str() { __dt__3StrFv(this, -1); }
};

// finds a button or a box of a window of the battle preview by the name it has in the window's file
extern "C" Win800E4ED4 *ToolWinFind(Menu800D7AA0 *WINDOW, const Str &NAME) {
  Str COPY(NAME);
  return (Win800E4ED4 *)ChildWindowFindChild(WINDOW->WINDOW, &COPY);
}
#endif
#include "game/proto/tool_win_create.h"
#include "game/proto/list_box.h"
#ifndef __MWERKS__
#include "game/debug/preview_controls.h"
#include "game/str.h"

// finds a button or a box of a window of the battle preview by the name it has in the window's file
extern "C" Widget800DFFEC *ToolWinFind(Menu800D7AA0 *WINDOW, const StrRaw *NAME) {
  return port_preview_find(WINDOW, NAME->data);
}

Widget800DFFEC *port_preview_find(Menu800D7AA0 *WINDOW, const char *NAME) {
  Str KEY(NAME);
  return ChildWindowFindChild(WINDOW->WINDOW, &KEY);
}

void port_preview_list_append(ListBox800DDC34 *LIST, StrRaw *TEXT, uptr VALUE) {
  ListBoxAdd(reinterpret_cast<char *>(LIST), TEXT, VALUE);
}
#endif
#pragma pop
