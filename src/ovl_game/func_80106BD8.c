/** Borg_UpdateBeamPhase @ 0x80106BD8 (GAME.OVL) [confirmed]
 * Beam phase of the driver 80107BBC: states 801206B4 0..7 (spin 90, odd pods 0xA000->0x14000, link beams, sweep
 * beams with 8011FDB8 up to 0x4000, return), spheres every 150..300 frames; returns 1 at end of cycle or with no
 * pods.
 */
#include "common.h"

#define BASE ((u8 *)D_801203A0)
#define D_801206B0 (*(u16 *)(BASE + 0x310))
#define D_801206B6 (*(s16 *)(BASE + 0x316))
#define D_8011FDA0 ((s32 *)(BASE - 0x600))
#define D_80120614 ((s32 *)(BASE + 0x274))
#define BEAMS ((BeamSlot *)(BASE + 0x2B8))
typedef struct { s32 value, b, c, d; } BeamSlot;
extern BeamSlot D_80120658[];
extern u16 D_801206B2;
extern s16 D_801206B4;
extern u32 D_801206C4;
#define D_801206CA (*(u16 *)(BASE + 0x32A))
#define D_8011FDB8 (*(s32 *)(BASE - 0x5E8))
extern s32 D_801203A0[];

extern void Borg_CreateLinkBeams(void);
extern void Borg_UpdateLinkBeams(s32 amount, s32 mode);
extern void Borg_CreateSweepBeams(void);
extern void Borg_UpdateSweepBeams(s32 amount);
extern void Borg_DestroySweepBeams(void);
extern void Beam_Kill(s32 beam);
extern void Borg_SpawnSphereTrio(void);
extern s32 Math_RandRange(s32 lo, s32 hi);
extern void Borg_UpdateRingPods(void);
extern s32 Borg_AnyRingPodAlive(void);

s32 Borg_UpdateBeamPhase(void) {
    s32 i;
    s32 found;
    s32 u;
    s32 t;
    s32 result;

    result = 0;
    D_801206B6--;
    switch (D_801206B4) {
    case 0:
        D_801206B0 -= D_801206B2;
        if (D_801206B6 <= 0) {
            D_801206B4 = 1;
            D_801206B6 = 90;
            D_801206C4 |= 1;
        }
        break;
    case 3:
        found = 0;
        D_801206B0 -= D_801206B2;
        for (i = 0; i < 6; i++) {
            if (D_8011FDA0[i] != 0 && (i & 1) != 0) {
                BEAMS[i].value += 0x1C7;
                if (BEAMS[i].value > 0x13FFF) {
                    found = 1;
                    D_80120658[i].value = 0x14000;
                }
            }
        }
        if (found) {
            D_801206B4 = 4;
            D_801206B6 = 30;
            Borg_CreateLinkBeams();
        }
        break;
    case 4:
        D_801206B0 -= D_801206B2;
        t = D_801206B6;
        if (t < 0) {
            t = i = 0;
        }
        t = __builtin_abs(t - 30);
        Borg_UpdateLinkBeams((t << 12) / 30, 0);
        if (D_801206B6 <= 0) {
            D_801206B4 = 5;
            D_801206B6 = 15;
            D_801206C4 &= ~1;
        }
        break;
    case 5:
        D_801206B0 -= D_801206B2;
        t = D_801206B6;
        if (t < 0) {
            t = i = 0;
        }
        t = __builtin_abs(t - 15);
        Borg_UpdateLinkBeams((t << 12) / 15, 1);
        if (D_801206B6 <= 0) {
            D_801206B4 = 6;
            D_801206B6 = 30;
            for (i = 0; i < 6; i++) {
                if (D_80120614[i] != 0) {
                    Beam_Kill(D_80120614[i]);
                    D_80120614[i] = 0;
                }
            }
            Borg_CreateSweepBeams();
        }
        break;
    case 6:
        t = D_801206B6;
        if (t < 0) {
            t = i = 0;
        }
        t = __builtin_abs(t - 30);
        Borg_UpdateSweepBeams((t << 12) / 30);
        D_801206B0 -= D_801206B2;
        if (D_801206B6 <= 0) {
            D_801206B4 = 2;
            D_801206B6 = 30;
        }
        break;
    case 2:
        Borg_UpdateSweepBeams(0x1000);
        D_8011FDB8 += 0x40;
        D_801206B0 -= D_801206B2 * 2;
        if (D_8011FDB8 >= 0x4000) {
            D_8011FDB8 = 0;
            D_801206B4 = 7;
            D_801206B6 = 15;
        }
        break;
    case 7:
        t = D_801206B6;
        if (t < 0) {
            t = i = 0;
        }
        Borg_UpdateSweepBeams((t << 12) / 15);
        D_801206B0 -= D_801206B2;
        if (D_801206B6 <= 0) {
            D_801206B4 = 3;
            D_801206B6 = 90;
            Borg_DestroySweepBeams();
        }
        break;
    case 1:
        found = 0;
        D_801206B0 -= D_801206B2;
        for (i = 0; i < 6; i++) {
            if (D_8011FDA0[i] != 0 && (i & 1) != 0) {
                BEAMS[i].value -= 0x1C7;
                if (BEAMS[i].value <= 0xA000) {
                    found = 1;
                    D_80120658[i].value = 0xA000;
                }
            }
        }
        if (found) {
            result = 1;
            D_801206B4 = 0;
            D_801206B6 = 30;
        }
        break;
    }
    u = (s16)--D_801206CA;
    if (u <= 0) {
        Borg_SpawnSphereTrio();
        D_801206CA = Math_RandRange(150, 300);
    }
    Borg_UpdateRingPods();
    if (Borg_AnyRingPodAlive() == 0) {
        return 1;
    }
    return result;
}
