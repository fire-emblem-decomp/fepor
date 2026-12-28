#ifndef GAME_PORT_HEAP_LOCK_H
#define GAME_PORT_HEAP_LOCK_H

// the game's heaps have no locks because the GameCube never switches between its threads inside an allocator call.
// host threads run in parallel, so the allocator's list updates take this lock. a thread never waits for another
// thread while it holds it
#ifdef __MWERKS__
#define PORT_HEAP_LOCK() ((void)0)
#define PORT_HEAP_UNLOCK() ((void)0)
#else
PORT_C_BEGIN
void port_heap_lock(void);
void port_heap_unlock(void);
PORT_C_END
#define PORT_HEAP_LOCK() port_heap_lock()
#define PORT_HEAP_UNLOCK() port_heap_unlock()
#endif

#endif
