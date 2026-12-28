#ifndef FEPOR_PORT_TEXT_LOG_H
#define FEPOR_PORT_TEXT_LOG_H

// the strings the game drew in the last finished frame, read by the replay state dump. the code is in
// port/src/host/port_text_log.cpp

#ifdef __cplusplus
extern "C" {
#endif

// only the replay state dump reads the strings, nothing is kept until it asks for them
void port_text_keep(void);
void port_text_drawn(const char *TEXT);
void port_text_frame(void);

#ifdef __cplusplus
}
#endif

// the hook in the game's two text draws. a test that links a game unit alone has no log
#ifdef FEPOR_RUNTIME
#define PORT_TEXT_DRAWN(TEXT) port_text_drawn(TEXT)
#else
#define PORT_TEXT_DRAWN(TEXT) ((void)0)
#endif

#endif
