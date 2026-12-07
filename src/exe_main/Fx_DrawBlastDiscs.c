/** Fx_DrawBlastDiscs @ 0x80027BA4 (SLUS_009.24) [confirmed]
 * draw callback +0x40: 3-phase state machine (+0x60): phase 0 grows (+0x54+=+0x5C, speed -3 beyond threshold
 * 0x7D; at speed<1 goes to phase 1 with +0x62=0x1E); screen flash 0x80,0x1C,0x1C at counter 10 and
 * 0xDC,0xB4,0xB4 at 15 (zeroing the flash counters first); phase 1 holds 30 frames; phase 2 shrinks (speed -4,
 * accelerating by v>>4) and at intensity<=0 calls +0x4C; draws 5 flat discs of 32 semi-transparent POLY_G3
 * (0x32, centre colour, black edges, angle step 0x80), with x/y radii from the short table 0x8004F40C (200/38,
 * 320/50, 400/58, 410/10, 420/15) for intensity*scale>>8, colours white, yellow, red-orange, white, yellow
 * (min(2*intensity,255)); centre projected with GTE RotTransPers, depth Gfx_AddPrimByDepth(z); the state
 * advances at every call without a viewport guard (twice per frame with two players).
 */
#include "common.h"

typedef struct SVECTOR {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct DVECTOR {
    s16 vx, vy;
} DVECTOR;

typedef struct MATRIX {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct PolyG3 {
    u8 a0, a1, a2, len;
    u32 c0;
    s16 x0, y0;
    u32 c1;
    s16 x1, y1;
    u32 c2;
    s16 x2, y2;
} PolyG3;

typedef struct Camera {
    u8 pad0[8];
    s32 x, y, z;
} Camera;

typedef struct BlastObj {
    u8 pad0[0x14];
    s32 x, y, z;
    u8 pad20[0x2C];
    void (*kill)(struct BlastObj *);
    u8 pad50[4];
    s32 size;
    s32 limit;
    s32 speed;
    s16 state;
    s16 timer;
    s16 scale;
} BlastObj;

extern s32 g_RandomSeed;
s32 D_80056998;
s32 D_8005699C;
s32 D_800569A0;
extern MATRIX D_8005B400;
extern Camera *g_CurrentCamera;
extern s16 D_8004F40C[];
extern PolyG3 *D_80056B18;

s32 rsin(s32);
s32 rcos(s32);
void Fx_AddScreenFlash(s32, s32, s32);
void SetRotMatrix(MATRIX *);
void SetTransMatrix(MATRIX *);
s32 RotTransPers(SVECTOR *, DVECTOR *, s32 *, s32 *);
void Gfx_AddPrimByDepth(s32, void *);

void Fx_DrawBlastDiscs(BlastObj *obj) {
    SVECTOR sv;
    DVECTOR sxy;
    s32 colors[5];
    s32 p, flag;
    s32 *sizep;
    s32 t;
    Camera *cam;
    s32 alpha, dx, dy, dz, v, shift, depth;
    s32 j, k, angle, prod, rx, ry, px, py;
    s32 *col;
    s16 *tab;
    PolyG3 *poly;

    sizep = &obj->size;
    alpha = obj->size * 2;
    if (alpha >= 0x100) {
        alpha = 0xFF;
    }
    colors[0] = alpha + (alpha << 8) + (alpha << 16);
    colors[1] = alpha + (alpha << 8) + ((alpha >> 2) << 16);
    colors[2] = alpha + ((alpha >> 2) << 8) + ((alpha >> 4) << 16);
    colors[3] = colors[0];
    colors[4] = colors[1];

    switch (obj->state) {
    case 0:
        g_RandomSeed = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5);
        if (++obj->timer == 10) {
            D_800569A0 = 0;
            D_8005699C = 0;
            D_80056998 = 0;
            Fx_AddScreenFlash(0x80, 0x1C, 0x1C);
        }
        if (obj->timer == 15) {
            D_800569A0 = 0;
            D_8005699C = 0;
            D_80056998 = 0;
            Fx_AddScreenFlash(0xDC, 0xB4, 0xB4);
        }
        obj->size += obj->speed;
        if (obj->size >= obj->limit) {
            if ((obj->speed -= 3) <= 0) {
                obj->state = 1;
                obj->timer = 30;
            }
        }
        break;
    case 1:
        g_RandomSeed = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5);
        if (--obj->timer <= 0) {
            obj->state = 2;
            obj->speed = -4;
        }
        break;
    case 2:
        obj->size += obj->speed;
        obj->speed += obj->speed >> 4;
        if (obj->size <= 0) {
            obj->kill(obj);
            return;
        }
        break;
    }

    D_8005B400.t[0] = 0;
    D_8005B400.t[1] = 0;
    D_8005B400.t[2] = 0;
    SetRotMatrix(&D_8005B400);
    SetTransMatrix(&D_8005B400);

    cam = g_CurrentCamera;
    dx = obj->x - cam->x;
    dy = obj->y - cam->y;
    dz = obj->z - cam->z;
    v = __builtin_abs(dx) | __builtin_abs(dy) | __builtin_abs(dz);
    shift = 0;
    for (v >>= 14; v != 0; v >>= 1) {
        shift++;
    }
    sv.vx = dx >> shift;
    sv.vy = dy >> shift;
    sv.vz = dz >> shift;
    depth = RotTransPers(&sv, &sxy, &p, &flag) << (shift + 2);
    if (depth <= 0x32) {
        return;
    }

    col = colors;
    tab = D_8004F40C;
    prod = sizep[0] * *(s16 *)(sizep + 4);
    for (j = 0; j < 5; j++) {
        rx = (tab[0] * prod) >> 8;
        ry = (tab[1] * prod) >> 8;
        obj = (BlastObj *)((rx * rsin(0)) >> 19);
        py = (ry * rcos(0)) >> 19;
        angle = 0;
        for (k = 0; k < 32; k++) {
            poly = D_80056B18;
            D_80056B18 = (PolyG3 *)((u8 *)poly + 0x1C);
            *(s32 *)&poly->x0 = *(s32 *)&sxy;
            poly->x1 = sxy.vx - (s32)obj;
            poly->y1 = sxy.vy - py;
            angle += 0x80;
            obj = (BlastObj *)((rx * rsin(angle)) >> 19);
            py = (ry * rcos(angle)) >> 19;
            poly->x2 = sxy.vx - (s32)obj;
            poly->y2 = sxy.vy - py;
            poly->c0 = *col;
            poly->len = 6;
            poly->c1 = 0;
            poly->c2 = 0;
            ((u8 *)poly)[7] = 0x32;
            Gfx_AddPrimByDepth(depth, poly);
        }
        col++;
        tab += 2;
    }
}
