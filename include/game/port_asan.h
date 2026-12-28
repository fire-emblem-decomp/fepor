#ifndef GAME_PORT_ASAN_H
#define GAME_PORT_ASAN_H

// see port/src/host/port_asan.cpp. the first two take the block after it left or before it enters the free list
struct Blk8032AB88;
struct Heap8032AB88;
void fepor_asan_block_used(const Blk8032AB88 *BLOCK);
// see FEPOR_TEST_LEFTOVERS in port_monkey.cpp
void fepor_asan_print_owners(const Heap8032AB88 *HEAP, const char *PLACE);
void fepor_asan_block_freed(const Blk8032AB88 *BLOCK);

#endif
