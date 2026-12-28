#include "m2c/m2c_prelude.h"
#include "game/proto/texture_cells.h"
#pragma use_lmw_stmw on

#ifdef __MWERKS__
#include "game/widget/layout_items.h"
typedef struct Str { u32 a, b, c; } Str;
typedef struct Alloc { u8 x; } Alloc;

void __ct__3StrFPCcRC5Alloc(Str *STRING, char *TEXT, Alloc *ALLOCATOR);
void __dt__3StrFv(Str *STRING, s32 FLAGS);
#else
#include "game/str_lifecycle.h"
typedef StrRaw Str;
#endif
void *LayoutFindTexture(void *LAYOUT, Str *NAME);

PORT_C_BEGIN
extern char lbl_8027BE70[];
PORT_C_END
#define TEXTURE_PARTS lbl_8027BE70       // "parts"
#define TEXTURE_LINE (lbl_8027BE70 + 6)  // "winbox"

#ifdef __MWERKS__
// the draw slot: the thumb at the place of its value and the line behind it
void SliderDraw(u8 *OBJECT, sptr CONTEXT) {
  // the layout first, then the texture of the line
  void *SOURCE;
  void *PARTS;
  s32 THUMB;

  Slider800EE8FC *SLIDER = (Slider800EE8FC *)OBJECT;
  SOURCE = SLIDER->BASE.BASE.BASE.RES;
  THUMB = SLIDER->VALUE * SLIDER->BASE.W / SLIDER->MAXIMUM;
  {
    Str NAME;
    Alloc ALLOCATOR;
    __ct__3StrFPCcRC5Alloc(&NAME, TEXTURE_PARTS, &ALLOCATOR);
    PARTS = LayoutFindTexture(SOURCE, &NAME);
    __dt__3StrFv(&NAME, -1);
  }
  TextureDrawCellSized(PARTS, (void *)CONTEXT, 2, SLIDER->BASE.BASE.X + THUMB, SLIDER->BASE.BASE.Y, SLIDER->BASE.BASE.F44, 0x10, 0x10, 0xFF, 0xFF, 0xFF, 0xFF, 0);
  {
    Str NAME;
    Alloc ALLOCATOR;
    __ct__3StrFPCcRC5Alloc(&NAME, TEXTURE_LINE, &ALLOCATOR);
    SOURCE = LayoutFindTexture(SOURCE, &NAME);
    __dt__3StrFv(&NAME, -1);
  }
  TextureDrawCellSized(SOURCE, (void *)CONTEXT, 0, SLIDER->BASE.BASE.X, SLIDER->BASE.BASE.Y + 6, SLIDER->BASE.BASE.F44, SLIDER->BASE.W, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0);
}
#else
#pragma cplusplus on
#include "game/widget/layout_items.h"
#include "game/widget/res_iface.h"

void Slider800EE8FC::v3(void *CONTEXT) {
  if (RES == NULL || MAXIMUM == 0) return;
  const s32 THUMB = (s32)((s64)VALUE * W / MAXIMUM);
  TextureDrawCellSized(RES->v2("Texture", TEXTURE_PARTS), CONTEXT, 2, X + THUMB, Y, F44, 0x10, 0x10,
    0xFF, 0xFF, 0xFF, 0xFF, 0);
  TextureDrawCellSized(RES->v2("Texture", TEXTURE_LINE), CONTEXT, 0, X, Y + 6, F44, W, 4,
    0xFF, 0xFF, 0xFF, 0xFF, 0);
}

PORT_C_ENTRY void SliderDraw(u8 *OBJECT, sptr CONTEXT) {
  static_cast<Slider800EE8FC *>(static_cast<void *>(OBJECT))->Slider800EE8FC::v3((void *)CONTEXT);
}
#endif
