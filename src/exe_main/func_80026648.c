#include "common.h"

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct {
    s16 sx, sy;     /* 0x00 */
    s32 dx, dy, dz; /* 0x04 */
    s32 pad10;
    s32 shift;      /* 0x14 */
    s32 mag;        /* 0x18 */
    s32 size;       /* 0x1C */
    s32 p;          /* 0x20 */
    s32 flag;       /* 0x24 */
    SVECTOR v;      /* 0x28 */
    s32 r, g, b;    /* 0x30 */
} GlowScratch;
typedef struct GlowObj {
    u8 pad0[0xD];
    s8 scale;           /* 0x0D */
    u8 padE[6];
    s32 pos[3];         /* 0x14 */
    u8 pad20[0x2C];
    void (*onDone)(struct GlowObj *); /* 0x4C */
    u8 pad50[4];
    s32 radius[2];      /* 0x54 */
    s32 radiusVel[2];   /* 0x5C */
    union { s32 packed; u8 c[4]; } color[2]; /* 0x64 */
    u8 pad6C[0x40];
    s32 fade1[3];       /* 0xAC */
    s32 age;            /* 0xB8 */
    u8 padBC[8];
    s16 fade2[3];       /* 0xC4 */
} GlowObj;
typedef struct { u8 pad[8]; s32 pos[3]; } Camera;
extern s16 D_80058DCC;
extern Camera * volatile D_80058C98;
extern MATRIX D_8005B400;
void SetRotMatrix(MATRIX *m);
void SetTransMatrix(MATRIX *m);
s32 RotTransPers(SVECTOR *v, s32 *sxy, s32 *p, s32 *flag);
void Fx_DrawGlowDisc(s16 x, s16 y, s32 size, s32 radius, s32 a, s32 color, s32 b);

#define SCR ((GlowScratch *)0x1F800000)

void func_80026648(GlowObj *obj)
{
    GlowScratch *scr = SCR;
    s32 t;
    s32 x, y, z;
    s32 *tz;
    MATRIX *m;
    Camera *c;

    if (D_80058DCC == 0) {
        t = obj->color[0].c[0];
        scr->r = t;
        scr->g = obj->color[0].c[1];
        scr->b = obj->color[0].c[2];
        if (t > 0) {
            if ((scr->r = t - obj->fade1[0]) < 0) scr->r = 0;
        }
        if (scr->g > 0) {
            if ((scr->g = scr->g - obj->fade1[1]) < 0) scr->g = 0;
        }
        if (scr->b > 0) {
            if ((scr->b = scr->b - obj->fade1[2]) < 0) scr->b = 0;
        }
        *(s32 *)((u8 *)obj + 0x64) = scr->r + (scr->g << 8) + (scr->b << 16);
        if (D_80058DCC == 0 && obj->age >= 16) {
            scr->r = obj->color[1].c[0];
            scr->g = obj->color[1].c[1];
            scr->b = obj->color[1].c[2];
            if (scr->r > 0) {
                if ((scr->r = scr->r - obj->fade2[0]) < 0) scr->r = 0;
            }
            if (scr->g > 0) {
                if ((scr->g = scr->g - obj->fade2[1]) < 0) scr->g = 0;
            }
            if (scr->b > 0) {
                if ((scr->b = scr->b - obj->fade2[2]) < 0) scr->b = 0;
            }
            obj->color[1].packed = scr->r + (scr->g << 8) + (scr->b << 16);
        }
    }
    scr->dx = obj->pos[0] - D_80058C98->pos[0];
    scr->dy = obj->pos[1] - D_80058C98->pos[1];
    c = D_80058C98;
    do { } while (0);
    scr->dz = obj->pos[2] - c->pos[2];
    scr->shift = 0;
    y = __builtin_abs(scr->dx) | __builtin_abs(scr->dy) | __builtin_abs(scr->dz);
    if ((scr->mag = y >> 14) != 0) {
        do {
            scr->mag = scr->mag >> 1;
            scr->shift = scr->shift + 1;
        } while (scr->mag != 0);
    }
    tz = D_8005B400.t;
    tz[0] = 0;
    D_8005B400.t[1] = 0;
    D_8005B400.t[2] = 0;
    m = &D_8005B400;
    SetRotMatrix(m);
    SetTransMatrix(m);
    scr->v.vx = scr->dx >> scr->shift;
    scr->v.vy = scr->dy >> scr->shift;
    scr->v.vz = scr->dz >> scr->shift;
    scr->size = RotTransPers((SVECTOR *)&scr->v, (s32 *)&scr->sx, (s32 *)&scr->p, (s32 *)&scr->flag) << (scr->shift + 2);
    if ((scr->flag & 0xFFFF0000) == 0 && scr->size > 0) {
        if (obj->color[0].packed != 0) {
            Fx_DrawGlowDisc(scr->sx, scr->sy, scr->size, obj->radius[0] >> (8 - obj->scale), 0, obj->color[0].packed, 1);
        }
        if (obj->color[1].packed != 0) {
            Fx_DrawGlowDisc(scr->sx, scr->sy, scr->size, obj->radius[1] >> (8 - obj->scale), 0, obj->color[1].packed, 1);
        }
    }
    if (D_80058DCC == 0) {
        obj->age++;
        obj->radius[0] += obj->radiusVel[0];
        obj->radius[1] += obj->radiusVel[1];
    }
    if (obj->color[0].packed == 0 && obj->color[1].packed == 0) {
        obj->onDone(obj);
    }
}
