#ifndef GAME_WINDOW_MEMBER_ACTIONS_H
#define GAME_WINDOW_MEMBER_ACTIONS_H

#ifndef __MWERKS__
#include "game/menu/ui_constructors.h"

template<class Argument, void (V8029C298::*METHOD)(Argument)>
struct WindowMemberAction {
  Argument ARGUMENT;
  explicit WindowMemberAction(Argument VALUE) : ARGUMENT(VALUE) {}
  void operator()(V8029C298 *WINDOW) const { (WINDOW->*METHOD)(ARGUMENT); }
};

typedef WindowMemberAction<BasesListProc *, &V8029C298::V4> WindowDrawAction;
typedef WindowMemberAction<BasesListProc *, &V8029C298::V5> WindowUpdateAction;
typedef WindowMemberAction<s32, &V8029C298::input_with_flags> WindowInputAction;

template<class Action>
void port_apply_window_action(LinkList &WINDOWS, const Action &APPLY) {
  LinkPtr *END = reinterpret_cast<LinkPtr *>(&WINDOWS.END);
  for (LinkPtr *NODE = reinterpret_cast<LinkPtr *>(WINDOWS.END.NEXT); NODE != END; NODE = NODE->NEXT) {
    APPLY(static_cast<V8029C298 *>(NODE->VAL));
  }
}
#endif
#endif
