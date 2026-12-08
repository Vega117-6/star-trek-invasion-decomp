#include "common.h"
/** Reticle_Init @ 0x800F3228 (GAME.OVL) [confirmed]
 * Called from Game_Main: for the 2 reticle contexts (0x8011E650, stride 200) zeroes the state and sets
 * +0x4C=15000, +0x68=0xBB0000, +0xB8/BC/C0=(100,100,250), sines/cosines of +-0x200 and +-0xF8 in +0x54..0x5A,
 * colors +0x04/+0x08 depending on DAT_8005BCF8==0xE6.
 */

s16 rsin(s32);
s16 rcos(s32);
extern s32 D_8005BCF8;
extern u8 D_8011E650;
extern u8 D_8011E654;
extern u8 D_8011E658;
extern u8 D_8011E65C;
extern u8 D_8011E65E;
extern u8 D_8011E660;
extern u8 D_8011E662;
extern u8 D_8011E664;
extern u8 D_8011E666;
extern u8 D_8011E668;
extern u8 D_8011E66C;
extern u8 D_8011E670;
extern u8 D_8011E672;
extern u8 D_8011E678;
extern u8 D_8011E67C;
extern u8 D_8011E680;
extern u8 D_8011E684;
extern u8 D_8011E686;
extern u8 D_8011E688;
extern u8 D_8011E68A;
extern u8 D_8011E68B;
extern u8 D_8011E690;
extern u8 D_8011E69C;
extern u8 D_8011E6A0;
extern u8 D_8011E6A4;
extern u8 D_8011E6A6;
extern u8 D_8011E6A8;
extern u8 D_8011E6AA;
extern u8 D_8011E6AC;
extern u8 D_8011E6AE;
extern u8 D_8011E6B0;
extern u8 D_8011E6B2;
extern u8 D_8011E6B4;
extern u8 D_8011E6B5;
extern u8 D_8011E6B6;
extern u8 D_8011E6B8;
extern u8 D_8011E6BC;
extern u8 D_8011E6C0;
extern u8 D_8011E6C4;
extern u8 D_8011E6CA;
extern u8 D_8011E6CB;
extern u8 D_8011E6FC;
extern u8 D_8011E700;
extern u8 D_8011E704;
extern u8 D_8011E708;
extern u8 D_8011E70C;
extern u8 D_8011E710;
#define F8(n) (*(s8 *)((u8 *)&n + off))
#define F16(n) (*(s16 *)((u8 *)&n + off))
#define F32(n) (*(s32 *)((u8 *)&n + off))

void Reticle_Init(void) {
    s32 v;
    s32 k13;
    s32 k100;
    s32 off;
    k13 = 0xD;
    k100 = 0x64;
    for (off = 0; off < 0x190; off += 0xC8) {
        F16(D_8011E65E) = 0x12;
        F16(D_8011E65C) = 0x12;
        F16(D_8011E662) = 4;
        F16(D_8011E666) = 0x3C;
        F16(D_8011E670) = 0xC8;
        F16(D_8011E672) = 0x5E;
        F32(D_8011E650) = 0;
        F16(D_8011E660) = 0;
        F16(D_8011E664) = 0;
        F32(D_8011E668) = 0;
        F32(D_8011E66C) = 0;
        F32(D_8011E678) = 0;
        F32(D_8011E67C) = 0;
        F32(D_8011E680) = 0;
        F16(D_8011E686) = 0;
        F16(D_8011E684) = k100;
        F16(D_8011E688) = k13;
        F32(D_8011E690) = 0;
        F32(D_8011E69C) = 0x3A98;
        F32(D_8011E6A0) = 0;
        F16(D_8011E6A4) = rsin(-0x200);
        F16(D_8011E6A8) = rcos(-0x200);
        F16(D_8011E6A6) = rsin(0x200);
        F16(D_8011E6AA) = rcos(0x200);
        F16(D_8011E6AC) = rsin(-0xF8);
        F16(D_8011E6B0) = rcos(-0xF8);
        F16(D_8011E6AE) = rsin(0xF8);
        F16(D_8011E6B2) = rcos(0xF8);
        F32(D_8011E6B8) = 0xBB0000;
        F32(D_8011E6BC) = 0;
        F32(D_8011E6C0) = 0;
        F8(D_8011E6B4) = 0;
        F8(D_8011E6B5) = k13;
        F32(D_8011E6C4) = 0;
        F8(D_8011E6B6) = 0;
        F8(D_8011E6CA) = 0;
        F8(D_8011E6CB) = 0;
        if (D_8005BCF8 == 0xE6) {
            v = 0xFF0000;
            *(volatile s32 *)((u8 *)&D_8011E654 + off) = 0xFF0000;
        } else {
            *(volatile s32 *)((u8 *)&D_8011E654 + off) = 0x888888;
            v = 0x80;
        }
        F32(D_8011E658) = v;
        F32(D_8011E6FC) = 0;
        F32(D_8011E700) = 0;
        F8(D_8011E68A) = 0;
        F32(D_8011E704) = 0;
        F8(D_8011E68B) = 0;
        F32(D_8011E708) = k100;
        F32(D_8011E70C) = k100;
        F32(D_8011E710) = 0xFA;
    }
}
