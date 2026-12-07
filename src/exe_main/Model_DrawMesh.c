/** Model_DrawMesh @ 0x8001C0D0 (SLUS_009.24) [confirmed]
 * chooses the vertex transform from wave amplitudes 0x8005698C (Z), 0x80056990 (YZ), 0x80056994 (XYZ), otherwise
 * Gte_TransformVertices (buffer in scratchpad if vertices<0xA9); then Model_ComputeEnvMapUv, wireframe debug
 * (0x80056974), Env GT3/GT4 lists, and the normal or Subdiv FT3/FT4/GT3/GT4 lists depending on param_3.
 */
#include "common.h"

typedef struct MeshData {
    s32 vertices;
    u8 pad4[4];
    s16 vertexCount;
    u8 padA[6];
    s16 countFT3;
    s16 countFT4;
    s16 countGT3;
    s16 countGT4;
    s16 countGT3Env;
    s16 countGT4Env;
} MeshData;

typedef struct MeshRef {
    MeshData *mesh;
    u8 pad4[2];
    s16 param;
} MeshRef;

s32 D_80056974;
s32 D_80056978;
s32 D_80056988;
s32 D_8005698C;
s32 D_80056990;
s32 D_80056994;
void *D_80056ADC;
void *D_80056AE8;
void *D_80056AEC;
extern u8 D_800598C0[];
extern u8 D_80059AD8[];
extern u8 D_8005AB70[];

extern void Gte_TransformVertices(s32, void *, void *, s16);
extern void Gte_TransformVerticesWaveXYZ(s32, void *, void *, s16);
extern void Gte_TransformVerticesWaveYZ(s32, void *, void *, s16);
extern void Gte_TransformVerticesWaveZ(s32, void *, void *, s16);
extern void Model_ComputeEnvMapUv(MeshData *, s32, s32);
extern void Model_DrawListFT3(MeshData *);
extern void Model_DrawListFT3Subdiv(MeshData *);
extern void Model_DrawListFT4(MeshData *);
extern void Model_DrawListFT4Subdiv(MeshData *);
extern void Model_DrawListGT3(MeshData *);
extern void Model_DrawListGT3Env(MeshData *);
extern void Model_DrawListGT3Subdiv(MeshData *);
extern void Model_DrawListGT4(MeshData *);
extern void Model_DrawListGT4Env(MeshData *);
extern void Model_DrawListGT4Subdiv(MeshData *);
extern void Model_DrawWireFT3(MeshData *);
extern void Model_DrawWireFT4(MeshData *);
extern void Model_DrawWireGT3(MeshData *);
extern void Model_DrawWireGT4(MeshData *);

void Model_DrawMesh(s32 arg0, MeshRef *ref, s32 subdiv, s32 arg3) {
    MeshData *m;

    m = ref->mesh;
    if (m->vertexCount < 0xA9) {
        D_80056AE8 = (void *)0x1F8002A8;
        D_80056AEC = (void *)0x1F800000;
        D_80056ADC = D_800598C0;
    } else {
        D_80056AE8 = D_8005AB70;
        D_80056AEC = D_80059AD8;
        D_80056ADC = D_800598C0;
    }
    if (D_8005698C != 0) {
        Gte_TransformVerticesWaveZ(m->vertices, D_80056AEC, D_80056AE8, ref->param);
    } else if (D_80056990 != 0) {
        Gte_TransformVerticesWaveYZ(m->vertices, D_80056AEC, D_80056AE8, ref->param);
    } else if (D_80056994 != 0) {
        Gte_TransformVerticesWaveXYZ(m->vertices, D_80056AEC, D_80056AE8, ref->param);
    } else {
        Gte_TransformVertices(m->vertices, D_80056AEC, D_80056AE8, ref->param);
    }
    if (*(s32 *)((u8 *)m + 0x18) != 0 && D_80056988 != 0) {
        Model_ComputeEnvMapUv(m, arg0, arg3);
    }
    if (D_80056974 != 0) {
        Model_DrawWireFT3(m);
        Model_DrawWireFT4(m);
        Model_DrawWireGT3(m);
        Model_DrawWireGT4(m);
        if (D_80056978 != 0) {
            return;
        }
    }
    if (m->countGT3Env != 0) {
        Model_DrawListGT3Env(m);
    }
    if (m->countGT4Env != 0) {
        Model_DrawListGT4Env(m);
    }
    if (subdiv != 0) {
        if (m->countFT3 != 0) {
            Model_DrawListFT3Subdiv(m);
        }
        if (m->countFT4 != 0) {
            Model_DrawListFT4Subdiv(m);
        }
        if (m->countGT3 != 0) {
            Model_DrawListGT3Subdiv(m);
        }
        if (m->countGT4 != 0) {
            Model_DrawListGT4Subdiv(m);
        }
    } else {
        if (m->countFT3 != 0) {
            Model_DrawListFT3(m);
        }
        if (m->countFT4 != 0) {
            Model_DrawListFT4(m);
        }
        if (m->countGT3 != 0) {
            Model_DrawListGT3(m);
        }
        if (m->countGT4 != 0) {
            Model_DrawListGT4(m);
        }
    }
}
