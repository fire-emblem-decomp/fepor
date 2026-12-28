#ifndef GAME_PORT_VIDEO_MODE_H
#define GAME_PORT_VIDEO_MODE_H

#include <dolphin/vi.h>

#ifdef __cplusplus
extern "C" {
#endif
void fepor_configure_video(const GXRenderModeObj *MODE);
// graphics.widescreen: VIConfigure with the logical width the window asks for
void fepor_wide_configure(const GXRenderModeObj *MODE);
void fepor_flush_video(void);
void fepor_latch_video_format(void);
u32 fepor_tv_format(void);
#ifdef __cplusplus
}
#endif

#endif
