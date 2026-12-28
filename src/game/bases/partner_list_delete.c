#include "m2c/m2c_prelude.h"
#include "game/native_vtbl.h"
#include "game/game_new.h"
#pragma cplusplus on

#include "game/list_link.h"

typedef LinkIt<Link> PartnerIt;

#ifdef __MWERKS__
PORT_MW_C_BEGIN
PartnerIt ListEraseRange(LinkList *LIST, PartnerIt FIRST, PartnerIt LAST);
PORT_MW_C_END
#endif

// what V8029F83C has that its destructor needs
struct PartnerWindow {
  void *VT;
  u8 PAD[0x58];
  LinkList PARTNERS;
};

// the destructor of the list and those of its two bases, each asks once more
inline void destroy_base(LinkList *LIST) {
  if (LIST != NULL) {
    Link *END = &LIST->END;
    ListEraseRange(LIST, END->NEXT, END);
  }
}

inline void destroy_middle(LinkList *LIST) {
  if (LIST != NULL) {
    destroy_base(LIST);
  }
}

inline void destroy_list(LinkList *LIST) {
  if (LIST != NULL) {
    destroy_middle(LIST);
  }
}

extern "C" {
PartnerWindow *ListWindowDestroy(PartnerWindow *WINDOW, s16 FREE);
#ifdef __MWERKS__
void __dl__FPv(PartnerWindow *);
#endif

// the destructor of the window with the partners. above 0 it frees the window too
PartnerWindow *PartnerListDelete(PartnerWindow *WINDOW, s16 FREE) {
  if (WINDOW != NULL) {
    WINDOW->VT = __vt__9V8029F83C;
    destroy_list(&WINDOW->PARTNERS);
    ListWindowDestroy(WINDOW, 0);
    if (FREE > 0) {
      __dl__FPv(WINDOW);
    }
  }
  return WINDOW;
}
}
