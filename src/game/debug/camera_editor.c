#include "m2c/m2c_prelude.h"
#include "game/battle/battle_params.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/system/pad_record.h"
#include "game/game_new.h"
#include "game/widget/list_box_record.h"
#include "game/widget/drop_box_record.h"
#include "game/proto/widget_functions.h"
#pragma cplusplus on
#include "game/debug/tool_window.h"
#include "game/debug/camera_editor_window.h"
#include "game/battle/camera_anime_widget.h"
#ifndef __MWERKS__
#include "game/widget/camera_widget.h"
#include "game/str_lifecycle.h"
#include "game/proto/debug_functions.h"
#include "game/proto/widget_functions_apart.h"
#include "game/proto/tex_db.h"
#include "game/vec3.h"
#include "game/proto/scene_widget.h"
#include "game/proto/list_box.h"
#include "game/proto/scene_camera.h"
#include "game/proto/camera_anime.h"
#include "game/proto/drop_box.h"
#endif
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
#pragma use_lmw_stmw on

// the window of the camera editor in the battle scene, a tool of the developers. it changes the camera movements of a layout and writes
// them to "xcam/"

// the strings of the file and those before it, in the original's order. the function itself is stripped
static void tu_pool_lbl_80287680(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "xcam/";
  P[5] = "";
  P[6] = "/";
  P[7] = ".dbx";
  P[8] = "%02d: %03d";
  P[9] = "camCharaL0";
  P[10] = "camCharaR0";
  P[11] = "camCharaL1";
  P[12] = "camCharaR1";
  P[13] = "cam1";
  P[14] = "ztool/";
  P[15] = "cameraWin.dbx";
  P[16] = "CameraWin";
  P[17] = "CamAnimeBox";
  P[18] = "CameraBox";
  P[19] = "AnimeList";
  P[20] = "AddBtn";
  P[21] = "DeleteBtn";
  P[22] = "ClearBtn";
  P[23] = "SetBtn";
  P[24] = "OkBtn";
  P[25] = "CancelBtn";
  P[26] = "string compare: pos > len\012";
  P[27] = "basic_string::assign pos out of range";
  P[28] = "basic_string::append pos out of range";
  P[29] = "string constructor: n > max_size\012";
  P[30] = "vector::insert length error\012";
  P[31] = "Memory allocation failure";
  P[32] = "basic_string::length error.  Resizing out of range\012";
  P[33] = "basic_string::replace pos out of range\012";
  P[34] = "basic_string::length error\012";
}

#pragma force_active on
Mgr801CC758 *CAMERA_EDITOR_WINDOW;
#pragma force_active off

// a new key takes 20 ticks, and none can have more than 999
#define NEW_KEY_TICKS 20
#define MOST_TICKS 999

// the row of the window with the list of keys
#define KEYS_ROW 3

// a place or a turn. a copy reads all three before it writes
struct Triple {
  f32 x, y, z;
  Triple() {}
  Triple(const Triple &FROM) {
    f32 X = FROM.x, Y = FROM.y, Z = FROM.z;
    x = X;
    y = Y;
    z = Z;
  }
};

// a key of a movement (Key801CE440) in the parts the camera hands out
struct CameraKey {
  Triple PLACE;
  Triple TURN;
  f32 DISTANCE;
  s32 TICKS;
};

extern "C" {
#ifdef PORT_GAME_SDK
u32 strlen(const char *TEXT);
int sprintf(char *TEXT, const char *FORMAT, ...);
#endif
#ifdef __MWERKS__
extern u8 lbl_802A2540[];
s32 ListBoxGetSelected(void *LIST);
void ToolWinInput(Menu800D7AA0 *WINDOW, u32 HELD, u32 PRESSED, u32 REPEATED);
Str WidgetGetName(void *WIDGET);
Str CameraAnimeFolder(void *ANIMATION);
Str CameraAnimeCaption(void *ANIMATION);
Str StrCopy(const Str &TEXT);
void *StrAssignChars(void *TEXT, sptr FROM, u32 LENGTH);
void *StrAppendChars(void *TEXT, sptr MORE, u32 LENGTH);
StrRaw *StrAppend(StrRaw *TEXT, const StrRaw *MORE, u32 START, u32 LENGTH);
StrBytes *StrAssign(StrBytes *TEXT, const StrBytes *FROM, u32 START, u32 LENGTH);
s32 StrCompare(const void *TEXT, u32 START, u32 LENGTH, const char *WITH, u32 WITH_LENGTH);
void WordVectorInsert(VecU800CA428 *VECTOR, u32 *POSITION, u32 COUNT, const u32 *VALUE);
void CameraAnimeWrite(void *ANIMATION, const Str *PATH);
void CameraAnimePlay(void *ANIMATION, s32 INDEX, s8 MIRROR_ROTATION, s8 MIRROR_X, u8 MOTION);
void CameraAnimeRemoveKey(void *ANIMATION, sptr INDEX);
void CameraAnimeInsertKey(void *ANIMATION, sptr AFTER, sptr KEY);
sptr CameraAnimeKey(void *ANIMATION, sptr INDEX);
s32 CameraAnimeKeyCount(void *ANIMATION);
void CameraAnimeShowKey(void *ANIMATION, sptr INDEX);
void CameraAnimeSetCamera(void *ANIMATION, const Str *NAME);
void *CameraAnimeGetCamera(void *ANIMATION);
f32 SceneCameraGetDistance(void *CAMERA);
Triple SceneCameraGetOffset(void *CAMERA);
Triple SceneWidgetGetRotation(void *CAMERA);
void DropBoxAdd(Widget8011DB70 *BOX, const Str &NAME, uptr VALUE);
void ListBoxClear(ListBox800DDC34 *LIST);
void ListBoxAdd(ListBox800DDC34 *LIST, const Str &NAME, uptr VALUE);
void ListBoxSetText(ListBox800DDC34 *LIST, sptr INDEX, const Str &NAME);
Str CameraEditorGetCamera(Mgr801CC758 *EDITOR);
#endif
void CameraEditorShow(Mgr801CC758 *EDITOR, sptr INDEX);
}

#ifndef __MWERKS__
PORT_CPP_BEGIN
// the functions with the string class, as mwcc declares them above
inline Str WidgetGetName(void *WIDGET) {
  StrRaw NAME;
  WidgetGetName(&NAME, static_cast<u8 *>(WIDGET));
  return port_str_adopt(NAME);
}

inline Str CameraAnimeFolder(Widget801CE440 *ANIMATION) {
  StrRaw FOLDER;
  CameraAnimeFolder(&FOLDER, ANIMATION);
  return port_str_adopt(FOLDER);
}

inline Str CameraAnimeCaption(const Widget801CE440 *ANIMATION) {
  StrRaw CAPTION;
  CameraAnimeCaption(&CAPTION, ANIMATION);
  return port_str_adopt(CAPTION);
}

inline Triple SceneCameraGetOffset(void *CAMERA) {
  Triple PLACE;
  SceneCameraGetOffset(&PLACE, CAMERA);
  return PLACE;
}

inline Triple SceneWidgetGetRotation(void *CAMERA) {
  Vec FROM;
  Triple TURN;
  SceneWidgetGetRotation(&FROM, static_cast<u8 *>(CAMERA));
  TURN.x = FROM.x;
  TURN.y = FROM.y;
  TURN.z = FROM.z;
  return TURN;
}

inline Str StrCopy(const Str &TEXT) { return Str(TEXT); }

inline void CameraAnimeWrite(Widget801CE440 *ANIMATION, const Str *PATH) {
  const StrRaw PATH_TEXT = port_str_view(*PATH);
  CameraAnimeWrite(ANIMATION, &PATH_TEXT);
}

inline void CameraAnimeSetCamera(Widget801CE440 *ANIMATION, const Str *NAME) {
  StrRaw NAME_TEXT = port_str_view(*NAME);
  CameraAnimeSetCamera(ANIMATION, &NAME_TEXT);
}

inline void DropBoxAdd(Widget8011DB70 *BOX, const Str &NAME, uptr VALUE) {
  StrRaw NAME_TEXT = port_str_view(NAME);
  DropBoxAdd(BOX, &NAME_TEXT, VALUE);
}

inline void ListBoxClear(ListBox800DDC34 *LIST) { ListBoxClear(reinterpret_cast<char *>(LIST)); }

inline void ListBoxAdd(ListBox800DDC34 *LIST, const Str &NAME, uptr VALUE) {
  StrRaw NAME_TEXT = port_str_view(NAME);
  ListBoxAdd(reinterpret_cast<char *>(LIST), &NAME_TEXT, VALUE);
}

inline void ListBoxSetText(ListBox800DDC34 *LIST, sptr INDEX, const Str &NAME) {
  StrRaw NAME_TEXT = port_str_view(NAME);
  ListBoxSetText(static_cast<void *>(LIST), INDEX, &NAME_TEXT);
}

inline Str CameraEditorGetCamera(Mgr801CC758 *EDITOR) {
  StrRaw NAME;
  CameraEditorGetCamera(&NAME, EDITOR);
  return port_str_adopt(NAME);
}
PORT_CPP_END
#endif

static inline const StrBytes *bytes_of(const Str &TEXT) {
  return (const StrBytes *)&TEXT;
}

static inline void set_text(Str *TEXT, const Str &FROM) {
  StrAssign((StrBytes *)TEXT, bytes_of(FROM), 0, -1);
}

static inline void set_text(Str *TEXT, const char *FROM) {
  StrAssignChars(TEXT, (sptr)FROM, strlen(FROM));
}

static inline void add_text(Str *TEXT, const char *MORE) {
  StrAppendChars(TEXT, (sptr)MORE, strlen(MORE));
}

static inline void add_text(Str *TEXT, const Str &MORE) {
  StrAppend((StrRaw *)TEXT, (const StrRaw *)&MORE, 0, -1);
}

static inline bool is_text(const Str &TEXT, const char *WITH) {
  u32 LENGTH = strlen(WITH);
  return StrCompare(&TEXT, 0, TEXT.a, WITH, LENGTH) == 0;
}

// the row of a drop-down box, and what belongs to it
#define SELECTED_ROW(BOX) DropBoxGetSelected(BOX)
static inline Widget801CE440 *animation_at(Widget8011DB70 *BOX, sptr ROW) {
  return (Widget801CE440 *)DropBoxGetValue((u8 *)BOX, ROW);
}

static inline void set_key(CameraKey *KEY, Triple PLACE, Triple TURN, f32 DISTANCE, s32 TICKS) {
  KEY->PLACE.x = PLACE.x;
  KEY->PLACE.y = PLACE.y;
  KEY->PLACE.z = PLACE.z;
  KEY->TURN.x = TURN.x;
  KEY->TURN.y = TURN.y;
  KEY->TURN.z = TURN.z;
  KEY->DISTANCE = DISTANCE;
  KEY->TICKS = TICKS;
}

// the movement the window shows
static inline Widget801CE440 *selected_animation(Mgr801CC758 *EDITOR) {
#ifndef __MWERKS__
  if (EDITOR == NULL || EDITOR->ANIMATIONS == NULL) {
    return NULL;
  }
#endif
  return animation_at(EDITOR->ANIMATIONS, SELECTED_ROW(EDITOR->ANIMATIONS));
}

extern "C" {

// "CancelBtn" writes the movement to "xcam/", in the folder it came from
s32 CameraEditorWrite(struct Win800E4ED4 *, s32, s32) {
  Str PATH;
  Str FOLDER;
  Widget801CE440 *ANIMATION = selected_animation(CAMERA_EDITOR_WINDOW);

#ifndef __MWERKS__
  if (ANIMATION == NULL) {
    return 0;
  }
#endif
  set_text(&FOLDER, CameraAnimeFolder(ANIMATION));
  set_text(&PATH, *(const Str *)&lbl_80376528->FOLDER);
  add_text(&PATH, "xcam/");
  if (!is_text(FOLDER, "")) {
    add_text(&PATH, StrConcatChars(FOLDER, "/"));
  }
  add_text(&PATH, WidgetGetName(ANIMATION));
  add_text(&PATH, ".dbx");
  CameraAnimeWrite(ANIMATION, &PATH);
  return 0;
}

// "OkBtn" plays the movement
s32 CameraEditorPlay(struct Win800E4ED4 *, s32, s32) {
  Widget801CE440 *ANIMATION = selected_animation(CAMERA_EDITOR_WINDOW);

#ifndef __MWERKS__
  if (ANIMATION == NULL) {
    return 0;
  }
#endif
  CameraAnimePlay((u8 *)ANIMATION, 0, 0, 0, 1);
  return 0;
}

// "SetBtn" gives the key in the list the place of the camera and the ticks of the list
s32 CameraEditorSetKey(struct Win800E4ED4 *, s32, s32) {
  sptr INDEX = ListBoxGetSelected(CAMERA_EDITOR_WINDOW->KEYS);
  Widget801CE440 *ANIMATION = selected_animation(CAMERA_EDITOR_WINDOW);
#ifndef __MWERKS__
  if (ANIMATION == NULL || INDEX < 0 || INDEX >= (sptr)CAMERA_EDITOR_WINDOW->TICKS.SIZE || INDEX >= ANIMATION->KEYS.SIZE || INDEX >= ANIMATION->NUM ||
      ANIMATION->CAMERA == NULL) {
    return 0;
  }
#endif
  CameraKey *KEY = (CameraKey *)CameraAnimeKey(ANIMATION, INDEX);
  void *CAMERA = CameraAnimeGetCamera(ANIMATION);
  Triple PLACE = SceneCameraGetOffset(CAMERA);
  Triple TURN = SceneWidgetGetRotation(CAMERA);
  f32 DISTANCE = SceneCameraGetDistance(CAMERA);

  set_key(KEY, PLACE, TURN, DISTANCE, CAMERA_EDITOR_WINDOW->TICKS.DATA[INDEX]);
  return 0;
}

// "ClearBtn" does nothing
s32 CameraEditorClear(struct Win800E4ED4 *, s32, s32) {
  return 0;
}

// "DeleteBtn" takes the key in the list out
s32 CameraEditorDeleteKey(struct Win800E4ED4 *, s32, s32) {
  sptr INDEX;
  Widget801CE440 *ANIMATION;

#ifndef __MWERKS__
  if (selected_animation(CAMERA_EDITOR_WINDOW) == NULL) {
    return 0;
  }
#endif
  INDEX = ListBoxGetSelected(CAMERA_EDITOR_WINDOW->KEYS);
  ANIMATION = selected_animation(CAMERA_EDITOR_WINDOW);
  CameraAnimeRemoveKey((char *)ANIMATION, INDEX);
  CameraEditorShow(CAMERA_EDITOR_WINDOW, SELECTED_ROW(CAMERA_EDITOR_WINDOW->ANIMATIONS));
  return 0;
}

// "AddBtn" puts a key at the place of the camera behind the one in the list
s32 CameraEditorAddKey(struct Win800E4ED4 *, s32, s32) {
  CameraKey KEY;
  Widget801CE440 *ANIMATION;
  void *CAMERA;
  sptr INDEX;

#ifndef __MWERKS__
  ANIMATION = selected_animation(CAMERA_EDITOR_WINDOW);
  if (ANIMATION == NULL || ANIMATION->CAMERA == NULL) {
    return 0;
  }
#endif
  INDEX = ListBoxGetSelected(CAMERA_EDITOR_WINDOW->KEYS);
  ANIMATION = selected_animation(CAMERA_EDITOR_WINDOW);
  CAMERA = CameraAnimeGetCamera(ANIMATION);
  Triple PLACE = SceneCameraGetOffset(CAMERA);
  Triple TURN = SceneWidgetGetRotation(CAMERA);
  f32 DISTANCE = SceneCameraGetDistance(CAMERA);
  KEY.PLACE = PLACE;
  KEY.TURN = TURN;
  KEY.DISTANCE = DISTANCE;
  KEY.TICKS = NEW_KEY_TICKS;
  CameraAnimeInsertKey((char *)ANIMATION, INDEX, (sptr)&KEY);
  CameraEditorShow(CAMERA_EDITOR_WINDOW, SELECTED_ROW(CAMERA_EDITOR_WINDOW->ANIMATIONS));
  return 0;
}

// another key in the list: the camera goes there
s32 CameraEditorKeySelected(void) {
  Widget801CE440 *ANIMATION = selected_animation(CAMERA_EDITOR_WINDOW);

#ifndef __MWERKS__
  if (ANIMATION == NULL) {
    return 0;
  }
#endif
  sptr INDEX = ListBoxGetSelected(CAMERA_EDITOR_WINDOW->KEYS);
  CameraAnimeShowKey(ANIMATION, INDEX);
  return 0;
}

// another camera in the box: the movement moves that one
s32 CameraEditorCameraSelected(void) {
  Str NAME;
  Widget801CE440 *ANIMATION = selected_animation(CAMERA_EDITOR_WINDOW);

#ifndef __MWERKS__
  if (ANIMATION == NULL) {
    return 0;
  }
#endif
  set_text(&NAME, CameraEditorGetCamera(CAMERA_EDITOR_WINDOW));
  CameraAnimeSetCamera(ANIMATION, &NAME);
  return 0;
}

// another movement in the box
s32 CameraEditorAnimationSelected(void) {
  sptr ROW = SELECTED_ROW(CAMERA_EDITOR_WINDOW->ANIMATIONS);

  CameraEditorShow(CAMERA_EDITOR_WINDOW, ROW);
  return 0;
}

// the name of the camera in the box
#ifdef __MWERKS__
Str CameraEditorGetCamera(Mgr801CC758 *EDITOR) {
  static Str NAMES[] = {"camCharaL0", "camCharaR0", "camCharaL1", "camCharaR1", "cam1"};

  sptr ROW = SELECTED_ROW(EDITOR->CAMERAS);
  return StrCopy(NAMES[ROW]);
}
#else
void CameraEditorGetCamera(StrRaw *RESULT, Mgr801CC758 *EDITOR) {
  static const char *const NAMES[] = {"camCharaL0", "camCharaR0", "camCharaL1", "camCharaR1", "cam1"};
  const uptr ROW = EDITOR != NULL && EDITOR->CAMERAS != NULL ? SELECTED_ROW(EDITOR->CAMERAS) : -1;

  __ct__3StrFPCcRC5Alloc(RESULT, ROW < sizeof(NAMES) / sizeof(NAMES[0]) ? NAMES[ROW] : "", NULL);
}
#endif

#pragma opt_loop_invariants off
// shows the movement of this row: its keys with their ticks, the camera it moves, and the camera at its first key
void CameraEditorShow(Mgr801CC758 *EDITOR, sptr ROW) {
  Str LINE;
  Str CAMERA;
  char BUFFER[0x30];
  Widget801CE440 *ANIMATION;
  s32 COUNT;
  Key801CE440 *KEY;
  s32 i;

  ListBoxClear(EDITOR->KEYS);
  EDITOR->TICKS.SIZE = 0;
  ANIMATION = animation_at(EDITOR->ANIMATIONS, ROW);
#ifndef __MWERKS__
  if (ANIMATION == NULL) {
    return;
  }
#endif
  COUNT = CameraAnimeKeyCount(ANIMATION);
#ifndef __MWERKS__
  if (COUNT > ANIMATION->KEYS.SIZE) {
    COUNT = ANIMATION->KEYS.SIZE;
  }
#endif
  for (i = 0; i < COUNT; i++) {
    KEY = (Key801CE440 *)CameraAnimeKey(ANIMATION, i);
    sprintf(BUFFER, "%02d: %03d", i, KEY->TICKS);
    set_text(&LINE, BUFFER);
    ListBoxAdd(EDITOR->KEYS, StrCopy(LINE), (uptr)KEY);
    WordVectorInsert(&EDITOR->TICKS, EDITOR->TICKS.DATA + EDITOR->TICKS.SIZE, 1, (const u32 *)&KEY->TICKS);
  }
#ifndef __MWERKS__
  if (ANIMATION->CAMERA != NULL)
#endif
    set_text(&CAMERA, WidgetGetName(CameraAnimeGetCamera(ANIMATION)));
  if (is_text(CAMERA, "camCharaL0")) {
    DropBoxSelect(EDITOR->CAMERAS, 0);
  } else if (is_text(CAMERA, "camCharaR0")) {
    DropBoxSelect(EDITOR->CAMERAS, 1);
  } else if (is_text(CAMERA, "camCharaL1")) {
    DropBoxSelect(EDITOR->CAMERAS, 2);
  } else if (is_text(CAMERA, "camCharaR1")) {
    DropBoxSelect(EDITOR->CAMERAS, 3);
  } else if (is_text(CAMERA, "cam1")) {
    DropBoxSelect(EDITOR->CAMERAS, 4);
  }
  CameraAnimeShowKey(ANIMATION, 0);
}
#pragma opt_loop_invariants reset

// shows the first movement
void CameraEditorShowFirst(void *EDITOR) {
  CameraEditorShow((Mgr801CC758 *)EDITOR, 0);
}

// puts a movement of the scene in the box
void CameraEditorAddAnimation(void *EDITOR, sptr ANIMATION) {
  DropBoxAdd(((Mgr801CC758 *)EDITOR)->ANIMATIONS, CameraAnimeCaption((Widget801CE440 *)ANIMATION), ANIMATION);
}
}

// the ticks of a key in the list, "SetBtn" writes them into the movement
static inline void change_ticks(Mgr801CC758 *EDITOR, sptr INDEX, s32 TICKS) {
  Str LINE;
  char BUFFER[0x24];

  EDITOR->TICKS.DATA[INDEX] = TICKS;
  sprintf(BUFFER, "%02d: %03d", (int)INDEX, TICKS);
  set_text(&LINE, BUFFER);
  ListBoxSetText(EDITOR->KEYS, INDEX, LINE);
}

#ifdef __MWERKS__
#define EDITOR_INPUT extern "C" void CameraEditorInput(Mgr801CC758 *EDITOR, u32 HELD, u32 PRESSED, u32 REPEATED)
#define WINDOW_INPUT ToolWinInput(EDITOR_WINDOW, HELD, PRESSED, REPEATED)
#define EDITOR_WINDOW (&EDITOR->PREFIX)
#else
Mgr801CC758::~Mgr801CC758() throw() {
  __dl__FPv(TICKS.DATA);
}

#define EDITOR_INPUT void Mgr801CC758::v1(u32 HELD, u32 PRESSED, u32 REPEATED)
#define WINDOW_INPUT Menu800D7AA0::v1(HELD, PRESSED, REPEATED)
#define EDITOR this
#define EDITOR_WINDOW this
#endif

// the buttons of the window, and left and right on the list of keys change the ticks of the key
EDITOR_INPUT {
  sptr INDEX;
  s32 TICKS;

  if (EDITOR_WINDOW->ACTIVE != 0 || (PRESSED & PAD_KEY_START)) {
    WINDOW_INPUT;
  }
  if (EDITOR_WINDOW->COLUMN == 0 && EDITOR_WINDOW->ROW == KEYS_ROW) {
    INDEX = ListBoxGetSelected(EDITOR->KEYS);
#ifndef __MWERKS__
    if (INDEX < 0 || INDEX >= (sptr)EDITOR->TICKS.SIZE) {
      return;
    }
#endif
    TICKS = EDITOR->TICKS.DATA[INDEX];
    if (REPEATED & PAD_KEY_LEFT) {
      if (--TICKS < 0) {
        TICKS = 0;
      }
      change_ticks(EDITOR, INDEX, TICKS);
    } else if (REPEATED & PAD_KEY_RIGHT) {
      if ((TICKS = TICKS + 1) > MOST_TICKS) {
        TICKS = MOST_TICKS;
      }
      change_ticks(EDITOR, INDEX, TICKS);
    }
  }
}
#ifndef __MWERKS__
#undef EDITOR

#include "game/proto/list_box_and_window_slots.h"
#endif

extern "C" {
#ifndef __MWERKS__
void port_camera_menu_input(Mgr801CC758 *EDITOR, u32 HELD, u32 PRESSED, u32 REPEATED) {
  if (EDITOR != NULL && EDITOR->WINDOW != NULL) {
    EDITOR->v1(HELD, PRESSED, REPEATED);
  }
}

void CameraEditorInput(struct MenuObject801CD258 *EDITOR, u32 HELD, u32 PRESSED, u32 REPEATED) {
  port_camera_menu_input(reinterpret_cast<Mgr801CC758 *>(EDITOR), HELD, PRESSED, REPEATED);
}

void port_camera_menu_visible(Mgr801CC758 *EDITOR, u8 ENABLED) {
  if (EDITOR != NULL && EDITOR->WINDOW != NULL) {
    EDITOR->WINDOW->SHOW = ENABLED != 0;
    EDITOR->ACTIVE = ENABLED;
  }
}

static void key_selected(ListBox800DDC34 *, s32, s32) {
  CameraEditorKeySelected();
}
#else
#define key_selected (void (*)(ListBox800DDC34 *, s32, s32))CameraEditorKeySelected
#endif

void *CameraEditorCreate(void *STORAGE, void *LAYOUT, s32 X, s32 Y) {
  Mgr801CC758 *EDITOR = TOOL_WINDOW(Mgr801CC758, STORAGE);
  Menu800D7AA0 *BASE = TOOL_BASE(EDITOR);

  ToolWinCreate(BASE, (Layout800E8D50 *)LAYOUT, X, Y, StrConcatChars(Str("ztool/"), "cameraWin.dbx"), Str("CameraWin"));
  TOOL_SET_VTABLE(EDITOR, lbl_802A2540);
  EDITOR->TICKS.CAP = 0;
  EDITOR->TICKS.SIZE = 0;
  EDITOR->TICKS.DATA = 0;
  EDITOR->ANIMATIONS = TOOL_CONTROL(Widget8011DB70, EDITOR, "CamAnimeBox");
  EDITOR->CAMERAS = TOOL_CONTROL(Widget8011DB70, EDITOR, "CameraBox");
  EDITOR->KEYS = TOOL_CONTROL(ListBox800DDC34, EDITOR, "AnimeList");
  EDITOR->ADD = TOOL_CONTROL(Win800E4ED4, EDITOR, "AddBtn");
  EDITOR->REMOVE = TOOL_CONTROL(Win800E4ED4, EDITOR, "DeleteBtn");
  EDITOR->CLEAR = TOOL_CONTROL(Win800E4ED4, EDITOR, "ClearBtn");
  EDITOR->SET = TOOL_CONTROL(Win800E4ED4, EDITOR, "SetBtn");
  BASE->START_BUTTON = EDITOR->OK = TOOL_CONTROL(Win800E4ED4, EDITOR, "OkBtn");
  EDITOR->CANCEL = TOOL_CONTROL(Win800E4ED4, EDITOR, "CancelBtn");
  EDITOR->ANIMATIONS->ON_PICK = CameraEditorAnimationSelected;
  EDITOR->CAMERAS->ON_PICK = CameraEditorCameraSelected;
  EDITOR->KEYS->ON_SELECT = key_selected;
  EDITOR->ADD->ON_CLICK = CameraEditorAddKey;
  EDITOR->REMOVE->ON_CLICK = CameraEditorDeleteKey;
  EDITOR->CLEAR->ON_CLICK = CameraEditorClear;
  EDITOR->SET->ON_CLICK = CameraEditorSetKey;
  EDITOR->OK->ON_CLICK = CameraEditorPlay;
  EDITOR->CANCEL->ON_CLICK = CameraEditorWrite;
  BASE->BUTTONS[0][0] = TOOL_BUTTON(EDITOR->ANIMATIONS);
  BASE->BUTTONS[1][0] = TOOL_BUTTON(EDITOR->CAMERAS);
  BASE->BUTTONS[2][0] = EDITOR->ADD;
  BASE->BUTTONS[2][1] = EDITOR->REMOVE;
  BASE->BUTTONS[2][2] = EDITOR->CLEAR;
  BASE->BUTTONS[KEYS_ROW][0] = TOOL_BUTTON(EDITOR->KEYS);
  BASE->BUTTONS[4][0] = EDITOR->SET;
  BASE->BUTTONS[5][0] = EDITOR->OK;
  BASE->BUTTONS[5][1] = EDITOR->CANCEL;
  BASE->FOCUS = TOOL_BUTTON(EDITOR->ANIMATIONS);
  ChildWindowTakeFocus(BASE->FOCUS);
  return EDITOR;
}
}
