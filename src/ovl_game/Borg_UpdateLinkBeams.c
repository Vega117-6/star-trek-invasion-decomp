#include "common.h"
/** Borg_UpdateLinkBeams @ 0x801055D0 (GAME.OVL) [confirmed]
 * For the even pods moves the beams 80120614 toward the neighbors (i+1 and i-1 mod 6): mode 0 interpolates the
 * end point with factor 0..0x1000, mode 1 moves the origin (+0x1C..0x24 of the beam) toward the neighbor; used
 * by states 4 and 5 of UpdateBeamPhase.
 */

typedef struct Beam { u8 pad[0x1C]; s32 v[3]; } Beam;
typedef struct Ship {
    u8 pad00[0x14];
    s32 pos[3];
    u8 pad20[0xEC];
    u8 m[1];
} Ship;

extern Ship *D_8011FDA0[];
void Beam_SetTargetPoint(Beam *beam, s32 *pt);
void ApplyTransposeMatrixLV(void *m, s32 *in, s32 *out);

#define LINK0(J) \
    if (*p != 0 && base[J] != 0) { \
        v[0] = base[J]->pos[0] - (*p)->pos[0]; \
        v[1] = base[J]->pos[1] - (*p)->pos[1]; \
        v[2] = base[J]->pos[2] - (*p)->pos[2]; \
        v[0] = (*p)->pos[0] + ((v[0] * t) >> 12); \
        v[1] = (*p)->pos[1] + ((v[1] * t) >> 12); \
        v[2] = (*p)->pos[2] + ((v[2] * t) >> 12); \
        Beam_SetTargetPoint(*q++, v); \
    }
#define LINK1(J) \
    if (*p != 0 && base[J] != 0) { \
        Beam_SetTargetPoint(*q, base[J]->pos); \
        v[0] = base[J]->pos[0] - (*p)->pos[0]; \
        v[1] = base[J]->pos[1] - (*p)->pos[1]; \
        v[2] = base[J]->pos[2] - (*p)->pos[2]; \
        v[0] = (v[0] * t) >> 12; \
        v[1] = (v[1] * t) >> 12; \
        v[2] = (v[2] * t) >> 12; \
        ApplyTransposeMatrixLV((*p)->m, v, v); \
        (*q)->v[0] = v[0]; \
        (*q)->v[1] = v[1]; \
        (*q++)->v[2] = v[2]; \
    }

#define ADDR(T, G) ((T *)((u32)&G >> 31 >> 1 | (u32)&G))
void Borg_UpdateLinkBeams(s32 t, s32 mode) {
    s32 v[3];
    s32 i;
    s32 j;

    if (mode == 0) {
        Ship **base;
        Ship **p;
        Beam **q;
        i = 0;
        base = (Ship **)((u32)D_8011FDA0 >> 31 >> 1 | (u32)D_8011FDA0);
        p = (Ship **)((u32)base >> 31 >> 1 | (u32)base);
        q = (Beam **)((u8 *)base + 0x874);        for (; i < 6; i++, p++) {
            if (!(i & 1)) {
                j = i + 1;
                if (j >= 6) { j = 1; j = 0; }
                LINK0(j)
                j = i - 1;
                if (j < 0) j = 5;
                LINK0(j)
            }
        }
    } else {
        Ship **base;
        Ship **p;
        Beam **q;
        i = 0;
        base = (Ship **)((u32)D_8011FDA0 >> 31 >> 1 | (u32)D_8011FDA0);
        p = (Ship **)((u32)base >> 31 >> 1 | (u32)base);
        q = (Beam **)((u8 *)base + 0x874);        for (; i < 6; i++, p++) {
            if (!(i & 1)) {
                j = i + 1;
                if (j >= 6) { j = 1; j = 0; }
                LINK1(j)
                j = i - 1;
                if (j < 0) j = 5;
                LINK1(j)
            }
        }
    }
}
