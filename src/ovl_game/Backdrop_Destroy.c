#include "common.h"
/** Backdrop_Destroy @ 0x8008ADF4 (GAME.OVL) [confirmed]
 * Verified: DAT_8011B7D8 = param_1+0x54, Mem_Free of +0x74 and, if non-null, of buffers at +0x78, +0x7C, +0x80
 * (offsets 0x24/0x28/0x2C from the saved pointer), then Ship_Destroy (800c113c); installed in +0x4C by 8008a524
 * (r.50) and 8008a7fc (r.45).
 */

void Mem_Free(void *ptr);
void Ship_Destroy(void *ship);
extern void *D_8011B7D8;

void Backdrop_Destroy(void *arg0) {
    void *first;

    first = *(void **)((u8 *)arg0 + 0x74);
    D_8011B7D8 = (u8 *)arg0 + 0x54;
    Mem_Free(first);
    if (*(void **)((u8 *)D_8011B7D8 + 0x24) != NULL) {
        Mem_Free(*(void **)((u8 *)D_8011B7D8 + 0x24));
    }
    if (*(void **)((u8 *)D_8011B7D8 + 0x28) != NULL) {
        Mem_Free(*(void **)((u8 *)D_8011B7D8 + 0x28));
    }
    if (*(void **)((u8 *)D_8011B7D8 + 0x2C) != NULL) {
        Mem_Free(*(void **)((u8 *)D_8011B7D8 + 0x2C));
    }
    Ship_Destroy(arg0);
}
