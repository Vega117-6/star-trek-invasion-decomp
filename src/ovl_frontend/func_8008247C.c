#include "common.h"
/** DualVessel_Commit @ 0x8008247C (FRONTEND.OVL) [confirmed]
 * Versus match start: options +0x14/+0x18 = TRK model of the ship (table 0x80093CF8), arena +0x30 (4 = random),
 * 0x8005BCF8=0, 0x8005BCFC=0, 0x8005BD04=0xCD, 0x8005BD0C=0x137, 0x8005BD00 = arena 0xFC-0xFF from table
 * 0x80093CC8
 */

typedef struct DualVesselEntry {
    s32 value0;
    u8 pad4[0x2C];
} DualVesselEntry;

typedef struct DualVesselTarget {
    u8 pad0[0x14];
    s32 value14;
    s32 value18;
    u8 pad1C[0x14];
    s32 index30;
} DualVesselTarget;

typedef struct DualVesselOwner {
    u8 pad0[0x10];
    DualVesselTarget *target;
} DualVesselOwner;

typedef struct DualVesselSource {
    s32 unk0;
    s32 unk4;
    s32 index8;
    s32 indexC;
} DualVesselSource;

typedef struct DualVesselEvent {
    s32 unk0;
    DualVesselSource *source;
} DualVesselEvent;

extern DualVesselEntry D_80093CF8[];
extern s32 D_80093CC8[];
extern s32 D_8005695C;
extern s32 D_8005BCF8;
extern s32 D_8005BCFC;
extern s32 D_8005BD00;
extern s32 D_8005BD04;
extern s32 D_8005BD0C;

void DualVessel_Commit(DualVesselOwner *arg0, DualVesselEvent *arg1) {
    DualVesselSource *src;
    DualVesselTarget *target;
    s32 idx;
    s32 seed;
    s32 next;
    s32 value;

    src = arg1->source;
    target = arg0->target;
    target->value14 = D_80093CF8[src->index8].value0;
    target->value18 = D_80093CF8[src->indexC].value0;
    idx = target->index30;
    if (idx == 4) {
        seed = D_8005695C;
        next = ((s32) -seed >> 3) ^ (seed << 5);
        D_8005695C = next;
        idx = next & 3;
    }
    value = D_80093CC8[idx];
    D_8005BD0C = 0x137;
    D_8005BCFC = 0;
    D_8005BCF8 = 0;
    D_8005BD04 = 0xCD;
    D_8005BD00 = value;
}
