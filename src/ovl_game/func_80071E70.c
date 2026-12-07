/** Proj_InitPool @ 0x80071E70 (GAME.OVL) [confirmed]
 * Mem_Alloc(DAT_80059062*0xa0), clears the 15 class heads g8011a49c..a4d4, count g8011a1ec and queue g8011a498,
 * chains blocks of 0xa0 via +0x68 as free list g8011a1e8 (prev +0x64), g8011a1d8=0 (peak); called by Game_Main.
 */
#include "common.h"

typedef struct Proj {
    s8 active;
    u8 pad1[0x5B];
    s32 f5C;
    s32 f60;
    struct Proj *prev;
    struct Proj *next;
    u8 pad6C[0x34];
} Proj;

Proj *Mem_Alloc(s32);
extern s16 D_80059062;
extern s32 D_80116A1C;
extern s32 D_80116A20;
extern s32 D_80116A24;
extern s32 D_80116A28;
extern s32 D_8011A1D8;
extern Proj *D_8011A1E0[];
extern s32 D_8011A1E4;
extern Proj *D_8011A1E8;
extern s32 D_8011A1EC;
extern s32 D_8011A498;

void Proj_InitPool(void) {
    s32 i;
    Proj **pool;
    s32 *slot;
    Proj *block;
    Proj *cur;
    Proj *prev;
    Proj *end;

    prev = 0;
    D_80116A1C = 0;
    D_80116A24 = 0;
    D_80116A20 = 0;
    D_80116A28 = 0;
    block = Mem_Alloc(D_80059062 * sizeof(Proj));
    i = 0xE;
    pool = D_8011A1E0;
    pool[0] = block;
    slot = (s32 *)((u8 *)pool + 0x2F4);
    D_8011A1EC = 0;
    D_8011A1E4 = 0;
    D_8011A1E8 = block;
    D_8011A498 = 0;
    do {
        *slot = 0;
        i -= 1;
        slot = slot - 1;
    } while (i >= 0);
    cur = D_8011A1E0[0];
    end = cur + D_80059062;
    while (cur < end) {
        cur->prev = prev;
        cur->f60 = 0;
        cur->f5C = 0;
        cur->active = 0;
        prev = cur;
        cur++;
        prev->next = cur;
    }
    prev->next = 0;
    D_8011A1D8 = 0;
}
