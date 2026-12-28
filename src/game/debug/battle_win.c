#include "m2c/m2c_prelude.h"
#include "game/widget/list_box_record.h"
#include "game/widget/drop_box_record.h"
#include "game/debug/battle_window.h"
#include "game/proto/debug_functions.h"
#include "game/proto/widget_functions.h"
#include "game/proto/drop_box.h"
#include "game/proto/tex_db.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
// the strings before those of this file, in the original's order. the function itself is stripped
static void tu_pool_lbl_8027BB40(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "%02d: ";
  P[5] = "\201@\201F";
  P[6] = "\201@";
  P[7] = "ztool/";
  P[8] = "battleWin.dbx";
  P[9] = "battleWin";
  P[10] = "ClassBoxL";
  P[11] = "ClassBoxR";
  P[12] = "ClassBoxS";
  P[13] = "TexBoxL";
  P[14] = "TexBoxR";
  P[15] = "TexBoxS";
  P[16] = "WeaponBoxL";
  P[17] = "WeaponBoxR";
  P[18] = "WeaponBoxS";
  P[19] = "TerrainBox";
  P[20] = "SkyBox";
  P[21] = "BgmBox";
  P[22] = "ActionBoxL";
  P[23] = "ActionBoxR";
  P[24] = "SkillBox";
  P[25] = "SkillBox2";
  P[26] = "ReturnFlag";
  P[27] = "LightFlag";
  P[28] = "DistanceBox";
  P[29] = "QuakeBox";
  P[30] = "ClassChgBox";
  P[31] = "SeqList";
  P[32] = "AddBtn";
  P[33] = "DeleteBtn";
  P[34] = "ClearBtn";
  P[35] = "OkBtn";
  P[36] = "CancelBtn";
  P[37] = "01: \215\266\201F\215U\214\202\201@\201@\201@\201F\226\275\222\206";
  P[38] = "02: \211E\201F\215U\214\202\201@\201@\201@\201F\226\275\222\206";
  P[39] = "basic_string::assign pos out of range";
  P[40] = "string constructor: n > max_size\012";
  P[41] = "basic_string::length error.  Resizing out of range\012";
  P[42] = "Memory allocation failure";
  P[43] = "basic_string::replace pos out of range\012";
  P[44] = "basic_string::length error\012";
}

#pragma cplusplus on
#include "game/str_lifecycle.h"
#include "game/debug/tool_window.h"
#include "game/proto/list_box.h"
#include "game/proto/battle_win.h"

// the window for a whole fight in the battle preview, "ztool/battleWin.dbx": the models, textures and weapons of the attacker (L), the
// defender (R) and the one who supports (S), the scene, and the list of what the two do one after the other

extern "C" {
#ifdef PORT_GAME_SDK
s32 sprintf(char *TEXT, const char *FORMAT, ...);
u32 strlen(const char *TEXT);
#endif
#ifdef __MWERKS__
char *DropBoxGetName(Widget8011DB70 *BOX);
void __dt__3StrFv(StrRaw *TEXT, s32 FLAGS);
extern u8 BATTLE_WIN_VTABLE[];
#endif

static inline void set_text(Str *TEXT, const char *FROM) {
  StrAssignChars(TEXT, (sptr)FROM, strlen(FROM));
}

static inline void add_text(Str *TEXT, const char *MORE) {
  StrAppendChars(TEXT, (sptr)MORE, strlen(MORE));
}

static inline StrRaw *raw_of(const Str &TEXT) {
  return (StrRaw *)&TEXT;
}

#pragma force_active on

// "add": puts the action the four boxes show at the end of the list, as "03: left: attack  skill". its value has the rows of the boxes in
// its four bytes
s32 BattleWinAdd(Win800E4ED4 *WINDOW, s32 X, s32 Y) {
  char NUMBER[0x30];
  Str TEXT;
  StrRaw COPY;
  s32 PLACE;
  s32 SIDE;
  s32 ACTION;
  s32 SKILL;
  s32 SKILL2;

  PLACE = ListBoxGetCount(BATTLE_WIN->SEQ_LIST) + 1;
  sprintf(NUMBER, "%02d: ", PLACE);
  set_text(&TEXT, NUMBER);
  add_text(&TEXT, DropBoxGetName(BATTLE_WIN->ACTION_BOX[0]));
  add_text(&TEXT, "\201@\201F");
  add_text(&TEXT, DropBoxGetName(BATTLE_WIN->ACTION_BOX[1]));
  add_text(&TEXT, "\201@");
  add_text(&TEXT, DropBoxGetName(BATTLE_WIN->ACTION_BOX[2]));
  add_text(&TEXT, "\201@");
  add_text(&TEXT, DropBoxGetName(BATTLE_WIN->ACTION_BOX[3]));
  SIDE = DropBoxGetSelected(BATTLE_WIN->ACTION_BOX[0]);
  ACTION = DropBoxGetSelected(BATTLE_WIN->ACTION_BOX[1]);
  SKILL = DropBoxGetSelected(BATTLE_WIN->ACTION_BOX[2]);
  SKILL2 = DropBoxGetSelected(BATTLE_WIN->ACTION_BOX[3]);
  StrCopy((StrBytes *)&COPY, (const StrBytes *)&TEXT);
  ListBoxAdd((char *)BATTLE_WIN->SEQ_LIST, &COPY,
    (u8)SIDE | ((u32)(u8)ACTION << 8) | ((u32)(u8)SKILL << 16) | ((u32)(u8)SKILL2 << 24));
  __dt__3StrFv(&COPY, -1);
  return 0;
}

void *BattleWinCreate(void *STORAGE, Layout800E8D50 *LAYOUT, s32 X, s32 Y) {
  G80375B68 *SCREEN = TOOL_WINDOW(G80375B68, STORAGE);
  Menu800D7AA0 *BASE = TOOL_BASE(SCREEN);

  ToolWinCreate(BASE, LAYOUT, X, Y, StrConcatChars(Str("ztool/"), "battleWin.dbx"), Str("battleWin"));
  TOOL_SET_VTABLE(SCREEN, BATTLE_WIN_VTABLE);
  SCREEN->CLASS_BOX[0] = TOOL_CONTROL(Widget8011DB70, SCREEN, "ClassBoxL");
  SCREEN->CLASS_BOX[1] = TOOL_CONTROL(Widget8011DB70, SCREEN, "ClassBoxR");
  SCREEN->CLASS_BOX[2] = TOOL_CONTROL(Widget8011DB70, SCREEN, "ClassBoxS");
  SCREEN->TEX_BOX[0] = TOOL_CONTROL(Widget8011DB70, SCREEN, "TexBoxL");
  SCREEN->TEX_BOX[1] = TOOL_CONTROL(Widget8011DB70, SCREEN, "TexBoxR");
  SCREEN->TEX_BOX[2] = TOOL_CONTROL(Widget8011DB70, SCREEN, "TexBoxS");
  SCREEN->WEAPON_BOX[0] = TOOL_CONTROL(Widget8011DB70, SCREEN, "WeaponBoxL");
  SCREEN->WEAPON_BOX[1] = TOOL_CONTROL(Widget8011DB70, SCREEN, "WeaponBoxR");
  SCREEN->WEAPON_BOX[2] = TOOL_CONTROL(Widget8011DB70, SCREEN, "WeaponBoxS");
  SCREEN->TERRAIN_BOX = TOOL_CONTROL(Widget8011DB70, SCREEN, "TerrainBox");
  SCREEN->SKY_BOX = TOOL_CONTROL(Widget8011DB70, SCREEN, "SkyBox");
  SCREEN->BGM_BOX = TOOL_CONTROL(Widget8011DB70, SCREEN, "BgmBox");
  SCREEN->ACTION_BOX[0] = TOOL_CONTROL(Widget8011DB70, SCREEN, "ActionBoxL");
  SCREEN->ACTION_BOX[1] = TOOL_CONTROL(Widget8011DB70, SCREEN, "ActionBoxR");
  SCREEN->ACTION_BOX[2] = TOOL_CONTROL(Widget8011DB70, SCREEN, "SkillBox");
  SCREEN->ACTION_BOX[3] = TOOL_CONTROL(Widget8011DB70, SCREEN, "SkillBox2");
  SCREEN->RETURN_FLAG = TOOL_CONTROL(Widget8011DB70, SCREEN, "ReturnFlag");
  SCREEN->LIGHT_FLAG = TOOL_CONTROL(Widget8011DB70, SCREEN, "LightFlag");
  SCREEN->DISTANCE_BOX = TOOL_CONTROL(Widget8011DB70, SCREEN, "DistanceBox");
  SCREEN->QUAKE_BOX = TOOL_CONTROL(Widget8011DB70, SCREEN, "QuakeBox");
  SCREEN->CLASS_CHG_BOX = TOOL_CONTROL(Widget8011DB70, SCREEN, "ClassChgBox");
  SCREEN->SEQ_LIST = TOOL_CONTROL(ListBox800DDC34, SCREEN, "SeqList");
  SCREEN->ADD = TOOL_CONTROL(Win800E4ED4, SCREEN, "AddBtn");
  SCREEN->REMOVE = TOOL_CONTROL(Win800E4ED4, SCREEN, "DeleteBtn");
  SCREEN->CLEAR = TOOL_CONTROL(Win800E4ED4, SCREEN, "ClearBtn");
  BASE->START_BUTTON = SCREEN->OK = TOOL_CONTROL(Win800E4ED4, SCREEN, "OkBtn");
  BASE->B_BUTTON = SCREEN->CANCEL = TOOL_CONTROL(Win800E4ED4, SCREEN, "CancelBtn");
  SCREEN->ADD->ON_CLICK = BattleWinAdd;
  SCREEN->REMOVE->ON_CLICK = BattleWinRemove;
  SCREEN->CLEAR->ON_CLICK = BattleWinClear;
  SCREEN->OK->ON_CLICK = BattleWinOk;
  SCREEN->CANCEL->ON_CLICK = BattleWinCancel;
  // "left: attack", "right: attack", both hits
  ListBoxAdd((char *)SCREEN->SEQ_LIST, raw_of(Str("01: \215\266\201F\215U\214\202\201@\201@\201@\201F\226\275\222\206")), 0);
  ListBoxAdd((char *)SCREEN->SEQ_LIST, raw_of(Str("02: \211E\201F\215U\214\202\201@\201@\201@\201F\226\275\222\206")), 1);
  DropBoxSelect(SCREEN->BGM_BOX, 1);
  BASE->BUTTONS[0][0] = TOOL_BUTTON(SCREEN->CLASS_BOX[0]);
  BASE->BUTTONS[0][1] = TOOL_BUTTON(SCREEN->CLASS_BOX[1]);
  BASE->BUTTONS[0][2] = TOOL_BUTTON(SCREEN->CLASS_BOX[2]);
  BASE->BUTTONS[1][0] = TOOL_BUTTON(SCREEN->TEX_BOX[0]);
  BASE->BUTTONS[1][1] = TOOL_BUTTON(SCREEN->TEX_BOX[1]);
  BASE->BUTTONS[1][2] = TOOL_BUTTON(SCREEN->TEX_BOX[2]);
  BASE->BUTTONS[2][0] = TOOL_BUTTON(SCREEN->WEAPON_BOX[0]);
  BASE->BUTTONS[2][1] = TOOL_BUTTON(SCREEN->WEAPON_BOX[1]);
  BASE->BUTTONS[2][2] = TOOL_BUTTON(SCREEN->WEAPON_BOX[2]);
  BASE->BUTTONS[3][0] = TOOL_BUTTON(SCREEN->TERRAIN_BOX);
  BASE->BUTTONS[3][1] = TOOL_BUTTON(SCREEN->SKY_BOX);
  BASE->BUTTONS[4][0] = TOOL_BUTTON(SCREEN->BGM_BOX);
  BASE->BUTTONS[5][0] = TOOL_BUTTON(SCREEN->ACTION_BOX[0]);
  BASE->BUTTONS[5][1] = TOOL_BUTTON(SCREEN->ACTION_BOX[1]);
  BASE->BUTTONS[5][2] = TOOL_BUTTON(SCREEN->ACTION_BOX[2]);
  BASE->BUTTONS[5][3] = TOOL_BUTTON(SCREEN->ACTION_BOX[3]);
  BASE->BUTTONS[6][0] = SCREEN->ADD;
  BASE->BUTTONS[6][1] = SCREEN->REMOVE;
  BASE->BUTTONS[6][2] = SCREEN->CLEAR;
  BASE->BUTTONS[6][15] = TOOL_BUTTON(SCREEN->LIGHT_FLAG);
  BASE->BUTTONS[7][0] = TOOL_BUTTON(SCREEN->SEQ_LIST);
  BASE->BUTTONS[7][15] = TOOL_BUTTON(SCREEN->DISTANCE_BOX);
  BASE->BUTTONS[8][0] = TOOL_BUTTON(SCREEN->RETURN_FLAG);
  BASE->BUTTONS[8][1] = SCREEN->OK;
  BASE->BUTTONS[8][2] = SCREEN->CANCEL;
  BASE->BUTTONS[8][15] = TOOL_BUTTON(SCREEN->QUAKE_BOX);
  BASE->BUTTONS[9][15] = TOOL_BUTTON(SCREEN->CLASS_CHG_BOX);
  BASE->FOCUS = TOOL_BUTTON(SCREEN->CLASS_BOX[0]);
  ChildWindowTakeFocus(BASE->FOCUS);
  return SCREEN;
}

}
#pragma force_active off
