// the ledger lists what the game decides, one block per step, so a run can be compared with the original's. tests only
#ifndef GAME_PORT_LEDGER_H
#define GAME_PORT_LEDGER_H

#if defined(FEPOR_RUNTIME) && !defined(__MWERKS__)
#ifdef __cplusplus
extern "C" {
#endif
// set by FEPOR_LEDGER, a normal run only tests it
extern unsigned char fepor_ledger_on;
void fepor_ledger_step(const char *KIND);
void fepor_ledger_draw(u32 NATIVE_FUNCTION, s32 LIMIT);
void fepor_ledger_line(const char *TEXT);
void fepor_ledger_end(const char *WHY);
// once per poll of the pad. a run that takes no step for ten minutes waits for a press nobody makes and ends
void fepor_ledger_poll(void);
// the player's own phase in the hands of the computer runs with the enemy's settings
void fepor_ledger_auto(void);
#ifdef __cplusplus
}
#endif
#define PORT_LEDGER(KIND) (fepor_ledger_on ? fepor_ledger_step(KIND) : (void)0)
#define PORT_LEDGER_AUTO() (fepor_ledger_on ? fepor_ledger_auto() : (void)0)
#define PORT_LEDGER_DRAW(NATIVE_FUNCTION, LIMIT) (fepor_ledger_on ? fepor_ledger_draw(NATIVE_FUNCTION, LIMIT) : (void)0)
#else
#define PORT_LEDGER(KIND) ((void)0)
#define PORT_LEDGER_AUTO() ((void)0)
#endif

#endif
