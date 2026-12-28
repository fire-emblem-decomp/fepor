// the empty tag StrInitRange's range constructors take after the allocator (c++ only)
#ifndef GAME_ITERATOR_CATEGORY_H
#define GAME_ITERATOR_CATEGORY_H

struct Category { Category() {} };
static inline Category category(const char *) { return Category(); }

#endif
