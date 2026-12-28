// the record the ItemListTabDestroy family reads and writes (address-based name, moved from the private view in item_list.c as it was)
#ifndef GAME_ITEM_GROUP_LIST_H
#define GAME_ITEM_GROUP_LIST_H
typedef struct Rec801455E4D1 { struct Rec801455E4D1 *prev; struct Rec801455E4D1 *next; } Rec801455E4D1;

typedef struct Rec801455E4 { s32 size; Rec801455E4D1 head; } Rec801455E4;
#endif
