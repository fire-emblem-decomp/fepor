// how the parts of the movie player hand their buffers on. the read thread fills a read buffer, the video thread makes a texture
// set of it and the audio thread an audio buffer, and each goes back to its first queue after its use
#ifndef GAME_THP_QUEUES_H
#define GAME_THP_QUEUES_H

#include <dolphin/os/OSMessage.h>
#include "game/gfx/thp_player_record.h"

PORT_C_BEGIN
// read buffers: free, with a frame, and those the audio thread is done with
extern OSMessageQueue THPFreeReadQueue;
extern OSMessageQueue THPReadedQueue;
extern OSMessageQueue THPReadedQueue2;
// texture sets: free, with a picture, and those that were on the screen
extern OSMessageQueue THPFreeTextureQueue;
extern OSMessageQueue THPDecodedTextureQueue;
extern OSMessageQueue THPUsedTextureQueue;
// audio buffers: free, and with sound
extern OSMessageQueue THPFreeAudioQueue;
extern OSMessageQueue THPDecodedAudioQueue;
// whether the first frame could be made, for THPPlayerPrepare
extern OSMessageQueue THPPrepareQueue;

// 1 after THPPlayerInit
extern s32 THPInitialized;
// who else plays sound: 0 nobody, 1 and 2 the game's own mixer
extern s32 THPAudioSystem;
PORT_C_END

#endif
