// the sheet of the icons that stand between the letters of a text ("#P01A" is one), at lbl_80375408 (c++ only). it draws from
// window/icon.tpl, 24 by 24 pixels each. TextGetIcons returns it
#if defined(__cplusplus) && !defined(GAME_TEXT_ICON_SHEET_H)
#define GAME_TEXT_ICON_SHEET_H
#include "game/gxcolor.h"
struct ResFixHdr;
// the class as the console has it. the host only compiles its methods and draws with the ones below
struct TextIconSheet {
  virtual void destroy();
  // sets the drawing up for icons, and back for letters
  virtual void begin_icons();
  virtual void begin_letters();
  virtual void load_picture();
  virtual void load_picture_matrix();
  virtual void draw(s32 ICON, GXColor *COLOR, f32 X, f32 Y, f32 Z, f32 HEIGHT);
  virtual char *path();
  virtual s32 picture_index();
  virtual void *palette_slot();
  virtual s32 picture_width();
  virtual s32 picture_height();
  virtual s32 columns();
  virtual s32 rows();
  virtual s32 icon_width();
  virtual s32 icon_height();
  ResFixHdr *ICON;
};

#ifdef __MWERKS__
struct Mgr80375408 : TextIconSheet {};
#else
struct Mgr80375408 {
  ResFixHdr *ICON;
  void begin_icons();
  void begin_letters();
  void load_picture();
  void load_picture_matrix();
  void draw(s32 INDEX, GXColor *COLOR, f32 X, f32 Y, f32 Z, f32 HEIGHT);
  s32 icon_width();
};
#endif
#endif
