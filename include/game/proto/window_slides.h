#ifndef GAME_PROTO_WINDOW_SLIDES_H
#define GAME_PROTO_WINDOW_SLIDES_H

#ifdef __cplusplus
extern "C" {
#endif
void WindowSlideOut(void *OWNER, void *WINDOW, const void *END, u8 BLOCKING);
void WindowSlideIn(void *OWNER, void *WINDOW, const void *END, u8 BLOCKING);
void WindowSlide(void *OWNER, void *WINDOW, const void *END, u8 BLOCKING);
#ifdef __cplusplus
}
#endif

#endif
