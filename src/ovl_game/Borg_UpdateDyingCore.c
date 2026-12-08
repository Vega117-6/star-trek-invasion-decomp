#include "common.h"
/** Borg_UpdateDyingCore @ 0x80108DB0 (GAME.OVL) [confirmed]
 * Update of core +0x5D0 after destruction: Fx_UpdateShipArcs, descends 100 per frame, sparks and explosions on
 * odd frames over a cylinder of radius 0x7800 around the core; when +0xB8 (0xB4) expires calls +0x4C and zeroes
 * +0x5D0.
 */

typedef struct DyingCore {
    u8 unk00[0x14];
    s32 posX;
    s32 posY;
    s32 posZ;
    u8 unk20[0x4C - 0x20];
    void (*onDeath)(struct DyingCore *);
    u8 unk50[0xB8 - 0x50];
    s32 timer;
} DyingCore;

s32 Math_RandRange(s32, s32);                       /* extern */
s32 RotMatrixYXZ(s16 *, s16 *);                     /* extern */
s32 ApplyMatrixLV(s16 *, s32 *, s32 *);             /* extern */
s32 Fx_UpdateShipArcs(void *, s32 *);               /* extern */
s32 Fx_SpawnSparkBurst(s32 *, s32, s32, s32, s32);  /* extern */
s32 Fx_SpawnExplosionAtPoint(s32 *, s32, s32);      /* extern */
extern void *D_80117144;
extern s32 D_8011FDBC;
extern s32 g_FrameCounter;

void Borg_UpdateDyingCore(DyingCore *arg0) {
    s16 rot[3];
    s32 vec[3];
    s16 matrix[16];

    Fx_UpdateShipArcs(arg0, &D_8011FDBC);
    arg0->posY = arg0->posY - 0x64;
    rot[0] = 0;
    rot[1] = Math_RandRange(0, 0x1000);
    rot[2] = 0;
    RotMatrixYXZ(rot, matrix);
    vec[0] = 0;
    vec[1] = Math_RandRange(-0x1400, 0x1400);
    vec[2] = 0x7800;
    ApplyMatrixLV(matrix, vec, vec);
    vec[0] += arg0->posX;
    vec[1] += arg0->posY;
    vec[2] += arg0->posZ;
    if (g_FrameCounter & 1) {
        Fx_SpawnSparkBurst(vec, 0x10, 0, 0x808080, 0xF);
        Fx_SpawnExplosionAtPoint(vec, 0, 0x808080);
    }
    arg0->timer = arg0->timer - 1;
    if (arg0->timer <= 0) {
        arg0->onDeath(arg0);
        *(s32 *)((u8 *)D_80117144 + 0x5D0) = 0;
    }
}
