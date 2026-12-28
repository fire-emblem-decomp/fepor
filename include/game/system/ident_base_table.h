#ifndef GAME_IDENT_BASE_TABLE_H
#define GAME_IDENT_BASE_TABLE_H

// the table of all names ("IdentBase"): scripts, script calls, messages, people, items, files. each has a value of the caller's, mostly
// an address, so it is pointer-wide on the host and the node grows past 0x10 bytes there
#define NAME_NODES 0x2800
#define NAME_LISTS 509

typedef struct HNode {
  struct HNode *NEXT;
  u32 KEY; // a second hash, two names with the same one are taken for the same
  const char *NAME; // NULL marks a free node
  sptr VALUE;
} HNode;

typedef struct HTable {
  s32 SEARCH_FROM; // for the next free node
  HNode *NODES;
  // the first hash picks the list
  HNode *LISTS[NAME_LISTS];
  s32 COUNTS[NAME_LISTS];
} HTable;

PORT_C_BEGIN
extern HTable lbl_802B8000;
PORT_C_END

#endif
