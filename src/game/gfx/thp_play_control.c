#include "m2c/m2c_prelude.h"
#include "game/gfx/thp_retrace_callback.h"
#include "game/gfx/thp_queues.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/thp_play_control.h"

// the heart of the movie player, with the names it has in the sdk (THPPlayer.c)

// 100.0f
extern const f32 lbl_8037A128;

#ifdef PORT_GAME_SDK
u32 VIGetNextField(void);
u32 VIGetTvFormat(void);
#endif

#define ActivePlayer THPActivePlayer

#pragma push
#pragma force_active off
// an interlaced movie starts with the field its first picture belongs to
static s32 ProperTimingForStart(void) {
    if (ActivePlayer.videoInfo.videoType & 1) {
        if (VIGetNextField() == 0)
            return 1;
    } else if (ActivePlayer.videoInfo.videoType & 2) {
        if (VIGetNextField() == 1)
            return 1;
    } else
        return 1;

    return 0;
}
#pragma pop

#pragma push
#pragma force_active off
// whether the next picture is due: every other field, or by the rate of the movie against 50 or 59.94 retraces a second
static s32 ProperTimingForGettingNextFrame(void) {
    if (ActivePlayer.videoInfo.videoType & 1) {
        if (VIGetNextField() == 0) {
            return 1;
        }
    } else if (ActivePlayer.videoInfo.videoType & 2) {
        if (VIGetNextField() == 1) {
            return 1;
        }
    } else {
        s32 frameRate = lbl_8037A128 * ActivePlayer.header.frameRate;
        if (VIGetTvFormat() == 1) {
            ActivePlayer.curCount = ActivePlayer.retaceCount * frameRate / 5000;
        } else {
            ActivePlayer.curCount = ActivePlayer.retaceCount * frameRate / 5994;
        }

        if (ActivePlayer.prevCount != ActivePlayer.curCount) {
            ActivePlayer.prevCount = ActivePlayer.curCount;
            return 1;
        }
    }

    return 0;
}
#pragma pop

#pragma push
#pragma force_active off
static void PushUsedTextureSet(void *buffer) {
    OSSendMessage(&THPUsedTextureQueue, buffer, OS_MESSAGE_NOBLOCK);
}
#pragma pop

// PlayControl of the sdk, runs after every retrace. shows the next picture when it is due, but waits while the sound is more than one
// frame behind, and notices the end of the movie
void THPPlayControl(u32 retraceCnt) {
    THPTextureSet *decodedTexture;

    if (THPOldVIPostCallback != NULL)
        THPOldVIPostCallback(retraceCnt);

    decodedTexture = (THPTextureSet *)-1;
    if (ActivePlayer.open && ActivePlayer.state == THP_STATE_PLAYING) {
        if (ActivePlayer.dvdError || ActivePlayer.videoError) {
            ActivePlayer.state = THP_STATE_ERROR;
            ActivePlayer.internalState = THP_STATE_ERROR;
            return;
        }

        ++ActivePlayer.retaceCount;

        if (ActivePlayer.retaceCount == 0) {
            if (ProperTimingForStart()) {
                if (ActivePlayer.audioExist) {
                    if (ActivePlayer.curVideoNumber - ActivePlayer.curAudioNumber <= 1) {
                        decodedTexture = PopDecodedTextureSet(OS_MESSAGE_NOBLOCK);
                        ActivePlayer.curVideoNumber++;
                    } else {
                        ActivePlayer.internalState = THP_STATE_PLAYING;
                    }
                } else {
                    decodedTexture = PopDecodedTextureSet(OS_MESSAGE_NOBLOCK);
                }
            } else {
                ActivePlayer.retaceCount = -1;
            }
        } else {
            if (ActivePlayer.retaceCount == 1) {
                ActivePlayer.internalState = THP_STATE_PLAYING;
            }

            if (ProperTimingForGettingNextFrame()) {
                if (ActivePlayer.audioExist) {
                    if (ActivePlayer.curVideoNumber - ActivePlayer.curAudioNumber <= 1) {
                        decodedTexture = PopDecodedTextureSet(OS_MESSAGE_NOBLOCK);
                        ActivePlayer.curVideoNumber++;
                    }
                } else {
                    decodedTexture = PopDecodedTextureSet(OS_MESSAGE_NOBLOCK);
                }
            }
        }

        if (decodedTexture != NULL && decodedTexture != (THPTextureSet *)-1) {
            if (ActivePlayer.dispTextureSet != NULL)
                PushUsedTextureSet(ActivePlayer.dispTextureSet);
            ActivePlayer.dispTextureSet = decodedTexture;
        }

        if ((ActivePlayer.playFlag & THP_LOOPS) == 0) {
            if (ActivePlayer.audioExist) {
                s32 audioFrame = ActivePlayer.curAudioNumber + ActivePlayer.initReadFrame;
                if (audioFrame == ActivePlayer.header.numFrames && ActivePlayer.playAudioBuffer == NULL) {
                    ActivePlayer.internalState = THP_STATE_PLAYED;
                    ActivePlayer.state = THP_STATE_PLAYED;
                }
            } else {
                s32 curFrame;
                if (ActivePlayer.dispTextureSet != NULL)
                    curFrame = ActivePlayer.dispTextureSet->frameNumber + ActivePlayer.initReadFrame;
                else
                    curFrame = ActivePlayer.initReadFrame - 1;
                if (curFrame == ActivePlayer.header.numFrames - 1 && decodedTexture == NULL) {
                    ActivePlayer.internalState = THP_STATE_PLAYED;
                    ActivePlayer.state = THP_STATE_PLAYED;
                }
            }
        }
    }
}
