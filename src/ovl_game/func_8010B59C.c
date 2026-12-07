/** Fx_InitDebris @ 0x8010B59C (GAME.OVL) [confirmed]
 * Sole caller Fx_InitAll: Mem_Alloc(0x1368) = 18 slots of 0x114 bytes at 0x80121178 (0x1368 = 18*0x114); zeroes
 * life +0 and attached object +0x100 of each slot and the ring index 0x80121170.
 */
#include "common.h"

typedef struct { s16 unk0; u8 pad[0xFE]; s32 unk100; u8 pad2[0x10]; } Debris;
void *Mem_Alloc(s32 size);
extern s32 D_80121170;
extern Debris *D_80121178;
void Fx_InitDebris(void) {
    Debris *d;
    s32 i;
    D_80121178 = Mem_Alloc(18 * sizeof(Debris));
    i = 0;
    d = D_80121178;
    for (; i < 18; i++) {
        d->unk0 = 0;
        d->unk100 = 0;
        d++;
    }
    D_80121170 = 0;
}
