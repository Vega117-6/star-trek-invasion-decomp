/** Ai_ChooseWeaponIndex @ 0x800BF34C (GAME.OVL) [confirmed]
 * Read: rand&0xF == 0 (1/16, and for hostile ships with 8011B434 only half the time) picks at random from the
 * secondary list (*param_2 = 0), == 1 picks at random among the primaries, otherwise (14/16) the last one =
 * weakest of the primaries (lists are sorted by decreasing damage by Ai_BuildClassActionLists); weapons 1 and 3
 * step back to the previous index 7 times out of 8.
 */
#include "common.h"

typedef struct WeaponSet {
    u16 primaryCount;
    u16 secondaryCount;
    s32 *list;
} WeaponSet;
typedef struct WeaponDef { u8 pad[52]; } WeaponDef;

extern s32 D_8005695C;
extern u8 D_8011B434;
extern WeaponDef *D_8011C308;

s32 Ai_ChooseWeaponIndex(WeaponSet *set, u8 *outFlag, u8 *ship) {
    s32 idx;
    s32 type;
    s32 seed;

    seed = (-D_8005695C >> 3) ^ (D_8005695C << 5);
    D_8005695C = seed;
    if ((seed & 0xF) >= 2) {
        idx = set->primaryCount - 1;
    } else {
        if ((seed & 0xF) == 0) {
            if ((*(u32 *)(ship + 0xFC) & 0x4000) && D_8011B434) {
                D_8005695C = (-D_8005695C >> 3) ^ (D_8005695C << 5);
                if ((D_8005695C & 0x3F) > 0x20) {
                    goto primary;
                }
            }
            D_8005695C = (-D_8005695C >> 3) ^ (D_8005695C << 5);
            idx = (D_8005695C & 0x7FFFFFFF) % set->secondaryCount;
            *outFlag = 0;
        } else {
primary:
            D_8005695C = (-D_8005695C >> 3) ^ (D_8005695C << 5);
            idx = (D_8005695C & 0x7FFFFFFF) % set->primaryCount;
        }
    }
    type = (WeaponDef *)set->list[idx] - D_8011C308;
    if (type == 1) goto dec;
    if (type == 3) {
dec:
        D_8005695C = (-D_8005695C >> 3) ^ (D_8005695C << 5);
        if ((D_8005695C & 7) == 0) {
            return idx;
        }
        idx--;
    }
    return idx;
}
