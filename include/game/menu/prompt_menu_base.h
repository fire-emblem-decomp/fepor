// base of the V8028E500 -> V8029C13C -> V8029BDD0 class chain (virtual destructor, one word member).
// include after a `#pragma cplusplus on`
#ifndef GAME_PROMPT_MENU_BASE_H
#define GAME_PROMPT_MENU_BASE_H
#ifdef __cplusplus
struct V8028E500 {
  s32 f0;
  virtual ~V8028E500();
  V8028E500(s32 x) { f0 = x; }
};
#endif
#endif
