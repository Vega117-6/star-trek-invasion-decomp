/** Ai_FreeClassActionLists @ 0x800C1504 (GAME.OVL) [confirmed]
 * Called in the Game_Main shutdown: Mem_Free of the primary/secondary lists of each type and of the table
 * 8011D8B0.
 */
#include "common.h"

extern u16 D_8011C2F8;
extern s32 D_8011D8B0;

void Mem_Free(s32 block);

void Ai_FreeClassActionLists(void) {
    s32 index;
    s32 base;
    u8 *cursor;

    base = D_8011D8B0;
    index = 0;
    if (D_8011C2F8 != 0) {
        cursor = (u8 *) (base + 8);
        do {
            if (*(s32 *) (cursor - 4) != 0) {
                Mem_Free(*(s32 *) (cursor - 4));
            }
            if (*(s32 *) cursor != 0) {
                Mem_Free(*(s32 *) cursor);
            }
            cursor += 0xC;
        } while ((u32) (++index & 0xFFFF) < D_8011C2F8);
    }
    Mem_Free(D_8011D8B0);
}
