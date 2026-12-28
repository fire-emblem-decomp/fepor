#ifndef FEPOR_PORT_CARD_H
#define FEPOR_PORT_CARD_H

// game.fast_transitions=instant shows the chapter title card short: the movie starts where the orb glows, the title
// words are there at once, and the card fades in from white, holds and fades out. every macro is inert under mwcc
#ifndef __MWERKS__
#ifdef __cplusplus
extern "C" {
#endif
// true once a movie picture is on the screen (thp_player.c)
u8 port_movie_showing(void);
#ifdef __cplusplus
}
#endif
#endif

#ifdef FEPOR_RUNTIME
#ifdef __cplusplus
extern "C" {
#endif
// the frame the movie of PATH starts at
s32 port_card_start_frame(const char *PATH);
// true when the short card took over the card process's tick (movie.c)
u8 port_card_short(void *SELF);
// white over the movie while the card waits for its title, fades in or out
void port_card_short_cover(void);
void port_card_short_waiting(void);
#ifdef __cplusplus
}
#endif
#define PORT_CARD_START_FRAME(PATH) port_card_start_frame(PATH)
#define PORT_CARD_SHORT(SELF) port_card_short(SELF)
#define PORT_CARD_SHORT_COVER() port_card_short_cover()
#define PORT_CARD_SHORT_WAITING() port_card_short_waiting()
#else
#define PORT_CARD_START_FRAME(PATH) 0
#define PORT_CARD_SHORT(SELF) 0
#define PORT_CARD_SHORT_COVER() ((void)0)
#define PORT_CARD_SHORT_WAITING() ((void)0)
#endif

#endif
