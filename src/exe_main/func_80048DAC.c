#include "common.h"

extern volatile u32 *D_80051170;
extern void (*D_80051174[])(void);
extern volatile u32 *D_80051194;
extern char D_80019004[];
extern char D_80019020[];
extern int printf(const char *fmt, ...);

void func_80048DAC(void) {
    s32 i;
    u32 mask;

    while ((mask = (*D_80051170 >> 24) & 0x7F)) {
        for (i = 0; mask && i < 7; i++, mask >>= 1) {
            if (mask & 1) {
                *D_80051170 &= (1 << (i + 24)) | 0xFFFFFF;
                if (D_80051174[i]) D_80051174[i]();
            }
        }
    }
    if ((*D_80051170 & 0xFF000000) == 0x80000000 || (*D_80051170 & 0x8000)) {
        printf(D_80019004, *D_80051170);
        for (i = 0; i < 7; i++)
            printf(D_80019020, i, D_80051194[i * 4]);
    }
}
