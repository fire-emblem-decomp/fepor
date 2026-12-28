#ifndef FEPOR_PORT_DC1_H
#define FEPOR_PORT_DC1_H

#ifdef __cplusplus
extern "C" {
#endif

// the dc1 state rows count colours that did not arrive where the game sent them. COLOR is the word 0xRRGGBBAA that was meant
// the map floor's material colour, checked against the record of what gx has
void port_dc1_floor(u32 COLOR);
// the gradient strip above the button captions, just queued. it goes from clear black at the top to solid black
void port_dc1_strip(void);
// a vertex coloured shape of a 2D layout, OWN when it got a gradient quad of its own
void port_dc1_shape(int OWN);
// a GXPeekZ call, ANSWERED when the renderer had a depth for it
void port_dc1_peek(int ANSWERED);
// a battle map object whose floor is sand, it draws before the units' shadows
void port_dc1_sand(void);
// the text effects of the newest yes or no prompt: 1 outline, 2 shadow
extern u32 port_dc1_prompt_effects;

#ifdef __cplusplus
}
#endif
#endif
