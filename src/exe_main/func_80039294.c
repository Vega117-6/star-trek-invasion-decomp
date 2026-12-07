#include "common.h"

s32 rcos(s32);
s32 rsin(s32);
extern s32 D_8005BDC0;
extern s32 D_8005BEC8;
extern s32 D_8011E168;
extern s32 D_800569BC;

void func_80039294(s16 **arg0) {
    s16 *p;
    s32 i;
    s32 flag;
    s16 v1;
    s16 v2;
    s16 v3;

    p = *arg0;
    flag = 0;
    if (((s32)arg0 != D_8005BDC0 && (s32)arg0 != D_8011E168) || D_8005BEC8 < 0x3FC0) {
        flag = 1;
    }
    if (flag != 0) {
        v1 = rsin(D_800569BC << 8) > 0 ? 0xFA0 : 0x3E8;
        p[4] = v1;
        p[5] = (rcos(D_800569BC << 9) >> 4) + 0xDAC;
        v2 = rsin(D_800569BC << 8) > 0 ? 0xFA0 : 0x3E8;
        p[6] = v2;
        p[7] = (rsin(D_800569BC << 9) >> 4) + 0xDAC;
        v3 = rsin(D_800569BC << 8) > 0 ? 0xFA0 : 0x3E8;
        p[8] = v3;
        p[9] = 0xDAC - (rsin(D_800569BC << 9) >> 4);
    } else {
        p[4] = (rsin(D_800569BC << 9) >> 4) + 0xDAC;
        p[5] = (rcos(D_800569BC << 9) >> 4) + 0xDAC;
        p[6] = 0xDAC - (rsin(D_800569BC << 9) >> 4);
        p[7] = (rsin(D_800569BC << 9) >> 4) + 0xDAC;
        p[8] = (rcos(D_800569BC << 9) >> 4) + 0xDAC;
        p[9] = 0xDAC - (rsin(D_800569BC << 9) >> 4);
    }
    for (i = 0; i < 6; i++) {
        p[12 + i] = p[4 + i];
    }
}
