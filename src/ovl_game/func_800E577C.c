#include "common.h"
/** Beam_FlushDeadList @ 0x800E577C (GAME.OVL) [confirmed]
 * For each node queued in 8011E470[0..8011E510) unlinks it from the active list (+0xF0/+0xF4) and from the per-
 * type list (+0xE8/+0xEC) and puts it back in free list 8011E468, decrementing 8011E46C; only caller
 * Beam_UpdateAll.
 */

typedef struct Beam {
    u8 pad0[4];
    s32 slot;
    u8 pad8[0xE0];
    struct Beam *prevB;
    struct Beam *nextB;
    struct Beam *prevA;
    struct Beam *nextA;
} Beam;

typedef struct { Beam *head; Beam *free; s32 freeCount; Beam *dead[0x28]; s32 deadCount; Beam *heads[1]; } Pool;
extern Pool D_8011E464;

void Beam_FlushDeadList(void) {
    s32 i;
    Beam *b;

    for (i = 0; i < D_8011E464.deadCount; i++) {
        b = D_8011E464.dead[i];
        if (b->prevA != 0) {
            if (b->nextA != 0) {
                b->prevA->nextA = b->nextA;
                b->nextA->prevA = b->prevA;
            } else {
                goto a_tail;
            }
        } else {
            if (b->nextA != 0) {
                b->nextA->prevA = 0;
                D_8011E464.head = b->nextA;
            } else {
a_tail:
                if (b->prevA != 0) {
                    b->prevA->nextA = 0;
                } else {
                    D_8011E464.head = 0;
                }
            }
        }
        if (b->prevB != 0) {
            if (b->nextB != 0) {
                b->prevB->nextB = b->nextB;
                b->nextB->prevB = b->prevB;
            } else {
                goto b_tail;
            }
        } else {
            if (b->nextB != 0) {
                b->nextB->prevB = 0;
                D_8011E464.heads[b->slot] = b->nextB;
            } else {
b_tail:
                if (b->prevB != 0) {
                    b->prevB->nextB = 0;
                } else {
                    D_8011E464.heads[b->slot] = 0;
                }
            }
        }
        b->nextA = D_8011E464.free;
        D_8011E464.free->prevA = b;
        D_8011E464.free = b;
        D_8011E464.freeCount--;
    }
    D_8011E464.deadCount = 0;
}
