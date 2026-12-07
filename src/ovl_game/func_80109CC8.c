/** Fx_InsertSortGroup @ 0x80109CC8 (GAME.OVL) [confirmed]
 * Callers: Fx_UpdateExplosions and Fx_UpdateDebris. If slot != NULL and flag +0 == 0: position relative to the
 * camera (DAT_80058C98+8..0x10) rotated by camera matrix 0x8005B400 (ApplyMatrixLV), z' = max(z-6000,0),
 * Gfx_AddPrimByDepthLen(z'+0x10, DAT_80056B18, 0) inserts into the bucket a packet of length 0 and 0xC bytes
 * (DAT_80056B18 += 0xC); saves return in +4, flag +0 = 1, timer +0xC = 10. The effect's polygons then attach
 * with Gfx_AddPrimLen to *(slot+4) - k*4 (hypothesis: k shifts the faces of the same effect by a few depth
 * buckets).
 */
#include "common.h"

typedef struct Cam { u8 pad[8]; s32 x, y, z; } Cam;
typedef struct Grp { s16 active; s16 pad; s32 prim; s32 pad8; s32 count; } Grp;
extern void ApplyMatrixLV(void *, s32 *, s32 *);
extern s32 Gfx_AddPrimByDepthLen(s32, s32, s32);
extern s32 D_80056B18;
extern u8 D_8005B400[];
extern Cam *g_CurrentCamera;

void Fx_InsertSortGroup(Grp *g, s32 *pos) {
    s32 vec[4];
    s32 z;
    s32 k;

    if (g != NULL && g->active == 0) {
        vec[0] = pos[0] - g_CurrentCamera->x;
        vec[1] = pos[1] - g_CurrentCamera->y;
        vec[2] = pos[2] - g_CurrentCamera->z;
        ApplyMatrixLV(D_8005B400, vec, vec);
        z = vec[2] - 6000;
        if (z < 0) {
            z = k = 0;
        }
        g->prim = Gfx_AddPrimByDepthLen(z + 0x10, D_80056B18, 0);
        g->active = 1;
        k = 10;
        g->count = k;
        D_80056B18 += 0xC;
    }
}
