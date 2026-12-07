/** Nebula_LoadBlended @ 0x8002F55C (SLUS_009.24) [confirmed]
 * Strings \NEBULA\%s0/1/2.TGA: loads three TGAs, allocates 0xB588 bytes into 0x8005D900 with flag 0x8005FA4A=1,
 * and precomputes colour differences between pairs divided by param_2 steps (cyclic fade among three nebulae).
 */
#include "common.h"

extern void *Mem_Alloc(s32 size);
extern void Mem_Free(void *p);
extern void Nebula_BuildSphere(void);
extern void Nebula_LoadColors(u8 *src, u8 *out);
extern s32 Res_FindByName(char *name);
extern u8 *Res_Load(s32 res, s32 a, s32 b);
extern s32 sprintf(char *buf, char *fmt, ...);
extern char D_80017EE8[];
extern char D_80017EF8[];
extern char D_80017F08[];
extern s16 D_8005FA4A;
extern s16 D_8005FA4C[];
extern s16 D_8005FA4E[];
extern u8 * volatile D_8005D900;

void Nebula_LoadBlended(char *name, s32 divisor) {
    char buf[0x80];
    u8 *res0;
    u8 *res1;
    u8 *res2;
    s32 found;
    s32 frame;
    s32 row;
    s32 col;
    s32 idx;
    s32 one;
    u8 *p;
    u8 *q;
    s16 lastFoundRow;
    u8 *clr;
    u8 *base;
    u8 *from;
    u8 *to;
    s32 frameOff;
    s32 k;
    s32 off;

    D_8005FA4A = 1;
    {
        u8 *m = Mem_Alloc(0xB588);
        D_8005D900 = m;
        *(s16 *)(m + 0xB580) = 0;
    }
    *(s16 *)(D_8005D900 + 0xB582) = divisor;
    *(s16 *)(D_8005D900 + 0xB584) = 0;
    *(s16 *)(D_8005D900 + 0xB586) = 3;
    found = 0;
    while ((s16)(found | 0) == 0) { Nebula_BuildSphere(); break; }
    sprintf(buf, D_80017EE8, name);
    res0 = Res_Load(Res_FindByName(buf), 0, 0);
    sprintf(buf, D_80017EF8, name);
    res1 = Res_Load(Res_FindByName(buf), 0, 0);
    sprintf(buf, D_80017F08, name);
    res2 = Res_Load(Res_FindByName(buf), 0, 0);
    Nebula_LoadColors(res0, D_8005D900 + 0x6300);
    Nebula_LoadColors(res0, D_8005D900 + 0x77A0);
    Nebula_LoadColors(res1, D_8005D900 + 0x8C40);
    Nebula_LoadColors(res2, D_8005D900 + 0xA0E0);
    lastFoundRow = 0;
    clr = D_8005D900 + 0x7380;
    k = 0;
    for (frame = 31; frame >= 0; frame--) {
        for (row = 31; row >= 0; row--) {
            clr[k] = 0;
            k++;
        }
    }
    frame = 0;
    if (frame < *(s16 *)(D_8005D900 + 0xB586)) {
    frameOff = 0;
    do {
        if (frame == 0) {
            from = res0;
            to = res1;
        } else if (frame == 1) {
            from = res1;
            to = res2;
        } else {
            from = res2;
            to = res0;
        }
        from += 0x12;
        to += 0x12;
        k = 0;
        row = 0;
        off = frameOff;
        for (; row < 32; row++) {
            col = 0;
            p = to + 2;
            q = from + 2;
            for (; col < 32; col++) {
                s32 a2 = k * 2;
                s32 d0;
                s32 d1;
                s32 d2;

                *(s16 *)(D_8005D900 + 0x4A40 + a2) = 0;
                *(s16 *)(D_8005D900 + 0x5280 + a2) = 0;
                *(s16 *)(D_8005D900 + 0x5AC0 + a2) = 0;
                d0 = ((p[0] - q[0]) << 8) / divisor;
                d1 = ((p[-1] - q[-1]) << 8) / divisor;
                d2 = ((to[0] - from[0]) << 8) / divisor;
                *(s16 *)((u8 *)(a2 + (s32)(u8 *)(off + (s32)D_8005D900))) = d0;
                { u8 *t = (u8 *)(off + (s32)D_8005D900 + 0x18C0); *(s16 *)(a2 + (s32)t) = d1; }
                { u8 *t = (u8 *)(off + (s32)D_8005D900 + 0x3180); *(s16 *)(a2 + (s32)t) = d2; }
                p += 3;
                q += 3;
                to += 3;
                from += 3;
                if (row == 31) {
                    { u8 *t = (u8 *)(a2 + (s32)(u8 *)(off + (s32)D_8005D900)); *(s16 *)(t + 0x40) = *(u16 *)t; }
                    { u8 *t = (u8 *)(off + (s32)D_8005D900 + 0x18C0); u8 *u = (u8 *)(a2 + (s32)t); *(s16 *)(u + 0x40) = *(u16 *)u; }
                    { u8 *t = (u8 *)(off + (s32)D_8005D900 + 0x3180); u8 *u = (u8 *)(a2 + (s32)t); *(s16 *)(u + 0x40) = *(u16 *)u; }
                    *(s16 *)(D_8005D900 + a2 + 0x4A80) = 0;
                    *(s16 *)(D_8005D900 + a2 + 0x52C0) = 0;
                    *(s16 *)(D_8005D900 + a2 + 0x5B00) = 0;
                }
                k++;
            }
        }
        frame++;
        frameOff += 0x840;
    } while (frame < *(s16 *)(D_8005D900 + 0xB586));
    }
    Mem_Free(res0);
    Mem_Free(res1);
    Mem_Free(res2);
    {
        s32 scanRow;
        s32 scanCol;
        u8 *tmp;
        u8 *f1;
        u8 *f2;
        u8 *f3;

        s16 *firstRow;
        s16 *lastp;

        scanRow = 0;
        one = 1;
        base = D_8005D900;
        D_8005FA4C[0] = 0;
        D_8005FA4E[0] = 0;
        tmp = base + 0x77A0;
        f1 = tmp + 0x1080;
        f2 = base + 0x9CC0;
        f3 = base + 0xB160;
        clr = base + 0x7380;
        for (; scanRow < 32; scanRow++) {
            for (scanCol = 0; scanCol < 32; scanCol++) {
                if (*f1 != 0 || *f2 != 0 || *f3 != 0) {
                    found = (s16)1;
                    lastFoundRow = scanRow;
                    *clr = one;
                }
                f1++;
                f2++;
                f3++;
                clr++;
            }
            if ((s16)(found | 0) == 0) {
                D_8005FA4C[0]++;
            }
        }
        D_8005FA4E[0] = lastFoundRow;
        if (lastFoundRow == 31) {
            D_8005FA4E[0] = lastFoundRow + 1;
        }
    }
}
