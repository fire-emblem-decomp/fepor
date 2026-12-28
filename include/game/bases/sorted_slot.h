// what the sort of an item list looks at: the place of an item in the item data and how often it can still be used
#ifndef GAME_SORTED_SLOT_H
#define GAME_SORTED_SLOT_H

typedef struct { u8 PAD0[0xE]; u16 INDEX; } SortedItem;
typedef struct { SortedItem *ITEM; u8 USES; } SortedSlot;

#endif
