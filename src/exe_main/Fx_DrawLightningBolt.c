/** Fx_DrawLightningBolt @ 0x80028030 (SLUS_009.24) [confirmed]
 * lightning: splits the world segment p1-p2 (camera-relative, reduced with shift) into param_3 pieces with a
 * random walk Math_RandRange(-j,j) per axis (last point forced to the end); amplitude j=param_4, reduced by
 * perspective ((param_4+param_4/8)*H/z>>10) if smaller; each point with RotTransPers; one semi-transparent
 * LINE_G2 of 5 words (code 0x52, tag 4) in colour param_5 on both ends; Gfx_AddPrimByDepth(mean z, or param_6 if
 * != 0); callers Fx_UpdateShipArcs, Boss_DrawPartArc, Fx_EmitWreckEdgeSparks, Model_DrawNode.
 */
#include "common.h"

typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { s16 vx, vy; } DVECTOR;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { u8 pad[8]; s32 x, y, z; } Camera;

typedef struct {
    u8 tag[3];
    u8 len;
    u32 rgb0;
    DVECTOR xy0;
    u32 rgb1;
    DVECTOR xy1;
} LineG2;

extern s32 D_8005B414[];
extern s32 D_8005B418;
extern s32 D_8005B41C;
extern Camera *g_CurrentCamera;
extern s16 D_8005C370;
extern u8 *D_80056B18;

void SetRotMatrix(void *m);
void SetTransMatrix(void *m);
s32 RotTransPers(SVECTOR *v, DVECTOR *sxy, s32 *p, s32 *flag);
void Gfx_AddPrimByDepth(s32 z, void *prim);
s32 Math_RandRange(s32 lo, s32 hi);

void Fx_DrawLightningBolt(s32 *start, s32 *end, s32 segments, s32 jitter, u32 color, s32 depth) {
    DVECTOR sxy0;
    DVECTOR sxy1;
    VECTOR d0;
    VECTOR d1;
    VECTOR step;
    SVECTOR cur;
    SVECTOR last;
    SVECTOR next;
    s32 p;
    s32 flag;
    s32 *mat;
    Camera *cam;
    s32 shift;
    s32 bits;
    s32 prevZ;
    s32 z;
    s32 i;
    s32 range;
    s32 scale;
    s32 avg;
    LineG2 *prim;

    mat = D_8005B414;
    *mat = 0;
    D_8005B418 = 0;
    D_8005B41C = 0;
    SetRotMatrix(mat - 5);
    SetTransMatrix(mat - 5);
    cam = g_CurrentCamera;
    d0.vx = start[0] - cam->x;
    d0.vy = start[1] - cam->y;
    d0.vz = start[2] - cam->z;
    d1.vx = end[0] - cam->x;
    d1.vy = end[1] - cam->y;
    d1.vz = end[2] - cam->z;
    prevZ = 0;
    shift = 0;
    range = jitter;
    bits = (__builtin_abs(d0.vx) | __builtin_abs(d0.vy) | __builtin_abs(d0.vz)) >> 14;
    while (bits != 0) {
        bits >>= 1;
        shift++;
    }
    cur.vx = d0.vx >> shift;
    cur.vy = d0.vy >> shift;
    cur.vz = d0.vz >> shift;
    last.vx = d1.vx >> shift;
    last.vy = d1.vy >> shift;
    last.vz = d1.vz >> shift;
    step.vx = (last.vx - cur.vx) / segments;
    step.vy = (last.vy - cur.vy) / segments;
    step.vz = (last.vz - cur.vz) / segments;
    for (i = 0; i < segments; i++) {
        if (i == 0) {
            next.vx = cur.vx;
            next.vy = cur.vy;
            next.vz = cur.vz;
        } else if (i + 1 >= segments) {
            next.vx = last.vx;
            next.vy = last.vy;
            next.vz = last.vz;
        } else {
            next.vx = cur.vx + step.vx + Math_RandRange(-range, range);
            next.vy = cur.vy + step.vy + Math_RandRange(-range, range);
            next.vz = cur.vz + step.vz + Math_RandRange(-range, range);
        }
        if (i == 0) {
            prevZ = RotTransPers(&cur, &sxy0, &p, &flag) << (shift + 2);
            if (prevZ != 0) {
                scale = (D_8005C370 << 16) / prevZ;
                range = jitter + (jitter >> 3);
                range = range * scale >> 10;
                if (jitter < range) {
                    range = jitter;
                }
            }
        }
        z = RotTransPers(&next, &sxy1, &p, &flag) << (shift + 2);
        avg = (prevZ + z) >> 1;
        if (!(flag & 0xFFFF0000)) { if (avg > 0) {
            prim = (LineG2 *)D_80056B18;
            D_80056B18 += 0x14;
            *(s32 *)&prim->xy0 = *(s32 *)&sxy0;
            *(s32 *)&prim->xy1 = *(s32 *)&sxy1;
            prim->len = 4;
            prim->rgb0 = color;
            prim->rgb1 = color;
            ((u8 *)prim)[7] = 0x52;
            if (depth != 0) {
                avg = depth;
            }
            Gfx_AddPrimByDepth(avg, prim);
        } }
        cur.vx = next.vx;
        cur.vy = next.vy;
        cur.vz = next.vz;
        prevZ = z;
        sxy0.vx = sxy1.vx;
        sxy0.vy = sxy1.vy;
    }
}
