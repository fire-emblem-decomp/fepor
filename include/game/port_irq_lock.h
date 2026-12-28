#ifndef GAME_PORT_IRQ_LOCK_H
#define GAME_PORT_IRQ_LOCK_H

// the sound manager nests its interrupt disabled sections with one shared counter, which is safe on the GameCube because
// its threads never run at the same time. host threads do, so each thread keeps its own nesting and saved levels
#ifndef __MWERKS__
PORT_C_BEGIN
void port_irq_lock(void);
void port_irq_unlock(void);
PORT_C_END
#endif

#endif
