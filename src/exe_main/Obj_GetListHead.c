/** Obj_GetListHead @ 0x800304E4 (SLUS_009.24) [confirmed]
 * Returns 0x80065F4C (all objects) for class 0/1, otherwise the head 0x80065F54+class*8.
 */
#include "common.h"

typedef struct { s32 vx, vy, vz; } SVEC3;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;

typedef struct {
    u8 pad0[0x14];
    SVEC3 pos;          /* 0x14 */
} Obj;

typedef struct {
    void *head;
    s32 count;
} ObjList;

void SetRotMatrix(MATRIX *m);
void SetTransMatrix(MATRIX *m);
void Fx_DrawGlowDiscList(void *list, s32 count, void *camPos, s32 viewport);
s32 Math_ApproxDistance3(s32 dx, s32 dy, s32 dz);

void *D_80056B80;
s32 D_80056B84;
extern u8 *g_CurrentCamera;
extern MATRIX D_8005B400;
extern s16 D_8005C370;
extern ObjList D_80065F4C;
extern ObjList D_80065F54[];
extern s32 D_80066608[];
extern s16 D_80066620;
extern s16 D_80066622;
extern s16 D_80066626;

void Fx_DrawGlowDiscQueue(void) {
    if (D_80056B84 != 0) {
        D_8005B400.t[0] = 0;
        D_8005B400.t[1] = 0;
        D_8005B400.t[2] = 0;
        SetRotMatrix(&D_8005B400);
        SetTransMatrix(&D_8005B400);
        if (D_80056B84 != 0) {
            Fx_DrawGlowDiscList(D_80056B80, D_80056B84, g_CurrentCamera + 8, D_8005C370);
        }
        D_80056B84 = 0;
    }
}

void Voice_Queue(s32 id) {
    if (D_80066626 == 0 && D_80066620 < 5) {
        D_80066608[D_80066622] = id;
        if (++D_80066622 >= 5) {
            D_80066622 = 0;
        }
        D_80066620++;
    }
}

s32 Obj_GetDistance(Obj *a, Obj *b) {
    s32 bx, ax, by, ay, bz, az;

    bx = b->pos.vx;
    ax = a->pos.vx;
    by = b->pos.vy;
    ay = a->pos.vy;
    bz = b->pos.vz;
    az = a->pos.vz;
    return Math_ApproxDistance3(bx - ax, by - ay, bz - az);
}

void *Obj_GetListHead(u32 kind) {
    if (kind < 2) {
        return D_80065F4C.head;
    }
    return D_80065F54[kind].head;
}
