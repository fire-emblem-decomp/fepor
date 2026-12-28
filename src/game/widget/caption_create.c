#include "m2c/m2c_prelude.h"
#ifndef __MWERKS__
#include "game/widget/tex_db_record.h"
#ifdef PORT_AURORA
#include <new>
#else
inline void *operator new(PORT_SIZE_T, void *STORAGE) { return STORAGE; }
#endif
#endif

#include "game/window_and_item_vtbl.h"
#include "game/proto/caption_create.h"

#pragma push
#pragma cplusplus on
#include "game/widget/caption_widget.h"
#include "game/widget/texdb_class_views.h"

extern "C" {
#ifdef PORT_GAME_SDK
u32 strlen(const char *TEXT);
#endif
#ifdef __MWERKS__
void *ChildWindowConstruct(void *STORAGE, void *SOURCE, void *CONFIG);
void *StrAssignChars(void *TEXT, sptr FROM, u32 LENGTH);
#endif
extern char CAPTION_STRINGS[];
}

#define TEXT_KEY CAPTION_STRINGS // "text"
#define NEGA_KEY (CAPTION_STRINGS + 5) // "nega"
#define CENTER_KEY (CAPTION_STRINGS + 0xA) // "center"
#define SIZE_KEY (CAPTION_STRINGS + 0x11) // "size"

// makes a caption from its entry in a layout file. a letter counts as 11 pixels for its width
#define LETTER_WIDTH 11
#define LINE_HEIGHT 16
#ifdef __MWERKS__
extern "C" Widget800DBB84 *CaptionCreate(Widget800DBB84 *CAPTION, void *SOURCE, void *CONFIG) {
  CfgVal VALUE;

  ChildWindowConstruct(CAPTION, SOURCE, CONFIG);
  CAPTION->BASE.BASE.BASE.VT = VTABLE_ADDRESS_8028E1BC(CAPTION_VTABLE);
  CAPTION->TEXT.size = 0;
  CAPTION->TEXT.cap = 0;
  CAPTION->TEXT.data = 0;
  CAPTION->TEXT.cap = 0;
  VALUE.w[3] = 0;
  VALUE.w[2] = 0;
  VALUE.w[1] = 0;
  VALUE.w[0] = 0;
  VALUE = TexDbFind(CONFIG, Str(TEXT_KEY));
  StrAssignChars(&CAPTION->TEXT, (sptr)VALUE.s, strlen(VALUE.s));
  CAPTION->NEGA = TexDbFind(CONFIG, Str(NEGA_KEY)).w[0] != 0;
  CAPTION->CENTER = TexDbFind(CONFIG, Str(CENTER_KEY)).w[0] != 0;
  CAPTION->SIZE = TexDbFind(CONFIG, Str(SIZE_KEY)).w[0];
  if (CAPTION->SIZE == 0) {
    CAPTION->SIZE = 16;
  }
  CAPTION->BASE.W = CAPTION->TEXT.size * LETTER_WIDTH;
  CAPTION->BASE.H = LINE_HEIGHT;
  return CAPTION;
}
#else
Widget800DBB84::Widget800DBB84(ResIface *SOURCE, Rec800C9A50 *CONFIG)
  : Win800E4ED4(SOURCE, CONFIG), TEXT(), NEGA(0), CENTER(0), SIZE(0) {
  port_str_init(&TEXT, port_texdb_value(CONFIG, TEXT_KEY).s);
  NEGA = port_texdb_value(CONFIG, NEGA_KEY).i != 0;
  CENTER = port_texdb_value(CONFIG, CENTER_KEY).i != 0;
  SIZE = port_texdb_value(CONFIG, SIZE_KEY).i;
  if (SIZE == 0) SIZE = 16;
  W = TEXT.size * LETTER_WIDTH;
  H = LINE_HEIGHT;
}

Widget800DBB84::~Widget800DBB84() {
  port_str_destroy(&TEXT, -1);
}

extern "C" Widget800DBB84 *CaptionCreate(Widget800DBB84 *WIDGET, void *SOURCE, void *CONFIG) {
  return ::new (WIDGET) Widget800DBB84(static_cast<ResIface *>(SOURCE), static_cast<Rec800C9A50 *>(CONFIG));
}

#endif
#pragma pop
