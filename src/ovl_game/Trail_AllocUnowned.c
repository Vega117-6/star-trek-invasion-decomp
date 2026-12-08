#include "common.h"
/** Trail_AllocUnowned @ 0x800D7F40 (GAME.OVL) [confirmed]
 * Takes the g8011e0e4 entry of the pool (30 x 0xe8) without checking whether it is free and sets +0=1 (reserved:
 * Trail_Spawn skips entries with +0!=0), flag +0x28=1 (active), length +0x18=15, head +0x1a=0; no owner; then
 * advances g8011e0e4 modulo 30. Only caller EnergyBarrier_InitTrails (800dd110); Trail_Clear releases them.
 * Note: does not return the trail, so the caller must get it from the index.
 */

typedef struct {
    s16 active;
    u8 pad2[0x16];
    s16 life;
    s16 age;
    u8 pad1C[0xC];
    s16 owner;
    u8 pad2A[0xE8 - 0x2A];
} Trail;
extern s32 D_8011E0E4;
extern Trail *D_8011E0F4;

Trail *Trail_AllocUnowned(void) {
    s32 i, j, n, k;
    Trail *t;

    i = D_8011E0E4;
    k = 0x88888889;
    j = (i << 3) - i;
    do {
    n = i + 1;
    t = (Trail *)((u8 *)D_8011E0F4 + ((((j << 2) + i)) << 3));
    t->active = 1;
    t->owner = 1;
    t->life = 0xF;
    t->age = 0;
    D_8011E0E4 = n % 30;
    } while (0);
    if (k != 0x88888889) t = 0;
    return t;
}
