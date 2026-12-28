// the doubly linked list link of the msl list, PREV at 0 and NEXT at 4. LinkList is the list object: a count then the
// end link, whose NEXT is the first element and PREV the last. nodes that carry a payload start with these two fields.
// the splice routines (ListSpliceAll, ListSplice) are written against this layout.
// kinds of node and list in this header:
//   Link, LinkList     no payload, the end link is 8 bytes
//   LinkData           payload bytes starting at DATA, the node of InfoEntriesErase
//   LinkS32, LinkPtr   one payload word (a signed word or a pointer), the c views of the ui lists
//   LinkVal<T>         c++ node with one pointer payload (Obj *, Ent *, Elem *), 12 bytes
//   LinkValList<T>     c++ list whose end node is a full LinkVal, 16 bytes
//   LinkValHead<T>     c++ list with the layout of a LinkList and typed links
//   LinkIt<N>          c++ iterator that only holds a node pointer
#ifndef GAME_LIST_LINK_H
#define GAME_LIST_LINK_H

typedef struct Link {
  struct Link *PREV;
  struct Link *NEXT;
} Link;

typedef struct LinkList {
  u32 COUNT;
  Link END;
} LinkList;

typedef struct LinkData {
  struct LinkData *PREV;
  struct LinkData *NEXT;
  u8 DATA[1];
} LinkData;

typedef struct LinkS32 {
  struct LinkS32 *PREV;
  struct LinkS32 *NEXT;
  s32 VAL;
} LinkS32;

typedef struct LinkPtr {
  struct LinkPtr *PREV;
  struct LinkPtr *NEXT;
  void *VAL;
} LinkPtr;

#ifndef __MWERKS__
PORT_C_BEGIN
void port_support_insert(LinkList *LIST, Link *POSITION, s32 WORD);
Link *ListEraseRange(LinkList *LIST, Link *FIRST, Link *LAST);
PORT_C_END
#endif

#endif

#if defined(__cplusplus) && !defined(GAME_LIST_LINK_CPP_H)
#define GAME_LIST_LINK_CPP_H
PORT_CPP_BEGIN

// the list iterator, it only holds a node pointer. N is Link or a node type that starts with the same two fields
template <class N> struct LinkIt {
  N *n;
  LinkIt(N *x) : n(x) {}
  LinkIt(const LinkIt &o) : n(o.n) {}
};

// a node with one pointer payload (Obj *, Ent *, Elem *). the node is 12 bytes
template <class T> struct LinkVal {
  LinkVal *PREV;
  LinkVal *NEXT;
  T VAL;
};

// the layout of a LinkList with typed links. the end node is not stored, the address of PREV stands in for it
template <class T> struct LinkValHead {
  u32 COUNT;
  LinkVal<T> *PREV;
  LinkVal<T> *NEXT;
};

// a list whose end node is a full LinkVal, so the list object is 16 bytes
template <class T> struct LinkValList {
  u32 COUNT;
  LinkVal<T> END;
};

PORT_CPP_END
#endif
