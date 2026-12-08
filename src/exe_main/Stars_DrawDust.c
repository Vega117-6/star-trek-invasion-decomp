#include "common.h"
/** Stars_DrawDust @ 0x8003B254 (SLUS_009.24) [confirmed]
 * Verified: space dust (velocity streaks). Skips if 0x80058E0C!=0 or 0x80066F12!=0. Computes the velocity vector
 * 0x80066ECC/D0/D4 = cam+8 - cam+0x18 (current minus previous position) plus camera velocity>>4 (zeroed if
 * camera mode 6 or 0x9A!=0), or from *(0x80056B88+0x14/0x1A/0x20) during loading (0x80058DF8!=0); length
 * (Math_ApproxDistance3) clamped to 0x168; brightness/length 0x80066EC8 = 0x80066F00 minus terms from velocity
 * and from 0x80066F02/0x80066F08 (minimum 0x20); the vector is rotated by the camera orientation (+0x5C.. or
 * *0x110/116/11C). Translation 0, camera 0x8005B400. If 0x80066F10==0 calls Fx_DrawSpaceDust (0x8001D82C) on the
 * 0x82 points at 0x80066AB8, with OT slot 0x80066EFC = OT+0x17B0 (OT+0x2440 if 0x80059044!=0); otherwise
 * Fx_DrawSpaceDustMoving (0x8001DB3C) with slot OT+0xBFC. The primitives of Fx_DrawSpaceDust are LINE_G2 (codes
 * 0x50/0x52, see its decompile; to be confirmed in its batch). Called from Stars_Draw and Game_Main.
 */

typedef struct MATRIX {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct DustState {
    s32 scale;     /* 0x00 */
    s32 vel[3];    /* 0x04 */
    s32 pad10;
    s32 move[3];   /* 0x14 */
    s32 pad20;
    s32 baseDepth; /* 0x24 */
    s32 pad28;
    s32 depth;     /* 0x2C */
    s32 pad30;
    s32 ot;        /* 0x34 */
    s16 baseScale; /* 0x38 */
    s16 speedScale;
    s16 pad3C[2];
    s16 camSpeed;  /* 0x40 */
    s16 posScale;
    s16 moveScale;
    s16 velScale;
    s16 moving;    /* 0x48 */
    s16 disabled;
} DustState;

typedef struct InnerObj {
    u8 pad[0x34];
    s32 v[3];
} InnerObj;

typedef struct CamObj {
    InnerObj *inner;
    u8 pad[0x10C];
    s16 rot[3][3]; /* 0x110 */
} CamObj;

typedef struct Camera {
    CamObj *obj;
    s32 pad4;
    s32 pos[3];  /* 0x08 */
    s32 pad14;
    s32 prev[3]; /* 0x18 */
    u8 pad24[0x36];
    s16 rot[3][3]; /* 0x5A */
    u8 pad6C[0xE];
    s16 prevRot[3][3]; /* 0x7A */
    u8 pad8C[0xC];
    s16 flags[2]; /* 0x98: modo, 0x9A: stato */
} Camera;

typedef struct StarCfg {
    u8 pad[0x10];
    s16 maxSpeed; /* 0x10 */
    u8 pad12[0x86];
    s16 noFlip;   /* 0x98 */
    u8 pad9A[0x32];
    s16 isStatic; /* 0xCC */
    u8 padCE[0x4E];
    s32 boost;    /* 0x11C */
    u8 pad120[0xA0];
} StarCfg;

typedef struct DustSrc {
    u8 pad[0x14];
    s16 rot[3][3];
} DustSrc;

extern void Fx_DrawSpaceDust(s32 *, s32 *, void *, DustState *);
extern void Fx_DrawSpaceDustMoving(s32 *, s32 *, void *, DustState *);
extern int abs(int);
extern s32 Math_ApproxDistance3(s32, s32, s32);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);
s32 D_80056AA0;
extern s32 D_80056B1C;
extern DustSrc *D_80056B88;
extern Camera *D_80058C98;
extern s32 D_80058DA4;
extern s32 D_80058DA8;
extern s32 D_80058DAC;
extern s32 D_80058DB4;
extern s16 D_80058DCA;
extern s16 D_80058DCC;
extern s16 D_80058DF8;
extern s16 D_80058E0C;
extern s16 D_80059044;
extern MATRIX D_8005B400;
extern StarCfg D_8005BDA8[];
extern u8 D_80066AB8[];
extern DustState D_80066EC8;

void Stars_DrawDust(void) {
    s32 pos[3];
    s32 delta[3];
    StarCfg *cfg;
    Camera *cam;
    InnerObj *inner;
    s32 dist;
    s32 drag;
    s32 m;
    s32 t;
    s32 q;
    s32 a;

    if (D_80058E0C != 0) {
        return;
    }
    if (D_80066EC8.disabled != 0) {
        return;
    }
    cfg = &D_8005BDA8[D_80058DCC];
    if (D_80058DF8 != 0) {
        D_80066EC8.vel[0] = (D_80056B88->rot[0][0] * 25) >> 9;
        D_80066EC8.vel[1] = (D_80056B88->rot[1][0] * 25) >> 9;
        D_80066EC8.vel[2] = (D_80056B88->rot[2][0] * 25) >> 9;
    } else if (D_80059044 != 0 && D_80056AA0 == 1) {
        D_80066EC8.vel[2] = 0;
        D_80066EC8.vel[1] = 0;
        D_80066EC8.vel[0] = 0;
    } else {
        cam = D_80058C98;
        delta[0] = cam->pos[0] - cam->prev[0];
        delta[1] = cam->pos[1] - cam->prev[1];
        delta[2] = cam->pos[2] - cam->prev[2];
        if (cam->flags[0] != 6 && cam->flags[1] == 0) {
            D_80066EC8.vel[0] = (cam->rot[0][1] - cam->prevRot[0][1]) >> 4;
            D_80066EC8.vel[1] = (cam->rot[1][1] - cam->prevRot[1][1]) >> 4;
            D_80066EC8.vel[2] = (cam->rot[2][1] - cam->prevRot[2][1]) >> 4;
        } else {
            D_80066EC8.vel[0] = 0;
            D_80066EC8.vel[1] = 0;
            D_80066EC8.vel[2] = 0;
        }
        D_80066EC8.vel[0] += delta[0];
        D_80066EC8.vel[1] += delta[1];
        D_80066EC8.vel[2] += delta[2];
    }

    dist = Math_ApproxDistance3(D_80066EC8.vel[0], D_80066EC8.vel[1], D_80066EC8.vel[2]);
    if (D_80059044 != 0) {
        if (dist < 6 && D_80066EC8.moving == 0) {
            return;
        }
    } else {
        if (dist > 360) {
            dist = 360;
        }
        if (cfg->noFlip == 0) {
            D_80066EC8.vel[0] = -D_80066EC8.vel[0];
            D_80066EC8.vel[1] = -D_80066EC8.vel[1];
            D_80066EC8.vel[2] = -D_80066EC8.vel[2];
        }
    }

    D_80066EC8.scale = D_80066EC8.baseScale;
    if (cfg->isStatic == 0) {
        if (dist >= 76) {
        dist -= 75;
        drag = ((cfg->boost == 0) ? D_80066EC8.speedScale * dist
                                  : (D_80066EC8.speedScale + 20) * dist) / 285;
        } else {
            drag = 0;
        }
    } else {
        drag = 0;
    }
    if (cfg->isStatic == 0) {
        m = 0;
        if (D_80058C98->obj != 0) {
            inner = D_80058C98->obj->inner;
            m = abs(inner->v[0]);
            t = abs(inner->v[1]);
            if (m < t) {
                m = t;
            }
            t = abs(inner->v[2]) >> 1;
            if (m < t) {
                m = t;
            }
            if (D_8005BDA8[D_80058DCC].maxSpeed < m) {
                m = D_8005BDA8[D_80058DCC].maxSpeed;
            }
        }
        q = (D_80066EC8.camSpeed * m) / D_8005BDA8[D_80058DCC].maxSpeed;
        if (drag < q) {
            D_80066EC8.scale -= q;
        } else {
            D_80066EC8.scale -= drag;
        }
        if (D_80059044 == 0 && D_80066EC8.scale < 32) {
            D_80066EC8.scale = 32;
        }
    } else {
        D_80066EC8.scale = 32;
    }

    if (D_80058C98->flags[0] == 6) {
        D_80066EC8.vel[0] >>= 2;
        D_80066EC8.vel[1] >>= 2;
        D_80066EC8.vel[2] >>= 2;
        D_80066EC8.scale >>= 1;
        D_80066EC8.depth = D_80066EC8.baseDepth - 25;
    } else if (cfg->isStatic == 0) {
        D_80066EC8.vel[0] = (D_80066EC8.vel[0] * 140) >> 8;
        D_80066EC8.vel[1] = (D_80066EC8.vel[1] * 140) >> 8;
        D_80066EC8.vel[2] = (D_80066EC8.vel[2] * 140) >> 8;
        D_80066EC8.scale = (D_80066EC8.scale * 160) >> 8;
        D_80066EC8.depth = D_80066EC8.baseDepth - 25;
    } else {
        D_80066EC8.scale = (D_80066EC8.scale * 230) >> 8;
        D_80066EC8.depth = D_80066EC8.baseDepth;
    }

    if (D_80066EC8.scale <= 0) {
        return;
    }
    if (D_80058DCA >= 2) {
        D_80066EC8.depth = 70;
    }
    cam = D_80058C98;
    if (*(s16 *)((u8 *)cam + 0x9A) == 0 && *(s16 *)((u8 *)cam + 0x98) == 1) {
        pos[0] = (cam->obj->rot[0][0] * D_80066EC8.posScale) >> 12;
        pos[1] = (cam->obj->rot[1][0] * D_80066EC8.posScale) >> 12;
        pos[2] = (cam->obj->rot[2][0] * D_80066EC8.posScale) >> 12;
    } else {
        pos[0] = (cam->rot[0][1] * D_80066EC8.posScale) >> 12;
        pos[1] = (cam->rot[1][1] * D_80066EC8.posScale) >> 12;
        pos[2] = (cam->rot[2][1] * D_80066EC8.posScale) >> 12;
    }
    if (D_80066EC8.moving != 0) {
        D_80066EC8.ot = D_80056B1C + 0xBFC;
    } else if (D_80059044 != 0) {
        D_80066EC8.ot = D_80056B1C + 0x2440;
    } else {
        D_80066EC8.ot = D_80056B1C + 0x17B0;
    }
    D_8005B400.t[0] = 0;
    D_8005B400.t[1] = 0;
    D_8005B400.t[2] = 0;
    SetRotMatrix(&D_8005B400);
    SetTransMatrix(&D_8005B400);
    if (D_80066EC8.moving != 0) {
        D_80066EC8.moving = 1;
        if (D_80058DB4 != 0) {
            D_80066EC8.move[0] = (D_80058DA4 * D_80066EC8.moveScale) >> 12;
            D_80066EC8.move[1] = (D_80058DA8 * D_80066EC8.moveScale) >> 12;
            D_80066EC8.move[2] = (D_80058DAC * D_80066EC8.moveScale) >> 12;
        } else {
            D_80066EC8.move[0] = (-D_80058C98->rot[0][0] * D_80066EC8.moveScale) >> 12;
            D_80066EC8.move[1] = (-D_80058C98->rot[1][0] * D_80066EC8.moveScale) >> 12;
            D_80066EC8.move[2] = (-D_80058C98->rot[2][0] * D_80066EC8.moveScale) >> 12;
        }
        D_80066EC8.vel[0] += (D_80058DA4 * D_80066EC8.velScale) >> 12;
        D_80066EC8.vel[1] += (D_80058DA8 * D_80066EC8.velScale) >> 12;
        D_80066EC8.vel[2] += (D_80058DAC * D_80066EC8.velScale) >> 12;
        Fx_DrawSpaceDustMoving(D_80058C98->pos, pos, D_80066AB8, &D_80066EC8);
        return;
    }
    Fx_DrawSpaceDust(D_80058C98->pos, pos, D_80066AB8, &D_80066EC8);
}
