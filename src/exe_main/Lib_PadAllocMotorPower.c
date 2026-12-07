/** Lib_PadAllocMotorPower @ 0x8004D0A8 (SLUS_009.24) [confirmed]
 * Read: zeroes the 6 bytes at +0x57 and re-enables them according to table +0x5D and buffer +0x28, with a power
 * budget (+10 per motor, cap 0x3C) at 0x800563D0.
 */
#include "common.h"

typedef struct PadActInfo {
    u8 pad0[2];
    u8 bits;
    u8 power;
    u8 pad4;
} PadActInfo;

typedef struct PadPort {
    u8 pad0[4];
    PadActInfo *actInfo;
    u8 pad8[0x20];
    u8 *actData;
    u8 pad2C[8];
    u8 actCount;
    u8 pad35[0x22];
    u8 act[6];
    u8 actAlign[6];
    u8 pad63[0x83];
    u16 actFlag;
    u8 mode;
    u8 actInfoCount;
} PadPort;

void bzero(void *, s32);
extern s32 D_800563D0;

void Lib_PadAllocMotorPower(PadPort *p) {
    s32 i;
    s32 j;
    s32 n;
    s32 found;
    s32 mask;
    u8 *align;
    u8 *data;
    u8 *act;
    s32 power;

    bzero(p->act, 6);
    if (p->actFlag != 0 && p->actData != 0) {
        n = 6;
        if (*(volatile u8 *)&p->actCount < 7) {
            n = p->actCount;
        }
        i = 0;
        if (p->actInfoCount != 0) do {
            found = 0;
            mask = 1;
            if (p->actInfo[i].bits != 0) {
                mask = 0xFF;
            }
            align = p->actAlign;
            data = p->actData;
            j = 0;
            if (n != 0) do {
                if (*align == i && (*data & mask)) {
                    found = 1;
                    goto scanned;
                }
                align++;
                j++;
                data++;
            } while (j < n);
scanned:
            if (found) {
                power = D_800563D0 + p->actInfo[i].power;
                if (power < 0x3D) {
                    D_800563D0 = power;
                } else {
                    found = 0;
                }
                if (found) {
                    align = p->actAlign;
                    do { do { act = p->act; } while (0); } while (0);
                    j = 0;
                    if (n != 0) do {
                        if (*align++ == i) {
                            *act = 1;
                        }
                        j++;
                        act++;
                    } while (j < n);
                }
            }
            i++;
        } while (i < p->actInfoCount);
    } else if (((u32)(p->mode - 4) < 2 || p->mode == 7) && p->actFlag == 0 && p->actCount >= 2) {
        data = p->actData;
        if ((data[0] & 0xC0) == 0x40 && (data[1] & 1) && D_800563D0 + 10 < 0x3D) {
            p->act[1] = 1;
            p->act[0] = 1;
            D_800563D0 += 10;
        }
    } else {
        s32 k3 = 3;
        if (*(volatile u8 *)&p->mode == k3) {
            p->act[0] = 1;
        } else if (p->actFlag == 0) {
        for (j = 0; j < 6; j++) {
            p->act[j] = 1;
        }
        }
    }
}
