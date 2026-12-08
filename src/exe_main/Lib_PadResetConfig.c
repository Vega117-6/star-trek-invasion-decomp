#include "common.h"
/** Lib_PadResetConfig @ 0x8004CE80 (SLUS_009.24) [confirmed]
 * Callback registered at 0x8005638C. If +0x49 is active, zeroes the state and the configuration pointers and
 * fills the six actuator map bytes at +0x5D with 0xFF.
 */

typedef struct {
    s32 unk0, unk4, unk8;
    u8 pad[0x8];
    s32 unk14, unk18;
    u8 pad2[0x2A];
    u8 unk46;
    u8 pad3[2];
    u8 unk49;
    u8 pad4[0x13];
    u8 unk5D[6];
    u8 pad5[0x80];
    u8 unkE3, unkE4;
    u8 pad6;
    s16 unkE6;
    u8 pad7;
    u8 unkE9, unkEA;
} Unk4CE80;
void Lib_PadResetConfig(Unk4CE80 *p) {
    s32 v;
    u8 *q;
    s32 i;
    if (p->unk49 != 0) {
        p->unk49 = 0;
        p->unk46 = 0;
        p->unkE6 = 0;
        p->unk14 = 0;
        p->unk18 = 0;
        p->unkE3 = 0;
        p->unkE4 = 0;
        p->unkE6 = 0;
        p->unkE9 = 0;
        p->unkEA = 0;
        p->unk0 = 0;
        p->unk4 = 0;
        p->unk8 = 0;
        q = p->unk5D;
        v = 0xFF;
        i = 5;
        do {
            *q = v;
            i--;
            q++;
        } while (i >= 0);
    }
}
