#include "common.h"
/** Pad_Read @ 0x80037A44 (SLUS_009.24) [confirmed]
 * Re-read in full: under a critical section saves previous buttons (0x80056B9C/BA0), clears 0x80056BC0/BC4; for
 * each of the two ports reads the type from byte 0x80066939/0x80066961 (>>4; 4 = digital, 7 = analog),
 * PadInfoMode, and calls Pad_DecodeDigital/Pad_DecodeAnalog; resolves opposites (up+down -> 0x10, left+right ->
 * 0x80), computes edges 0x80056BA4/BA8 and calls Pad_UpdateVibration(0/1).
 */

extern void EnterCriticalSection(void);
extern void ExitCriticalSection(void);
extern s32 PadInfoMode(s32 id, s32 mode, s32 arg);
extern void Pad_DecodeDigital(u8 *buf);
extern void Pad_DecodeAnalog(u8 *buf);
extern void Pad_UpdateVibration(s32 port);

extern u8 D_80066938[];
extern u8 D_80066960[];

s32 D_80056BC0;
s32 D_80056BC4;
u8 D_80056BB8;
u8 D_80056BB9;
s32 D_80056B9C;
s32 D_80056BB0;
s32 D_80056BA0;
s32 D_80056BBC;
s16 D_80056B90;
s16 D_80056B92;
s32 D_80056BA4;
s32 D_80056BA8;

void Pad_Read(void) {
    EnterCriticalSection();
    D_80056B9C = D_80056BC0;
    D_80056BA0 = D_80056BC4;
    D_80056BC0 = 0;
    D_80056BC4 = 0;
    D_80056BB8 = 0;
    D_80056BB9 = 0;
    D_80056BBC = D_80066938[1] >> 4;
    D_80056BB0 = D_80066938[1] & 0xF;
    if (D_80066938[0] == 0xFF) {
        D_80056B90 = 0;
    } else {
        D_80056B90 = D_80056BBC;
        if (PadInfoMode(0, 2, 0)) {
            D_80056BB8 = 1;
        }
        switch (D_80056BBC) {
        case 4:
            Pad_DecodeDigital(D_80066938);
            break;
        case 7:
            Pad_DecodeAnalog(D_80066938);
            break;
        }
    }
    D_80056BBC = D_80066960[1] >> 4;
    D_80056BB0 = D_80066960[1] & 0xF;
    if (D_80066960[0] == 0xFF) {
        D_80056B92 = 0;
    } else {
        D_80056B92 = D_80056BBC;
        if (PadInfoMode(0x10, 2, 0)) {
            D_80056BB9 = 1;
        }
        switch (D_80056BBC) {
        case 4:
            Pad_DecodeDigital(D_80066960);
            break;
        case 7:
            Pad_DecodeAnalog(D_80066960);
            break;
        }
    }

    if ((D_80056BC0 & 0x50) == 0x50) {
        D_80056BC0 = 0x10;
    }
    if ((D_80056BC4 & 0x50) == 0x50) {
        D_80056BC4 = 0x10;
    }
    if ((D_80056BC0 & 0xA0) == 0xA0) {
        D_80056BC0 = 0x80;
    }
    if ((D_80056BC4 & 0xA0) == 0xA0) {
        D_80056BC4 = 0x80;
    }
    D_80056BA4 = (D_80056B9C ^ D_80056BC0) & D_80056BC0;
    D_80056BA8 = (D_80056BA0 ^ D_80056BC4) & D_80056BC4;
    Pad_UpdateVibration(0);
    Pad_UpdateVibration(1);
    ExitCriticalSection();
}
