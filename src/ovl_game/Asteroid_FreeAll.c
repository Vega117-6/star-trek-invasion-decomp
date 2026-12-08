#include "common.h"
/** Asteroid_FreeAll @ 0x800C4DC0 (GAME.OVL) [confirmed]
 * Mem_Free of da30 (node pool) and da3c (backdrop sprites) zeroing the pointers; called in the Game_Main
 * shutdown.
 */

extern void *D_8011DA30[];
extern void *D_8011DA3C;
void Mem_Free(void *ptr);

void Asteroid_FreeAll(void) {
    if (D_8011DA30[0] != NULL) {
        Mem_Free(D_8011DA30[0]);
        D_8011DA30[0] = NULL;
    }
    if (D_8011DA3C != NULL) {
        Mem_Free(D_8011DA3C);
        D_8011DA3C = NULL;
    }
}
