#include "common.h"
/** Fx_InitShipArcs @ 0x800284AC (SLUS_009.24) [confirmed]
 * initialises (in param_6, a struct of at least 0x164 bytes) a ship's electric arcs: count at +0x15C (if >10
 * becomes 9, so up to 10); colour at +4; duration at +0x15E (0 = infinite); segments at +0x160 (increased by 50%
 * if obj+0xD>0); amplitude +0x162 = 0x7F (obj+0xD<=0) or 0xFF; matrix pointer at +0 (obj+0x10C, 0x8005BDC4 if
 * flag +0xFC&0x20000, 0x8005BF84 if &0x40000); per-arc timers at +0x148 cleared; pairs of vectors of 0x20 bytes
 * at +8; callers Ai_OrderStartShipArcs, Borg_OnCoreDestroyed, Borg_SpawnRingPods, Fx_StartShipEnergyFlash,
 * Weapon_StunHit.
 */

extern u8 D_8005BDC4[];
extern u8 D_8005BF84[];

void *Fx_InitShipArcs(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u8 *arg5) {
    s32 count;
    s32 flags;
    s32 i;
    s16 *p;
    u16 speed;

    count = arg1;
    if (count >= 0xB) {
        count = 9;
    }
    *(s32 *)(arg5 + 4) = arg2;
    *(s16 *)(arg5 + 0x15C) = count;
    *(s16 *)(arg5 + 0x15E) = arg3;
    *(u16 *)(arg5 + 0x160) = (u16)arg4;
    flags = *(s32 *)(arg0 + 0xFC);
    if (flags & 0x20000) {
        *(void **)arg5 = D_8005BDC4;
    } else if (flags & 0x40000) {
        *(void **)arg5 = D_8005BF84;
    } else {
        *(void **)arg5 = arg0 + 0x10C;
    }
    if (*(s8 *)(arg0 + 0xD) <= 0) {
        *(s16 *)(arg5 + 0x162) = 0x7F;
    } else {
        *(s16 *)(arg5 + 0x162) = 0xFF;
        speed = *(u16 *)(arg5 + 0x160);
        *(u16 *)(arg5 + 0x160) = (u16)(speed + (((s16)speed) >> 1));
    }    for (i = 0; i < *(s16 *)(arg5 + 0x15C); i++) {
        *(s16 *)(arg5 + 0x148 + i * 2) = 0;
    }
    return arg5;
}
