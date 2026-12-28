#include "m2c/m2c_prelude.h"
#include "game/proto/bases_functions.h"
#include "game/list_link.h"
#pragma cplusplus on
#include "game/bases/sorted_slot.h"
struct Node;
typedef struct { Node *PREV; Node *NEXT; } LIST_LINK;
struct Node { LIST_LINK LINKS; SortedSlot *SLOT; };
typedef struct { u32 SIZE; LIST_LINK END; } List;
typedef struct { Node *N; } It;
typedef struct { u8 PAD; } Cmp;

struct NODE_CURSOR {
  Node *VALUE;
  NODE_CURSOR(Node *INPUT) : VALUE(INPUT) {}
};

// whether NEW goes in front of OLD: by the place in the item data, then by the uses left
static inline u8 goes_before(SortedSlot *OLD, SortedSlot *NEW) {
  u16 OLD_INDEX = OLD->ITEM->INDEX;
  u16 NEW_INDEX = NEW->ITEM->INDEX;
  if (NEW_INDEX == OLD_INDEX) {
    u8 NEW_USES;
    u8 OLD_USES;
    OLD_USES = OLD->USES;
    NEW_USES = NEW->USES;
    if (NEW_USES != OLD_USES) {
      return NEW_USES < OLD_USES;
    }
    return (uptr)NEW < (uptr)OLD;
  }
  return NEW_INDEX < OLD_INDEX;
}

// the merge step of the sort of an item list: moves the nodes of OTHER into LIST, both sorted. a run of nodes that belongs before
// one place goes over at once
extern "C" void ItemListMerge(List *LIST, List *OTHER, Cmp LESS) {
  Node *TAKEN;
  Node *TAIL;
  Node *LIST_END;
  Node *OTHER_END;
  u32 COUNT;
  It POSITION;

  if (LIST == OTHER) {
    return;
  }
  NODE_CURSOR PLACE(LIST->END.NEXT);
  LIST_END = (Node *)&LIST->END;
  TAKEN = OTHER->END.NEXT;
  OTHER_END = (Node *)&OTHER->END;
  while (PLACE.VALUE != LIST_END && TAKEN != OTHER_END) {
    if (goes_before(PLACE.VALUE->SLOT, TAKEN->SLOT)) {
      NODE_CURSOR AFTER(TAKEN->LINKS.NEXT);
      COUNT = 1;
      while (AFTER.VALUE != OTHER_END) {
        if (!goes_before(PLACE.VALUE->SLOT, AFTER.VALUE->SLOT)) {
          break;
        }
        AFTER.VALUE = AFTER.VALUE->LINKS.NEXT;
        COUNT++;
      }
      TAIL = AFTER.VALUE->LINKS.PREV;
      TAKEN->LINKS.PREV->LINKS.NEXT = TAIL->LINKS.NEXT;
      TAIL->LINKS.NEXT->LINKS.PREV = TAKEN->LINKS.PREV;
      PLACE.VALUE->LINKS.PREV->LINKS.NEXT = TAKEN;
      TAKEN->LINKS.PREV = PLACE.VALUE->LINKS.PREV;
      PLACE.VALUE->LINKS.PREV = TAIL;
      TAIL->LINKS.NEXT = PLACE.VALUE;
      TAKEN = AFTER.VALUE;
      OTHER->SIZE -= COUNT;
      LIST->SIZE += COUNT;
    }
    PLACE.VALUE = PLACE.VALUE->LINKS.NEXT;
  }
  if (TAKEN != OTHER_END) {
    POSITION.N = PLACE.VALUE;
    ListSpliceAll((LinkList *)LIST, (Link **)&POSITION, (LinkList *)OTHER, (void *)TAKEN, (void *)OTHER_END);
  }
}
