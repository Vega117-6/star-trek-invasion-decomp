/** Borg_CreateSweepBeams @ 0x801060AC (GAME.OVL) [confirmed]
 * For each odd pod with both live neighbors creates 3 Beam_FireFromShip beams (0x2040FF) in 8012062C, zeroes the
 * sweep angle 8011FDB8 and starts the sound with Borg_StartBeamSound; called in state 5 of UpdateBeamPhase.
 */
#include "common.h"

typedef struct { s32 a, b, c, d; } Quad;
typedef struct Beam { s32 pad0; s32 pad4; s32 flags; } Beam;
typedef struct Unit { u8 pad[0x14]; s32 pos; } Unit;
Beam *Beam_FireAtPoint(Unit *, Quad *, s32 *, s32, s32, s32, s32);
void Borg_StartBeamSound(void);
extern Quad D_8006CF38;
extern Unit *D_8011FDA0[];
extern s32 D_8011FDB8;

void Borg_CreateSweepBeams(void) {
    Quad color;
    Unit **base;
    Unit **src;
    Unit **s;
    Beam **out;
    Beam **dst;
    Beam *bm;
    s32 i, j, n;

    color = D_8006CF38;
    base = D_8011FDA0;
    i = 0;
    src = base;
    out = (Beam **)((u8 *)base + 0x88C);
    for (; i < 6; i++, src++) {
    if (i & 1) {
        if (*src != 0 && (n = i - 1, base[n] != 0)) {
            n = i + 1;
            if (n >= 6) {
                n = 0; bm = 0;
            }
            if (base[n] != 0) {
                do { j = 0; } while (0);
                s = src;
                dst = out;
            inner:
                do { *dst = Beam_FireAtPoint(*s, &color, &(*s)->pos, -1, 0x2040FF, 0, 0); } while (0);
                (*dst)->flags |= 0x100;
                (*dst)->flags |= 0x400;
                bm = *dst;
                bm->flags &= ~0x20;
                j++;
                dst++;
                do { if (j < 3) goto inner; } while (0);
            }
        }
        out += 3;
    }
    D_8011FDB8 = 0;
    }
    Borg_StartBeamSound();
}
