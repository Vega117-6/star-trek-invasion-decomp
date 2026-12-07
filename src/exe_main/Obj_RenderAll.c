/** Obj_RenderAll @ 0x8003138C (SLUS_009.24) [confirmed]
 * For each live object with draw +0x40: sets SetLightMatrix 0x8005B450 and Light_SetColor (global fade
 * 0x8005B6F8..), SetBackColor from ext+0xC0, calls +0x40 (or Obj_RenderWithWobble if +0xD<0), then damps impulse
 * +0x2C..+0x34 (v-=v>>4, zero if |v|<16) adding v>>8 to pos; finally Obj_FlushPendingFrees.
 */
#include "common.h"

typedef struct Model {
    u8 pad0[0xC0];
    s16 hasBack;
    s16 backR;
    s16 backG;
    s16 backB;
} Model;

typedef struct Obj {
    struct Model *model;
    u8 pad4[8];
    s8 active;
    s8 state;
    u8 padE[6];
    s32 x;
    s32 y;
    s32 z;
    u8 pad20[0xC];
    s32 vx;
    s32 vy;
    s32 vz;
    u8 pad38[8];
    void (*draw)(struct Obj *);
    u8 pad44[0xFC - 0x44];
    s32 flags;
    s32 flags2;
    u8 pad104[0x130 - 0x104];
    struct Obj *next;
    u8 pad134[0x160 - 0x134];
    s16 type;
} Obj;

u8 D_80056B48;
extern s16 D_8005B45C[];
extern s16 D_8005B45E;
extern s16 D_8005B460;
extern s16 D_8005B6F8[];
extern s16 D_8005B6FA;
extern s16 D_8005B6FC;
extern s16 D_8005B6FE[];
extern s16 D_8005B700[];
extern u16 D_8005B702;
extern u16 D_8005B704;
extern u16 D_8005B706;
extern s16 D_8005C484;
extern s16 D_8005C486;
extern s16 D_8005C488;
extern u8 D_8005C9C0[];
extern Obj *D_80065F4C;

void Light_SetColor(s32 a, s32 r, s32 g, s32 b);
void Math_NormalizeVector(s32 *a, s32 *b);
void Obj_FlushPendingFrees(void);
void Obj_RenderWithWobble(Obj *o);
void SetBackColor(s16 r, s16 g, s16 b);
void SetLightMatrix(void *m);
int abs(int);

void Obj_RenderAll(void) {
    s32 vec[3];
    s32 *p;
    Obj *o;
    Model *m;
    s32 a1, a2, a3;
    s32 v;
    s16 t;

    o = D_80065F4C;
    if (D_8005B6F8[0] != 0) {
        if (D_8005B6FC != 0) {
            t = D_8005B6FC - D_8005B702;
            D_8005B6FC = t;
            if (t <= 0) D_8005B6FC = 0;
        }
        if (D_8005B6FE[0] != 0) {
            t = D_8005B6FE[0] - D_8005B704;
            D_8005B6FE[0] = t;
            if (t <= 0) D_8005B6FE[0] = 0;
        }
        if (D_8005B700[0] != 0) {
            t = D_8005B700[0] - D_8005B706;
            D_8005B700[0] = t;
            if (t <= 0) D_8005B700[0] = 0;
        }
        if (*(s32 *)&D_8005B6FC == 0 && D_8005B700[0] == 0) {
            D_8005B6F8[0] = 0;
        } else {
            Light_SetColor(2, D_8005B6FC, D_8005B6FE[0], D_8005B700[0]);
        }
    }
    D_80056B48 = 0;
    for (; o != 0; o = o->next) {
        if (o->active == 0 || o->draw == 0) continue;
        if (D_8005B6F8[0] != 0) {
          p = vec;
          if (*(s16 *)(D_8005C9C0 + o->type * 0x64) != 0) {
            vec[0] = o->x - ((s32 *)D_8005B6F8)[-4];
            vec[1] = o->y - ((s32 *)D_8005B6F8)[-3];
            vec[2] = o->z - ((s32 *)D_8005B6F8)[-2];
            Math_NormalizeVector(p, p);
            D_8005B45C[0] = vec[0];
            D_8005B45E = vec[1];
            D_8005B460 = vec[2];
            SetLightMatrix((u8 *)D_8005B45C - 0xC);
            if (o->state >= 7) {
                Light_SetColor(2, 0, 0, 0);
            } else {
                Light_SetColor(2, D_8005B6F8[2], D_8005B6F8[3], D_8005B6F8[4]);
            }
          }
        }
        m = o->model;
        if (m != 0) {
            if (m->hasBack != 0) {
                SetBackColor(m->backR, m->backG, m->backB);
            }
            if (o->model != 0 && (o->flags & 4)) {
                if (*(s32 *)((u8 *)o->model + 0x2C) != 0 && *(u16 *)((u8 *)o->model + 0xDA) == 0 && !(o->flags & 0x800) && !(o->flags2 & 8)) {
                    D_80056B48++;
                }
                if (o->state < 0 && !(o->flags2 & 1)) {
                    Obj_RenderWithWobble(o);
                    goto after;
                }
            }
        }
        o->draw(o);
after:
        if (o->model != 0 && o->model->hasBack != 0) {
            SetBackColor(D_8005C484, D_8005C486, D_8005C488);
        }
        if (o->vx != 0 || o->vy != 0 || o->vz != 0) {
            o->vx -= o->vx >> 4;
            if (abs(o->vx) < 0x10) o->vx = 0;
            o->vy -= o->vy >> 4;
            if (abs(o->vy) < 0x10) o->vy = 0;
            o->vz -= o->vz >> 4;
            if (abs(o->vz) < 0x10) o->vz = 0;
            o->x = o->x + (o->vx >> 8);
            o->y = o->y + (o->vy >> 8);
            o->z = o->z + (o->vz >> 8);
        }
    }
    if (D_8005B6F8[0] != 0) {
        Light_SetColor(2, 0, 0, 0);
        if (D_8005B6FA != 0) {
            D_8005B6FA--;
        } else {
            if (D_8005B6FC != 0) {
                t = D_8005B6FC - D_8005B702;
                D_8005B6FC = t;
                if (t <= 0) D_8005B6FC = 0;
            }
            if (D_8005B6FE[0] != 0) {
                t = D_8005B6FE[0] - D_8005B704;
                D_8005B6FE[0] = t;
                if (t <= 0) D_8005B6FE[0] = 0;
            }
            if (D_8005B700[0] != 0) {
                t = D_8005B700[0] - D_8005B706;
                D_8005B700[0] = t;
                if (t <= 0) D_8005B700[0] = 0;
            }
            if (*(s32 *)&D_8005B6FC == 0 && D_8005B700[0] == 0) {
                D_8005B6F8[0] = 0;
            }
        }
    }
    Obj_FlushPendingFrees();
}
