/** Trail_Update @ 0x80024F2C (SLUS_009.24) [confirmed]
 * for each trail in the chain (+0x28): only in viewport 0 (0x80058DCC==0) writes into the circular buffer
 * (points of 0x20 bytes: VECTOR + RGB colour at +0x10) the object position (param_1) or a rotated offset via
 * ApplyMatrix(param_3)+pos, advances head and counter; fades the colour channels (fade if +0x12!=0); computes
 * the side vector with OuterProduct12 between the direction to the camera (DAT_80058c98+8) and the direction to
 * the next point, normalised, scaled by shift (0xC-+0x14) or by +0x22/+0x24; calls Trail_DrawSegments
 * 0x8003594C; camera matrix DAT_8005B400 with zero translation; called only from Trail_UpdateAll.
 */
#include "common.h"

typedef struct TrailPoint {
    s32 x;
    s32 y;
    s32 z;
    s32 pad0C;
    u8 r;
    u8 g;
    u8 b;
    u8 pad13;
    s16 dx;
    s16 dy;
    s16 dz;
    s16 pad1A;
    s32 pad1C;
} TrailPoint;

typedef struct Trail {
    TrailPoint *points;
    s16 offset[4];
    s16 count;
    s16 head;
    s16 prev;
    s16 fade;
    s16 shift;
    s16 max;
    u8 r;
    u8 g;
    u8 b;
    u8 pad1B;
    u16 fadeR;
    u16 fadeG;
    u16 fadeB;
    s16 width;
    s16 div;
    s16 useMatrix;
    struct Trail *next;
} Trail;

typedef struct Cam {
    s32 pad0;
    s32 pad4;
    s32 pos[3];
} Cam;

void ApplyMatrix(void *, void *, void *);
void SetRotMatrix(void *);
void SetTransMatrix(void *);
void Math_NormalizeVector(s32 *, s32 *);
void OuterProduct12(s32 *, s32 *, s32 *);
void Trail_DrawSegments(Trail *, s32 *, s32 *, s32);
extern s16 D_80058DCC;
extern s32 D_8005B414[];
extern Cam *D_80058C98;

void Trail_Update(s32 *pos, Trail *t, void *mat) {
    s32 seg[3];
    s32 b[3];
    struct {
        TrailPoint *base;
        TrailPoint *p;
        s32 zero[4];
        s32 prev;
    } w;
    s32 a[3];
    s32 c[3];
    TrailPoint *q;
    s32 next;
    s32 col;

    for (; t != 0; t = t->next) {
        w.zero[1] = 0;
        w.zero[2] = 0;
        w.zero[3] = 0;
        w.zero[0] = 0;
        w.base = t->points;
        if (D_80058DCC == 0) {
            w.p = w.base + t->head;
            if (t->useMatrix != 0) {
                ApplyMatrix(mat, t->offset, w.p);
                w.p->x += pos[0];
                w.p->y += pos[1];
                w.p->z += pos[2];
            } else {
                w.p->x = pos[0];
                w.p->y = pos[1];
                w.p->z = pos[2];
            }
            w.p->r = t->r;
            w.p->g = t->g;
            w.p->b = t->b;
            w.p->dx = 0;
            w.p->dy = 0;
            w.p->dz = 0;
            t->prev = t->head;
            if (++t->head >= t->max) {
                t->head = 0;
            }
            if (t->count < t->max) {
                t->count++;
            }
        }
        if (t->count != 0) {
            D_8005B414[0] = 0;
            D_8005B414[1] = 0;
            D_8005B414[2] = 0;
            SetRotMatrix(D_8005B414 - 5);
            SetTransMatrix(D_8005B414 - 5);
            w.prev = t->prev;
            next = w.prev + 1;
            if (next >= t->max) { next = 0; col = 0; }
            w.p = w.base + w.prev;
            q = w.base + next;
            if (t->fade != 0) {
                if (t->r != 0) {
                    col = t->r;
                    t->r = t->r - (t->fadeR >> 8);
                    if (col < t->r) {
                        t->r = 0;
                    }
                }
                if (t->g != 0) {
                    col = t->g;
                    t->g = t->g - (t->fadeG >> 8);
                    if (col < t->g) {
                        t->g = 0;
                    }
                }
                if (t->b != 0) {
                    col = t->b;
                    t->b = t->b - (t->fadeB >> 8);
                    if (col < t->b) {
                        t->b = 0;
                    }
                }
            }
            a[0] = w.p->x - D_80058C98->pos[0];
            a[1] = w.p->y - D_80058C98->pos[1];
            a[2] = w.p->z - D_80058C98->pos[2];
            Math_NormalizeVector(a, a);
            b[0] = w.p->x - q->x;
            b[1] = w.p->y - q->y;
            b[2] = w.p->z - q->z;
            Math_NormalizeVector(b, b);
            OuterProduct12(a, b, c);
            Math_NormalizeVector(c, c);
            if (t->width != 0) {
                b[0] = (c[0] * t->width) >> 12;
                b[1] = (c[1] * t->width) >> 12;
                b[2] = (c[2] * t->width) >> 12;
            } else {
                b[0] = c[0] >> (12 - t->shift);
                b[1] = c[1] >> (12 - t->shift);
                b[2] = c[2] >> (12 - t->shift);
            }
            if (t->div != 0) {
                seg[0] = b[0] / t->div;
                seg[1] = b[1] / t->div;
                seg[2] = b[2] / t->div;
            }
            Trail_DrawSegments(t, seg, D_80058C98->pos, D_80058DCC);
        }
    }
}
