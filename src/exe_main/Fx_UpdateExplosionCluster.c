#include "common.h"
/** Fx_UpdateExplosionCluster @ 0x800262A8 (SLUS_009.24) [confirmed]
 * callback +0x48 (per-frame update): if Math_RandRange(0,100)<+0x58 plays Snd_PlayExplosion (0x800CC83C) and
 * calls Fx_SpawnExplosionAtPoint at a point +-radius(+0x54) per axis; the two Math_RandRange(2,0x1e)/(10,0x28)
 * and the colour 0x808080 are passed but ignored by the wrapper; decrements +0xB8 and at <=0 calls destructor
 * +0x4C; no direct caller (function pointer).
 */

typedef struct ExplosionCluster {
    s32 unk00[5];                                 /* 0x00 */
    s32 pos[3];                                   /* 0x14 */
    u8 pad20[0x2C];                               /* 0x20 */
    void (*onFinish)(struct ExplosionCluster *);  /* 0x4C */
    u8 pad50[4];                                  /* 0x50 */
    s32 spread;                                   /* 0x54 */
    s32 chance;                                   /* 0x58 */
    u8 pad5C[0x5C];                               /* 0x5C */
    s32 life;                                     /* 0xB8 */
} ExplosionCluster;

extern s32 Math_RandRange(s32 min, s32 max);
extern void func_800CC83C(void *pos, s32 mode);
extern void Fx_SpawnExplosionAtPoint(s32 *pos, s32 size, u32 color);

void Fx_UpdateExplosionCluster(ExplosionCluster *cluster) {
    s32 pos[3];

    if (Math_RandRange(0, 0x64) < cluster->chance) {
        func_800CC83C(cluster->pos, 0);
        pos[0] = cluster->pos[0] + Math_RandRange(-cluster->spread, cluster->spread);
        pos[1] = cluster->pos[1] + Math_RandRange(-cluster->spread, cluster->spread);
        pos[2] = cluster->pos[2] + Math_RandRange(-cluster->spread, cluster->spread);
        Math_RandRange(2, 0x1E);
        Fx_SpawnExplosionAtPoint(pos, Math_RandRange(0xA, 0x28), 0x808080);
    }
    cluster->life = cluster->life - 1;
    if (cluster->life <= 0) {
        cluster->onFinish(cluster);
    }
}
