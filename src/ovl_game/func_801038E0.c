#include "common.h"
/** Obj_RestoreTransform @ 0x801038E0 (GAME.OVL) [confirmed]
 * memcpy, then restores from param_2 the position obj+0x14..0x1C (from +0x3C..0x44) and the matrix obj+0x10C
 * (from +4, Math_CopyMatrixRot); called from BorgTube_SpawnElementShip, mirror of 8010394C.
 */

void *memcpy(void *, void *, s32);
void Math_CopyMatrixRot(void *, void *);

void Obj_RestoreTransform(u8 *dst, u8 *src, s32 unused, s32 size) {
    memcpy(dst + 0x68, *(void **)(src + 0x74), size);
    *(s32 *)(dst + 0x14) = *(s32 *)(src + 0x3C);
    *(s32 *)(dst + 0x18) = *(s32 *)(src + 0x40);
    *(s32 *)(dst + 0x1C) = *(s32 *)(src + 0x44);
    Math_CopyMatrixRot(src + 4, dst + 0x10C);
}
