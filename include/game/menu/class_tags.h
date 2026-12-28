// names of c++ classes for c regions under mwcc. a class has to be declared in c++ mode first: a c mention of its tag
// (a typedef, struct X;) before that makes mwcc reject the later class definition ("tag redefined"). so the class
// forward declaration sits in a c++ block and the c typedef after it, the same pair the host headers write by hand.
// include this before any header that names one of these classes in c
#ifndef GAME_CLASS_TAGS_H
#define GAME_CLASS_TAGS_H
#ifdef __MWERKS__
#pragma push
#pragma cplusplus on
class Menu8028E500;
class Item8028E4B4;
class Menu80290490;
#pragma pop
typedef struct Menu8028E500 Menu8028E500;
typedef struct Item8028E4B4 Item8028E4B4;
typedef struct Menu80290490 Menu80290490;
#endif
#endif
