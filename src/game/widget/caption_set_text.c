#include "m2c/m2c_prelude.h"
#include "game/proto/widget_functions_apart.h"
#include "game/proto/tex_db.h"
#include "game/widget/caption_widget.h"

// gives a caption another text
void CaptionSetText(void *OBJECT, void *TEXT) {
  Widget800DBB84 *CAPTION = (Widget800DBB84 *)OBJECT;
  StrAssign((StrBytes *)&CAPTION->TEXT, TEXT, 0, -1);
}
