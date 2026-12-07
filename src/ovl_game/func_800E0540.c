/** Proj_UpdateGlowingShots @ 0x800E0540 (GAME.OVL) [confirmed]
 * Read: list 8011a4b8 from Proj_UpdateAll; three Fx_AddSprite calls (0xffffff radius +0x84, 0x2080ff +0x7C,
 * 0x0530af +0x80 behind +0x74..78), advances pos, lifetime +6; when lifetime < +0x7C the radii shrink by 1 per
 * frame; Proj_Kill when lifetime <1.
 */
#include "common.h"

typedef struct Proj {
    u8 active;
    u8 pad1[5];
    s16 life;
    u8 pad8[0x24];
    s32 pos[3];
    u8 pad38[0xC];
    s32 vel[3];
    u8 pad50[0x10];
    struct Proj *next;
    u8 pad64[0x10];
    s16 trail[3];
    s16 pad7A;
    s32 glowA;
    s32 glowB;
    s32 glowC;
    s32 fading;
} Proj;

void Fx_QueueGlowDisc(s32 *pos, s32 radius, s32 color, s32 flags);
void Proj_Kill(Proj *p);

void Proj_UpdateGlowingShots(Proj *p) {
    s32 pos[3];

    if (p != 0) {
        do {
            if (p->active != 0) {
                pos[0] = p->pos[0];
                pos[1] = p->pos[1];
                pos[2] = p->pos[2];
                Fx_QueueGlowDisc(pos, p->glowC, 0xFFFFFF, 0);
                Fx_QueueGlowDisc(pos, p->glowA, 0x2080FF, 0);
                pos[0] -= p->trail[0];
                pos[1] -= p->trail[1];
                pos[2] -= p->trail[2];
                Fx_QueueGlowDisc(pos, p->glowB, 0x530AF, 0);
                p->pos[0] += p->vel[0];
                p->pos[1] += p->vel[1];
                p->pos[2] += p->vel[2];
                p->life--;
                if (p->fading == 0) {
                    if (p->life < p->glowA) {
                        p->fading = 1;
                    }
                } else {
                    if (p->glowA != 0) {
                        p->glowA--;
                    }
                    if (p->glowB != 0) {
                        p->glowB--;
                    }
                    if (p->glowC != 0) {
                        p->glowC--;
                    }
                }
                if (p->life <= 0) {
                    Proj_Kill(p);
                }
            }
            p = p->next;
        } while (p != 0);
    }
}
