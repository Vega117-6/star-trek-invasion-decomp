#include "common.h"

extern volatile s32 *D_80051170;
extern void *D_80051174[];

void *setIntrDMA(s32 index, void *func) {
    void *prev = D_80051174[index];

    if (func != prev) {
        if (func != NULL) {
            D_80051174[index] = func;
            *D_80051170 = (*D_80051170 & 0xFFFFFF) | 0x800000 | (1 << (index + 16));
        } else {
            D_80051174[index] = 0;
            *D_80051170 = ((*D_80051170 & 0xFFFFFF) | 0x800000) & ~(1 << (index + 16));
        }
    }
    return prev;
}
