#include "common.h"
/** Borg_OnRingPodDestroyed @ 0x80105440 (GAME.OVL) [confirmed]
 * Callback +0x50 of the pods (SpawnRingPods): kills the beams 80120614 of index i+-1 and the 3 sweep beams
 * 8012062C+(i>>1)*3 if i is odd, zeroes 8011FDA0[i], if no pod is alive removes 0x20 from +0xFC of the core
 * +0x5D0, then Ship_OnDestroyed.
 */

typedef struct Flags { u8 pad[0xFC]; s32 flags; } Flags;
typedef struct Game { u8 pad[0x5D0]; Flags *ship; } Game;
typedef struct Pod { u8 pad[0x54]; s32 index; } Pod;
extern void Beam_Kill(s32 beam);
extern s32 Borg_AnyRingPodAlive(void);
extern void Ship_OnDestroyed(Pod *pod);
extern Game *D_80117144;
extern s32 D_8011FDA0[];
extern s32 D_80120614[];

void Borg_OnRingPodDestroyed(Pod *pod) {
    s32 idx[2];
    s32 i;
    s32 *p;
    s32 half;
    s32 *base;
    s32 n = pod->index;

    if (n == 0) {
        idx[0] = 1;
        idx[1] = 5;
    } else if (n == 5) {
        idx[0] = n;
        idx[1] = 0;
    } else {
        idx[0] = n + 1;
        idx[1] = pod->index - 1;
    }
    for (i = 0; i < 2; i++) {
        if (D_80120614[idx[i]] != 0) {
            Beam_Kill(D_80120614[idx[i]]);
            D_80120614[idx[i]] = 0;
        }
    }
    D_8011FDA0[pod->index] = 0;
    n = pod->index;
    base = D_8011FDA0;
    if (n & 1) {
        half = n >> 1;
        i = 0;
        base += 0x223;
        p = base + half * 3;
        for (i = 0; i < 3; i++, p++) {
            if (*p != 0) {
                Beam_Kill(*p);
                *p = 0;
            }
        }
    }
    if (Borg_AnyRingPodAlive() == 0) {
        Flags *f = D_80117144->ship;
        f->flags &= ~0x20;
    }
    Ship_OnDestroyed(pod);
}
