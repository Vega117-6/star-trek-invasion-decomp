#include "common.h"
/** Reticle_DrawCrosshairAndPointer @ 0x800F4350 (GAME.OVL) [confirmed]
 * Aim point = screen center 0x8005C36A/E or, in views 1 and 6, the RotTransPers projection of a point in front
 * of the ship; saves it in +0x44, calls Reticle_DrawCrosshair and draws a semi-transparent gouraud arrow (0x52,
 * 2 prims) toward the target with ratan2 on Ai_ComputeBearing.
 */

typedef struct { s32 vx, vy, vz, pad; } RVec;
typedef struct { s16 vx, vy, vz, pad; } RSVec;
typedef struct { s16 vx, vy; } RDVec;
typedef struct { s32 xy; } RXy;
typedef struct { s16 m[3][3]; s32 t[3]; } RMat;

typedef struct {
    u32 tag;
    s32 c0;
    s32 xy0;
    s32 c1;
    s32 xy1;
} RLineG2;

typedef struct {
    u8 pad0[0xA];
    u8 visible[0x14 - 0xA];
    RVec pos;
    u8 pad24[0xFC - 0x24];
    s32 flags;
} RTarget;

typedef struct {
    u8 pad0[0xC];
    s16 mode;
    u8 padE[0x1C - 0xE];
    RMat mat;
    RTarget *target;
    u8 pad40[0xB6 - 0x40];
    s16 unkB6;
    u8 padB8[0x1C0 - 0xB8];
} RPlayer;

typedef struct {
    RTarget *obj;
    s32 unk4;
    s32 x, y, z;
    u8 pad14[0x98 - 0x14];
    s16 mode;
} RCamera;

typedef struct {
    u8 pad0[0xC];
    s16 kind;
    u8 padE[0x18 - 0xE];
    RTarget *target;
    u8 pad1C[0x44 - 0x1C];
    RDVec screen;
    u8 pad48[0x4C - 0x48];
    s32 depth;
    u8 pad50[0x54 - 0x50];
    s16 rot[4];
    u8 pad5C[0x68 - 0x5C];
    s32 col[3];
    u8 pad74[0x7A - 0x74];
    u8 state;
    u8 timer;
    u8 pad7C[0x84 - 0x7C];
    RDVec pointer;
} Reticle;

extern RLineG2 *D_80056B18;
extern RCamera *g_CurrentCamera;
extern s16 D_80058DCC;
extern s32 D_8005B414[];
extern s32 D_8005B418;
extern s32 D_8005B41C;
extern RPlayer D_8005BDA8[];
extern s16 D_8005C36A;
extern s16 D_8005C36E;
extern RVec D_8006CE0C;
extern RTarget *g_PlayerShips;
extern RTarget *D_80115ED8;
extern s32 g_BearingYaw;
extern s32 g_BearingPitch;
extern s16 D_8011DAF6;
extern s16 g_TurretMode;

void ApplyMatrixLV(RMat *m, RVec *v0, RVec *v1);
void SetRotMatrix(RMat *m);
void SetTransMatrix(RMat *m);
s32 RotTransPers(RSVec *v, RDVec *sxy, s32 *p, s32 *flag);
s32 ratan2(s32 y, s32 x);
s32 Math_Sqrt(s32 v);
void Ai_ComputeBearing(s32 a, RVec *pos, s32 b);
void Ai_ComputeBearingFromCamera(s32 a, RVec *pos);
void Reticle_DrawCrosshair(Reticle *r, RDVec *screen, s32 kind);
void Cam_ProjectObjectToScreen(RTarget *t, RDVec *out);
void Gfx_AddPolyG3(s32 *col, RSVec *a, RSVec *b, RSVec *c, s32 e, s32 depth);
void Gfx_AddPrimByDepthLen(s32 depth, void *prim, s32 len);

void Reticle_DrawCrosshairAndPointer(Reticle *r)
{
    RDVec screen;
    RVec rel;
    RVec off;
    RSVec sv;
    RDVec sxy;
    RVec v;
    RSVec pts[3];
    s32 col[6];
    s32 p;
    s32 flag;
    RPlayer *pl;
    RTarget *target;
    RMat *m;
    s32 depth;
    s32 shift;
    s32 bits;
    s32 yaw;
    s32 pitch;
    s32 len;
    s32 dx;
    s32 dy;
    s16 bx;
    s16 by;
    s32 scale;
    s32 c0, c1, c2;

    v = D_8006CE0C;
    pl = &D_8005BDA8[D_80058DCC];
    depth = 0x50;
    if (pl->mode == 3) {
        return;
    }
    v.vz = r->depth;
    switch (g_CurrentCamera->mode) {
    case 1:
    case 6:
        rel.vx = g_CurrentCamera->obj->pos.vx - g_CurrentCamera->x;
        rel.vy = g_CurrentCamera->obj->pos.vy - g_CurrentCamera->y;
        rel.vz = g_CurrentCamera->obj->pos.vz - g_CurrentCamera->z;
        v.vy -= 0x107;
        ApplyMatrixLV(&pl->mat, &v, &off);
        shift = 0;
        rel.vx += off.vx;
        rel.vy += off.vy;
        rel.vz += off.vz;
        bits = (__builtin_abs(rel.vx) | __builtin_abs(rel.vy) | __builtin_abs(rel.vz)) >> 14;
        while (bits != 0) {
            bits >>= 1;
            shift++;
        }
        D_8005B414[0] = 0;
        D_8005B418 = 0;
        D_8005B41C = 0;
        m = (RMat *)(D_8005B414 - 5);
        sv.vx = rel.vx >> shift;
        sv.vy = rel.vy >> shift;
        sv.vz = rel.vz >> shift;
        SetRotMatrix(m);
        SetTransMatrix(m);
        RotTransPers(&sv, &sxy, &p, &flag);
        { s32 unused[2]; }
        screen.vx = sxy.vx;
        screen.vy = sxy.vy;
        break;
    default:
        screen.vx = D_8005C36A;
        screen.vy = D_8005C36E;
        break;
    }
    Reticle_DrawCrosshair(r, &screen, r->kind);
    r->screen = screen;
    if (pl->mode == 1) {
        return;
    }
    if (pl->target == 0) {
        return;
    }
    if (D_8011DAF6 != 0) {
        if (pl->unkB6 == 0) {
            target = D_80115ED8;
        } else {
            target = g_PlayerShips;
        }
    } else {
        target = pl->target;
        if (r->target != 0) {
            target = r->target;
        }
    }
    if (target->flags & 0x10) {
        return;
    }
    if (target->visible[D_80058DCC] != 0) {
        switch (r->state) {
        case 2:
            return;
        case 0:
            r->pointer = screen;
            goto next;
        case 1:
            Cam_ProjectObjectToScreen(target, &r->pointer);
            r->timer++;
            if (r->timer < 0x20) {
                r->pointer.vx = screen.vx + (((r->pointer.vx - screen.vx) * r->timer) >> 5);
                len = screen.vy;
                len += ((r->pointer.vy - len) * r->timer) >> 5;
                r->pointer.vy = len;
                r->col[0] = (((0x20 - r->timer) * 0xBB0000) >> 5) & 0xFF0000;
                r->col[1] = 0;
                r->col[2] = 0;
                break;
            }
        next:
            r->timer = 0;
            r->state++;
            break;
        }
    } else {
        r->state = 0;
        r->col[0] = 0xBB0000;
        r->col[1] = 0;
        r->col[2] = 0;
        r->pointer = screen;
    }
    if (g_TurretMode == 0) {
        Ai_ComputeBearing(g_CurrentCamera->unk4, &target->pos, 0);
    } else {
        Ai_ComputeBearingFromCamera(g_CurrentCamera->unk4, &target->pos);
    }
    yaw = g_BearingYaw;
    pitch = g_BearingPitch * 2;
    if (yaw == 0) {
        if (pitch == 0) {
            yaw = 10;
        }
    }
    ratan2(yaw, pitch);
    len = Math_Sqrt(yaw * yaw + pitch * pitch);
    if (len == 0) {
        len = 1;
    }
    scale = 62;
    dx = yaw * scale / len;
    dy = pitch * scale / len;
    yaw = dx >> 1;
    pts[0].vx = yaw;
    bx = (yaw * 3) >> 2;
    pts[1].vx = bx;
    pts[2].vx = bx;
    dy = -dy;
    pitch = dy >> 1;
    pts[0].vy = dy >> 2;
    by = (pitch * 3) >> 2;
    pts[1].vy = by;
    pts[2].vy = by;
    pts[1].vx = (bx * r->rot[2] + by * r->rot[0]) >> 12;
    pts[1].vy = (by * r->rot[2] - bx * r->rot[0]) >> 13;
    pts[2].vx = (bx * r->rot[3] + by * r->rot[1]) >> 12;
    pts[2].vy = (by * r->rot[3] - bx * r->rot[1]) >> 13;
    pts[0].vx += r->pointer.vx;
    pts[0].vy += r->pointer.vy;
    pts[1].vx += r->pointer.vx;
    pts[1].vy += r->pointer.vy;
    pts[2].vx += r->pointer.vx;
    pts[2].vy += r->pointer.vy;
    Gfx_AddPolyG3(r->col, &pts[0], &pts[1], &pts[2], 1, depth);
    c0 = r->col[0] | 0x52000000;
    c1 = r->col[1] | 0x52000000;
    c2 = r->col[2] | 0x52000000;
    col[0] = c0;
    col[2] = c1;
    col[4] = c2;
    *(u32 *)&D_80056B18->xy0 = ((RXy *)&pts[0])->xy;
    *(u32 *)&D_80056B18->xy1 = ((RXy *)&pts[1])->xy;
    D_80056B18->c0 = c0;
    D_80056B18->c1 = c1;
    Gfx_AddPrimByDepthLen(depth, D_80056B18, 0x4000000);
    D_80056B18++;
    *(u32 *)&D_80056B18->xy0 = ((RXy *)&pts[2])->xy;
    *(u32 *)&D_80056B18->xy1 = ((RXy *)&pts[0])->xy;
    D_80056B18->c0 = col[4];
    D_80056B18->c1 = col[0];
    Gfx_AddPrimByDepthLen(depth, D_80056B18, 0x4000000);
    D_80056B18++;
}
