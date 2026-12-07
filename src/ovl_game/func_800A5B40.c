/** Obj_CopyTransform @ 0x800A5B40 (GAME.OVL) [confirmed]
 * Copies position +0x14..+0x1c and rotation matrix into +0x10c (source +0x10c, or 8005bdc4 if flag
 * +0xfc&0x20000, or 8005bf84 if 0x40000), and +0xe0/+0xf4 if +0xf4!=0; callers Ship_DrawCloakFade,
 * Ai_DrawScaledClone.
 */
#include "common.h"

void Math_CopyMatrixRot(void *src, void *dst);
extern u8 D_8005BDC4[];
extern u8 D_8005BF84[];

void Obj_CopyTransform(void *arg0, void *arg1) {
    s32 flags;
    void *src;
    s16 rot;

    *(s32 *)((u8 *)arg1 + 0x14) = *(s32 *)((u8 *)arg0 + 0x14);
    *(s32 *)((u8 *)arg1 + 0x18) = *(s32 *)((u8 *)arg0 + 0x18);
    *(s32 *)((u8 *)arg1 + 0x1C) = *(s32 *)((u8 *)arg0 + 0x1C);
    flags = *(s32 *)((u8 *)arg0 + 0xFC);
    if (flags & 0x20000) {
        Math_CopyMatrixRot(D_8005BDC4, (u8 *)arg1 + 0x10C);
    } else if (flags & 0x40000) {
        Math_CopyMatrixRot(D_8005BF84, (u8 *)arg1 + 0x10C);
    } else {
        Math_CopyMatrixRot((u8 *)arg0 + 0x10C, (u8 *)arg1 + 0x10C);
    }
    rot = *(s16 *)((u8 *)arg0 + 0xF4);
    if (rot != 0) {
        *(s16 *)((u8 *)arg1 + 0xF4) = rot;
        Math_CopyMatrixRot((u8 *)arg0 + 0xE0, (u8 *)arg1 + 0xE0);
    }
}
