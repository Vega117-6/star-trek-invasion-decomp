#include "common.h"
/** Fx_SpawnShockwaveRing @ 0x80028A3C (SLUS_009.24) [confirmed]
 * Obj_Create(0,0,0,0) with draw +0x40 = Fx_DrawShockwaveRing, life +0x66=0x1E; copies 4 words of obj+0x14..0x20
 * into +0x54..+0x60 (position); radius +0x68=0; speed +0x6C=0x100000; primitive model +0x70=0x2E404040 (semi-
 * transparent grey FT4); +0x64=obj+0xD; and a UV/CLUT/tpage template of sprite index 0x122 of *0x80056B68
 * (offset 0x1220) at +0x74..+0x7F; caller Ai_UpdateWanderAndPulse (0x800AC5D8).
 */

void *Obj_Create(s32, s32, s32, s32, s32);
extern u8 *D_80056B68;
extern u8 Fx_DrawShockwaveRing[];

void Fx_SpawnShockwaveRing(u8 *arg0) {
    u8 *obj;
    u8 *fx;
    u32 a0;
    u32 cluty;
    u32 clutx, page, width, height, height2;
    u32 a1;
    u32 a2;
    u32 t0;
    s32 size;
    s32 ring0;
    s32 ring1;
    s32 ring2;
    s32 ring3;

    obj = Obj_Create(0, 0, 0, 0, 1);
    *(void **)(obj + 0x40) = Fx_DrawShockwaveRing;
    *(s16 *)(obj + 0x66) = 0x1E;
    ring0 = *(s32 *)(arg0 + 0x14);
    ring1 = *(s32 *)(arg0 + 0x18);
    ring2 = *(s32 *)(arg0 + 0x1C);
    ring3 = *(s32 *)(arg0 + 0x20);
    *(s32 *)(obj + 0x54) = ring0;
    *(s32 *)(obj + 0x58) = ring1;
    *(s32 *)(obj + 0x5C) = ring2;
    *(s32 *)(obj + 0x60) = ring3;
    size = arg0[0xD];
    fx = D_80056B68;
    *(s32 *)(obj + 0x68) = 0;
    *(s32 *)(obj + 0x6C) = 0x100000;
    *(s32 *)(obj + 0x70) = 0x2E404040;
    *(s16 *)(obj + 0x64) = (s8)size;

    cluty = *(u16 *)(fx + 0x122A);
    clutx = *(u16 *)(fx + 0x1228);
    a1 = *(u16 *)(fx + 0x1220);
    t0 = fx[0x1222];
    *(s16 *)(obj + 0x76) = (cluty << 6) | ((clutx >> 4) & 0x3F);

    a2 = *(u16 *)(fx + 0x1222);
    a0 = *(u16 *)(fx + 0x1220);
    a1 &= 0x3F;
    a1 <<= 2;
    *(s8 *)(obj + 0x74) = a1;
    *(u8 *)(obj + 0x75) = t0;
    page = (a2 >> 4) & 0x10;
    a0 &= 0x3FF;
    a0 >>= 6;
    a0 |= 0x20;
    page |= a0;
    a2 &= 0x200;
    a2 <<= 2;
    page |= a2;
    *(s16 *)(obj + 0x7A) = page;
    width = fx[0x1224];
    *(u8 *)(obj + 0x79) = t0;
    *(s8 *)(obj + 0x7C) = a1;
    *(s8 *)(obj + 0x78) = (a1 + (width << 2)) - 1;
    height = fx[0x1226];
    height -= 1;
    *(s8 *)(obj + 0x7D) = t0 + height;
    a1 += fx[0x1224] << 2;
    a1 -= 1;
    *(s8 *)(obj + 0x7E) = a1;
    height2 = fx[0x1226];
    height2 -= 1;
    t0 += height2;
    *(s8 *)(obj + 0x7F) = t0;
}
