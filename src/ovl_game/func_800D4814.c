#include "common.h"
/** Model_NodeDistanceToPoint @ 0x800D4814 (GAME.OVL) [confirmed]
 * Node offset (8005C9C8[model]+n*0x30+8) rotated with matrix obj+0x10C, << scale obj+0xD, + obj+0x14, minus
 * point param_3, then Math_ApproxDistance3; sole caller BorgTube_UpdatePlayerNode.
 */

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))

void ApplyMatrixLV(void *matrix, void *src, s32 *dst);
s32 Math_ApproxDistance3(s32 x, s32 y, s32 z);
extern void *D_8005C9C8[];

s32 Model_NodeDistanceToPoint(void *arg0, s32 arg1, void *arg2) {
    s32 vec[3];
    u8 *element;

    element = (u8 *)D_8005C9C8[FIELD(arg0, s16, 0x160) * 25];
    ApplyMatrixLV((u8 *)arg0 + 0x10C, element + (arg1 * 3) * 16 + 8, vec);
    vec[0] = vec[0] << FIELD(arg0, s8, 0xD);
    vec[1] = vec[1] << FIELD(arg0, s8, 0xD);
    vec[2] = vec[2] << FIELD(arg0, s8, 0xD);
    vec[0] = vec[0] + FIELD(arg0, s32, 0x14);
    vec[1] = vec[1] + FIELD(arg0, s32, 0x18);
    vec[2] = vec[2] + FIELD(arg0, s32, 0x1C);
    vec[0] = vec[0] - FIELD(arg2, s32, 0);
    vec[1] = vec[1] - FIELD(arg2, s32, 4);
    vec[2] = vec[2] - FIELD(arg2, s32, 8);
    return Math_ApproxDistance3(vec[0], vec[1], vec[2]);
}
