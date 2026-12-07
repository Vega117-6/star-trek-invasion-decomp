/** Score_ResolveRecordTies @ 0x8009A904 (GAME.OVL) [confirmed]
 * Read in part: if both players beat the same record (bit 2 in +0x3A/+0x3C) keeps the best by comparing the
 * +0x98 values of the two objects.
 */
#include "common.h"

typedef struct RecInfo {
    u8 pad0[0x2E];
    u16 mask;
    s16 count;
    u8 pad1[2];
    s32 v34;
    s32 v38;
    s32 v3C;
    s32 v40;
} RecInfo;

typedef struct RecObj {
    u8 pad0[0x40];
    void *handler;
    u8 pad1[8];
    void (*fn)(void *);
    u8 pad2[0x48];
    s32 score;
} RecObj;

typedef struct ScoreState {
    u8 pad0[0x28];
    RecObj *objA;
    RecObj *objB;
    s16 stateA;
    s16 stateB;
    u8 pad1[6];
    u16 maskA;
    u16 maskB;
} ScoreState;

extern void Score_UpdateEnterInitials();

void Score_ResolveRecordTies(ScoreState *st) {
    RecObj *a = st->objA;
    RecInfo *ia = 0;
    RecObj *b = st->objB;
    RecInfo *ib = 0;

    if (a != 0) {
        if (b != 0) {
            ia = (RecInfo *)((u8 *)a + 0x54);
            ib = (RecInfo *)((u8 *)b + 0x54);
            if ((st->maskA & 2) && (st->maskB & 2)) {
                if (a->score > b->score) st->maskB &= ~2;
                else st->maskA &= ~2;
            }
            if ((st->maskA & 4) && (st->maskB & 4)) {
                if (ia->v38 > ib->v38) st->maskB &= ~4;
                else st->maskA &= ~4;
            }
            if ((st->maskA & 8) && (st->maskB & 8)) {
                if (ia->v3C > ib->v3C) st->maskB &= ~8;
                else st->maskA &= ~8;
            }
            if ((st->maskA & 0x10) && (st->maskB & 0x10)) {
                if (ia->v40 > ib->v40) st->maskB &= ~0x10;
                else st->maskA &= ~0x10;
            }
            if ((st->maskA & 1) && (st->maskB & 1)) {
                if (ia->v34 >= ib->v34) ib->count++;
                else ia->count++;
                if (ia->count >= 5) st->maskA &= ~1;
                if (ib->count >= 5) st->maskB &= ~1;
            }
            if ((s16)st->maskA == 0) {
                a->fn(a);
                a = 0;
                st->stateA = 2;
            }
            if ((s16)st->maskB == 0) {
                b->fn(b);
                b = 0;
                st->stateB = 2;
            }
        }
        if (a != 0) {
            a->handler = Score_UpdateEnterInitials;
            ia->mask = st->maskA;
        }
    }
    if (b != 0) {
        b->handler = Score_UpdateEnterInitials;
        ib->mask = st->maskB;
    }
}
