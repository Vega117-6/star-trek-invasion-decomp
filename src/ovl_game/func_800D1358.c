/** BorgTube_UpdateDisabledSpinner @ 0x800D1358 (GAME.OVL) [confirmed]
 * Update (+0x48) of the switched-off bgtutu spinner: with 1/21 probability per frame takes a random vertex of
 * the model (Model_GetVertexWorld) and generates sparks and particles 0x114181; moves nothing.
 */
#include "common.h"

typedef struct { s32 vx, vy, vz; } Vec3;
typedef struct { u8 pad0[0x8]; s16 count; } Mesh;
typedef struct { u8 pad0[0x8]; Mesh **meshes; } MeshList;
typedef struct { u8 pad0[0xC]; MeshList *list; } ModelDef;
typedef struct { u8 pad0[0x8]; u8 xf[0x24]; ModelDef *def; } Part;
typedef struct { u8 pad0[0x14]; Part *part; u8 pad18[0x2C]; s16 state; u8 pad46[0x1E]; } TubeEntry;
typedef struct { u8 pad0[0xD]; s8 lod; u8 pad0e[6]; Vec3 pos; u8 pad20[0xEC]; u8 mtx[0x54]; s16 index; } Spinner;
extern TubeEntry D_8005C9B0[];
extern s32 Math_RandRange(s32 min, s32 max);
extern void Model_GetVertexWorld(void *m, Mesh *mesh, void *xf, s32 v, Vec3 *out, s32 lod);
extern void Fx_SpawnSparkBurst(Vec3 *pos, s32 a1, s32 a2, s32 a3, s32 a4);
extern void Fx_SpawnParticlesDir(Vec3 *pos, Vec3 *vel, s32 a2, s32 a3, s32 a4);

void BorgTube_UpdateDisabledSpinner(Spinner *s) {
    Vec3 pos;
    s32 pad;
    Vec3 vel;
    TubeEntry *e;
    Part *part;
    Mesh *mesh;

    e = &D_8005C9B0[s->index];
    if (e->state >= 2 && Math_RandRange(0, 0x14) == 0) {
        part = e->part;
        mesh = part->def->list->meshes[0];
        Model_GetVertexWorld(s->mtx, mesh, part->xf, Math_RandRange(0, mesh->count - 1), &pos, s->lod);
        pos.vx += s->pos.vx;
        pos.vy += s->pos.vy;
        pos.vz += s->pos.vz;
        vel.vx = 0;
        vel.vy = 0;
        vel.vz = 0x1000;
        Fx_SpawnSparkBurst(&pos, 0xF, 0x80, 0xFFFF, 0xF);
        Fx_SpawnParticlesDir(&pos, &vel, 0x114181, 5, 0x32);
    }
}
