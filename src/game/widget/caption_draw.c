#include "m2c/m2c_prelude.h"
#include "game/proto/tex_db.h"
#include "game/proto/text_draw.h"

#pragma cplusplus on
#include "game/widget/caption_widget.h"
extern "C" {
#include "game/widget/layer_functions.h"

// draws a caption. its place counts from its layer's, and "center" puts the middle of the text there
#ifdef __MWERKS__
void CaptionDraw(Widget800DBB84 *CAPTION) {
  Widget800E3540 *POSITION = &CAPTION->BASE.BASE;
  Widget800DFFEC *BASE = &POSITION->BASE;
  Layer800DC908 *LAYER;
  s32 SHIFT;

  LAYER = LayoutFindLayer(BASE->RES, &BASE->LAYERNAME);
  SHIFT = 0;
  if (CAPTION->CENTER != 0) {
    SHIFT = -TextWidth(StrChars(&CAPTION->TEXT), -1, 1.0f) / 2;
  }
  ((Win800E4ED4Input *)CAPTION)->v6((s32)((f32)SHIFT + (((Layer800DC908 *)BASE->LAYERRES)->WAVE + (f32)(POSITION->X + LAYER->SIZE[0]))),
    POSITION->Y + LAYER->SIZE[1], &CAPTION->TEXT, CAPTION->NEGA, 6, (f32)CAPTION->SIZE);
}
}
#else
void CaptionDraw(Widget800DBB84 *CAPTION) {
  CAPTION->Widget800DBB84::v3(NULL);
}
}

void Widget800DBB84::v3(void *) {
  const Layer800DC908 *LAYER_WIDGET = static_cast<const Layer800DC908 *>(LAYERRES);
  if (LAYER_WIDGET == NULL) return;
  const s32 SHIFT = CENTER && TEXT.data != NULL ? -TextWidth(TEXT.data, -1, 1.0f) / 2 : 0;
  v6((s32)((f32)SHIFT + (LAYER_WIDGET->WAVE + (f32)(X + LAYER_WIDGET->SIZE[0]))),
    Y + LAYER_WIDGET->SIZE[1], &TEXT, NEGA, 6, (f32)SIZE);
}
#endif
