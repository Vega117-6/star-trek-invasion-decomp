#include "common.h"
/** Trk_FreeEngineMeshes @ 0x80038A78 (SLUS_009.24) [confirmed]
 * Frees only the ENGI records in part+0x38 (+0xC,+0x10,+0x14, record, vertex buffer at +0x20 if outside the
 * scratchpad). Called from Model_FreeSlot.
 */

typedef struct Mesh {
    u8 pad0[0xC];
    void *verts;
    void *norms;
    void *prims;
    u8 pad18[0x8];
    s32 tex;
} Mesh;

typedef struct Engine {
    u8 pad0[0x38];
    Mesh *mesh;
} Engine;

typedef struct Track {
    u8 pad0[0x10];
    s16 engineCount;
    u8 pad12[0x2];
    Engine *engines;
} Track;

void Mem_Free(void *);

void Trk_FreeEngineMeshes(Track *trk) {
    Engine *e;
    s32 i;

    if (trk->engines != 0) {
        for (i = 0, e = trk->engines; i < trk->engineCount; i++, e++) {
            if (e->mesh != 0) {
                Mem_Free(e->mesh->verts);
                if (e->mesh->norms != 0) {
                    Mem_Free(e->mesh->norms);
                }
                if (e->mesh->prims != 0) {
                    Mem_Free(e->mesh->prims);
                }
                Mem_Free(e->mesh);
                if (e->mesh->tex < 0x1F800000) {
                    Mem_Free((void *)e->mesh->tex);
                    e->mesh->tex = 0;
                }
                e->mesh = 0;
            }
        }
    }
}
