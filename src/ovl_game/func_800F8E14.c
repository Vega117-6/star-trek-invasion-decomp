/** Fx_UpdateWarpGate @ 0x800F8E14 (GAME.OVL) [confirmed]
 * Callback +0x48 (update+draw) created by Fx_CreateWarpGate (800f85c8, which installs +0x40=800f9640,
 * +0x4c=800f9794, +0xd0=WGATE object, texture WARPGATE.TIM resource 0x12e): steps the scale (g8011e864 toward
 * e860) and the spin speed (e86e toward e86c), accumulates the angle e872; copies position and matrix from
 * object +0xd0 (if +0xc==0 calls +0x4c); updates 3 orbiting points (g8011e852=3, stride 0x14) on the rim (radius
 * 3200); the 16x16 polar grid (g8011e7fc, 0x800 bytes, radius 200*j, sector 0x100*i) receives Z =
 * profile[j]*rsin(DAT_800569bc<<6)>>12 (16-entry profile g8011e800); if in view (Model_IsInView 15000) or
 * DAT_8011c36c!=0, and (facing the camera or distance<0x191), rotates/scales with
 * Math_RotateMatrixZ/ScaleMatrixRot, Gte_TransformVertices (GTE) and copies the coordinates into 15x16=240
 * POLY_GT4 (code 0x3e, 12 words, stride 0x34, double buffer g8011e7f8 0x6800 = 2x0x3400 chosen by
 * DAT_800569bc&1) added with AddPrim into OT slots DAT_80056b1c+0x303c-4k (k=ring 0..14, OT bottom). The meaning
 * of the last argument of Gte_TransformVertices (g8011e86a=0x56) is not clarified.
 */
#include "common.h"

typedef struct Mtx {
    s16 m[9];
    s16 pad;
    s32 t[3];
} Mtx;

typedef struct WarpParticle {
    s32 pos[3];
    s32 pad;
    s16 angle;
    u16 life;
} WarpParticle;

typedef struct WarpState {
    WarpParticle p[3];
    s32 vec[3];
    u8 pad0[6];
    s16 count;
    u8 pad1[0xC];
    s32 target;
    s32 cur;
    s16 step;
    s16 verts;
    s16 spinTarget;
    s16 spin;
    u16 spinStep;
    u16 angle;
} WarpState;

typedef struct WarpWave {
    s32 offs[16];
    s32 base[16];
    s32 amp[16];
    s32 target;
    s32 cur;
    s32 step;
    s16 phase;
    s16 speed;
} WarpWave;

typedef struct Camera {
    u8 pad0[8];
    s32 pos[3];
    u8 pad1[0x48];
    s16 fwd0;
    s16 p1;
    s16 p2;
    s16 fwd1;
    s16 p3;
    s16 p4;
    s16 fwd2;
} Camera;

typedef struct WarpObj {
    u8 pad0[0x14];
    s32 pos[3];
    u8 pad1[0x2C];
    void (*update)(void *);
    u8 pad2[0x10C - 0x50];
    u8 matrix[0x20];
} WarpObj;

extern WarpState D_8011E804;

extern s32 *D_8011E7F8;
extern s32 *D_8011E7FC[];
typedef struct { WarpWave *p; } WaveHolder;
extern WaveHolder D_8011E800;
#define WAVE D_8011E800.p
#define VW ((u8 *)WAVE)
#define W_TARGET (*(s32 *)((u8 *)WAVE + 0xC0))
#define W_CUR (*(s32 *)((u8 *)WAVE + 0xC4))
#define W_STEP (*(s32 *)((u8 *)WAVE + 0xC8))
#define W_PHASE (*(s16 *)((u8 *)WAVE + 0xCC))
#define W_SPEED (*(s16 *)((u8 *)WAVE + 0xCE))
extern s32 D_80059AD8[];
extern s32 D_8005AB70;
extern s32 D_8005B400;
extern s16 D_8011C36C;
extern s32 D_80056B1C;
extern s32 D_800569BC;
extern Camera *D_80058C98;

s32 AddPrim(s32, s32);
void ApplyMatrixLV(void *, s32 *, s32 *);
void ApplyMatrixSV(void *, s16 *, s16 *);
void Gte_TransformVertices(void *, void *, void *, s16);
s32 Math_ApproxDistance3(s32, s32, s32);
void Math_CopyMatrixRot(void *, void *);
s32 Math_DotProduct(s32 *, s32 *);
void Math_NormalizeVector(s32 *, s32 *);
void Math_RotateMatrixZ(void *, void *, s16);
void Math_ScaleMatrixRot(void *, void *, s32);
void Math_ShiftMatrixRot(void *, void *, s32);
s32 Model_IsInView(s32, s32, s32 *);
void MulMatrix0(void *, void *, void *);
void SetRotMatrix(void *);
void SetTransMatrix(void *);
s32 rsin(s32);

void Fx_UpdateWarpGate(WarpObj *obj) {
    s32 sp10[4];
    s16 sp20[4];
    Mtx m;
    s32 sp48[4];
    s32 sp58[4];
    s32 sp68[4];

    s32 i, j, shift, prev, tgt, dist;
    WarpObj *parent;
    u8 *w;
    s32 *vtx;
    s32 *src;
    s32 col;
    s32 v;
    s32 kk;
    s32 *vb;

    {
        s32 c = D_8011E804.cur, t = D_8011E804.target;
        if (c < t) {
            D_8011E804.cur = c + D_8011E804.step;
            if (t < D_8011E804.cur) D_8011E804.cur = t;
        } else if (t < c) {
            D_8011E804.cur = c - D_8011E804.step;
            if (D_8011E804.cur < t) D_8011E804.cur = t;
        }
    }
    {
        s16 c = D_8011E804.spin, t = D_8011E804.spinTarget;
        if (c < t) {
            D_8011E804.spin = c + D_8011E804.spinStep;
            if (t < D_8011E804.spin) D_8011E804.spin = t;
        } else if (t < c) {
            D_8011E804.spin = c - D_8011E804.spinStep;
            if (D_8011E804.spin < t) D_8011E804.spin = t;
        }
    }
    D_8011E804.angle += (s16)D_8011E804.spin >> 8;
    parent = *(WarpObj **)((u8 *)obj + 0xD0);
    if (*((s8 *)parent + 0xC) == 0) {
        obj->update(obj);
    }
    obj->pos[0] = parent->pos[0];
    obj->pos[1] = parent->pos[1];
    obj->pos[2] = parent->pos[2];
    Math_CopyMatrixRot(parent->matrix, obj->matrix);
    v = D_8011E804.cur;
    v >>= 8;
    sp68[0] = (D_8011E804.vec[0] * v) >> 8;
    sp68[1] = (D_8011E804.vec[1] * v) >> 8;
    sp68[2] = (D_8011E804.vec[2] * v) >> 8;
    {
        WarpParticle *p = D_8011E804.p;
        for (i = 0; i < D_8011E804.count; i++) {
            Math_RotateMatrixZ(obj->matrix, &m, p->angle);
            ApplyMatrixLV(&m, sp68, p->pos);
            p->pos[0] += obj->pos[0];
            *(u32 *)((u8 *)p + 4) += obj->pos[1];
            *(u32 *)((u8 *)p + 8) += obj->pos[2];
            { s32 life = p->life;
            s32 spin = D_8011E804.spin;
            s32 angle = (u16)p->angle;
            p->angle = angle + (spin >> 8);
            p->life = life + 0x28; }
            p++;
        }
    }
    {
    s32 c = WAVE->cur, t = WAVE->target;
    s32 old = c >> 8;
    if (c < t) {
        WAVE->cur = c + WAVE->step;
        { s32 cur = WAVE->cur;
          s32 target = WAVE->target;
          if (target < cur) WAVE->cur = target; }
    } else if (t < c) {
        WAVE->cur = c - WAVE->step;
        if (WAVE->cur < WAVE->target) WAVE->cur = WAVE->target;
    }
    if ((W_CUR >> 8) != old) {
        for (i = 0; i < 16; i++) {
            *(s32 *)((u8 *)WAVE + 0x80 + i * 4) = *(s32 *)((u8 *)WAVE + 0x40 + i * 4) * (W_CUR >> 8);
        }
    }
    }
    sp10[0] = obj->pos[0] - D_80058C98->pos[0];
    sp10[1] = obj->pos[1] - D_80058C98->pos[1];
    sp10[2] = obj->pos[2] - D_80058C98->pos[2];
    ApplyMatrixLV(&D_8005B400, sp10, sp68);
    if (D_8011C36C == 0 && Model_IsInView(0x3A98, 0, sp68) == 0) {
        return;
    }
    {
        s32 x = sp10[0], y = sp10[1], z = sp10[2];
        if (x < 0) x = -x;
        if (y < 0) y = -y;
        x |= y;
        z = __builtin_abs(z);
        x |= z;
        x >>= 14;
        shift = 0;
        while (x != 0) {
            x >>= 1;
            shift++;
        }
    }
    sp20[0] = sp10[0] >> shift;
    sp20[1] = sp10[1] >> shift;
    sp20[2] = sp10[2] >> shift;
    ApplyMatrixSV(&D_8005B400, sp20, sp20);
    sp48[0] = D_80058C98->fwd0;
    sp48[1] = D_80058C98->fwd1;
    sp48[2] = D_80058C98->fwd2;
    sp58[0] = obj->pos[0] - D_80058C98->pos[0];
    sp58[1] = obj->pos[1] - D_80058C98->pos[1];
    sp58[2] = obj->pos[2] - D_80058C98->pos[2];
    dist = Math_ApproxDistance3(sp58[0], sp58[1], sp58[2]);
    Math_NormalizeVector(sp58, sp58);
    if (Math_DotProduct(sp48, sp58) < 0 && dist >= 0x191) {
        return;
    }
    W_PHASE += W_SPEED;
    { u8 *wp = VW;
    s32 phase = *(s16 *)(wp + 0xCC);
    phase = __builtin_abs(phase);
    if (phase >= 0x10) {
        *(s16 *)(wp + 0xCE) = -*(s16 *)(wp + 0xCE);
    } }
    {
        s32 *amp;
        src = (s32 *)WAVE;
        amp = src + 0x20;
        for (i = 0; i < 16; i++, amp++) {
            if (*amp != 0) {
                *src = (*amp * rsin(D_800569BC << 6)) >> 12;
            } else {
                *src = 0;
            }
            src++;
        }
    }
    vtx = D_8011E7FC[0];
    for (i = 0; i < 16; i++) {
        src = D_8011E7FC[1];
        for (col = 0; col < 16; col++) {
            *(s16 *)((u8 *)vtx + 4) = *src;
            src++;
            vtx += 2;
        }
    }
    Math_ShiftMatrixRot(obj->matrix, &m, shift);
    MulMatrix0(&D_8005B400, &m, &m);
    Math_RotateMatrixZ(&m, &m, D_8011E804.angle);
    Math_ScaleMatrixRot(&m, &m, D_8011E804.cur >> 8);
    m.t[0] = sp20[0];
    m.t[1] = sp20[1];
    m.t[2] = sp20[2];
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    vb = D_80059AD8;
    Gte_TransformVertices(D_8011E7FC[0], vb, &D_8005AB70, D_8011E804.verts);
    for (shift = 0, kk = 1; shift < 16; shift++) {
        s32 a2;
        s32 n;

        s32 n1;
        s32 off;
        s32 frame;
        j = 0;
        a2 = shift << 4;
        frame = D_800569BC;
        n = ((shift + 1) & 0xF) << 4;
        n1 = n + 1;
        off = -0x303C;
        i = (s32) (u8 *)D_8011E7F8 + (frame & 1) * 0x3400 + shift * 0x340;
        for (; j < 15; j++) {
            *(s32 *)((u8 *)i + 8) = vb[a2 + j];
            *(s32 *)((u8 *)i + 0x14) = vb[n + j];
            *(s32 *)((u8 *)i + 0x20) = vb[kk + j];
            *(s32 *)((u8 *)i + 0x2C) = vb[n1 + j];
            AddPrim(D_80056B1C - off, i);
            i += 0x34;
            off += 4;
        }
        kk += 16;
    }
}
