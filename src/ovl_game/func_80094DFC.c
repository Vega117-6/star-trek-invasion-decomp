/** Weapon_DropMineBehind @ 0x80094DFC (GAME.OVL) [confirmed]
 * Read: spawns weapon id 0x11 (GRAVITIC MINES) with Weapon_SpawnProjectileEntity at pos - Z axis*0x7D>>8, with
 * velocity -Z axis*0xAF0>>12 (Z axis = column +0x110/+0x116/+0x11C); only caller Ai_UpdateMineLayer.
 */
#include "common.h"

void D_800AF644(void *, s32 *, s32 *, s32, s32, s32, s32); /* extern, unnamed symbol in the project */

void Weapon_DropMineBehind(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 pos[3];
    s32 unused;
    s32 vel[3];
    s32 scale;
    u8 *obj;

    obj = arg0;
    pos[0] = *(s32 *)(obj + 0x14);
    pos[1] = *(s32 *)(obj + 0x18);
    pos[2] = *(s32 *)(obj + 0x1C);
    pos[0] -= (*(s16 *)(obj + 0x110) * 0x7D) >> 8;
    pos[1] -= (*(s16 *)(obj + 0x116) * 0x7D) >> 8;
    pos[2] -= (*(s16 *)(obj + 0x11C) * 0x7D) >> 8;
    scale = 0xAF0;
    vel[0] = -((*(s16 *)(obj + 0x110) * scale) >> 12);
    vel[1] = -((*(s16 *)(obj + 0x116) * scale) >> 12);
    vel[2] = -((*(s16 *)(obj + 0x11C) * scale) >> 12);
    D_800AF644(arg0, pos, vel, arg2, 0x11, arg3, 0);
}
