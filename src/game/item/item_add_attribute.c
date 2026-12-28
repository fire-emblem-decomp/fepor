#include "m2c/m2c_prelude.h"
#include "game/proto/item_functions.h"
#ifdef PORT_GAME_SDK
s32 strcmp(const char *, const char *);
#endif
#include "game/item/item_strings.h"

#include "game/item/item_record.h"
// sets the attribute that a word of the item data names
void ItemAddAttribute(ItemRec *ITEM, const char *WORD) {
    if (WORD != 0) {
        if (strcmp(WORD, STR_WORD_INFINITY) == 0) {
            ITEM->flags |= ITEM_INFINITY;
            return;
        }
        if (strcmp(WORD, STR_WORD_VALUABLE) == 0) {
            ITEM->flags |= ITEM_VALUABLE;
            return;
        }
        if (strcmp(WORD, STR_WORD_TWICE) == 0) {
            ITEM->flags |= ITEM_TWICE;
            return;
        }
        if (strcmp(WORD, STR_WORD_REVATR) == 0) {
            ITEM->flags |= ITEM_REVATR;
            return;
        }
        if (strcmp(WORD, STR_WORD_LONGFAR) == 0) {
            ITEM->flags |= ITEM_LONGFAR;
            return;
        }
        if (strcmp(WORD, STR_WORD_FANG) == 0) {
            ITEM->flags |= ITEM_FANG | ITEM_INFINITY | ITEM_VALUABLE;
            return;
        }
        if (strcmp(WORD, STR_WORD_MAGSW) == 0) {
            ITEM->flags |= ITEM_MAGSW;
            return;
        }
        if (strcmp(WORD, STR_WORD_POISON) == 0) {
            ITEM->flags |= ITEM_POISON;
            return;
        }
        if (strcmp(WORD, STR_WORD_RESIRE) == 0) {
            ITEM->flags |= ITEM_RESIRE;
            return;
        }
        if (strcmp(WORD, STR_WORD_SH) == 0) {
            ITEM->flags |= ITEM_SHOOTER;
            return;
        }
        if (strcmp(WORD, STR_WORD_CRIT0) == 0) {
            ITEM->flags |= ITEM_CRIT0;
            return;
        }
        if (strcmp(WORD, STR_WORD_SEALCRIT) == 0) {
            ITEM->flags |= ITEM_SEALCRIT;
            return;
        }
        if (strcmp(WORD, STR_WORD_SKYSFXSEAL) == 0) {
            ITEM->flags |= ITEM_SKYSFXSEAL;
            return;
        }
        if (strcmp(WORD, STR_WORD_LYCSFXSEAL) == 0) {
            ITEM->flags |= ITEM_LYCSFXSEAL;
            return;
        }
        if (strcmp(WORD, STR_WORD_LYCDAMHALF) == 0) {
            ITEM->flags |= ITEM_LYCDAMHALF;
            return;
        }
        if (strcmp(WORD, STR_WORD_HEROONLY) == 0) {
            ITEM->flags |= ITEM_HEROONLY;
            return;
        }
        if (strcmp(WORD, STR_WORD_HUMANONLY) == 0) {
            ITEM->flags |= ITEM_HUMANONLY;
            return;
        }
        if (strcmp(WORD, STR_WORD_BEASTONLY) == 0) {
            ITEM->flags |= ITEM_BEASTONLY;
            return;
        }
        if (strcmp(WORD, STR_WORD_SFXSEAL) == 0) {
            ITEM->flags |= ITEM_SFXSEAL;
            return;
        }
        if (strcmp(WORD, STR_WORD_KNIGHTONLY) == 0) {
            ITEM->flags |= ITEM_KNIGHTONLY;
            return;
        }
        if (strcmp(WORD, STR_WORD_BREATH) == 0) {
            ITEM->flags |= ITEM_BREATH;
            return;
        }
        if (strcmp(WORD, STR_WORD_SHOOTONLY) == 0) {
            ITEM->flags |= ITEM_SHOOTONLY;
            return;
        }
        if (strcmp(WORD, STR_WORD_EQA) == 0) {
            ITEM->flags |= ITEM_EQA;
            return;
        }
        if (strcmp(WORD, STR_WORD_EQB) == 0) {
            ITEM->flags |= ITEM_EQB;
            return;
        }
        if (strcmp(WORD, STR_WORD_EQC) == 0) {
            ITEM->flags |= ITEM_EQC;
            return;
        }
        if (strcmp(WORD, STR_WORD_EQD) == 0) {
            ITEM->flags |= ITEM_EQD;
            return;
        }
        if (strcmp(WORD, STR_WORD_EQREVA) == 0) {
            ITEM->flags |= ITEM_EQREVA;
            return;
        }
        if (strcmp(WORD, STR_WORD_MOVTW) == 0) {
            ITEM->flags |= ITEM_MOVTW;
            return;
        }
        if (strcmp(WORD, STR_WORD_BEASTSAMUL) == 0) {
            ITEM->flags |= ITEM_BEASTSAMUL;
            return;
        }
        if (strcmp(WORD, STR_WORD_JH) == 0) {
            ITEM->flags |= ITEM_HALF_BEAST;
            return;
        }
        if (strcmp(WORD, STR_WORD_WEAKA) == 0) {
            ITEM->flags |= ITEM_WEAKA;
            return;
        }
        if (strcmp(WORD, STR_WORD_STORMSW) == 0) {
            ITEM->flags |= ITEM_STORMSW;
            return;
        }
        if (strcmp(WORD, STR_WORD_FLUTTER) == 0) {
            ITEM->flags |= ITEM_FLUTTER;
            return;
        }
        if (strcmp(WORD, STR_WORD_FINALONLY) == 0) {
            ITEM->flags |= ITEM_FINALONLY;
            return;
        }
        if (strcmp(WORD, STR_WORD_BLACKONLY) == 0) {
            ITEM->flags |= ITEM_BLACKONLY;
            return;
        }
        if (strcmp(WORD, STR_WORD_NONEART) == 0) {
            ITEM->flags |= ITEM_ARTICLE_NONE;
        }
    }
}
