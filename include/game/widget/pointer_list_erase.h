#ifndef GAME_POINTER_LIST_ERASE_H
#define GAME_POINTER_LIST_ERASE_H

template <class T>
static inline void erase_pointer_item(T **ITEMS, s32 &COUNT, s32 INDEX) {
  for (s32 i = INDEX + 1; i < COUNT; i++) {
    ITEMS[i - 1] = ITEMS[i];
  }
  COUNT--;
}

#endif
