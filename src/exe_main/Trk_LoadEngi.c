/** Trk_LoadEngi @ 0x80038290 (SLUS_009.24) [confirmed]
 * While 0x80056A84<0x1E: relocates pointers +0xC/+0x10/+0x14, copies the header from 0x4C and three arrays
 * (count short +2 x0x18, +4 x0x1C, +6 x0x24) with Mem_Alloc+memcpy, registers in 0x80066A40. Trk_Parse calls it
 * on tag 0x49474E45 (ENGI).
 */
#include "common.h"

struct Engi {
    s16 f0;
    s16 count2;
    s16 count4;
    s16 count6;
    u8 pad8[4];
    void *fC;
    void *f10;
    void *f14;
    u8 pad18[0x34];
};

s32 D_80056A84;
extern struct Engi *D_80066A40[];
void *Mem_Alloc(s32 size);
void memcpy(void *dst, void *src, s32 n);

void Trk_LoadEngi(struct Engi *engi) {
    struct Engi *copy;

    if (D_80056A84 < 30) {
        engi->f10 = (u8 *)engi->f10 + (s32)engi;
        engi->f14 = (u8 *)engi->f14 + (s32)engi;
        engi->fC = (u8 *)engi->fC + (s32)engi;
        copy = Mem_Alloc(0x4C);
        *copy = *engi;
        copy->f10 = Mem_Alloc(engi->count4 * 28);
        memcpy(copy->f10, engi->f10, engi->count4 * 28);
        copy->f14 = Mem_Alloc(engi->count6 * 36);
        memcpy(copy->f14, engi->f14, engi->count6 * 36);
        copy->fC = Mem_Alloc(engi->count2 * 24);
        memcpy(copy->fC, engi->fC, engi->count2 * 24);
        D_80066A40[D_80056A84++] = copy;
    }
}
