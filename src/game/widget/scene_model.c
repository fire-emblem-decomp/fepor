#include "m2c/m2c_prelude.h"
#include "game/model/node_names.h"
#include "game/model/anim_marks.h"
#include "game/no_allocator.h"
#include "game/proto/GAnim.h"
#include "game/proto/skeleton.h"
#include "game/proto/model_file.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
// the strings of this file in the original's order. the function itself is stripped
static void tu_pool_lbl_8027AB08(const char **P) {
  P[0] = "";
  P[1] = ".ga";
  P[2] = "folder";
  P[3] = "/";
  P[4] = "model";
  P[5] = "noTexLoad";
  P[6] = ".cmp";
  P[7] = ".g";
  P[8] = ".gs";
  P[9] = ".tpl";
  P[10] = "%s \202\252\202\310\202\242\201I\201I\201I\012";
  P[11] = "Model";
  P[12] = "string compare: pos > len\012";
  P[13] = "basic_string::substr pos out of range\012";
  P[14] = "basic_string::assign pos out of range";
  P[15] = "basic_string::append pos out of range";
  P[16] = "string constructor: n > max_size\012";
  P[17] = "string copy constructor: pos > str len\012";
  P[18] = "basic_string::length error.  Resizing out of range\012";
  P[19] = "Memory allocation failure";
  P[20] = "basic_string::replace pos out of range\012";
  P[21] = "basic_string::length error\012";
  P[22] = "tree::insert length error\012";
}

#pragma cplusplus on
#include "game/alloc.h"
#ifdef __MWERKS__
extern "C" void __dl__FPv(void *OBJECT);
// the string as the tree at the end of this file has it, with its copy constructor and destructor in the class. the destructor has to
// keep the name of the real one, so the class of str.h goes by TextStr in this file
#include "game/widget/iterator_category.h"
struct Str;
extern "C" void StrInitRange(Str *TEXT, const char *BEGIN, const char *END, const Alloc *ALLOCATOR, const Category &TAG);

struct Str {
  u32 SIZE;
  u32 CAP;
  char *DATA;
  void init_tag(const char *BEGIN, const char *END, const Alloc &A, Category TAG) {
    StrInitRange(this, BEGIN, END, &A, TAG);
  }
  void init_range(const char *BEGIN, u32 LENGTH, u32 CAPACITY, const Alloc &A) {
    CAP = CAPACITY;
    init_tag(BEGIN, BEGIN + LENGTH, A, category(BEGIN));
  }
  Alloc allocator() const { return Alloc(); }
  Str(const Str &FROM) {
    init_range(FROM.DATA, FROM.SIZE, FROM.CAP, FROM.allocator());
  }
  const char *chars() const { return DATA; }
  ~Str() {
    if (DATA) {
      __dl__FPv(DATA);
    }
  }
};
typedef Str KeyStr;
#define Str TextStr
#endif
#include "game/system/cache_flags.h"
#include "game/window_and_item_vtbl.h"
#include "game/game_new.h"
#include "game/widget/tex_db_record.h"
#include "game/widget/msl_vectors.h"
#include "game/widget/model_widget.h"
#include "game/str_class_views.h"
#include "game/widget/texdb_class_views.h"
#include "game/proto/debug_functions.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/model_functions.h"
#include "game/proto/menu_and_prompt_slots.h"
#include "game/proto/file_cache.h"
#include "game/proto/scene_model.h"
#include "game/proto/widget.h"
#ifndef __MWERKS__
#include "game/widget/str_assign.h"
#include "game/widget/layer_functions.h"
#include "game/widget/layout_functions.h"
#include "game/str_lifecycle.h"
#include "game/proto/GActor.h"
#include "game/proto/tex_db.h"
#ifdef PORT_AURORA
#include <new>
#else
inline void *operator new(PORT_SIZE_T, void *STORAGE) { return STORAGE; }
#endif
#endif

// the models of a layout, "Model" in its file: the skeleton, the shape and the textures, with all motions by their name

// the value LAYER has for a model, which nothing draws
#define MODEL_LAYER -0x30

#ifdef __MWERKS__
#define WIDGET_OF(MODEL) (&(MODEL)->BASE)
#else
#define WIDGET_OF(MODEL) (MODEL)
#endif

#ifdef __MWERKS__
struct MotionNode;
struct MotionTree;
#endif

extern "C" {
#ifdef __MWERKS__
void __ct__3StrFPCcRC5Alloc(TextStr *TEXT, const char *FROM, const Alloc *ALLOCATOR);
void __dt__3StrFv(TextStr *TEXT, s32 FLAGS);
#endif
#ifdef PORT_GAME_SDK
u32 strlen(const char *TEXT);
void *memcpy(void *TO, const void *FROM, u32 LENGTH);
int memcmp(const void *LEFT, const void *RIGHT, u32 LENGTH);
void abort(void);
int fprintf(void *STREAM, const char *FORMAT, ...);
#include <ansi_files.h>
#endif
void AnimRelease(void *MOTION);
void ActorDelete(struct GNode *NODE);
void ActorPrepare(Obj__34_8005EB40 *NODE);
void RbTreeBalance(RbNode *NODE, RbNode *ROOT);
void *WidgetDestroy(void *WIDGET, s16 FLAGS);
#ifdef __MWERKS__
GNode *GActorCreate(void);
Widget800DFFEC *WidgetCreate(Widget800DFFEC *WIDGET, struct ResIface *SOURCE, const StrRaw *CLASS, const StrRaw *NAME, const StrRaw *LAYER);
void *__nw__FUl(u32 SIZE);
Str StrConcat(const Str &FIRST, const Str &SECOND);
Str StrConcatChars(const Str &TEXT, const char *MORE);
void *StrAssignChars(void *TEXT, sptr FROM, u32 LENGTH);
StrBytes *StrAssign(StrBytes *TEXT, const StrBytes *FROM, u32 START, u32 LENGTH);
s32 StrCompare(const void *TEXT, u32 START, u32 LENGTH, const char *WITH, u32 WITH_LENGTH);
StrRaw *StrAppend(StrRaw *TEXT, const StrRaw *MORE, u32 START, u32 LENGTH);
void *StrVectorDestroy(void *VECTOR, s16 FLAGS);
StrPair800D6218 *StrTreeGetEntry(StrTree800D6218 *TREE, const Str *KEY);
Str StrSubstring(const Str &TEXT, u32 START, u32 LENGTH);
void StrTreeDeleteNodes(void *TREE, RbNode *NODE);
Str LayoutGetMotionPrefix(void *LAYOUT);
WidgetMotionPair *MotionTreeFind(MotionTree *TREE, const KeyStr *KEY);
void RbTreeNext(RbNode **AT);
void MotionTreeFree(MotionTree *TREE, MotionNode *NODE);
void MotionTreeClear(WidgetModelTree *TREE);
extern u8 MODEL_VTABLE[];
void MotionTreeInit(WidgetModelTree *TREE, const NoAllocator &COMPARATOR, const NoAllocator &ALLOCATOR);
void StrTreeInit(StrTree800D6218 *TREE, const NoAllocator &COMPARATOR, const NoAllocator &ALLOCATOR);
#endif
extern char lbl_803750F8; // the zero at the end of a string
}

#ifdef __MWERKS__
inline TextStr::TextStr(const char *FROM, const Alloc &ALLOCATOR) { __ct__3StrFPCcRC5Alloc(this, FROM, &ALLOCATOR); }
inline TextStr::~TextStr() { __dt__3StrFv(this, -1); }
#endif

static inline const StrRaw *raw_of(const Str &TEXT) {
  return (const StrRaw *)&TEXT;
}

static inline void set_text(Str *TEXT, const char *FROM) {
  StrAssignChars(TEXT, (sptr)FROM, strlen(FROM));
}

static inline void set_text(Str *TEXT, const Str &FROM) {
  StrAssign((StrBytes *)TEXT, (const StrBytes *)&FROM, 0, -1);
}

// 0 when they are the same
static inline s32 compare(const Str *TEXT, const char *WITH) {
  u32 LENGTH = strlen(WITH);
  return StrCompare(TEXT, 0, TEXT->a, WITH, LENGTH);
}

static inline u8 file_exists(const Str &PATH) {
  return (u16)CacheGetFlagsOrDisc(StrChars(&PATH)) != CACHE_NOT_FOUND;
}

#ifdef __MWERKS__
// the tree of the original, one class on the other. of the destructors only the last does something
struct FileTreeBase : StrTree800D6218 {
  ~FileTreeBase() { if (HEAD.l != NULL) StrTreeDeleteNodes(this, HEAD.l); }
};
struct FileTree : FileTreeBase { ~FileTree() {} };
#endif

#ifndef __MWERKS__
// the entry of a motion, a new one without a motion when the model doesn't have it. the original does this in MotionTreeFind
static WidgetMotionNode *model_entry(WidgetModelTree *TREE, const StrRaw *KEY) {
  RbNode *PARENT = &TREE->HEAD;
  RbNode **EDGE = &PARENT->l;
  while (*EDGE != NULL) {
    PARENT = *EDGE;
    WidgetMotionNode *NODE = (WidgetMotionNode *)PARENT;
    u32 COMMON = KEY->size < NODE->PAIR.KEY.size ? KEY->size : NODE->PAIR.KEY.size;
    s32 DIFF = COMMON != 0 ? memcmp(KEY->data, NODE->PAIR.KEY.data, COMMON) : 0;
    if (DIFF == 0) {
      if (KEY->size == NODE->PAIR.KEY.size) {
        return NODE;
      }
      DIFF = KEY->size < NODE->PAIR.KEY.size ? -1 : 1;
    }
    EDGE = DIFF < 0 ? &PARENT->l : &PARENT->r;
  }
  if (TREE->COUNT == 0xFFFFFFFFu) {
    abort();
  }
  WidgetMotionNode *NODE = (WidgetMotionNode *)__nw__FUl(sizeof(*NODE));
  if (NODE == NULL) {
    abort();
  }
  *NODE = {};
  StrAppend(&NODE->PAIR.KEY, KEY, 0, -1);
  rbSetParent(&NODE->LINK, PARENT);
  *EDGE = &NODE->LINK;
  RbTreeBalance(&NODE->LINK, TREE->HEAD.l);
  ++TREE->COUNT;
  return NODE;
}

static void release_model_motions(RbNode *LINK) {
  if (LINK != NULL) {
    release_model_motions(LINK->l);
    WidgetMotionNode *NODE = (WidgetMotionNode *)LINK;
    if (NODE->PAIR.MOTION != NULL) AnimRelease(NODE->PAIR.MOTION);
    release_model_motions(LINK->r);
  }
}

static void free_model_nodes(RbNode *LINK) {
  if (LINK == NULL) {
    return;
  }
  free_model_nodes(LINK->l);
  free_model_nodes(LINK->r);
  WidgetMotionNode *NODE = (WidgetMotionNode *)LINK;
  port_str_destroy(&NODE->PAIR.KEY, -1);
  __dl__FPv(NODE);
}

// the functions below with the string class, as mwcc declares them above
inline Str LayoutGetMotionPrefix(void *LAYOUT) {
  StrRaw PREFIX;
  LayoutGetMotionPrefix(&PREFIX, static_cast<Layout800E8D50 *>(LAYOUT));
  return port_str_adopt(PREFIX);
}

inline Str StrSubstring(const Str &TEXT, u32 START, u32 LENGTH) {
  StrRaw PART;
  StrSubstring(&PART, raw_of(TEXT), START, LENGTH);
  return port_str_adopt(PART);
}
#endif

#ifdef __MWERKS__
struct Pair {
  KeyStr KEY;
  s32 MOTION;
  Pair(const KeyStr &K, s32 M) : KEY(K), MOTION(M) {}
};

struct MotionNode {
  MotionNode *LEFT;
  MotionNode *RIGHT;
  uptr PARENT;
  Pair PAIR;
};

struct MotionTree {
  u32 SIZE;
  MotionNode *ROOT;
  s32 COMPARATOR;
  MotionNode *FIRST;
};

// what the library calls on the way to free a node, empty or nearly so
extern "C" {
// empty, probably a constructor of the node allocator
inline void MotionTreeNodeAllocatorNop(void *) {}
// empty, probably a constructor of the pair allocator
inline void MotionTreePairAllocatorNop(MotionTree *) {}
inline void MotionTreeFreeNode(void *ALLOCATOR, MotionNode *NODE, s32 COUNT) { __dl__FPv(NODE); }
inline void *MotionTreeGetNodeAllocator(MotionTree *TREE) { MotionTreeNodeAllocatorNop(&TREE->ROOT); return &TREE->ROOT; }
inline void MotionTreeDestroyPair(void *ALLOCATOR, Pair *PAIR) { PAIR->~Pair(); }
inline void *MotionTreeGetPairAllocator(MotionTree *TREE) { MotionTreePairAllocatorNop(TREE); return TREE; }
}
#endif

extern "C" {
#pragma use_lmw_stmw on

// adds the motion in the file FOLDER.ga under the name KEY
#ifdef __MWERKS__
void ModelAddMotion(Widget800DE674 *MODEL, const StrRaw *KEY, const StrRaw *FILE) {
  Str PATH;
  char *CHARS;
  WidgetMotionPair *PAIR;

  set_text(&PATH, StrConcatChars(*(const Str *)FILE, ".ga"));
  CHARS = StrChars(&PATH);
  PAIR = MotionTreeFind((MotionTree *)&MODEL->MOTIONS, (const KeyStr *)KEY);
  PAIR->MOTION = (Anim8006387C *)AnimLoad(CHARS);
}
#else
void ModelAddMotion(Widget800DE674 *MODEL, const StrRaw *KEY, const StrRaw *FILE) {
  StrRaw PATH = {};
  StrAppend(&PATH, FILE, 0, -1);
  StrAppendChars(&PATH, (sptr)".ga", 3);
  model_entry(&MODEL->MOTIONS, KEY)->PAIR.MOTION = (struct Anim8006387C *)AnimLoad(PATH.data);
  port_str_destroy(&PATH, -1);
}
#endif

// the file of a motion. the original returns the characters of a copy that it has just freed
#ifdef __MWERKS__
sptr ModelGetMotionFile(void *OBJECT, void *KEY) {
  Str FILE;
  set_text(&FILE, *(const Str *)&StrTreeGetEntry(&((Widget800DE674 *)OBJECT)->ALIASES, (const Str *)KEY)->VALUE);
  return (sptr)StrChars(&FILE);
}
#else
sptr ModelGetMotionFile(void *OBJECT, void *KEY) {
  Widget800DE674 *MODEL = (Widget800DE674 *)OBJECT;
  StrPair800D6218 *PAIR = StrTreeGetEntry(&MODEL->ALIASES, (const StrRaw *)KEY);
  return (sptr)StrChars(&PAIR->VALUE);
}
#endif

// a motion by its name, NULL when the model doesn't have it
#ifdef __MWERKS__
void *ModelGetMotion(void *OBJECT, const StrRaw *KEY) {
  return MotionTreeFind((MotionTree *)&((Widget800DE674 *)OBJECT)->MOTIONS, (const KeyStr *)KEY)->MOTION;
}
#else
void *ModelGetMotion(Widget800DE674 *MODEL, const StrRaw *KEY) {
  return model_entry(&MODEL->MOTIONS, KEY)->PAIR.MOTION;
}
#endif

// frees a node that was made from the model. what belongs to the model stays, but textures that were loaded for the node alone go too
#ifdef __MWERKS__
void ModelDeleteNode(void *OBJECT, void *ACTOR) {
  Widget800DE674 *MODEL = (Widget800DE674 *)OBJECT;
  GNode *NODE = (GNode *)ACTOR;
  ResFixHdr *SHARED;
  ResFixHdr *OWN;

  NODE->SKELETON = 0;
  NODE->MODEL = 0;
  NODE->ANIMATION = 0;
  SHARED = MODEL->TEXTURES;
  if (SHARED != 0) {
    OWN = NODE->TEXTURES;
    if (OWN == SHARED) {
      TexturesRelease(OWN);
      NODE->TEXTURES = 0;
    }
  }
  ActorDelete(NODE);
}
#else
void ModelDeleteNode(void *OBJECT, void *ACTOR) {
  Widget800DE674 *MODEL = (Widget800DE674 *)OBJECT;
  GNode *NODE = (GNode *)ACTOR;
  NODE->SKELETON = NULL;
  NODE->MODEL = NULL;
  NODE->ANIMATION = NULL;
  if (MODEL != NULL && MODEL->TEXTURES != NULL && NODE->TEXTURES == MODEL->TEXTURES) {
    TexturesRelease(NODE->TEXTURES);
    NODE->TEXTURES = NULL;
  }
  ActorDelete(NODE);
}
#endif

// a node that shows the model
void *ModelCreateNode(void *OBJECT) {
  Widget800DE674 *MODEL = (Widget800DE674 *)OBJECT;
  GNode *NODE = GActorCreate();
  GInfo *SKELETON;
  void *SHAPE;
  ResFixHdr *TEXTURES;

  if (NODE != NULL) {
    SKELETON = (GInfo *)MODEL->SKELETON;
    if (SKELETON != NULL) {
      NODE->SKELETON = SKELETON;
    }
    SHAPE = MODEL->SHAPE;
    if (SHAPE != NULL) {
      NODE->MODEL = SHAPE;
    }
    TEXTURES = MODEL->TEXTURES;
    if (TEXTURES != NULL) {
      NODE->TEXTURES = TEXTURES;
    }
    ActorPrepare((Obj__34_8005EB40 *)NODE);
  }
  return NODE;
}

#ifndef __MWERKS__
GNode *port_model_create_node(Widget800DE674 *MODEL) {
  return static_cast<GNode *>(ModelCreateNode(MODEL));
}
#endif

#ifdef __MWERKS__
// the destructor of a model, with its motions
void *ModelDestroy(u8 *OBJECT, s16 FLAGS) {
  RbNode *AT;
  RbNode *END;
  Widget800DE674 *MODEL = (Widget800DE674 *)OBJECT;

  if (OBJECT != NULL) {
    MODEL->BASE.VT = VTABLE_ADDRESS_8028E1BC(MODEL_VTABLE);
    if (MODEL->SKELETON != NULL) SkeletonRelease(MODEL->SKELETON);
    if (MODEL->SHAPE != NULL) ModelRelease(MODEL->SHAPE);
    END = &MODEL->MOTIONS.HEAD;
    for (AT = MODEL->MOTIONS.LINKS.FIRST; AT != END; RbTreeNext(&AT)) {
      if (((WidgetMotionNode *)AT)->PAIR.MOTION != NULL) AnimRelease(((WidgetMotionNode *)AT)->PAIR.MOTION);
    }
    MotionTreeClear(&MODEL->MOTIONS);
    if (MODEL->ARCHIVE != NULL) CacheRelease(MODEL->ARCHIVE);
    ((FileTree *)&MODEL->ALIASES)->~FileTree();
    if (&MODEL->MOTIONS != NULL) {
      if (&MODEL->MOTIONS != NULL) {
        if (END->l != NULL) MotionTreeFree((MotionTree *)&MODEL->MOTIONS, (MotionNode *)END->l);
      }
    }
    WidgetDestroy(OBJECT, 0);
    if (FLAGS > 0) __dl__FPv(OBJECT);
  }
  return OBJECT;
}
#else
// the destructor of a model, with its motions
void *ModelDestroy(u8 *OBJECT, s16 FLAGS) {
  Widget800DE674 *MODEL = static_cast<Widget800DE674 *>(static_cast<void *>(OBJECT));
  if (FLAGS > 0) {
    delete MODEL;
  } else if (MODEL != NULL) {
    MODEL->~Widget800DE674();
  }
  return OBJECT;
}
}

Widget800DE674::~Widget800DE674() {
  if (SKELETON != NULL) SkeletonRelease(SKELETON);
  if (SHAPE != NULL) ModelRelease(SHAPE);
  release_model_motions(MOTIONS.HEAD.l);
  free_model_nodes(MOTIONS.HEAD.l);
  if (ARCHIVE != NULL) CacheRelease(ARCHIVE);
  port_str_tree_destroy(&ALIASES);
}

extern "C" {
#endif

#ifdef __MWERKS__
static inline void start_motions(WidgetModelTree *TREE) {
  NoAllocator COMPARATOR;
  NoAllocator ALLOCATOR;
  MotionTreeInit(TREE, COMPARATOR, ALLOCATOR);
}

static inline void start_files(StrTree800D6218 *TREE) {
  NoAllocator COMPARATOR;
  NoAllocator ALLOCATOR;
  StrTreeInit(TREE, COMPARATOR, ALLOCATOR);
}
#endif

static inline void add_motion(Widget800DE674 *MODEL, const Str *NAME, char *PATH) {
#ifdef __MWERKS__
  WidgetMotionPair *PAIR = MotionTreeFind((MotionTree *)&MODEL->MOTIONS, (const KeyStr *)NAME);
#else
  WidgetMotionPair *PAIR = &model_entry(&MODEL->MOTIONS, raw_of(*NAME))->PAIR;
#endif
  PAIR->MOTION = (Anim8006387C *)AnimLoad(PATH);
}

static inline void add_file(Widget800DE674 *MODEL, const Str *NAME, const char *PATH) {
#ifdef __MWERKS__
  set_text((Str *)&StrTreeGetEntry(&MODEL->ALIASES, NAME)->VALUE, PATH);
#else
  set_text((Str *)&StrTreeGetEntry(&MODEL->ALIASES, raw_of(*NAME))->VALUE, PATH);
#endif
}

static inline s32 number_of(const CfgVal &VALUE) {
  s32 NUMBER = VALUE.i;
  return NUMBER;
}

static inline u8 same_text(const Str &LEFT, const Str &RIGHT) {
  u8 SAME = 0;
  if (LEFT.a == RIGHT.a && StrCompare(&LEFT, 0, LEFT.a, RIGHT.p, RIGHT.a) == 0) SAME = 1;
  return SAME;
}

// whether the layout wants the motion NAME: only those that begin with its MOTION_PREFIX, or all without one
static inline u8 is_wanted(void *LAYOUT, const Str &NAME) {
  Str PREFIX;
  Str START;

  set_text(&PREFIX, LayoutGetMotionPrefix(LAYOUT));
  if (compare(&PREFIX, "") == 0) {
    return 1;
  }
  set_text(&START, StrSubstring(NAME, 0, PREFIX.a));
  if (same_text(PREFIX, START)) {
    return 1;
  }
  return 0;
}

// loads the files of a model by its entry in a layout file: "folder" and "model" are the path of the .cmp, .g, .gs and .tpl file, and
// each row behind them is a motion, its name and its .ga file in the folder
#ifdef __MWERKS__
Widget800DE674 *ModelCreateFromConfig(Widget800DE674 *MODEL, void *SOURCE, void *CONFIG) {
#else
static void read_model(Widget800DE674 *MODEL, Rec800C9A50 *CONFIG) {
#endif
#ifdef __MWERKS__
  WidgetCreateFromConfig(&MODEL->BASE, (struct ResIface *)SOURCE, CONFIG);
  MODEL->BASE.VT = VTABLE_ADDRESS_8028E1BC(MODEL_VTABLE);
  start_motions(&MODEL->MOTIONS);
  start_files(&MODEL->ALIASES);
#endif
  // nothing is ever put into it, the original has it too
  VecStr800CA9F0 NAMES;
  NAMES.CAP = 0;
  NAMES.SIZE = 0;
  NAMES.DATA = 0;
  {
    Str FOLDER;
    Str FOLDER_NAME;
    Str NAME;
    Str MOTION_PATH;
    Str PATH;
    s32 NO_TEXTURES;

    WIDGET_OF(MODEL)->LAYER = MODEL_LAYER;
    WIDGET_OF(MODEL)->F3C = 0;
    set_text(&FOLDER_NAME, TexDbFind(CONFIG, Str("folder")).s);
    if (compare(&FOLDER_NAME, "") != 0) {
      StrAppend((StrRaw *)&FOLDER, raw_of(StrConcatChars(FOLDER_NAME, "/")), 0, -1);
    }
    set_text(&NAME, TexDbFind(CONFIG, Str("model")).s);
    NO_TEXTURES = number_of(TexDbFind(CONFIG, Str("noTexLoad")));
    set_text(&PATH, StrConcatChars(StrConcat(FOLDER, NAME), ".cmp"));
    if (file_exists(PATH)) {
      MODEL->ARCHIVE = CacheLoad(StrChars(&PATH));
    } else {
      MODEL->ARCHIVE = 0;
    }
    set_text(&PATH, StrConcatChars(StrConcat(FOLDER, NAME), ".g"));
    MODEL->SKELETON = SkeletonLoad(StrChars(&PATH));
    set_text(&PATH, StrConcatChars(StrConcat(FOLDER, NAME), ".gs"));
    MODEL->SHAPE = ModelLoad(StrChars(&PATH));
    if (NO_TEXTURES) {
      MODEL->TEXTURES = 0;
    } else {
      set_text(&PATH, StrConcatChars(StrConcat(FOLDER, NAME), ".tpl"));
      MODEL->TEXTURES = TexturesLoad(StrChars(&PATH));
    }
    {
      Str MOTION;
      while ((u8)TexDbNextRow(CONFIG)) {
        set_text(&MOTION, TexDbGetName(CONFIG));
        const CfgVal &FILE = TexDbGetValue(CONFIG);
        set_text(&MOTION_PATH, StrConcatChars(StrConcatChars(FOLDER, FILE.s), ".ga"));
        if (is_wanted(WIDGET_OF(MODEL)->RES, MOTION)) {
          if (file_exists(MOTION_PATH)) {
            add_motion(MODEL, &MOTION, StrChars(&MOTION_PATH));
          } else {
            DebugPrint("%s \202\252\202\310\202\242\201I\201I\201I\012", StrChars(&MOTION_PATH));
          }
          add_file(MODEL, &MOTION, TexDbGetValue(CONFIG).s);
        }
      }
    }
  }
  StrVectorDestroy(&NAMES, 0);
#ifdef __MWERKS__
  return MODEL;
#endif
}

#ifndef __MWERKS__
Widget800DE674 *ModelCreateFromConfig(Widget800DE674 *MODEL, ResIface *SOURCE, void *CONFIG) {
  return ::new (MODEL) Widget800DE674(SOURCE, static_cast<Rec800C9A50 *>(CONFIG));
}
#endif

// makes a model with a name from the .cmp, .g, .gs and .tpl file at the path FILE, without any motion
#ifdef __MWERKS__
Widget800DE674 *ModelCreate(Widget800DE674 *MODEL, struct ResIface *SOURCE, const StrRaw *LABEL, const StrRaw *FILE) {
  WidgetCreate(&MODEL->BASE, SOURCE, raw_of(Str("Model")), LABEL, raw_of(Str("")));
  MODEL->BASE.VT = VTABLE_ADDRESS_8028E1BC(MODEL_VTABLE);
  start_motions(&MODEL->MOTIONS);
  start_files(&MODEL->ALIASES);
  {
    Str PATH;
    MODEL->BASE.LAYER = MODEL_LAYER;
    MODEL->BASE.F3C = 0;
    set_text(&PATH, StrConcatChars(*(const Str *)FILE, ".cmp"));
    if (file_exists(PATH)) {
      MODEL->ARCHIVE = CacheLoadWithFlags(StrChars(&PATH), CACHE_KEEP_IN_ARAM);
    } else {
      MODEL->ARCHIVE = 0;
    }
    set_text(&PATH, StrConcatChars(*(const Str *)FILE, ".g"));
    MODEL->SKELETON = SkeletonLoad(StrChars(&PATH));
    set_text(&PATH, StrConcatChars(*(const Str *)FILE, ".gs"));
    MODEL->SHAPE = ModelLoad(StrChars(&PATH));
    set_text(&PATH, StrConcatChars(*(const Str *)FILE, ".tpl"));
    MODEL->TEXTURES = TexturesLoad(StrChars(&PATH));
  }
  return MODEL;
}
#else
Widget800DE674 *ModelCreate(Widget800DE674 *MODEL, struct ResIface *SOURCE, const StrRaw *LABEL, const StrRaw *FILE) {
  return ::new (MODEL) Widget800DE674(static_cast<ResIface *>(SOURCE), *LABEL, *FILE);
}
}

Widget800DE674::Widget800DE674(ResIface *SOURCE, Rec800C9A50 *CONFIG)
  : Widget800DFFEC(SOURCE, CONFIG), ARCHIVE(NULL), SKELETON(NULL), SHAPE(NULL), TEXTURES(NULL), MOTIONS(), ALIASES() {
  StrTreeInit(&ALIASES);
  read_model(this, CONFIG);
}

static StrRaw model_class_name() {
  const StrRaw NAME = {5, 5, const_cast<char *>("Model")};
  return NAME;
}

Widget800DE674::Widget800DE674(ResIface *SOURCE, const StrRaw &LABEL, const StrRaw &FILE)
  : Widget800DFFEC(SOURCE, model_class_name(), LABEL, StrRaw()), ARCHIVE(NULL), SKELETON(NULL), SHAPE(NULL), TEXTURES(NULL),
    MOTIONS(), ALIASES() {
  StrTreeInit(&ALIASES);
  LAYER = MODEL_LAYER;
  F3C = 0;
  StrRaw PATH = {};
  port_str_assign(&PATH, &FILE);
  StrAppendChars(&PATH, (sptr)".cmp", 4);
  ARCHIVE = (u16)CacheGetFlagsOrDisc(PATH.data) != CACHE_NOT_FOUND ? CacheLoadWithFlags(PATH.data, CACHE_KEEP_IN_ARAM) : NULL;
  port_str_assign(&PATH, &FILE);
  StrAppendChars(&PATH, (sptr)".g", 2);
  SKELETON = SkeletonLoad(PATH.data);
  port_str_assign(&PATH, &FILE);
  StrAppendChars(&PATH, (sptr)".gs", 3);
  SHAPE = ModelLoad(PATH.data);
  port_str_assign(&PATH, &FILE);
  StrAppendChars(&PATH, (sptr)".tpl", 4);
  TEXTURES = TexturesLoad(PATH.data);
  port_str_destroy(&PATH, -1);
}

extern "C" {
#endif

// the search in the tree of the motions. it adds an entry without a motion when the name isn't there

static inline char *message_at(u32 OFFSET) {
  char *MESSAGE = "";
  MESSAGE += OFFSET;
  return MESSAGE;
}
}

// matching note: the capacity passed as an extra init_range parameter, similar classes use a copy constructor instead
// it changes no behaviour, plainer code compiles to different instructions
template <class T> static inline const T &smaller(const T &LEFT, const T &RIGHT) {
  return (RIGHT < LEFT) ? RIGHT : LEFT;
}

#ifdef __MWERKS__
static inline s32 compare_key(const KeyStr *TEXT, u32 START, u32 LENGTH, const char *WITH, u32 WITH_LENGTH) {
  if (START > TEXT->SIZE) {
    // "string compare: pos > len"
    fprintf(PORT_MSL_STREAM(&__files._stderr, stderr), message_at(0x46));
    abort();
  }
  u32 PART = smaller(TEXT->SIZE - START, LENGTH);
  s32 RESULT = memcmp(TEXT->DATA + START, WITH, smaller(PART, WITH_LENGTH));
  if (RESULT == 0) {
    if (PART < WITH_LENGTH) {
      RESULT = -1;
    } else if (PART == WITH_LENGTH) {
      RESULT = 0;
    } else {
      RESULT = 1;
    }
  }
  return RESULT;
}

extern "C" {
MotionNode *MotionTreeInsert(MotionTree *TREE, MotionNode *PARENT, u8 IS_LEFT, u8 IS_FIRST, const Pair &PAIR);

#pragma push
#pragma opt_propagation off
WidgetMotionPair *MotionTreeFind(MotionTree *TREE, const KeyStr *KEY) {
  MotionNode *NOT_ABOVE = 0;
  MotionNode *PARENT = (MotionNode *)&TREE->ROOT;
  u8 IS_LEFT = 1;
  u8 IS_FIRST = 1;
  MotionNode *AT = TREE->ROOT;

  while (AT) {
    PARENT = AT;
    if (compare_key(KEY, 0, KEY->SIZE, AT->PAIR.KEY.chars(), AT->PAIR.KEY.SIZE) < 0) {
      AT = AT->LEFT;
      IS_LEFT = 1;
    } else {
      NOT_ABOVE = AT;
      AT = AT->RIGHT;
      IS_LEFT = 0;
      IS_FIRST = 0;
    }
  }
  if (NOT_ABOVE != 0) {
    u32 LENGTH = NOT_ABOVE->PAIR.KEY.SIZE;
    const char *DATA = KEY->chars();
    if (compare_key(&NOT_ABOVE->PAIR.KEY, 0, LENGTH, DATA, KEY->SIZE) >= 0) {
      goto FOUND;
    }
  }
  return (WidgetMotionPair *)&MotionTreeInsert(TREE, PARENT, IS_LEFT, IS_FIRST, Pair(*KEY, 0))->PAIR;
FOUND:
  return (WidgetMotionPair *)&NOT_ABOVE->PAIR;
}
#pragma pop
}
#endif

extern "C" {
// the next node of a tree in the order of the names
void RbTreeNext(RbNode **AT) {
  RbNode *NODE = (*AT)->r;

  if (NODE != NULL) {
    while (NODE->l != NULL) {
      NODE = NODE->l;
    }
    *AT = NODE;
    return;
  }
  {
    RbNode *CHILD;
    while (CHILD = *AT, NODE = rbGetParent(CHILD), CHILD != NODE->l) {
      *AT = NODE;
    }
    *AT = NODE;
  }
}

#ifdef __MWERKS__
// frees NODE and all below it
#pragma push
#pragma opt_propagation off
void MotionTreeFree(MotionTree *TREE, MotionNode *NODE) {
  if (NODE->LEFT) MotionTreeFree(TREE, NODE->LEFT);
  if (NODE->RIGHT) MotionTreeFree(TREE, NODE->RIGHT);
  MotionTreeDestroyPair(MotionTreeGetPairAllocator(TREE), &NODE->PAIR);
  MotionTreeFreeNode(MotionTreeGetNodeAllocator(TREE), NODE, 1);
}
#pragma pop
#endif

// takes everything out of the tree
#ifdef __MWERKS__
void MotionTreeClear(WidgetModelTree *TREE) {
  if (TREE->HEAD.l != NULL) {
    MotionTreeFree((MotionTree *)TREE, (MotionNode *)TREE->HEAD.l);
    TREE->COUNT = 0;
    TREE->HEAD.l = 0;
    TREE->LINKS.FIRST = &TREE->HEAD;
  }
}
#else
void MotionTreeClear(WidgetModelTree *TREE) {
  free_model_nodes(TREE->HEAD.l);
  *TREE = {};
}
#endif

// makes an empty tree
#ifdef __MWERKS__
void MotionTreeInit(WidgetModelTree *TREE, const NoAllocator &COMPARATOR, const NoAllocator &ALLOCATOR) {
  TREE->COUNT = 0;
  TREE->HEAD.l = 0;
  TREE->LINKS.COMPARATOR = COMPARATOR.EMPTY;
  TREE->LINKS.FIRST = &TREE->HEAD;
}
#endif

// adds a node below PARENT with a copy of PAIR and balances the tree
#ifdef __MWERKS__
MotionNode *MotionTreeInsert(MotionTree *TREE, MotionNode *PARENT, u8 IS_LEFT, u8 IS_FIRST, const Pair &PAIR) {
  MotionNode *NODE;
  Pair *TO;
  StrRaw *KEY;
  const StrRaw *FROM = (const StrRaw *)&PAIR.KEY;
  u32 LENGTH;
  char *BEGIN;
  char *END;
  char *BUFFER;

  if (TREE->SIZE > 0xFFFFFFFEU) {
    fprintf(PORT_MSL_STREAM(&__files._stderr, stderr), "tree::insert length error\012");
    abort();
  }
  NODE = (MotionNode *)__nw__FUl(sizeof(MotionNode));
  if (NODE == NULL) {
    fprintf(PORT_MSL_STREAM(&__files._stderr, stderr), "Memory allocation failure");
    abort();
  }
  TO = &NODE->PAIR;
  KEY = (StrRaw *)&TO->KEY;
  if (KEY != NULL) {
    KEY->cap = FROM->cap;
    BEGIN = FROM->data;
    END = BEGIN + FROM->size;
    KEY->data = 0;
    KEY->size = 0;
    KEY->cap = 0;
    if (BEGIN != END) {
      LENGTH = END - BEGIN;
      KEY->cap = (LENGTH + 3) - (LENGTH & 3);
      BUFFER = (char *)__nw__FUl(KEY->cap + 1);
      if (BUFFER == NULL) {
        fprintf(PORT_MSL_STREAM(&__files._stderr, stderr), "Memory allocation failure");
        abort();
      }
      KEY->data = BUFFER;
      memcpy(KEY->data, BEGIN, LENGTH);
      KEY->size = LENGTH;
      KEY->data[LENGTH] = lbl_803750F8;
    }
    TO->MOTION = PAIR.MOTION;
  }
  NODE->RIGHT = 0;
  NODE->LEFT = 0;
  NODE->PARENT = (uptr)PARENT | (NODE->PARENT & 1);
  if (IS_LEFT) {
    PARENT->LEFT = NODE;
  } else {
    PARENT->RIGHT = NODE;
  }
  TREE->SIZE++;
  RbTreeBalance((RbNode *)NODE, (RbNode *)TREE->ROOT);
  if (IS_FIRST) {
    TREE->FIRST = NODE;
  }
  return NODE;
}
#endif
}
