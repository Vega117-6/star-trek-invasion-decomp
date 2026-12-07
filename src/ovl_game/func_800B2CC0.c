/** Weapon_FreeFactionShotTemplates @ 0x800B2CC0 (GAME.OVL) [confirmed]
 * From Fx_FreeAll: for each pointer 80116B60[f] frees the 13 blocks +0xC and the table, clears.
 */
#include "common.h"

extern void Mem_Free(void *);
extern u8 D_80116B5C[];

void Weapon_FreeFactionShotTemplates(void) {
    u8 *base;
    void **s3;
    void *s2;
    u8 *s0;
    s32 s1;

    base = D_80116B5C;
    s3 = (void **)(base + 4);
    do {
        s2 = *s3;
        if (s2 != NULL) {
            s1 = 0;
            s0 = s2;
            do {
                if (*(void **)(s0 + 0xC) != NULL) {
                    Mem_Free(*(void **)(s0 + 0xC));
                }
                s1++;
                s0 += 0x10;
            } while (s1 < 0xD);
            Mem_Free(s2);
        }
        *s3 = NULL;
        s3++;
    } while ((s32)s3 < (s32)(base + 0x2C));
}
