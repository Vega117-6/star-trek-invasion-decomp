/** Asteroid_AllocPool @ 0x800C4B54 (GAME.OVL) [confirmed]
 * Mem_Alloc(0x5140)=200 nodes of 0x68 in da30, chains them into free list da38 (next +0x60, prev +0x64), active
 * list da34 and total da84 zeroed; called by Asteroid_InitField and Asteroid_SetupLargeAsteroid.
 */
#include "common.h"

void *Mem_Alloc(s32 n);
extern void *D_8011DA30;
extern s32 D_8011DA34;
extern void *D_8011DA38;
extern s16 D_8011DA84;
void Asteroid_AllocPool(void) {
    s32 i; void **a; void **v;
    a = Mem_Alloc(0x5140);
    v = 0; i = 0;
    D_8011DA30 = a; D_8011DA34 = 0; D_8011DA84 = 0; D_8011DA38 = a;
    do {
        a[0x19] = v;
        a[0x18] = 0;
        v = a;
        a = v + 0x1A;
        i++;
        v[0x18] = a;
    } while (i < 0xC8);
    v[0x18] = 0;
}
