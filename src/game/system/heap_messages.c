#include "m2c/m2c_prelude.h"

// what the heap manager in arena.c and arena_alloc_block.c prints, one message after the other
#pragma force_active on
PORT_SECTION(".rodata") static const char HEAP_MESSAGES[464] =
  "me+size=ta\n\0"
  "me=ta+size\n\0"
  "\n\0"
  // the memory of the console
  "%08X-%08X(%8d)  \203Q\201[\203\200\203L\203\205\201[\203u\202\314\203\201\203\202\203\212\213\363\212\324\n\0"
  // the memory the manager has
  "%08X-%08X(%8d)  \203}\203l\201[\203W\203\203\202\252\212\307\227\235\202\265\202\304\202\242\202\351\203\201\203\202\203\212\213\363\212\324\n\0"
  // the memory that is free now
  "%08X-%08X(%8d)  \214\273\215\335\202\314\213\363\202\253\203A\203\212\201[\203i\213\363\212\324\n\0"
  "================================================\n\0"
  "#%2d:[%08X-%08X](%7d) %s\n\0"
  // the heap %s is destroyed
  "\203q\201[\203v%s\202\315\224j\212\374\202\263\202\352\202\334\202\267\n\0"
  // a heap of %d kbytes was made at %08X, its name is %s
  "0x%08X\202\311%s\202\306\226\274\225t\202\257\202\347\202\352\202\275%dkbyte\202\314\203q\201[\203v\202\360\215\354\220\254\202\265\202\334\202\265\202\275\n\0"
  "Arena::Initialize()\n\0"
  // manages this memory
  "\210\310\211\272\202\314\203\201\203\202\203\212\227\314\210\346\202\360\212\307\227\235\202\265\202\334\202\267(0x%08X-0x%08X)\n\0"
  // a cell with its size and the ones before and after it
  "\007%dC%06X(%7d) P%06X N%06X\n\0"
  // an unused one
  "\0077\0"
  "Total Size: %08X(%8d)\n\0"
  "Cell Count: %8d(%8d[byte])\n";
