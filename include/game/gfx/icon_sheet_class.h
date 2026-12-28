#ifdef __MWERKS__
#ifndef GAME_G802FA7E8_ICON_STORAGE_H
#define GAME_G802FA7E8_ICON_STORAGE_H
#include "game/gfx/gfx2d_queue.h"

struct ResFixHdr;

typedef struct IconSheet8005A498State {
  struct ResFixHdr *RESOURCE;
  Gfx2DWords8 TEXTURE;
  Gfx2DWords3 PALETTE;
  Gfx2DWords3 TINTED_PALETTE;
  u16 *TINTED_DATA;
  u8 HAS_PALETTE;
} IconSheet8005A498State;

typedef struct IconSheet8005A498Native {
  IconSheet8005A498State STATE;
  void **DISPATCH;
} IconSheet8005A498Native;

PORT_LAYOUT(IconSheetNativeDispatch, PORT_OFFSET(IconSheet8005A498Native, DISPATCH) == 0x44)
PORT_LAYOUT(IconSheetNativeSize, sizeof(IconSheet8005A498Native) == 0x48)

extern IconSheet8005A498Native lbl_802FA7E8[];
extern IconSheet8005A498Native lbl_802FA830[];
#endif

// a sheet of icons as a class (c++ only), with its vtable pointer at 0x44. both sheets are pictures of window/icon.tpl:
// lbl_802FA7E8 has the items and skills, lbl_802FA830 the second picture. icons count from 1, 0 draws nothing
#if defined(__cplusplus) && !defined(GAME_ICON_SHEET_CLASS_H)
#define GAME_ICON_SHEET_CLASS_H
#include "game/gfx/icon_color.h"

struct Icon802FA7E8 {
  IconSheet8005A498State STATE;
  virtual void preload();
  virtual void load();
  virtual void release();
  virtual void draw(s32 X, s32 Y, s32 INDEX);
  virtual void pulse(s32 X, s32 Y, s32 INDEX, u8 ACTIVE);
  virtual void draw_tinted(s32 X, s32 Y, s32 INDEX, Col802FA7E8 COLOR);
  virtual void draw_alpha(u8 ALPHA, s32 INDEX, f32 X, f32 Y);
  virtual void draw_transformed(u8 ALPHA, s32 FLAGS, s32 INDEX, f32 X, f32 Y, f32 Z);
  virtual char *path();
  virtual s32 texture_index();
  virtual s32 sheet_width();
  virtual s32 sheet_height();
  virtual s32 columns();
  virtual s32 rows();
  virtual s32 tile_width();
  virtual s32 tile_height();
};
PORT_LAYOUT(IconSheetNativeVirtualSize, sizeof(Icon802FA7E8) == sizeof(IconSheet8005A498Native))
#endif

#else
#ifndef GAME_ICON_8005A498_HOST_H
#define GAME_ICON_8005A498_HOST_H

#include "game/gfx/icon_color.h"

typedef struct IconSheet8005A498 IconSheet8005A498;

#ifdef __cplusplus
#include "game/gfx/gfx2d_queue.h"

struct ResFixHdr;

struct IconSheet8005A498 {
  IconSheet8005A498();
  virtual ~IconSheet8005A498();

  virtual void preload();
  virtual void load();
  virtual void release();
  virtual void draw(s32 X, s32 Y, s32 INDEX);
  virtual void pulse(s32 X, s32 Y, s32 INDEX, u8 ACTIVE);
  virtual void draw_tinted(s32 X, s32 Y, s32 INDEX, Col802FA7E8 COLOR);
  virtual void draw_alpha(u8 ALPHA, s32 INDEX, f32 X, f32 Y);
  virtual void draw_transformed(u8 ALPHA, s32 FLAGS, s32 INDEX, f32 X, f32 Y, f32 Z);

  virtual const char *path() const;
  virtual s32 texture_index() const;
  virtual s32 sheet_width() const;
  virtual s32 sheet_height() const;
  virtual s32 columns() const;
  virtual s32 rows() const;
  virtual s32 tile_width() const;
  virtual s32 tile_height() const;

protected:
  void select_texture(u16 FLAGS);
  void quad(f32 X, f32 Y, s32 INDEX);

private:
  IconSheet8005A498(const IconSheet8005A498 &);
  IconSheet8005A498 &operator=(const IconSheet8005A498 &);

  ResFixHdr *RESOURCE;
  Gfx2DWords8 TEXTURE;
  Gfx2DWords3 PALETTE;
  Gfx2DWords3 TINTED_PALETTE;
  const u8 *PALETTE_DATA;
  u8 *TINTED_DATA;
  u16 PALETTE_ENTRIES;
};
#endif

PORT_C_BEGIN
IconSheet8005A498 *fepor_item_icon_sheet(void);
IconSheet8005A498 *fepor_status_icon_sheet(void);
PORT_C_END

#define lbl_802FA7E8 (fepor_item_icon_sheet())
#define lbl_802FA830 (fepor_status_icon_sheet())

#endif
#endif
