#ifndef GAME_AI_EVENT_PROBE_H
#define GAME_AI_EVENT_PROBE_H

typedef struct {
  void *vt;
  s32 MIND;
} Msg801035D4;

PORT_LAYOUT(Msg801035D4Layout, PORT_OFFSET(Msg801035D4, MIND) == 4)

#endif
