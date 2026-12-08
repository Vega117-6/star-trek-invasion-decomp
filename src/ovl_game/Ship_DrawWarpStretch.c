#include "common.h"
/** Ship_DrawWarpStretch @ 0x8008B208 (GAME.OVL) [confirmed]
 * Read: copies matrix +0x10c, adds to +0x110/+0x116/+0x11c its own value*+0x54>>12, Obj_DrawModel, restores.
 */

extern void Math_CopyMatrixRot(void *, void *);
extern void Obj_DrawModel(void *);
void Ship_DrawWarpStretch(void *arg0) {
    s16 mat[12];
    s32 unused[2];
    void *rot;
    rot = (u8 *)arg0 + 0x10C;
    Math_CopyMatrixRot(rot, mat);
    *(s16 *)((u8 *)arg0 + 0x110) += (*(s16 *)((u8 *)arg0 + 0x110) * *(s32 *)((u8 *)arg0 + 0x54)) >> 12;
    *(s16 *)((u8 *)arg0 + 0x116) += (*(s16 *)((u8 *)arg0 + 0x116) * *(s32 *)((u8 *)arg0 + 0x54)) >> 12;
    *(s16 *)((u8 *)arg0 + 0x11C) += (*(s16 *)((u8 *)arg0 + 0x11C) * *(s32 *)((u8 *)arg0 + 0x54)) >> 12;
    Obj_DrawModel(arg0);
    Math_CopyMatrixRot(mat, rot);
}
