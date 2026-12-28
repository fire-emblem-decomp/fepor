#ifndef GAME_THP_RETRACE_CALLBACK_H
#define GAME_THP_RETRACE_CALLBACK_H

typedef void (*VIRetraceCallback)(u32);

// the post-retrace callback that was installed before the THP player replaced it with
// THPPlayControl. THPPlayControl calls it and THPPlayerStop puts it back
extern VIRetraceCallback THPOldVIPostCallback;

#endif
