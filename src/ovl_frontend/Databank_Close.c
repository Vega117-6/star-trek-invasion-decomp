#include "common.h"
/** Databank_Close @ 0x8007D84C (FRONTEND.OVL) [confirmed]
 * Read: exit animation of six screen 8 widgets with delays 0,10,20,30.. (offsets 0x92C..0x1FCC).
 */

#define FIELD(p, T, off) (*(T *)((u8 *)(p) + (off)))

void Databank_Close(void *arg0, void *arg1) {
    void *ch;
    void *desc;

    ch = FIELD(FIELD(arg0, void *, 4), void *, 0x1FCC);
    FIELD(ch, u16, 4) |= 1;
    desc = FIELD(ch, void *, 0x10);
    FIELD(desc, s32, 0x18) = 0;
    desc = FIELD(ch, void *, 0x10);
    FIELD(desc, s32, 0x10) = FIELD(desc, s16, 0x1E) << 16;

    ch = FIELD(FIELD(arg0, void *, 4), void *, 0x12AC);
    FIELD(ch, u16, 4) |= 1;
    desc = FIELD(ch, void *, 0x10);
    FIELD(desc, s32, 0x18) = 0xA;
    desc = FIELD(ch, void *, 0x10);
    FIELD(desc, s32, 0x10) = FIELD(desc, s16, 0x1E) << 16;

    ch = FIELD(FIELD(arg0, void *, 4), void *, 0x95C);
    FIELD(ch, u16, 4) |= 1;
    desc = FIELD(ch, void *, 0x10);
    FIELD(desc, s32, 0x18) = 0x14;
    desc = FIELD(ch, void *, 0x10);
    FIELD(desc, s32, 0x10) = FIELD(desc, s16, 0x1E) << 16;

    ch = FIELD(FIELD(arg0, void *, 4), void *, 0x94C);
    desc = FIELD(ch, void *, 0x10);
    FIELD(ch, u16, 4) |= 1;
    FIELD(desc, s32, 0x18) = 0x1E;
    FIELD(desc, s32, 0x10) = FIELD(desc, s16, 0x1E) << 16;

    ch = FIELD(FIELD(arg0, void *, 4), void *, 0x93C);
    desc = FIELD(ch, void *, 0x10);
    FIELD(ch, u16, 4) |= 1;
    FIELD(desc, s32, 0x18) = 0x28;
    FIELD(desc, s32, 4) = 0;
    FIELD(desc, s32, 0x10) = 0;

    ch = FIELD(FIELD(arg0, void *, 4), void *, 0x92C);
    desc = FIELD(ch, void *, 0x10);
    FIELD(ch, u16, 4) |= 1;
    FIELD(desc, s32, 0x18) = 0x32;
    FIELD(desc, s32, 4) = -(FIELD(desc, s16, 0x1C)) << 16;
    FIELD(arg1, s8, 0x12) = 5;
}
