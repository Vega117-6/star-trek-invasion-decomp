/** Settings_LoadFromGlobals @ 0x80076A88 (FRONTEND.OVL) [confirmed]
 * Copies the global options (volumes 0x8005BD18/1C/20, screen offset 0x8005BD50/52, 0x8005BD54-5A, pad
 * 0x8005BD2C/2E, dual play 0x8005BD30-4C, 0x8005BD64) into the ctx+0x10 block (0x800937E8); clears 0x8005BCFC
 * and 0x8005BD00
 */
#include "common.h"

extern void Snd_SetSfxVolume(u16);
extern s32 D_8005BCFC;
extern s32 D_8005BD00;
extern s32 D_8005BD18;
extern s32 D_8005BD1C;
extern s32 D_8005BD20;
extern s32 D_8005BD24;
extern u16 D_8005BD2C;
extern u16 D_8005BD2E;
extern u8 D_8005BD30;
extern u8 D_8005BD31;
extern u8 D_8005BD32;
extern s32 D_8005BD34;
extern s32 D_8005BD38;
extern s32 D_8005BD3C;
extern s32 D_8005BD40;
extern s32 D_8005BD44;
extern s32 D_8005BD48;
extern s32 D_8005BD4C;
extern u16 D_8005BD50;
extern u16 D_8005BD52;
extern u16 D_8005BD54;
extern u16 D_8005BD56;
extern u16 D_8005BD58;
extern u16 D_8005BD5A;
extern s16 D_8005BD64;

#define F16(o) (*(u16 *)(s + (o)))
#define F8(o) (*(s8 *)(s + (o)))
#define F32(o) (*(s32 *)(s + (o)))

void Settings_LoadFromGlobals(u8 *owner) {
    u8 *s = *(u8 **)(owner + 0x10);
    u16 a;
    u16 b;

    F16(0xA) = D_8005BD18;
    F16(0xC) = D_8005BD1C;
    F16(0xE) = D_8005BD20;
    if (D_8005BD24 == 0) {
        Snd_SetSfxVolume(F16(0xA));
    }
    F16(0x10) = D_8005BD50;
    F16(0x12) = D_8005BD52;
    F8(4) = D_8005BD5A;
    F8(6) = D_8005BD54;
    F8(5) = D_8005BD58;
    F8(7) = D_8005BD56;
    F32(0x14) = D_8005BD34;
    F32(0x18) = D_8005BD38;
    F32(0x1C) = D_8005BD64;
    F32(0x20) = D_8005BD3C;
    F32(0x24) = D_8005BD40;
    F32(0x28) = D_8005BD44;
    F32(0x2C) = D_8005BD48;
    F32(0x30) = D_8005BD4C;
    F8(0x34) = D_8005BD30;
    F8(0x35) = D_8005BD31;
    F8(0x36) = D_8005BD32;
    F8(8) = D_8005BD2C;
    if (F8(8) >= 3) {
        F8(8)++;
    }
    F8(9) = D_8005BD2E;
    if (F8(9) >= 3) {
        F8(9)++;
    }
    D_8005BCFC = 0;
    D_8005BD00 = 0;
}
