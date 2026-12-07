/** Obj_SetEngineMeshTargetMode @ 0x8003920C (SLUS_009.24) [confirmed]
 * Sets obj+0x100 |= 0x4000000 (Obj_DrawEngineMeshes follows the targets +0x18 instead of speed) and copies the
 * mesh pointer part+0x38 into obj+0x54. Called from Mission_SpawnPlayer and Mission_SpawnPlayerSpecial.
 */
#include "common.h"

extern u8 D_8005C9B0[];void Obj_SetEngineMeshTargetMode(void *arg0) {
    u8 *entry;
    u8 *item;
    s32 i;
    s32 v;
    entry = D_8005C9B0 + *(s16 *)((u8 *)arg0 + 0x160) * 100;
    if (*(s32 *)arg0 != 0) {
        *(s32 *)((u8 *)arg0 + 0x100) |= 0x04000000;
        item = *(u8 **)(entry + 0x14);
        for (i = 0; i < *(s16 *)(entry + 0x10); i++) {
            v = *(s32 *)(item + 0x38);
            if (v != 0) {
                *(s32 *)((u8 *)arg0 + 0x54) = v;
            }
            item += 0x3C;
        }
    }
}
