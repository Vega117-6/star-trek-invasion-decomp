#include "common.h"
/** Pad_UpdateRepeat @ 0x80070040 (GAME.OVL) [confirmed]
 * Read: updates counters +0x12/+0x16 of the buttons (config masks +0x40/+0x42) and builds the 'repeated' bits
 * +0x18 and 'held' bits +0x1C with delays +0x20/+0x22; sole caller Pad_Update.
 */

typedef struct Pad {
    u8 pad0[4];
    s32 held;
    u8 pad1[8];
    s16 delay0;
    u16 count0;
    s16 delay1;
    u16 count1;
    s32 repeat;
    s32 initial;
    s16 delayMax0;
    s16 repeatMax0;
    s16 delayMax1;
    s16 repeatMax1;
} Pad;

typedef struct PadMask {
    u8 pad0[0x40];
    s16 mask0;
    s16 mask1;
} PadMask;

void Pad_UpdateRepeat(Pad *pad, PadMask *m) {
    s16 d;
    s16 r;

    pad->repeat = 0;
    pad->initial = 0;
    if (pad->held & m->mask0) {
        pad->count0 = pad->count0 + 1;
    } else {
        pad->count0 = 0;
    }
    if (pad->held & m->mask1) {
        pad->count1 = pad->count1 + 1;
    } else {
        pad->count1 = 0;
    }
    if (pad->delay0 >= pad->delayMax0) {
        pad->initial |= m->mask0;
    } else {
        pad->delay0++;
    }
    if (pad->delay1 >= pad->delayMax1) {
        pad->initial |= m->mask1;
    } else {
        pad->delay1++;
    }
    r = pad->repeatMax0;
    if (r > 0 && (s16)pad->count0 >= r) {
        pad->repeat |= m->mask0;
        pad->count0 = 0;
    }
    r = pad->repeatMax1;
    if (r > 0 && (s16)pad->count1 >= r) {
        pad->repeat |= m->mask1;
        pad->count1 = 0;
    }
}
