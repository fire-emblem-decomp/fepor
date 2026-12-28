#include "m2c/m2c_prelude.h"
#include "game/proto/widget_functions_apart.h"

// how far two places in the buffer are apart
s32 WidgetSortBufferDistance(s32 *LAST, s32 *FIRST) {
    return (s32) (*LAST - *FIRST) / 4;
}
