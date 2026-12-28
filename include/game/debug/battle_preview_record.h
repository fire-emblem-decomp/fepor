// the battle preview (E_BattlePreview), a tool of the developers that the game still has: windows from "ztool/" to look at a battle
// model and its animations, with any weapon, terrain, sky and effect, and to set up a whole fight
#ifndef GAME_BATTLE_PREVIEW_RECORD_H
#define GAME_BATTLE_PREVIEW_RECORD_H

#include "game/str.h"
#include "game/widget/msl_vectors.h"
#include "game/widget/layout_record.h"
#include "game/debug/tool_window_menu.h"

struct Actor8011848C;
struct Weapon8019B8E4;

extern "C" void *StrVectorDestroy(void *VECTOR, s16 FLAGS);

#ifdef __MWERKS__
extern "C" void __dl__FPv(void *OBJECT);

// the vectors of the original, one class on the other. of their destructors only the last does something
struct ArrayStorage {
  u32 CAP;
  u32 SIZE;
  Menu800D7AA0 **DATA;
  ~ArrayStorage() { if (DATA != NULL) __dl__FPv(DATA); }
};
struct ArrayBase : ArrayStorage { ~ArrayBase() {} };
struct EntryArray : ArrayBase { ~EntryArray() {} };

struct ValueStorage {
  u32 CAP;
  u32 SIZE;
  StrRaw *DATA;
  ~ValueStorage() { StrVectorDestroy(this, 0); }
};
struct Values : ValueStorage { ~Values() {} };
typedef Values PreviewNames;
#else
struct PreviewNames : VecStr800CA9F0 {
  ~PreviewNames() { StrVectorDestroy(this, 0); }
};
#endif

struct BattlePreview {
  void *ARCHIVE;  // zdbx.cmp, the packed layout files
  Layout800E8D50 *LAYOUT;
#ifdef __MWERKS__
  u8 PAD8[8];
#endif
  Actor8011848C *ACTOR;
#ifdef __MWERKS__
  u32 F14;
#endif
  Weapon8019B8E4 *WEAPON;
#ifdef __MWERKS__
  EntryArray PANES;
#else
  Menu800D7AA0 *PANES[10];
#endif
  s32 WINDOW_COUNT;  // the number of windows
  s32 FOCUS_INDEX;  // the place of FOCUS among them
  Menu800D7AA0 *FOCUS;
  // the files behind the rows of the lists
  PreviewNames MODELS, WEAPONS, TERRAINS, SKIES, EFFECTS;
  Str MODEL;   // the model of ACTOR
  Str CAMERA;  // the camera the pad moves
  u8 LIT;      // light falls on the model and its weapon
  u8 DONE;
  void *MOTIONS;  // the packed motions of the model for its kind of weapon
  ~BattlePreview();
};

#ifdef __MWERKS__
PORT_LAYOUT(BattlePreviewNativeSize, sizeof(BattlePreview) == 0x90 &&
  PORT_OFFSET(BattlePreview, ACTOR) == 0x10 && PORT_OFFSET(BattlePreview, PANES) == 0x1C &&
  PORT_OFFSET(BattlePreview, MODELS) == 0x34 && PORT_OFFSET(BattlePreview, MODEL) == 0x70)
#endif

#endif
