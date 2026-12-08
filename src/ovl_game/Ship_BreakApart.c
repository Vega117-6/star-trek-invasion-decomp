#include "common.h"
/** Ship_BreakApart @ 0x800898A8 (GAME.OVL) [confirmed]
 * Read: checks 8005ca10[type*100], pool, creates the controller with Obj_Create (+0x48
 * Ship_UpdateBreakApartController, +0x4c Ship_FreeBreakApartController), copies state with
 * Ship_CopyStateToWreck, allocates 0x44, one fragment per node with flag 4 (+0x34); called by Ship_SpawnWreck.
 */

#define FIELD(p, t, o) (*(t *)((u8 *)(p) + (o)))

typedef struct Edge { s16 a, b, c, d; } Edge;
typedef struct EdgeSet { s32 count; Edge *edges; } EdgeSet;
typedef struct Point {
    s32 pad0[2];
    s32 x, y, z, w;
    s32 pad18[2];
    s32 hasNode;
    s32 pad24[4];
    s32 flags;
    s32 pad38;
} Point;
typedef struct Part { s32 flags; u8 *node; s32 pad[2]; } Part;
typedef struct CountEnt { s16 count; u8 pad[0x62]; } CountEnt;
typedef struct PointEnt { Point *points; u8 pad[0x60]; } PointEnt;
typedef struct EdgeEnt { EdgeSet *set; u8 pad[0x60]; } EdgeEnt;
typedef struct Wreck { s32 slots[8]; Edge *edges; u8 *chunks[8]; } Wreck;
typedef struct Vec4 { s32 x, y, z, w; } Vec4;

extern CountEnt D_8005C9C0[];
extern PointEnt D_8005C9C4[];
extern EdgeEnt D_8005CA10[];
extern s16 D_80065FA4;
extern s16 D_80065FAA;
extern s16 D_80058DCA;

void *Obj_Create(s32 type, s32 x, s32 y, s32 z, s32 flag);
void ApplyMatrixLV(void *mat, s32 *in, s32 *out);
void VectorNormal(s32 *in, s32 *out);
void VectorNormalSS(s16 *in, s16 *out);
s32 Math_RandRange(s32 lo, s32 hi);
void Math_CopyMatrixRot(void *src, void *dst);
void Debris_RandomizeSpin(void *obj);
void *Mem_Alloc(s32 size);
void *memcpy(void *dst, void *src, s32 n);
void *memset_80042F00(void *dst, s32 c, s32 n);
void Fx_ExplodeAtPartPoints(void *obj);
void Ship_CopyStateToWreck(void *ship, void *wreck);
void Callback_Nop();
void Ship_UpdateBreakApartController();
void Ship_FreeBreakApartController();
void Debris_DrawChunk();
void Debris_ExplodeChunk();
void Debris_DestroyChunk();
void Debris_UpdateChunk();
void Debris_UpdateFlyingChunk();

s32 Ship_BreakApart(u8 *ship) {
    s32 v[3];
    s16 sv[4];
    u8 *wreck;
    u8 *obj;
    Wreck *info;
    Point *pt;
    Edge *e;
    s16 i;
    s16 j;
    s16 n;
    s32 k;
    s16 sh;
    u8 *node;
    Part *part;

    if (D_8005CA10[FIELD(ship, s16, 0x160)].set == 0) {
        return 0;
    }
    if (FIELD(ship, s8, 0xC) == 0) {
        return 0;
    }
    if (D_80065FAA - 10 < D_80065FA4) {
        return 0;
    }
    if (D_80058DCA == 2) {
        return 0;
    }
    if (FIELD(ship, s8, 0xC) == 0x67 && (FIELD(FIELD(ship, u8 *, 0x144), s32, 0x40) & 1)) {
        Fx_ExplodeAtPartPoints(ship);
    }
    wreck = Obj_Create(FIELD(ship, s16, 0x160), FIELD(ship, s32, 0x14), FIELD(ship, s32, 0x18),
                       FIELD(ship, s32, 0x1C), 1);
    FIELD(wreck, void *, 0x48) = Ship_UpdateBreakApartController;
    FIELD(wreck, void *, 0x40) = Callback_Nop;
    FIELD(wreck, void *, 0x4C) = Ship_FreeBreakApartController;
    FIELD(wreck, s32, 0xB8) = 0;
    if (FIELD(ship, s32, 0xFC) & 0x800) {
        Ship_CopyStateToWreck(ship, wreck);
    }
    info = Mem_Alloc(0x44);
    info->edges = Mem_Alloc(D_8005CA10[FIELD(ship, s16, 0x160)].set->count * 8);
    memcpy(info->edges, D_8005CA10[FIELD(ship, s16, 0x160)].set->edges,
           D_8005CA10[FIELD(ship, s16, 0x160)].set->count * 8);
    for (i = 0; i < 8; i++) {
        info->slots[i] = 0;
    }
    FIELD(wreck, Wreck *, 0x6C) = info;

    k = 0;
    for (i = 0; i < D_8005C9C0[FIELD(ship, s16, 0x160)].count; i++) {
        pt = &D_8005C9C4[FIELD(ship, s16, 0x160)].points[i];
        if (pt->flags & 4) {
            if (pt->hasNode != 0) {
                part = &FIELD(ship, Part *, 0x144)[i];
                node = part->node;
                ApplyMatrixLV(ship + 0x10C, (s32 *)(node + 0x30), v);
                if (FIELD(ship, s8, 0xD) > 0) {
                    v[0] <<= FIELD(ship, s8, 0xD);
                    v[1] <<= FIELD(ship, s8, 0xD);
                    v[2] <<= FIELD(ship, s8, 0xD);
                } else {
                    sh = __builtin_abs(FIELD(ship, s8, 0xD));
                    v[0] >>= sh;
                    v[1] >>= sh;
                    v[2] >>= sh;
                }
            } else {
                v[0] = pt->x;
                v[1] = pt->y;
                v[2] = pt->z;
                if (FIELD(ship, s8, 0xD) > 0) {
                    v[0] <<= FIELD(ship, s8, 0xD);
                    v[1] <<= FIELD(ship, s8, 0xD);
                    v[2] <<= FIELD(ship, s8, 0xD);
                } else {
                    sh = __builtin_abs(FIELD(ship, s8, 0xD));
                    v[0] >>= sh;
                    v[1] >>= sh;
                    v[2] >>= sh;
                }
                ApplyMatrixLV(ship + 0x10C, v, v);
            }
            v[0] += FIELD(ship, s32, 0x14);
            v[1] += FIELD(ship, s32, 0x18);
            v[2] += FIELD(ship, s32, 0x1C);
            obj = Obj_Create(FIELD(ship, s16, 0x160), v[0], v[1], v[2], 1);
            sv[0] = pt->x;
            sv[1] = pt->y;
            sv[2] = pt->z;
            VectorNormalSS(sv, sv);
            FIELD(obj, s16, 0xC4) = sv[0];
            FIELD(obj, s16, 0xC6) = sv[1];
            FIELD(obj, s16, 0xC8) = sv[2];
            FIELD(obj, Vec4, 0x7C) = *(Vec4 *)&pt->x;
            FIELD(obj, s32, 0xB8) = 0;
            FIELD(obj, s32, 0x54) = 0;
            FIELD(obj, void *, 0x40) = Debris_DrawChunk;
            Math_CopyMatrixRot(ship + 0x10C, obj + 0x10C);
            FIELD(obj, s32, 0x100) |= 0x800;
            FIELD(obj, s32, 0xFC) |= 0x10000;
            FIELD(obj, Part *, 0x144)[i].flags |= 1;
            FIELD(obj, Part *, 0x144)[i].flags |= 2;
            FIELD(obj, void *, 0x50) = Debris_ExplodeChunk;
            FIELD(obj, void *, 0x4C) = Debris_DestroyChunk;
            FIELD(obj, void *, 0x48) = Debris_UpdateChunk;
            FIELD(obj, s8, 0x16B) = i;
            FIELD(obj, u8, 0xD) = FIELD(ship, u8, 0xD);
            FIELD(obj, s32, 0x38) = 0;
            FIELD(obj, s32, 0x3C) = 0x98967F;
            FIELD(obj, s32, 0xF8) = FIELD(ship, s32, 0xF8);
            FIELD(obj, u8 *, 0xD0) = 0;
            if (FIELD(ship, s32, 0xFC) & 0x800) {
                FIELD(obj, u8 *, 0xD0) = wreck;
            }
            FIELD(obj, s32, 0x58) = 0;
            FIELD(obj, s32, 0x5C) = 0;
            FIELD(obj, s32, 0x60) = 0;

            n = 0;
            e = D_8005CA10[FIELD(ship, s16, 0x160)].set->edges;
            for (j = 0; j < D_8005CA10[FIELD(ship, s16, 0x160)].set->count; j++, e++) {
                if (e->a == k || e->b == k) {
                    n++;
                }
            }
            FIELD(obj, s32, 0x64) = n;
            FIELD(obj, s32 *, 0x68) = Mem_Alloc(n * 4);
            memset_80042F00(FIELD(obj, void *, 0x6C) = Mem_Alloc(n * 4), 0, n * 4);
            FIELD(obj, s32, 0x70) = 0;
            if (FIELD(ship, u8 *, 0) != 0) {
                FIELD(obj, s32, 0x70) = FIELD(FIELD(ship, u8 *, 0), s32, 0x2C);
                FIELD(obj, s32, 0xAC) = FIELD(ship, s16, 0x110);
                FIELD(obj, s32, 0xB0) = FIELD(ship, s16, 0x116);
                FIELD(obj, s32, 0xB4) = FIELD(ship, s16, 0x11C);
            }
            n = 0;
            e = D_8005CA10[FIELD(ship, s16, 0x160)].set->edges;
            for (j = 0; j < D_8005CA10[FIELD(ship, s16, 0x160)].set->count; j++, e++) {
                if (e->a == k) {
                    FIELD(obj, s32 *, 0x68)[n] = e->c;
                    n++;
                } else if (e->b == k) {
                    FIELD(obj, s32 *, 0x68)[n] = e->d;
                    n++;
                }
            }
            info->chunks[k] = obj;
            k++;
            Debris_RandomizeSpin(obj);
        }
    }

    for (i = 0; i < D_8005C9C0[FIELD(ship, s16, 0x160)].count; i++) {
        part = &FIELD(ship, Part *, 0x144)[i];
        pt = &D_8005C9C4[FIELD(ship, s16, 0x160)].points[i];
        if ((part->flags & 1) && (pt->flags & 0x10)) {
            if (pt->hasNode != 0) {
                node = part->node;
                ApplyMatrixLV(ship + 0x10C, (s32 *)(node + 0x30), v);
                if (FIELD(ship, s8, 0xD) > 0) {
                    v[0] <<= FIELD(ship, s8, 0xD);
                    v[1] <<= FIELD(ship, s8, 0xD);
                    v[2] <<= FIELD(ship, s8, 0xD);
                } else {
                    sh = __builtin_abs(FIELD(ship, s8, 0xD));
                    v[0] >>= sh;
                    v[1] >>= sh;
                    v[2] >>= sh;
                }
            } else {
                v[0] = pt->x;
                v[1] = pt->y;
                v[2] = pt->z;
                if (FIELD(ship, s8, 0xD) > 0) {
                    v[0] <<= FIELD(ship, s8, 0xD);
                    v[1] <<= FIELD(ship, s8, 0xD);
                    v[2] <<= FIELD(ship, s8, 0xD);
                } else {
                    sh = __builtin_abs(FIELD(ship, s8, 0xD));
                    v[0] >>= sh;
                    v[1] >>= sh;
                    v[2] >>= sh;
                }
                ApplyMatrixLV(ship + 0x10C, v, v);
            }
            obj = Obj_Create(FIELD(ship, s16, 0x160), 0, 0, 0, 1);
            FIELD(obj, void *, 0x50) = Debris_ExplodeChunk;
            FIELD(obj, s32, 0x14) = v[0] + FIELD(ship, s32, 0x14);
            FIELD(obj, s32, 0x18) = v[1] + FIELD(ship, s32, 0x18);
            FIELD(obj, s32, 0x1C) = v[2] + FIELD(ship, s32, 0x1C);
            FIELD(obj, s32, 0xB8) = Math_RandRange(900, 3000);
            FIELD(obj, s32, 0xF8) = FIELD(ship, s32, 0xF8);
            v[0] += Math_RandRange(-100, 100);
            v[1] += Math_RandRange(-100, 100);
            v[2] += Math_RandRange(-100, 100);
            VectorNormal(v, v);
            FIELD(obj, s32, 0x54) = (v[0] * 600) >> 13;
            FIELD(obj, s32, 0x58) = (v[1] * 600) >> 13;
            FIELD(obj, s32, 0x5C) = (v[2] * 600) >> 13;
            FIELD(obj, s32, 0x70) = 0;
            if (FIELD(ship, u8 *, 0) != 0) {
                FIELD(obj, s32, 0x70) = FIELD(FIELD(ship, u8 *, 0), s32, 0x2C);
                FIELD(obj, s32, 0xAC) = FIELD(ship, s16, 0x110);
                FIELD(obj, s32, 0xB0) = FIELD(ship, s16, 0x116);
                FIELD(obj, s32, 0xB4) = FIELD(ship, s16, 0x11C);
            }
            Math_CopyMatrixRot(ship + 0x10C, obj + 0x10C);
            FIELD(obj, s8, 0x16B) = i;
            FIELD(obj, s32, 0x104) |= 0x80000;
            FIELD(obj, s32, 0xFC) |= 0x10000;
            FIELD(obj, u8, 0xD) = FIELD(ship, u8, 0xD);
            FIELD(obj, s32, 0x38) = 0;
            FIELD(obj, s32, 0x3C) = 0x98967F;
            FIELD(obj, void *, 0x48) = Debris_UpdateFlyingChunk;
            FIELD(obj, s32, 0x60) = Math_RandRange(0, 2);
            FIELD(obj, s32, 0x64) = Math_RandRange(0, 2);
            FIELD(obj, s32, 0x68) = Math_RandRange(0, 2);
            FIELD(obj, Part *, 0x144)[i].flags |= 1;
            FIELD(obj, Part *, 0x144)[i].flags |= 2;
            Debris_RandomizeSpin(obj);
        }
    }
    return 1;
}
