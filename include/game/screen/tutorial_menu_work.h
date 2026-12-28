#ifndef GAME_TUTORIAL_MENU_WORK_H
#define GAME_TUTORIAL_MENU_WORK_H

#include "game/system/proc_record.h"
#include "game/system/proc_view.h"
#include "game/list_link.h"
#include "game/screen/tutorial_entries.h"
#include "game/game_new.h"

#ifndef __cplusplus
#error tutorial_menu_work.h needs c++ mode, include it after #pragma cplusplus on
#endif

// the rows of the menu, a list of the c++ library. each way to sort it has a type of its own
struct TutorialNode {
  TutorialNode *prev;
  TutorialNode *next;
  TutorialEntry *val;
};

struct TutorialIt {
  TutorialNode *n;
  TutorialIt() {}
  TutorialIt(TutorialNode *p) : n(p) {}
  TutorialIt &operator++() { n = n->next; return *this; }
  TutorialEntry *&operator*() const { return n->val; }
  bool operator==(const TutorialIt &o) const { return n == o.n; }
  bool operator!=(const TutorialIt &o) const { return n != o.n; }
};

// the iterator clear() passes to ListEraseRange, it has the copy constructor of the msl list iterator
struct TutorialEraseIt {
  TutorialNode *N;
  TutorialEraseIt(TutorialNode *A) : N(A) {}
  TutorialEraseIt(const TutorialEraseIt &O) : N(O.N) {}
};

// takes the headings out
struct RemoveHeadings {};
struct ByOrder {};
struct ByCategory {};
struct ByLesson {};

static inline RemoveHeadings idc(RemoveHeadings c) { const RemoveHeadings *pc = &c; return *pc; }
static inline ByOrder idc(ByOrder c) { const ByOrder *pc = &c; return *pc; }
static inline ByCategory idc(ByCategory c) { const ByCategory *pc = &c; return *pc; }
static inline ByLesson idc(ByLesson c) { const ByLesson *pc = &c; return *pc; }

struct TutorialList;

extern "C" {
void LessonListRemoveHeadings(TutorialList *l, RemoveHeadings c);
void LessonListSortByOrder(TutorialList *l, ByOrder c);
void LessonListSortByCategory(TutorialList *l, ByCategory c);
void LessonListSortByNumber(TutorialList *l, ByLesson c);
#ifdef __MWERKS__
TutorialIt LinkListInsert(TutorialList *l, const TutorialIt &pos, TutorialEntry *const &v);
#endif
#ifdef __MWERKS__
TutorialEraseIt ListEraseRange(TutorialList *l, TutorialEraseIt first, TutorialEraseIt last);
#endif
}

#ifndef __MWERKS__
#ifdef PORT_GAME_SDK
extern "C" void abort(void);
#endif
#endif

struct TutorialList : LinkList {
  TutorialIt begin() { return TutorialIt((TutorialNode *)END.NEXT); }
  TutorialIt end() { return TutorialIt((TutorialNode *)&END); }
  void sort(RemoveHeadings c) { LessonListRemoveHeadings(this, idc(c)); }
  void sort(ByOrder c) { LessonListSortByOrder(this, idc(c)); }
  void sort(ByCategory c) { LessonListSortByCategory(this, idc(c)); }
  void sort(ByLesson c) { LessonListSortByNumber(this, idc(c)); }
  void clear() {
    TutorialNode *EN = (TutorialNode *)&END;
#ifdef __MWERKS__
    ListEraseRange(this, EN->next, EN);
#else
    ListEraseRange(this, (Link *)EN->next, (Link *)EN);
#endif
  }
  void insert(TutorialIt pos, TutorialEntry *const &v) {
#ifdef __MWERKS__
    LinkListInsert(this, pos, v);
#else
    LinkPtr *NODE = (LinkPtr *)__nw__FUl(sizeof(LinkPtr));

    if (NODE == NULL) {
      abort();
    }
    NODE->VAL = v;
    NODE->PREV = (LinkPtr *)pos.n->prev;
    NODE->NEXT = (LinkPtr *)pos.n;
    ((Link *)NODE->PREV)->NEXT = (Link *)NODE;
    pos.n->prev = (TutorialNode *)NODE;
    COUNT++;
#endif
  }
  void push_back(TutorialEntry *const &v) {
#ifdef __MWERKS__
    LinkListInsert(this, TutorialIt((TutorialNode *)&END), v);
#else
    insert(end(), v);
#endif
  }
};

// what the rows are grouped by, the three tabs
typedef enum TutorialMode {
  TUTORIAL_BY_CHAPTER,
  TUTORIAL_BY_CATEGORY,
  TUTORIAL_BY_INITIAL,
  TUTORIAL_MODES
} TutorialMode;

// where the hand is: on the plates of the groups at the left, or on the lessons
typedef enum TutorialSection {
  TUTORIAL_GROUPS,
  TUTORIAL_LESSONS
} TutorialSection;

typedef struct TutorialMenuWork {
  s8 MODE;
  s8 SECTION;
  s8 GROUP;
  s8 ROW;
  // 0 to 8, how far the glow on the row of the hand has come up
  volatile u8 HIGHLIGHT;
  u8 PAD35;
  // the pixels the rows are scrolled by, and where they are on their way to
  s16 SCROLL;
  s16 TARGET;
  s16 SCROLL_STEP;
  s16 CURSOR_X;
  s16 CURSOR_Y;
  void *TEXT_MODULE;
  // the keys of the names of the groups
  PORT_BP32(char) *CHAPTERS;
  PORT_BP32(char) *CATEGORIES;
  PORT_BP32(char) *INITIALS;
  TutorialList ENTRIES;
  struct TutorialScrollBar *SCROLLBAR;
  void *CAPTION;
  struct ResFixHdr *TEXTURE;
  s16 cur() const { return SCROLL; }
  s16 end() const { return TARGET; }
} TutorialMenuWork;

PROC_VIEW(TutorialMenuProc, TutorialMenuWork)

PORT_C_BEGIN
extern ProcWord TUTORIAL_SCRIPT[82];
PORT_C_END

#endif
