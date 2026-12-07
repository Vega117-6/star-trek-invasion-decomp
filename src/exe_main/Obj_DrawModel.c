/** Obj_DrawModel @ 0x8001AE08 (SLUS_009.24) [confirmed]
 * object drawing, 13 GAME callers (Player_DrawShip, Decoy_Draw, Debris_DrawChunk...): position obj+0x14 minus
 * camera (*0x80058C98+8), scale obj+0xD, matrix obj+0x10C, per-viewport LOD at obj+0x158/0x15A, Model_IsInView
 * per part, Obj_DrawSubMesh, then Obj_DrawLightPoints and SetGeomScreen(cam+0xA8); the old 'no callers' note was
 * false.
 */
#include "common.h"

#define ABS(x) ((x) < 0 ? -(x) : (x))
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;

#define FLD(p, T, o) (*(T *)((u8 *)(p) + (o)))

typedef struct { s16 counter; s16 lod; } ObjLod;
typedef struct { s32 count; u8 *subs; } SubList;
typedef struct { MATRIX m; s16 shift; s16 flag; s32 depth; s32 info; } DrawRec;
typedef struct Obj {
    u8 * owner;
    u8 padC[0x8];
    s8 type;
    s8 scale;
    u8 pad14[0x6];
    s32 posX;
    s32 posY;
    s32 posZ;
    u8 padCC[0xAC];
    u8 tintR;
    u8 tintG;
    u8 tintB;
    u8 tintTimer;
    u8 padF8[0x28];
    s32 radiusF8;
    u32 flagsFC;
    u32 flags100;
    u32 flags104;
    u8 pad10C[0x4];
    MATRIX rot;
    u8 pad13C[0x10];
    s32 dist13C;
    u8 pad144[0x4];
    u8 * parts;
    u8 pad158[0x10];
    ObjLod lod[2];
    s16 slotIndex;
    u8 pad16B[0x9];
    u8 lodPart;
} Obj;
#define LODC(o) ((o)->lod[cs->idx].counter)
#define LODL(o) ((o)->lod[cs->idx].lod)

extern void ApplyMatrixLV(MATRIX *m, VECTOR *v, VECTOR *out);
extern s32 Math_ApproxDistance3(s32 dx, s32 dy, s32 dz);
extern void Math_CopyMatrixRot(MATRIX *src, MATRIX *dst);
extern void Math_RotateMatrixYXZ(MATRIX *m, s32 rx, s32 ry, s32 rz);
extern void Math_ShiftMatrixRot(MATRIX *src, MATRIX *dst, s32 shift);
extern s32 Model_IsInView(s32 radius, s32 scale, VECTOR *pos);
extern s32 Model_SelectLod(void *slot, void *pos, s32 scale, s32 dist);
extern void MulMatrix0(MATRIX *a, MATRIX *b, MATRIX *out);
extern void Obj_DrawLightPoints(void *obj);
extern void Obj_DrawSubMesh(void *obj, void *mesh);
extern void Obj_UpdateLightPointAnims(void *obj);
extern void Obj_UpdateModelAnims(void *obj);
extern void Obj_UpdateTextureAnims(void *obj);
extern void SetGeomScreen(s32 h);
extern void SetLightMatrix(MATRIX *m);

s32 D_80056958;
s32 g_RandomSeed;
s32 D_80056960;
s32 D_80056964;
s32 D_80056984;
s32 D_80056AD0;
u8 *D_80056AD4;
s32 D_80056AE0;
s32 D_80056AF0;
s32 D_80056AF8;
extern u8 *g_CurrentCamera;
typedef struct { s16 idx; } CamSel;
extern CamSel D_80058DCC[];
extern MATRIX D_80059870;
extern VECTOR D_80059890;
extern MATRIX D_800598A0;
extern MATRIX D_80059AB8;
extern MATRIX D_8005B3C0;
extern MATRIX D_8005B400;
extern VECTOR D_8005B420;
extern MATRIX D_8005B430;
extern MATRIX D_8005B450;
extern s16 D_8005C370;
extern u8 D_8005C9B0[];

void Obj_DrawModel(Obj *obj) {
    VECTOR v;
    VECTOR w;
    u8 *slot;
    s32 lod;
    s32 count;
    s32 visible;
    DrawRec *rec;
    s32 keepColor;
    s32 h;
    s32 shift;
    s32 dist;
    s32 bits;
    s32 i;
    s32 j;
    s32 k;
    u8 *e;
    u8 *m;
    SubList *list;
    u8 *sub;
    MATRIX *rot;
    u8 *owner;
    s32 seed;

    FLD((u8 *)obj + D_80058DCC[0].idx, u8, 0xA) = 0;
    Obj_UpdateModelAnims(obj);
    lod = 0;
    visible = 0;
    rec = NULL;
    if (obj->flagsFC & 0x80) {
        shift = obj->scale;
        if (shift >= 0) {
            dist = obj->dist13C >> shift;
        } else {
            dist = obj->dist13C << __builtin_abs(shift);
        }
        if (dist > 0x64190) {
            D_80056964 = 0;
            return;
        }
    }
    slot = D_8005C9B0 + obj->slotIndex * 100;
    owner = obj->owner;
    D_80056AF8 = 0x1068;
    if (owner != NULL) {
        FLD(owner, u16, 0x16) = 0;
        rec = FLD(obj->owner, DrawRec *, 4);
    }
    v.vx = obj->posX - FLD(g_CurrentCamera, s32, 0x8);
    v.vy = obj->posY - FLD(g_CurrentCamera, s32, 0xC);
    v.vz = obj->posZ - FLD(g_CurrentCamera, s32, 0x10);
    D_80056AF0 = 0;
    if (obj->scale >= 0) {
        v.vx >>= obj->scale;
        v.vy >>= obj->scale;
        v.vz >>= obj->scale;
        D_80056AE0 = obj->scale;
        D_80056AF8 <<= obj->scale;
    } else {
        s32 neg;
        D_80056AE0 = 0;
        neg = obj->scale;
        D_80056AF8 = 1;
        D_80056AF0 = __builtin_abs(neg);


    }
    {
        s32 ax = v.vx;
        s32 ay = v.vy;
        s32 az = v.vz;
        if (ax < 0) {
            ax = -ax;
        }
        if (ay < 0) {
            ay = -ay;
        }
        ax |= ay;
        az = __builtin_abs(az);
        bits = (ax | az) >> 14;


    }
    j = 0;
    while (bits != 0) {
        bits >>= 1;
        D_80056AE0++;
        D_80056AF0++;
        j++;
    }
    v.vx >>= j;
    v.vy >>= j;
    v.vz >>= j;
    ApplyMatrixLV(&D_8005B400, &v, &D_80059890);
    D_8005B420.vx = D_80059890.vx << D_80056AE0;
    D_8005B420.vy = D_80059890.vy << D_80056AE0;
    D_8005B420.vz = D_80059890.vz << D_80056AE0;
    if (obj->owner != NULL) {
        FLD(obj->owner, s16, 0x88) = v.vx;
        FLD(obj->owner, s16, 0x8A) = v.vy;
        FLD(obj->owner, s16, 0x8C) = v.vz;
    }
    if (D_80056984 == 0) {
        if (D_8005B420.vz + obj->radiusF8 + (obj->radiusF8 >> 2) < 0) {
            return;
        }
    }
    Math_ShiftMatrixRot(&obj->rot, &D_80059870, D_80056AF0);
    if (obj->flags104 & 0x1000000) {
        Math_RotateMatrixYXZ(&D_80059870, FLD(obj->owner, s16, 0x17E),
                             FLD(obj->owner, s16, 0x180), FLD(obj->owner, s16, 0x182));
    }
    MulMatrix0(&D_8005B400, &D_80059870, &D_8005B3C0);
    if (obj->type == 0x6A) {
        MulMatrix0(&D_8005B450, &D_80059AB8, &D_800598A0);
    } else {
        rot = &obj->rot;
        if (obj->flags104 & 0x1000000) {
            Math_CopyMatrixRot(rot, &D_800598A0);
            rot = &D_800598A0;
            Math_RotateMatrixYXZ(rot, FLD(obj->owner, s16, 0x17E),
                                 FLD(obj->owner, s16, 0x180), FLD(obj->owner, s16, 0x182));
        }
        MulMatrix0(&D_8005B450, rot, &D_800598A0);
    }
    SetLightMatrix(&D_800598A0);
    if (obj == FLD(g_CurrentCamera, Obj *, 4) || (obj->flags104 & 0x100000)) {
        h = D_8005C370;
    } else {
        h = FLD(g_CurrentCamera, s16, 0xA8);
    }
    gte_SetGeomScreen(h);
    if (obj->flagsFC & 0x80) {
        D_80056AD0 = obj->dist13C;
    } else {
        D_80056AD0 = Math_ApproxDistance3(obj->posX - FLD(g_CurrentCamera, s32, 0x8),
                                          obj->posY - FLD(g_CurrentCamera, s32, 0xC),
                                          obj->posZ - FLD(g_CurrentCamera, s32, 0x10));
    }
    if (FLD(slot, s16, 0x44) >= 2) {
        CamSel *cs = D_80058DCC;
        LODC(obj)--;
        if (LODC(obj) <= 0) {
            lod = Model_SelectLod(slot, &obj->posX, obj->scale, D_80056AD0);
            LODC(obj) = ((g_RandomSeed = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5)) & 7) + 2;
            LODL(obj) = lod;
        } else {
            lod = LODL(obj);
        }
    }
    Obj_UpdateTextureAnims(obj);
    Obj_UpdateLightPointAnims(obj);
    if (obj->flagsFC & 2) {
        D_80056960 = 2;
    } else {
        D_80056960 = 0;
    }
    if ((obj->flags100 & 0x800) || (obj->flags104 & 0x80000)) {
        e = obj->parts;
        count = 1;
        D_80056AD4 = FLD(slot, u8 *, 0x14) + obj->lodPart * 0x3C;
    } else {
        e = obj->parts;
        count = FLD(slot, s16, 0x10);
        D_80056AD4 = FLD(slot, u8 *, 0x14);
    }
    keepColor = D_80056964 != 0;
    for (i = 0; i < count; i++) {
        if (obj->flags100 & 0x100000) {
            D_80056964 = (obj->tintB << 16) + (obj->tintG << 8) + obj->tintR;
            if (i == 0) {
                if (--obj->tintTimer == 0) {
                    obj->flags100 ^= 0x100000;
                }
            }
        }
        if (FLD(e, u32, 0) & 1) {
            D_80056958 = FLD(D_80056AD4, s16, 6);
            if ((obj->flags100 & 0x800) || (obj->flags104 & 0x80000)) {
                v.vx = 0;
                v.vy = 0;
                v.vz = 0;
            } else {
                ApplyMatrixLV(&D_8005B3C0, (VECTOR *)(D_80056AD4 + 8), &v);
            }
            v.vx += D_80059890.vx;
            v.vy += D_80059890.vy;
            v.vz += D_80059890.vz;
            if (Model_IsInView(FLD(D_80056AD4, s16, 6), obj->scale, &v) != 0 || D_80056984 != 0) {
                visible = 1;
                if (FLD(e, s16, 0xA) != 0) {
                    D_80056964 = 0xFFFFFF;
                }
                if (obj->owner != NULL && FLD(obj->owner, s32 *, 0x15C) != NULL) {
                    s32 *c = FLD(obj->owner, s32 *, 0x15C);
                    D_80056964 = (c[0] >> 8) + ((c[1] >> 8) << 8) + ((c[2] >> 8) << 16);
                }
                if (FLD(e, u32, 0) & 4) {
                    D_8005B430.t[0] = D_80059890.vx;
                    D_8005B430.t[1] = D_80059890.vy;
                    D_8005B430.t[2] = D_80059890.vz;
                } else if (FLD(D_80056AD4, s32, 0x20) != 0 && !(obj->flags104 & 0x80000)
                           && !(obj->flags100 & 0x800)) {
                    m = FLD(e, u8 *, 4);
                    ApplyMatrixLV(&D_8005B3C0, (VECTOR *)(m + 0x30), &v);
                    MulMatrix0(&D_8005B3C0, (MATRIX *)(m + 0x10), &D_8005B430);
                    D_8005B430.t[0] = D_80059890.vx + v.vx;
                    D_8005B430.t[1] = D_80059890.vy + v.vy;
                    D_8005B430.t[2] = D_80059890.vz + v.vz;
                } else {
                    Math_CopyMatrixRot(&D_8005B3C0, &D_8005B430);
                    if ((obj->flags100 & 0x800) || (obj->flags104 & 0x80000)) {
                        D_8005B430.t[0] = D_80059890.vx;
                        D_8005B430.t[1] = D_80059890.vy;
                        D_8005B430.t[2] = D_80059890.vz;
                    } else {
                        ApplyMatrixLV(&D_8005B3C0, (VECTOR *)(D_80056AD4 + 8), &w);
                        D_8005B430.t[0] = D_80059890.vx + w.vx;
                        D_8005B430.t[1] = D_80059890.vy + w.vy;
                        D_8005B430.t[2] = D_80059890.vz + w.vz;
                    }
                }
                if (lod >= FLD(D_80056AD4, s32, 0x28)) {
                    list = &FLD(D_80056AD4, SubList *, 0x2C)[FLD(D_80056AD4, s32, 0x28) - 1];
                } else {
                    list = &FLD(D_80056AD4, SubList *, 0x2C)[lod];
                }
                if (FLD(D_80056AD4, u32, 0x34) & 8) {
                    if (obj->owner != NULL) {
                        FLD(obj->owner, u16, 0x24) = h;
                        rec->m = D_8005B430;
                        rec->flag = 1;
                        rec->shift = D_80056AE0;
                        rec->info = FLD(D_80056AD4, s32, 0x38);
                        if (obj->scale >= 0) {
                            rec->depth = D_8005B420.vz - (D_80056958 << obj->scale);
                        } else {
                            rec->depth = D_8005B420.vz - (D_80056958 >> -obj->scale);
                        }
                        rec++;
                        FLD(obj->owner, u16, 0x16)++;
                    }
                } else {
                    sub = list->subs;
                    for (k = 0; k < list->count; k++) {
                        Obj_DrawSubMesh(obj, FLD(sub, u8 *, 8));
                        sub += 0xC;
                    }
                }
                if (!keepColor) {
                    D_80056964 = 0;
                }
            }
            if (FLD(e, s16, 0xA) != 0) {
                FLD(e, s16, 0xA)--;
            }
        }
        D_80056AD4 += 0x3C;
        e += 0x10;
    }
    D_80056960 = 0;
    D_80056964 = 0;
    if (visible && FLD(slot, s16, 0x42) != 0) {
        Obj_DrawLightPoints(obj);
    }
    SetGeomScreen(FLD(g_CurrentCamera, s16, 0xA8));
}
