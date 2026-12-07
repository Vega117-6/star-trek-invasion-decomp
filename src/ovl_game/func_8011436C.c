/** Arena_DestroyProjectilesOutside @ 0x8011436C (GAME.OVL) [confirmed]
 * Scans the active list 8011A1E4 (link +0x68, active +0, position +0x2C..0x34) and for those outside the cube
 * with center param_2 and half-side param_1 calls Proj_Kill 80072328, impact flash Fx_SpawnImpactFlash if class
 * is in 0x1FFE, and sound; called from callback 80114FF8 only with viewport 0.
 */
#include "common.h"

typedef struct Vec4 {
    s32 a, b, c, d;
} Vec4;

typedef struct Proj {
    u8 active;
    u8 type;
    u8 pad0[0x2C - 2];
    s32 x, y, z;
    u8 pad1[0x68 - 0x38];
    struct Proj *next;
} Proj;

extern Vec4 D_8006CFDC;
extern Proj *D_8011A1E4;
extern void Proj_Kill(Proj *);
extern void Fx_SpawnImpactFlash(void *, void *, s32, s32, s32, s32);
extern void Arena_PlayBoundarySound(void *);

void Arena_DestroyProjectilesOutside(s32 margin, s32 *center) {
    s32 hi[3];
    s32 lo[3];
    Vec4 color;
    Proj *p;

    color = D_8006CFDC;
    hi[0] = center[0] + margin;
    hi[1] = center[1] + margin;
    hi[2] = center[2] + margin;
    lo[0] = center[0] - margin;
    lo[1] = center[1] - margin;
    lo[2] = center[2] - margin;
    for (p = D_8011A1E4; p != 0; p = p->next) {
        if (p->active != 0
            && (p->x < lo[0] || hi[0] < p->x || p->y < lo[1] || hi[1] < p->y || p->z < lo[2] || hi[2] < p->z)) {
            Proj_Kill(p);
            if ((0x1FFE >> p->type) & 1) {
                Fx_SpawnImpactFlash(&p->x, &color, 0x9080, 0x505050, 0, 10);
            }
            Arena_PlayBoundarySound(&p->x);
        }
    }
}
