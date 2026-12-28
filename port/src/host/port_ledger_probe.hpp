#ifndef FEPOR_PORT_LEDGER_PROBE_HPP
#define FEPOR_PORT_LEDGER_PROBE_HPP

#include <cstdio>

// writes what the game's own functions say about every unit, item and a few hundred pairs of units. SEED picks the pairs, null for
// the default ones, and BATTLE writes the forecast the game has just worked out
void ledger_probe(std::FILE *OUT, const char *SEED, void (*BATTLE)());

#endif
