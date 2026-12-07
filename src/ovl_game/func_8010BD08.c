/** Fx_UpdateDebris @ 0x8010BD08 (GAME.OVL) [confirmed]
 * Called by Fx_DrawAll. For the 18 slots of 0x80121178. Update (only DAT_80058DCC == 0): life--; if attached
 * (+0x100) pos = obj+0x14 + ApplyMatrixLV(obj+0x10C, +0x104), life = 0x10 if obj+0xFC < 0, detached if obj+0xC
 * == 0; otherwise mode 0 pos += vel>>8, mode 1 vel -= vel>>4, pos += vel>>8 and coupling vx += vy>>3, vy +=
 * vz>>3; if DAT_80058DB4 != 0 and 0x8011E164 == 0 vel += -2*(DAT_80058DA4/A8/AC); angles +0x1E..0x22 incremented
 * with values derived from the slot address. If trail color +0x24 != 0 and life > 0xF writes a puff (xyz short =
 * pos - ref, life 0x10, random angle) into ring +0xFC (16 elements of 0xC from +0x38) and rebases if needed;
 * puffs lose life and rotate by 0x20. Drawing: Fx_InsertSortGroup(group +0xF8, +0x28), then for each puff with
 * life L: GTE (SetRotMatrix/TransMatrix with ref - camera, gte_ldv0+rtps+stsxy/stszotz), size =
 * min(0x1000,(16-L)*0x32+0x1C2)*0x800000/z, quad with rsin/rcos, POLY_FT4 (0x28 bytes, tag 0x09000000) with
 * Gfx_AddPrimLen on the group (+4 - (16-L)*4), color Gfx_ScaleColor(+0x24, L*0x1000>>4) (word with code 0x2E),
 * UV 0x8011DF70 + (16-L)*0x10. Skips drawing if bit 0x10 of obj+0xFC is set.
 */
#include "common.h"

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy; } DVECTOR;

typedef struct Obj {
    u8 pad0[0xC];
    s8 alive;
    u8 padD[0x7];
    s32 posX;
    s32 posY;
    s32 posZ;
    u8 pad20[0xDC];
    s32 flagsFC;
    u32 flags100;
    u32 flags104;
    u8 pad108[0x4];
    MATRIX rot;
} Obj;

typedef struct { u8 pad[4]; u32 *ot; } SortGroup;

typedef struct {
    s16 x, y, z;
    s16 life;
    s16 ang;
    s16 padA;
} DebrisTrail;

typedef struct {
    s16 life;
    s16 mode;
    s32 posX, posY, posZ;
    s32 velX, velY, velZ;
    s16 pad1C;
    s16 rotX, rotY, rotZ;
    s32 color;
    s32 baseX, baseY, baseZ, pad34;
    DebrisTrail trail[16];
    SortGroup *group;
    s16 head;
    s16 shift;
    Obj *obj;
    VECTOR off;
} Debris;

typedef struct {
    u32 tag;
    s32 color;
    s32 xy0;
    s32 uv0;
    s32 xy1;
    s32 uv1;
    s32 xy2;
    s32 uv2;
    s32 xy3;
    s32 uv3;
} PolyFT4;

typedef union { s32 w; DVECTOR v; s32 pad[2]; } Sxy;

typedef struct { u8 pad[8]; s32 x, y, z; } Camera;

extern void ApplyMatrixLV(MATRIX *m, VECTOR *v, VECTOR *out);
extern void Fx_InsertSortGroup(SortGroup *g, s32 *pos);
extern void Fx_RebaseDebrisTrail(Debris *p);
extern void Gfx_AddPrimLen(u32 *ot, void *prim, s32 len);
extern s32 Gfx_ScaleColor(s32 color, s32 scale);
extern void Math_SetIdentityMatrix(MATRIX *m);
extern void Math_ShiftMatrixRot(MATRIX *src, MATRIX *dst, s32 shift);
extern s32 rsin(s32 a);
extern s32 rcos(s32 a);

extern s32 g_RandomSeed;
extern s32 D_80056AE0;
extern s32 D_80056AF0;
extern PolyFT4 *D_80056B18;
extern Camera *g_CurrentCamera;
typedef struct { s32 g[4]; s32 on; } GravInfo;
extern GravInfo D_80058DA4;
extern s16 D_80058DCC;
extern MATRIX D_8005B400;
typedef struct { s32 uv0, uv1, uv2, uv3; } UvSet;
extern UvSet D_8011DF70[];
extern s16 g_TurretMode;
extern Debris *D_80121178;

void Fx_UpdateDebris(void) {
    VECTOR v;
    VECTOR d;
    MATRIX m;
    MATRIX rot;
    MATRIX id;
    DVECTOR sxy;
    s32 pad94;
    Sxy q[4];
    s32 flag;
    s32 otz;
    Debris *p;
    DebrisTrail *t;
    GravInfo *grav;
    s32 gravOn;
    s32 i, j;
    s32 hidden;
    s32 k;
    s32 col;
    s32 size;
    PolyFT4 *prim;
    UvSet *uv;

    gravOn = 0;
    if (D_80058DA4.on != 0) {
        gravOn = g_TurretMode == 0;
    }
    if (D_80058DCC == 0) {
        p = D_80121178;
        for (i = 0; i < 18; i++, p++) {
            if (p->life == 0) {
                continue;
            }
            if (--p->life == 0) {
                if (p->obj != NULL) {
                    p->obj->flags104 &= ~2;
clear:
                    p->obj = NULL;
                }
            } else if (p->obj != NULL) {
                if (p->obj->alive == 0) {
                    goto clear;
                } else {
                    ApplyMatrixLV(&p->obj->rot, &p->off, &v);
                    p->posX = p->obj->posX + v.vx;
                    p->posY = p->obj->posY + v.vy;
                    p->posZ = p->obj->posZ + v.vz;
                    if (p->obj->flagsFC < 0) {
                        p->life = 16;
                    }
                }
            } else {
                switch (p->mode) {
                case 0:
                    p->posX += p->velX >> 8;
                    p->posY += p->velY >> 8;
                    p->posZ += p->velZ >> 8;
                    break;
                case 1:
                    p->velX -= p->velX >> 4;
                    p->velY -= p->velY >> 4;
                    p->velZ -= p->velZ >> 4;
                    p->posX += p->velX >> 8;
                    p->posY += p->velY >> 8;
                    p->posZ += p->velZ >> 8;
                    p->velX += p->velY >> 3;
                    p->velY += p->velZ >> 3;
                    break;
                }
                if (gravOn) {
                    p->velX -= D_80058DA4.g[0] * 2;
                    p->velY -= D_80058DA4.g[1] * 2;
                    p->velZ -= D_80058DA4.g[2] * 2;
                }
                p->rotX += (((s32)p * 2) & 0xFF) - 0x80;
                p->rotY += (((s32)p * 4) & 0xFF) - 0x80;
                p->rotZ += (((s32)p * 8) & 0xFF) - 0x80;
            }
            if (p->color != 0) {
                if (p->life >= 16) {
                    t = &p->trail[p->head];
                    t->x = p->posX - p->baseX;
                    t->y = p->posY - p->baseY;
                    t->z = p->posZ - p->baseZ;
                    g_RandomSeed = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5);
                    t->ang = g_RandomSeed & 0xFFF;
                    if ((__builtin_abs(t->x) | __builtin_abs(t->y) | __builtin_abs(t->z)) >= 0x2000) {
                        Fx_RebaseDebrisTrail(p);
                    }
                    p->head = (p->head + 1) % 16;
                    t->life = 16;
                }
                for (j = 0, t = p->trail; j < 16; j++, t++) {
                    if (t->life != 0) {
                        t->life--;
                    }
                    t->ang = (t->ang + 0x20) & 0xFFF;
                }
            }
        }
    }

    for (i = 0, p = D_80121178; i < 18; i++, p++) {
        hidden = 0;
        if (p->obj != NULL) {
            hidden = p->obj->flagsFC & 0x10;
        }
        if (p->life == 0) continue;
        if (p->color == 0) continue;
        if (hidden) continue;
        if (p->group == NULL) continue;
        Fx_InsertSortGroup(p->group, &p->baseX);
        d.vx = p->baseX - g_CurrentCamera->x;
        d.vy = p->baseY - g_CurrentCamera->y;
        d.vz = p->baseZ - g_CurrentCamera->z;
        D_80056AF0 = 0;
        if (p->shift >= 0) {
            d.vx >>= p->shift;
            d.vy >>= p->shift;
            d.vz >>= p->shift;
            D_80056AE0 = p->shift;
        } else {
            D_80056AE0 = 0;
            D_80056AF0 = -p->shift;
        }
        while (__builtin_abs(d.vx) >= 0x4000 || __builtin_abs(d.vy) >= 0x4000 || __builtin_abs(d.vz) >= 0x4000) {
            d.vx >>= 1;
            d.vy >>= 1;
            d.vz >>= 1;
            D_80056AE0++;
            D_80056AF0++;
        }
        ApplyMatrixLV(&D_8005B400, &d, (VECTOR *)m.t);
        Math_SetIdentityMatrix(&id);
        Math_ShiftMatrixRot(&id, &rot, D_80056AF0);
        gte_MulMatrix0(&D_8005B400, &rot, &m);
        gte_SetRotMatrix(&m);
        gte_SetTransMatrix(&m);
        for (j = 0, t = p->trail; j < 16; j++, t++) {
            if (t->life == 0) {
                continue;
            }
            k = 16 - t->life;
            col = Gfx_ScaleColor(p->color, (t->life << 12) / 16);
            gte_ldv0(t);
            gte_rtps();
            gte_stsxy(&sxy);
            gte_stdp(&flag);
            gte_stflg(&flag);
            gte_stszotz(&otz);
            if (otz <= 0) {
                continue;
            }
            otz <<= D_80056AE0 + 2;
            size = k * 50 + 450;
            if (size > 0x1000) {
                size = 0x1000;
            }
            size = ((0x800000 / otz) * size) >> 8;
            q[0].v.vx = sxy.vx + ((rsin(t->ang) * size) >> 17);
            q[0].v.vy = sxy.vy - ((rcos(t->ang) * size) >> 18);
            q[1].v.vx = sxy.vx + ((rcos(t->ang) * size) >> 17);
            q[1].v.vy = sxy.vy + ((rsin(t->ang) * size) >> 18);
            q[2].v.vx = sxy.vx - ((rcos(t->ang) * size) >> 17);
            q[2].v.vy = sxy.vy - ((rsin(t->ang) * size) >> 18);
            q[3].v.vx = sxy.vx - ((rsin(t->ang) * size) >> 17);
            q[3].v.vy = sxy.vy + ((rcos(t->ang) * size) >> 18);
            if (q[0].w & q[1].w & q[2].w & q[3].w & 0x80008000) {
                continue;
            }
            if ((q[0].v.vx & 0xFE00) && (q[1].v.vx & 0xFE00) && (q[2].v.vx & 0xFE00) && (q[3].v.vx & 0xFE00)) {
                continue;
            }
            if ((q[0].v.vy & 0xFF00) && (q[1].v.vy & 0xFF00) && (q[2].v.vy & 0xFF00) && (q[3].v.vy & 0xFF00)) {
                continue;
            }
            prim = D_80056B18;
            prim->xy0 = q[0].w;
            prim->xy1 = q[1].w;
            prim->xy2 = q[2].w;
            prim->xy3 = q[3].w;
            prim->color = col;
            uv = &D_8011DF70[k];
            prim->uv0 = uv->uv0;
            prim->uv1 = uv->uv1;
            prim->uv2 = uv->uv2;
            prim->uv3 = uv->uv3;
            Gfx_AddPrimLen(p->group->ot - k, prim, 0x09000000);
            D_80056B18++;
        }
    }
}
