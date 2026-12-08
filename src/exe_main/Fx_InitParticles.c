#include "common.h"
/** Fx_InitParticles @ 0x80033284 (SLUS_009.24) [confirmed]
 * Verified: zeroes 0x80056B78 ('to draw' flag) and 0x80056B7C (circular cursor); Mem_Alloc(0x8005905E*0x1C) into
 * 0x80056B70 (default 0x55=85 particles = 2380 bytes, reduced to 0x33=51 by Script_Cmd_ReduceFxPools) and zeroes
 * the activity flag +0x16 of each; prepares the UV model at 0x800665F8: sprite 0xE2 (offset 0xE20 in
 * *0x80056B68, same 0xE2 as Fx_InitSprites): CLUT 0x800665FE, TPage 0x80066602 (|0x20 = semi-transparency 1,
 * additive), u0/v0 0x800665FC/FD, u1/v1 0x80066600/01, u2/v2 0x80066604/05, u3/v3 0x80066606/07, and at
 * 0x800665F8 the width scale factor*800. Called from Game_Main.
 */

void *Mem_Alloc(s32);
extern u8 *D_80056B68;
void *D_80056B70;
s32 D_80056B78;
s32 D_80056B7C;
extern s16 D_8005905E[];
extern s32 D_800665F8;
extern u8 D_800665FC;
extern u8 D_800665FD;
extern u16 D_800665FE;
extern u8 D_80066600;
extern u8 D_80066601;
extern u16 D_80066602;
extern u8 D_80066604;
extern u8 D_80066605;
extern u8 D_80066606;
extern u8 D_80066607;

void Fx_InitParticles(void) {
    s32 i;
    u8 *p;
    u8 *base;
    s32 x;
    s32 y;
    s32 h;
    u16 t;
    u32 a;
    u32 b;

    D_80056B78 = 0;
    D_80056B7C = 0;
    p = Mem_Alloc(D_8005905E[0] * 0x1C);
    D_80056B70 = p;
    for (i = 0; i < D_8005905E[0]; i++) {
        *(s16 *)(p + i * 0x1C + 0x16) = 0;
    }
    base = D_80056B68;
    D_800665FE = (*(u16 *)(base + 0xE2A) << 6) | ((*(u16 *)(base + 0xE28) >> 4) & 0x3F);
    t = *(u16 *)(base + 0xE22);
    a = (t >> 4) & 0x10;
    b = ((*(u16 *)(base + 0xE20) & 0x3FF) >> 6) | 0x20;
    D_80066602 = a | b | ((t & 0x200) << 2);
    D_800665F8 = *(s16 *)(base + 0xE24) * 0x320;
    y = *(u8 *)(base + 0xE22);
    x = (*(u16 *)(base + 0xE20) & 0x3F) << 2;
    D_800665FC = x;
    D_800665FD = y;
    D_80066600 = x + (*(u8 *)(base + 0xE24) << 2) - 1;
    D_80066601 = y;
    D_80066604 = x;
    h = *(u8 *)(base + 0xE26) - 1;
    D_80066605 = y + h;
    D_80066606 = x + (*(u8 *)(base + 0xE24) << 2) - 1;
    h = *(u8 *)(base + 0xE26) - 1;
    D_80066607 = y + h;
}
