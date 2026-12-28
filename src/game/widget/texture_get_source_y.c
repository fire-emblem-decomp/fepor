#include "m2c/m2c_prelude.h"
#include "game/widget/texture_widget.h"
#include "game/proto/widget_functions.h"

// how far down in the image the part to draw starts
s32 TextureGetSourceY(void *TEXTURE) {
    return ((Widget800E4084 *)TEXTURE)->SRCY;
}
