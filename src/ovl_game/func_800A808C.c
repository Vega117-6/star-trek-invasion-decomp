/** Fx_ExplodeAtPartPoints @ 0x800A808C (GAME.OVL) [confirmed]
 * Verified: two-point loop: index from table 0x80116A00, part = 0x8005C9C4[ship type +0x160 * 0x19] +
 * index*0x3C, position +8/+0xC/+0x10 with byte scale shift +0xD, ApplyMatrixLV with matrix +0x10C + ship
 * position; Fx_SpawnExplosionAt(0,pos,-1) and Snd_PlayExplosion(pos,-2). Called by Ship_BreakApart and
 * Ai_OrderStartCaptureBeam (800A8214).
 */
#include "common.h"

void ApplyMatrixLV(void *, s32 *, s32 *);
void Fx_SpawnExplosionAt(s32, s32 *, s32);
void Snd_PlayExplosion(s32 *, s32);
extern u8 D_8005C9B0[];
extern s32 D_80116A00[];

void Fx_ExplodeAtPartPoints(u8 *obj) {
    s32 in[3];
    s32 out[3];
    s32 i;
    u8 *tab;
    u8 *pt;
    s32 *lst;
    s32 idx;

    tab = (u8 *)D_8005C9B0 + *(s16 *)(obj + 0x160) * 0x64;
    for (i = 0; i < 2; i++) {
        idx = D_80116A00[i];
        lst = *(s32 **)(tab + 0x14);
        pt = (u8 *)lst + idx * 0x3C;
        in[0] = *(s32 *)(pt + 8);
        in[1] = *(s32 *)(pt + 0xC);
        in[2] = *(s32 *)(pt + 0x10);
        if (*(s8 *)(obj + 0xD) > 0) {
            in[0] = in[0] << *(s8 *)(obj + 0xD);
            in[1] = in[1] << *(s8 *)(obj + 0xD);
            in[2] = in[2] << *(s8 *)(obj + 0xD);
        } else {
            in[0] = in[0] >> -*(s8 *)(obj + 0xD);
            in[1] = in[1] >> -*(s8 *)(obj + 0xD);
            in[2] = in[2] >> -*(s8 *)(obj + 0xD);
        }
        ApplyMatrixLV(obj + 0x10C, in, out);
        out[0] += *(s32 *)(obj + 0x14);
        out[1] += *(s32 *)(obj + 0x18);
        out[2] += *(s32 *)(obj + 0x1C);
        Fx_SpawnExplosionAt(0, out, -1);
        Snd_PlayExplosion(out, -2);
    }
}
