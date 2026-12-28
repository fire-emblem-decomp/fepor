#ifndef FEPOR_PORT_VIDEO_H
#define FEPOR_PORT_VIDEO_H

#include <dolphin/gx.h>

#ifdef __cplusplus
extern "C" {
#endif

GXRenderModeObj fepor_unpack_render_mode(const u32 *WORDS);
void fepor_apply_packed_render_mode(const u32 *WORDS);
void DemoReInit(GXRenderModeObj *MODE);

#ifdef __cplusplus
}
#endif

#endif
