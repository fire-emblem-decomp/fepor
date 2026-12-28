// the window of the developers' camera editor in the battle scene, "ztool/cameraWin.dbx": the camera movements of the scene, the
// camera a movement moves, and the keys of the movement
#ifndef GAME_CAMERA_EDITOR_WINDOW_H
#define GAME_CAMERA_EDITOR_WINDOW_H
#ifdef __MWERKS__
#include "game/debug/tool_window_menu.h"
#include "game/widget/msl_vectors.h"
#include "game/widget/drop_box_record.h"
#include "game/widget/list_box_record.h"
typedef struct Mgr801CC758 {
  Menu800D7AA0 PREFIX;
  // the ticks of each key in the list
  VecU800CA428 TICKS;
  Widget8011DB70 *ANIMATIONS;
  Widget8011DB70 *CAMERAS;
  ListBox800DDC34 *KEYS;
  struct Win800E4ED4 *ADD;
  struct Win800E4ED4 *REMOVE;
  struct Win800E4ED4 *CLEAR;
  struct Win800E4ED4 *SET;
  struct Win800E4ED4 *OK;
  struct Win800E4ED4 *CANCEL;
} Mgr801CC758;
PORT_LAYOUT(Mgr801CC758NativeLayout, PORT_OFFSET(Mgr801CC758, TICKS) == 0x424 &&
  PORT_OFFSET(Mgr801CC758, ANIMATIONS) == 0x430 && PORT_OFFSET(Mgr801CC758, KEYS) == 0x438 &&
  PORT_OFFSET(Mgr801CC758, CANCEL) == 0x450 && sizeof(Mgr801CC758) == 0x454)
#else
#include "game/debug/tool_window_menu.h"
#include "game/widget/msl_vectors.h"
struct Layout800E8D50;
struct Win800E4ED4;
struct Widget8011DB70;
struct ListBox800DDC34;

typedef struct Mgr801CC758 Mgr801CC758;
#if defined(__cplusplus)
PORT_CPP_BEGIN
struct Mgr801CC758 : Menu800D7AA0 {
  ~Mgr801CC758() throw() override;
  void v1(u32 HELD, u32 PRESSED, u32 REPEAT) override;
#else
struct Mgr801CC758 {
  Menu800D7AA0 BASE;
#endif
  // the ticks of each key in the list
  VecU800CA428 TICKS;
  struct Widget8011DB70 *ANIMATIONS;
  struct Widget8011DB70 *CAMERAS;
  struct ListBox800DDC34 *KEYS;
  struct Win800E4ED4 *ADD;
  struct Win800E4ED4 *REMOVE;
  struct Win800E4ED4 *CLEAR;
  struct Win800E4ED4 *SET;
  struct Win800E4ED4 *OK;
  struct Win800E4ED4 *CANCEL;
};
#ifdef __cplusplus
PORT_CPP_END
#endif

PORT_C_BEGIN
void port_camera_menu_visible(Mgr801CC758 *MENU, u8 ENABLED);
void port_camera_menu_input(Mgr801CC758 *MENU, u32 HELD, u32 PRESSED, u32 REPEAT);
void CameraEditorGetCamera(StrRaw *RESULT, Mgr801CC758 *MENU);
void CameraEditorShow(Mgr801CC758 *MENU, sptr INDEX);
PORT_C_END
#endif

PORT_C_BEGIN
extern Mgr801CC758 *CAMERA_EDITOR_WINDOW;
PORT_C_END
#endif
