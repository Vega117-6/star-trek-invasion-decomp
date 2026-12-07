#include "common.h"

void Snd_SetVoice3D(void *pos, s32 voice, s32 range);
void Tractor_ReleaseHeldObjectOfShip(void *ship);
void Weapon_OnPickup(void *ship);
void Tractor_Release(void *obj, s32 *pos, void *t);
void Tractor_GetEmitterPos(void *t, void *cs, s32 *out);
void Tractor_Stop(void *obj);
void Tractor_FindTarget(void *ship, void *slot, void *t);
void Tractor_UpdateHeldObject(void *t, s32 *emit, s32 *pos);
s32 Fx_CreateAttachedSparkJets(void *ship, s32 *v, s32 color, s32 a, s32 b, s32 c);
void Collision_StartKnockback(void *obj, s32 *dir, s32 amount, s32 k);
void MulMatrix0(void *a, void *b, void *c);
void Tractor_DrawBeam(void *t, s32 *emit, s32 *pos, s32 width, s32 color);

typedef struct {
    u8 pad0[0xC];
    s8 alive;
    u8 pad0d[0x7];
    s32 x, y, z;
    u8 pad20[0x20];
    s32 knock;
    u8 pad44[0xB8];
    s32 flagsFC;
    s32 flags100;
    u8 pad104[8];
    u8 mat[0x20];
} TObj;

typedef struct {
    u8 pad0[4];
    TObj *ship;
    s16 vx, vy, vz;
    u8 pad0e[2];
    s32 jets;
    s32 voice;
    TObj *held;
    u8 pad1c[0x14];
    s32 knock;
    u8 mat[0x20];
    s32 len;
    s32 maxLen;
    u8 pad5c[4];
    s16 state;
} Tractor;

typedef struct {
    u8 pad0[0x1C];
    s16 m[3][3];
    u8 pad2e[0x14];
    s16 button;
} CamSel;

typedef struct {
    u8 pad0[0x54];
    Tractor *t;
} TrObj;

extern s32 *D_80058C9C;
extern s16 D_80058DCC;
extern s16 D_80058E14[];
extern u8 D_8005BDA8[];
extern TObj *D_80115ED8;
extern s32 D_8011A164;

void func_800E0D34(TrObj *obj)
{
    Tractor *t;
    CamSel *cs;
    s32 idx;
    TObj *h;
    s32 len;
    s32 emit[4];
    s32 pos[4];
    s32 v[4];
    s32 d[3];

    t = obj->t;
    if (D_80058DCC == 0 && t->voice != 0) {
        Snd_SetVoice3D(&t->ship->x, t->voice, 8000);
    }
    h = t->ship;
    idx = h == D_80115ED8;
    cs = (CamSel *)(D_8005BDA8 + idx * 0x1C0);
    if (h->alive == 0 || D_80058E14[idx] != 0) {
        goto stop;
    }
    if (D_8011A164 != 0 && t->state != 2) {
        Tractor_ReleaseHeldObjectOfShip(h);
    }
    if (t->held != NULL) {
        pos[0] = t->held->x;
        pos[1] = t->held->y;
        pos[2] = t->held->z;
        h = t->held;
        if (h->alive == 0 || (h->flagsFC & 0x10)) {
            goto release;
        }
        if (h->flags100 & 0x4000) {
            Weapon_OnPickup(t->ship);
        release:
            Tractor_Release(obj, pos, t);
        }
    }
    Tractor_GetEmitterPos(t, cs, emit);
    switch (t->state) {
    case 0:
        if (D_80058DCC == idx) {
            if (++t->len >= t->maxLen) {
                t->state = 1;
            }
        }
        len = t->len * 2000;
        pos[0] = emit[0] + ((cs->m[0][2] * len) >> 12);
        pos[1] = emit[1] + ((cs->m[1][2] * len) >> 12);
        pos[2] = emit[2] + ((cs->m[2][2] * len) >> 12);
        if (D_80058DCC == idx) {
            if (!(D_80058C9C[0] & cs->button)) {
                Tractor_Release(obj, pos, t);
            } else {
                Tractor_FindTarget(t->ship, &t->held, t);
            }
        }
        break;
    case 1:
        if (D_80058DCC == idx) {
            if ((t->len -= 2) <= 0) {
            stop:
                Tractor_Stop(obj);
                return;
            }
        }
        len = t->len * 2000;
        pos[0] = emit[0] + ((cs->m[0][2] * len) >> 12);
        pos[1] = emit[1] + ((cs->m[1][2] * len) >> 12);
        pos[2] = emit[2] + ((cs->m[2][2] * len) >> 12);
        break;
    case 2:
        len = t->len * 2000;
        pos[0] = emit[0] + ((cs->m[0][2] * len) >> 12);
        pos[1] = emit[1] + ((cs->m[1][2] * len) >> 12);
        pos[2] = emit[2] + ((cs->m[2][2] * len) >> 12);
        if (D_80058DCC == idx) {
            if (!(D_80058C9C[0] & cs->button)) {
                Tractor_Release(obj, pos, t);
            } else {
                Tractor_FindTarget(t->ship, &t->held, t);
            }
        }
        break;
    case 3:
        Tractor_UpdateHeldObject(t, emit, pos);
        if (D_80058DCC == idx) {
            if (D_80058C9C[2] & cs->button) {
                t->state = 4;
                t->len = 0;
                t->maxLen = 30;
                v[0] = t->vx;
                v[1] = t->vy;
                v[2] = t->vz;
                t->jets = Fx_CreateAttachedSparkJets(t->ship, v, 0xBF30BF, 0x96, 10, 14);
            }
        }
        break;
    case 4:
        Tractor_UpdateHeldObject(t, emit, pos);
        if (D_80058DCC == idx) {
            if (t->len < t->maxLen) {
                t->len++;
            }
            if (!(D_80058C9C[0] & cs->button)) {
                d[0] = pos[0] - emit[0];
                d[1] = pos[1] - emit[1];
                d[2] = pos[2] - emit[2];
                len = t->len * 1500 / t->maxLen;
                Collision_StartKnockback(t->held, d, len, 0x1000);
                t->state = 2;
                t->held->knock = t->knock;
                MulMatrix0(cs->m, t->mat, t->held->mat);
                Tractor_Release(obj, pos, t);
            }
        }
        break;
    }
    Tractor_DrawBeam(t, emit, pos, 0x78, 0x1004);
}
