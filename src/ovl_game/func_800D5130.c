/** BorgTube_GetNodeDoorOffset @ 0x800D5130 (GAME.OVL) [confirmed]
 * Copies into param_3 the door offset (door+4..+0xc, index byte node+2), rotates it with Math_EulerToMatrix of
 * the node and with the object matrix +0x10c; callers DrawVisibleNodes and Borg_DrawInterior.
 */
#include "common.h"

void ApplyMatrixLV(void *, void *, void *);
void Math_EulerToMatrix(void *, s16, s16, s16);

extern u8 D_8005C9C8[];

typedef struct { s32 x, y, z; } VecL;

void BorgTube_GetNodeDoorOffset(u8 **arg0, s32 arg1, VecL *out) {
    s32 mtx[8];
    u8 *obj;
    u8 *node;
    u8 *door;
    s32 idx;

    obj = arg0[0];
    node = arg0[1] + arg0[3][arg1 * 0x1C + 2] * 0x38;
    idx = *(s16 *)(obj + 0x160);
    out->x = *(s32 *)(node + 4);
    out->y = *(s32 *)(node + 8);
    out->z = *(s32 *)(node + 0xC);
    door = *(u8 **)(D_8005C9C8 + idx * 100);
    door = door + arg1 * 0x30;
    Math_EulerToMatrix(mtx, *(s16 *)(door + 0x18), *(s16 *)(door + 0x1A), *(s16 *)(door + 0x1C));
    ApplyMatrixLV(mtx, out, out);
    ApplyMatrixLV(obj + 0x10C, out, out);
}
