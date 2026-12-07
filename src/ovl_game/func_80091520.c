/** Fx_DrawShipSquash @ 0x80091520 (GAME.OVL) [confirmed]
 * Verified: clone copying matrix/position from ship +0xD0 (destroys itself if +0xC==0), tint Color_StepFade
 * (+0x78) into DAT_80056964 and flags DAT_80056974/78; state 0 scales the X column of the matrix
 * (+0x10C/112/118) with Math_ApproachClamped, state 1 scales the Y column (+0x10E/114/11A), state 2 tint only
 * (+0x74 counter up/down until +0x70=15); mode 1 = appear (X from 0 to 1, Y from 5 to 1, then tint fading; at
 * end restores the ship's Obj_DrawModel draw, removes flag 0x10 and destroys the clone); other mode = tint, Y
 * squash to 0x500, then X to 0 and destroys the clone (ship stays undrawn). Draws with Obj_DrawModel. Names of
 * the modes and the meaning of 'squash' are hypotheses.
 */
#include "common.h"

typedef struct Squash {
    s32 state;      /* 0x54 */
    s32 mode;       /* 0x58 */
    s32 target;     /* 0x5C */
    s32 speed;      /* 0x60 */
    s32 scaleX;     /* 0x64 */
    s32 scaleY;     /* 0x68 */
    s32 pad6C;      /* 0x6C */
    s32 time;       /* 0x70 */
    s32 counter;    /* 0x74 */
    s32 r;          /* 0x78 */
    s32 g;          /* 0x7C */
    s32 b;          /* 0x80 */
} Squash;

typedef struct Obj {
    u8 pad0[0xC];
    s8 active;                      /* 0x0C */
    u8 padD[0x14 - 0xD];
    s32 pos[3];                     /* 0x14 */
    u8 pad20[0x40 - 0x20];
    void (*draw)(struct Obj *);     /* 0x40 */
    u8 pad44[0x4C - 0x44];
    void (*update)(struct Obj *);   /* 0x4C */
    u8 pad50[0x54 - 0x50];
    Squash sq;                      /* 0x54 */
    u8 pad84[0xD0 - 0x84];
    struct Obj *parent;             /* 0xD0 */
    u8 padD4[0xFC - 0xD4];
    s32 flags;                      /* 0xFC */
    u8 pad100[0x10C - 0x100];
    s16 m[3][3];                    /* 0x10C */
} Obj;

void Math_CopyMatrixRot(void *src, void *dst);
s32 Math_ApproachClamped(s32 cur, s32 target, s32 speed);
void Color_StepFade(void *color);
void Obj_DrawModel(Obj *obj);

extern s16 D_80058DCC[];
extern s32 D_80056978;
extern s32 D_80056974;
extern s32 D_80056964;

void Fx_DrawShipSquash(Obj *obj) {
    s32 saved[8];
    Obj *parent;
    Squash *sq;
    s32 r;
    s32 g;
    s32 b;

    parent = obj->parent;
    if (parent->active == 0) {
        obj->update(obj);
        return;
    }
    Math_CopyMatrixRot(parent->m, obj->m);
    obj->pos[0] = parent->pos[0];
    obj->pos[1] = parent->pos[1];
    obj->pos[2] = parent->pos[2];
    sq = &obj->sq;
    if (D_80058DCC[0] == 0) {
        Color_StepFade(&obj->sq.r);
    }
    switch (obj->sq.state) {
    case 0:
        obj->sq.scaleX = Math_ApproachClamped(obj->sq.scaleX, obj->sq.target, obj->sq.speed);
        Math_CopyMatrixRot(obj->m, saved);
        obj->m[0][0] = (obj->m[0][0] * (obj->sq.scaleX >> 8)) >> 8;
        obj->m[1][0] = (obj->m[1][0] * (obj->sq.scaleX >> 8)) >> 8;
        obj->m[2][0] = (obj->m[2][0] * (obj->sq.scaleX >> 8)) >> 8;
        obj->m[0][1] = (obj->m[0][1] * (obj->sq.scaleY >> 8)) >> 8;
        obj->m[1][1] = (obj->m[1][1] * (obj->sq.scaleY >> 8)) >> 8;
        obj->m[2][1] = (obj->m[2][1] * (obj->sq.scaleY >> 8)) >> 8;
        D_80056978 = 1;
        D_80056974 = 1;
        D_80056964 = (obj->sq.r >> 8) + ((obj->sq.g >> 8) << 8) + ((obj->sq.b >> 8) << 16);
        Obj_DrawModel(obj);
        D_80056974 = 0;
        D_80056964 = 0;
        Math_CopyMatrixRot(saved, obj->m);
        if (obj->sq.scaleX == obj->sq.target) {
            if (obj->sq.mode == 1) {
                obj->sq.target = 0x10000;
                obj->sq.state = 1;
                obj->sq.speed = 0x7D0;
            } else {
                obj->update(obj);
            }
        }
        break;
    case 1:
        obj->sq.scaleY = Math_ApproachClamped(obj->sq.scaleY, obj->sq.target, obj->sq.speed);
        Math_CopyMatrixRot(obj->m, saved);
        obj->m[0][1] = (obj->m[0][1] * (obj->sq.scaleY >> 8)) >> 8;
        obj->m[1][1] = (obj->m[1][1] * (obj->sq.scaleY >> 8)) >> 8;
        obj->m[2][1] = (obj->m[2][1] * (obj->sq.scaleY >> 8)) >> 8;
        D_80056978 = 1;
        D_80056974 = 1;
        D_80056964 = (obj->sq.r >> 8) + ((obj->sq.g >> 8) << 8) + ((obj->sq.b >> 8) << 16);
        Obj_DrawModel(obj);
        D_80056974 = 0;
        D_80056964 = 0;
        Math_CopyMatrixRot(saved, obj->m);
        if (obj->sq.scaleY == obj->sq.target) {
            if (obj->sq.mode == 1) {
                obj->sq.state = 2;
                obj->sq.counter = obj->sq.time;
            } else {
                obj->sq.scaleX = 0x10000;
                obj->sq.state = 0;
                obj->sq.target = 0;
                obj->sq.speed = 0x1770;
            }
        }
        break;
    case 2:
        if (D_80058DCC[0] == 0) {
            if (obj->sq.mode == 1) {
                obj->sq.counter--;
            } else {
                obj->sq.counter++;
            }
        }
        r = ((sq->r >> 8) * sq->counter) / sq->time;
        g = ((sq->g >> 8) * sq->counter) / sq->time;
        b = ((sq->b >> 8) * sq->counter) / sq->time;
        D_80056974 = 1;
        D_80056978 = 0;
        D_80056964 = r + (g << 8) + (b << 16);
        Obj_DrawModel(obj);
        D_80056974 = 0;
        D_80056964 = 0;
        if (sq->counter <= 0) {
            parent->draw = Obj_DrawModel;
            if (parent->flags & 0x10) {
                parent->flags ^= 0x10;
            }
            obj->update(obj);
        } else if (sq->counter >= sq->time) {
            sq->target = 0x500;
            sq->speed = 0x7D0;
            sq->state = 1;
            sq->scaleY = 0x10000;
        }
        break;
    }
}
