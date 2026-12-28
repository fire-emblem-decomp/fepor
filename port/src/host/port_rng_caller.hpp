#ifndef FEPOR_PORT_RNG_CALLER_HPP
#define FEPOR_PORT_RNG_CALLER_HPP

#include <string>

// the name of the game function that asked for the random number being drawn, from the stack above the generator. slow, so only the
// traces of the test runs ask (port_state_trace.cpp has it)
std::string rng_caller();

#endif
