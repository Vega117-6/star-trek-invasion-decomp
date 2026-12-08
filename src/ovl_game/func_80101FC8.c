#include "common.h"
/** Boss_Shutdown @ 0x80101FC8 (GAME.OVL) [confirmed]
 * If 8011FC9C (0x9B8 buffer allocated in Boss_Update state 0) is non-null calls Mem_Free; called from Game_Main at
 * shutdown.
 */

extern void *D_8011FC9C;
void Mem_Free(void *ptr);

void func_80101FC8(void) {
    if (D_8011FC9C != NULL) {
        Mem_Free(D_8011FC9C);
    }
}
