// ends a GXBegin batch on the host. the original code has no GXEnd and the mwcc build emits nothing for this macro.
// Aurora's GXBegin stops on a second begin without an end when its check is compiled in
#ifndef GAME_GX_BATCH_H
#define GAME_GX_BATCH_H

#ifdef PORT_AURORA
#define GX_BATCH_END() GXEnd()
#else
#define GX_BATCH_END()
#endif

#endif
