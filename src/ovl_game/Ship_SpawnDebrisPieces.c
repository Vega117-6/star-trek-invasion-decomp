#include "common.h"
/** Ship_SpawnDebrisPieces @ 0x80089250 (GAME.OVL) [confirmed]
 * Read: two passes (iVar6=0,1) over nodes 8005c9c4+type (stride 0x3c): Obj_Create class 1 with speed 600 or
 * 0x960 (>>8), Debris_UpdateDrift in +0x48 and Debris_ExplodeChunk in +0x50, flag +0xfc|=0x10000; pool limit
 * DAT_80065fa4.
 */

typedef struct DebrisPoint {
    s32 pad0;
    s32 pad4;
    s32 x;
    s32 y;
    s32 z;
    u8 c;
    s32 t;
    s16 *tp;
    u8 pad14[0x28];
} DebrisPoint;

typedef struct DebrisInfo {
    s16 count;
    s16 pad2;
    DebrisPoint *points;
    u8 pad8[0x5C];
} DebrisInfo;

typedef struct CamTarget {
    s32 pad0;
    s32 pad4;
    s32 x;
    s32 y;
    s32 z;
    u8 c;
    s32 t;
    s16 *tp;
} CamTarget;

extern DebrisInfo D_8005C9C0[];
extern s16 D_80065FA4;
extern s16 D_80065FAA;
extern s16 D_8011A19E[];
extern CamTarget *g_CurrentCamera;

void *Obj_Create(s32 type, s32 x, s32 y, s32 z, s32 flag);
void ApplyMatrixLV(void *mat, s32 *in, s32 *out);
void VectorNormal(s32 *in, s32 *out);
void Math_NormalizeVector(s32 *in, s32 *out);
s32 Math_RandRange(s32 lo, s32 hi);
void Math_CopyMatrixRot(void *src, void *dst);
void Debris_RandomizeSpin(void *obj);
void Debris_UpdateDrift(void);
void Debris_ExplodeChunk(void);

void Ship_SpawnDebrisPieces(u8 *ship) {
    s32 vec[3];
    s32 pass;
    s32 i;
    s32 offs;
    u8 *pt;
    u8 *obj;
    s32 sh;
    s32 mul;
    s32 sc;
    u8 *mat;
    s32 x;
    s32 y;
    s32 z;
    u8 c;
    s32 t;
    s16 *tp;

    pass = 0;
    mat = ship + 0x10C;
    do {
        tp = D_8011A19E;
        i = 0;
        if (i < D_8005C9C0[*tp].count) {
        offs = 0;
        do {
            if (D_80065FA4 + 5 >= D_80065FAA) {
                return;
            }
            pt = (u8 *)D_8005C9C0[*tp].points + offs;
            vec[0] = x = *(s32 *)(pt + 8);
            vec[1] = y = *(s32 *)(pt + 0xC);
            vec[2] = z = *(s32 *)(pt + 0x10);
            sc = *(s8 *)(ship + 0xD);
            sh = __builtin_abs(sc);
            if (pass > 0) {
                sh >>= 2;
            }
            if (sc > 0) {
                vec[0] = x << sh;
                vec[1] = y << sh;
                vec[2] = z << sh;
            } else {
                vec[0] = x >> sh;
                vec[1] = y >> sh;
                vec[2] = z >> sh;
            }
            ApplyMatrixLV(mat, vec, vec);
            vec[0] += *(s32 *)(ship + 0x14);
            vec[1] += *(s32 *)(ship + 0x18);
            vec[2] += *(s32 *)(ship + 0x1C);
            obj = Obj_Create(D_8011A19E[0], vec[0], vec[1], vec[2], 1);
            if (pass == 0) {
                *(s32 *)(obj + 0x58) = *(s32 *)(pt + 8);
                *(s32 *)(obj + 0x5C) = *(s32 *)(pt + 0xC);
                *(s32 *)(obj + 0x60) = *(s32 *)(pt + 0x10);
                ApplyMatrixLV(mat, (s32 *)(obj + 0x58), (s32 *)(obj + 0x58));
                VectorNormal((s32 *)(obj + 0x58), (s32 *)(obj + 0x58));
            } else {
                *(s32 *)(obj + 0x58) = (*(CamTarget * volatile *)&g_CurrentCamera)->x - *(s32 *)(ship + 0x14);
                *(s32 *)(obj + 0x5C) = (*(CamTarget * volatile *)&g_CurrentCamera)->y - *(s32 *)(ship + 0x18);
                *(s32 *)(obj + 0x60) = (*(CamTarget * volatile *)&g_CurrentCamera)->z - *(s32 *)(ship + 0x1C);
                Math_NormalizeVector((s32 *)(obj + 0x58), (s32 *)(obj + 0x58));
                *(s32 *)(obj + 0x58) += Math_RandRange(-300, 300);
                *(s32 *)(obj + 0x5C) += Math_RandRange(-300, 300);
                *(s32 *)(obj + 0x60) += Math_RandRange(-300, 300);
            }
            mul = 0x258;
            if (pass > 0) {
                mul = 0x960;
            }
            *(s32 *)(obj + 0x58) = (*(s32 *)(obj + 0x58) * mul) >> 8;
            *(s32 *)(obj + 0x5C) = (*(s32 *)(obj + 0x5C) * mul) >> 8;
            *(s32 *)(obj + 0x60) = (*(s32 *)(obj + 0x60) * mul) >> 8;
            if (pass > 0) {
                *(s32 *)(obj + 0x64) = 0;
                *(s32 *)(obj + 0xB8) = 0x96;
            } else {
                *(s32 *)(obj + 0xB8) = -Math_RandRange(0x96, 0x12C);
                *(s32 *)(obj + 0x64) = 1;
            }
            Math_CopyMatrixRot(ship + 0x10C, obj + 0x10C);
            *(void **)(obj + 0x48) = Debris_UpdateDrift;
            *(void **)(obj + 0x50) = Debris_ExplodeChunk;
            *(s8 *)(obj + 0x16B) = i;
            *(s32 *)(obj + 0x104) |= 0x80000;
            *(s32 *)(obj + 0xFC) |= 0x10000;
            c = *(u8 *)(ship + 0xD);
            *(u8 *)(obj + 0xD) = c;
            if (pass > 0) {
                *(u8 *)(obj + 0xD) = (s32)(c << 24) >> 26;
            }
            *(s32 *)(obj + 0x38) = 0;
            *(s32 *)(obj + 0x3C) = 0x98967F;
            t = *(s32 *)(ship + 0xF8);
            *(s32 *)(obj + 0x70) = 0;
            *(s32 *)(obj + 0xF8) = t;
            if (*(u8 **)ship != 0) {
                *(s32 *)(obj + 0x70) = *(s32 *)(*(u8 **)ship + 0x2C);
                *(s32 *)(obj + 0xAC) = *(s16 *)(ship + 0x110);
                *(s32 *)(obj + 0xB0) = *(s16 *)(ship + 0x116);
                *(s32 *)(obj + 0xB4) = *(s16 *)(ship + 0x11C);
            }
            Debris_RandomizeSpin(obj);
            offs += 0x3C;
            tp = D_8011A19E;
            i++;
        } while (i < D_8005C9C0[*tp].count);
        }
        pass++;
    } while (pass < 2);
}
