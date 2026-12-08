#include "common.h"
/** Backdrop_FreeRingTables @ 0x80032D78 (SLUS_009.24) [confirmed]
 * Verified: Mem_Free of 0x80056B5C and 0x80056B54 if non-null (does not zero them: Backdrop_ResetRingTables
 * does). Called from Game_Main. Renamed to match Backdrop_InitRingTables.
 */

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

void Gfx_FreeFontAtlas(void);

void Backdrop_FreeRingTables(void) {
    if (D_80056B5C != NULL) {
        Mem_Free(D_80056B5C);
    }
    if (D_80056B54 != NULL) {
        Mem_Free(D_80056B54);
    }
}

void Fx_DrawParticles(void);

void Fx_AllocGlowDiscQueue(void);

void Fx_QueueGlowDisc(SVEC3 *pos, s32 intensity, s32 size, s32 color);
