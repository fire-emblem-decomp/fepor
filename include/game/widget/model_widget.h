// the model widget class ModelCreateFromConfig constructs (address-based name): the widget base plus the model, texture and
// animation resources it loads from the layout entry's "folder" and "model" keys, and two containers
#ifndef GAME_MODEL_WIDGET_H
#define GAME_MODEL_WIDGET_H
#include "game/widget/widget_record.h"

#include "game/battle/string_tree.h"

typedef struct WidgetModelTree {
  u32 COUNT;
  union {
    RbNode HEAD;
#ifdef __MWERKS__
    struct {
      RbNode *ROOT;
      u8 COMPARATOR;
      RbNode *FIRST;
    } LINKS;
#endif
  };
} WidgetModelTree;

typedef struct {
  StrRaw KEY;
  struct Anim8006387C *MOTION;
} WidgetMotionPair;

typedef struct {
  RbNode LINK;
  WidgetMotionPair PAIR;
} WidgetMotionNode;

#if !defined(__MWERKS__) && defined(__cplusplus)
PORT_CPP_BEGIN
struct Widget800DE674 : Widget800DFFEC {
  Widget800DE674(ResIface *SOURCE, Rec800C9A50 *CONFIG);
  Widget800DE674(ResIface *SOURCE, const StrRaw &LABEL, const StrRaw &FILE);
  virtual ~Widget800DE674();
#else
typedef struct Widget800DE674 {
  Widget800DFFEC BASE;
#endif
  u8 PAD44[4];
  void *ARCHIVE;   // the ".cmp" file with the files of the model, NULL when there is none
  void *SKELETON;  // the ".g" file
  void *SHAPE;     // the ".gs" file
  struct ResFixHdr *TEXTURES;  // the ".tpl" file, NULL with "noTexLoad"
  WidgetModelTree MOTIONS;   // the motions by their name
  StrTree800D6218 ALIASES;   // and the files they are in
#if !defined(__MWERKS__) && defined(__cplusplus)
};
PORT_CPP_END
#else
} Widget800DE674;
#endif

#ifdef __MWERKS__
PORT_LAYOUT(WidgetModelMemberOffsets, PORT_OFFSET(Widget800DE674, MOTIONS) == 0x58 &&
  PORT_OFFSET(Widget800DE674, ALIASES) == 0x68 && PORT_OFFSET(WidgetModelTree, HEAD) == 4 &&
  PORT_OFFSET(WidgetModelTree, LINKS.FIRST) == 0xc && PORT_OFFSET(WidgetMotionPair, MOTION) == 0xc)
PORT_LAYOUT(Widget800DE674SizeCheck, sizeof(Widget800DE674) == 0x78)
#endif

#ifndef __MWERKS__
struct ResIface;
PORT_C_BEGIN
Widget800DE674 *ModelCreateFromConfig(Widget800DE674 *MODEL, struct ResIface *RES, void *CONFIG);
void *ModelGetMotion(Widget800DE674 *MODEL, const StrRaw *KEY);
struct GNode *port_model_create_node(Widget800DE674 *MODEL);
PORT_C_END
#endif
#endif
