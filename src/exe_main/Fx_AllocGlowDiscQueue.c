/** Fx_AllocGlowDiscQueue @ 0x8003381C (SLUS_009.24) [confirmed]
 * Verified: Mem_Alloc(0x80059060*0x18) into 0x80056B80 (default 0xAF=175 elements = 4200 bytes, reduced to
 * 0x46=70 by Script_Cmd_ReduceFxPools) and count 0x80056B84=0. Renamed: the elements are not textured sprites
 * but fan-shaped soft discs of POLY_G3 (see Fx_DrawGlowDiscList). Called from Game_Main.
 */
#include "common.h"

typedef struct { s32 vx, vy, vz; } SVEC3;
typedef struct {
    SVEC3 pos;
    s32 size;
    s32 color;
    s32 intensity;
} GlowDisc;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;

void Mem_Free(void *p);
void *Mem_Alloc(s32 size);
void SetRotMatrix(MATRIX *m);
void SetTransMatrix(MATRIX *m);
void Fx_UpdateDrawParticles(void *list, void *ot, void *camPos, s32 viewport);

void *D_80056B68;
void *D_80056B54;
void *D_80056B5C;
s32 D_80056B70;
s32 D_80056B74;
s32 D_80056B78;
GlowDisc *D_80056B80;
s32 D_80056B84;
extern u8 *g_CurrentCamera;
extern s16 D_80058DCC;
extern s16 D_8005905E;
extern s16 D_80059060;
extern s32 D_8005B414;
extern s32 D_8005B418;
extern s32 D_8005B41C;
extern s32 D_800665F8;

void Gfx_FreeFontAtlas(void) {
    Mem_Free(D_80056B68);
}

void Backdrop_FreeRingTables(void) {
    if (D_80056B5C != NULL) {
        Mem_Free(D_80056B5C);
    }
    if (D_80056B54 != NULL) {
        Mem_Free(D_80056B54);
    }
}

void Fx_DrawParticles(void) {
    MATRIX *m;

    if (D_80056B78 != 0) {
        m = (MATRIX *)((u8 *)&D_8005B414 - 0x14);
        D_8005B414 = 0;
        D_8005B418 = 0;
        D_8005B41C = 0;
        SetRotMatrix(m);
        SetTransMatrix(m);
        D_80056B78 = 0;
        D_80056B74 = D_8005905E;
        Fx_UpdateDrawParticles((void *)D_80056B70, &D_800665F8, g_CurrentCamera + 8, D_80058DCC);
    }
}

void Fx_AllocGlowDiscQueue(void) {
    D_80056B80 = Mem_Alloc(D_80059060 * sizeof(GlowDisc));
    D_80056B84 = 0;
}

void Fx_QueueGlowDisc(SVEC3 *pos, s32 intensity, s32 size, s32 color) {
    GlowDisc *d;

    if (intensity != 0 && D_80056B84 < D_80059060) {
        d = &D_80056B80[D_80056B84];
        d->pos.vx = pos->vx;
        d->pos.vy = pos->vy;
        D_80056B84++;
        d->intensity = intensity;
        d->size = size;
        d->color = color;
        d->pos.vz = pos->vz;
    }
}
