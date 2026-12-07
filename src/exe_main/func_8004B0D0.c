#include "common.h"

extern void (*D_8005638C)(s32);
extern s32 D_800563BC;
extern s32 D_800563C0;
extern s32 D_800563D8;
extern s32 D_800563DC;
extern s32 D_8006BFB8[];
extern s32 D_8006BFBC[];

s32 func_8004B0D0(u32 arg0) {
    s32 state;

    state = (D_800563DC * 2) | (D_800563D8 == 0);
    if (state == arg0) {
        return state;
    }
    {
        D_800563C0 = 0;
        if (arg0 & 1) {
            D_800563D8 = 0;
            if (D_8006BFB8[0] >= 0x96) {
                D_8005638C(D_800563BC);
            }
            D_8006BFB8[0] = 0;
        } else {
            D_800563D8 = 1;
        }
        if (arg0 & 2) {
            D_800563DC = 1;
            if (D_8006BFBC[0] >= 0x96) {
                D_8005638C(D_800563BC + 0xF0);
            }
            D_8006BFBC[0] = 0;
        } else {
            D_800563DC = 0;
        }
        D_800563C0 = 1;
    }
    return state;
}
