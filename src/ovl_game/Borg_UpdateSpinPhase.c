#include "common.h"
/** Borg_UpdateSpinPhase @ 0x80107298 (GAME.OVL) [confirmed]
 * Every 2 frames speed 801206B2 +2 while the timer >=0xE2 then -2, limit +-0x32, rotates the ring
 * (801206B0+=speed), Fx_UpdateShipArcs on the pods, spheres every 30..120; returns 1 at timer<=0 or with no
 * pods.
 */

extern u16 D_801206B0;
extern s16 D_801206B2;
extern u16 D_801206B6[];
extern u16 D_801206CA[];
void Borg_UpdateRingPods(void);
void Fx_UpdateShipArcs(s32 a, u8 *b);
void Borg_SpawnSphereTrio(void);
s16 Math_RandRange(s32 a, s32 b);
s32 Borg_AnyRingPodAlive(void);

s32 Borg_UpdateSpinPhase(void) {
    s32 done = 0;
    s32 i;
    s32 *ids;
    u8 *arcs;
    s16 *p;
    u16 t;
    u16 *r;
    u16 *q;

    r = D_801206B6;
    t = *r - 1;
    *r = t;
    if (t & 1) {
        if ((s16)t >= 0xE2) {
            D_801206B2 = D_801206B2 + 2;
        } else {
            D_801206B2 = D_801206B2 - 2;
        }
    }
    p = (s16 *)D_801206B6;
    if (*p <= 0) {
        done = 1;
    }
    if (D_801206B2 >= 0x33) {
        D_801206B2 = 0x32;
    }
    if (D_801206B2 < -0x32) {
        D_801206B2 = -0x32;
    }
    i = 0;
    arcs = (u8 *)p - 0x8FA;
    D_801206B0 += D_801206B2;
    Borg_UpdateRingPods();
    ids = (s32 *)((u8 *)p - 0x916);
    for (; i < 6; i++) {
        if (*ids != 0) {
            Fx_UpdateShipArcs(*ids, arcs);
        }
        arcs += 0x164;
        ids++;
    }
    q = D_801206CA;
    t = *q - 1;
    *q = t;
    if ((s16)t <= 0) {
        Borg_SpawnSphereTrio();
        *q = Math_RandRange(0x1E, 0x78);
    }
    if (Borg_AnyRingPodAlive() == 0) {
        return 1;
    }
    return done;
}
