#include "common.h"
/** BorgTube_InitElementFromNode @ 0x800D2E5C (GAME.OVL) [confirmed]
 * Identity in element+4, position from node+0x10..0x14 into +0x24..+0x2c, params at 80117148+node[8]*0xc (or
 * 80117160 for drone with flag 1) in +0x68, and +0x34/+0x38 from Borg_GetShipTypeByFlag: not just the transform.
 */

void *Borg_GetShipTypeByFlag(void *);
void Math_SetIdentityMatrix(void *);

extern u8 D_80117148[];

void BorgTube_InitElementFromNode(void *arg0, void *arg1) {
    s16 temp_v1;
    void *temp_v0;

    Math_SetIdentityMatrix((u8 *)arg0 + 4);
    *(s32 *)((u8 *)arg0 + 0x24) = *(s16 *)((u8 *)arg1 + 0x10);
    *(s32 *)((u8 *)arg0 + 0x28) = *(s16 *)((u8 *)arg1 + 0x12);
    *(s32 *)((u8 *)arg0 + 0x2C) = *(s16 *)((u8 *)arg1 + 0x14);
    temp_v1 = *(s16 *)((u8 *)arg1 + 8);
    if (temp_v1 == -1) {
        *(u8 **)((u8 *)arg0 + 0x68) = D_80117148;
        if ((*(s32 *)arg0 == 0x40) && ((*(s32 *)((u8 *)arg1 + 0xC) & 0xF) == 1)) {
            *(u8 **)((u8 *)arg0 + 0x68) = D_80117148 + 0x18;
        }
    } else {
        *(u8 **)((u8 *)arg0 + 0x68) = D_80117148 + temp_v1 * 0xC;
    }
    temp_v0 = Borg_GetShipTypeByFlag(arg0);
    if (temp_v0 != 0) {
        *(s32 *)((u8 *)arg0 + 0x38) = *(s16 *)((u8 *)temp_v0 + 0xE);
        *(s32 *)((u8 *)arg0 + 0x34) = *(s16 *)((u8 *)temp_v0 + 0xC);
    }
}
