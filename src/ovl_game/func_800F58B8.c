/** Reticle_DrawCrosshair @ 0x800F58B8 (GAME.OVL) [confirmed]
 * Draws the reticle sprite (0x80056B68+0x11C0) with color faded blue(100,100,250)/red(255,0,0) via
 * Hud_StepColorFade if Reticle_IsTargetInRange, then the state machine +0x64 (0 free, 1 closing, 2 locked, 3/4
 * returning) with 3 calls to Reticle_DrawLockTriangle at +0x74, +0x58E, +0xA71.
 */
#include "common.h"

#define ABS(x) ((x) < 0 ? -(x) : (x))
typedef struct Pt { s16 x; s16 y; } Pt;

typedef struct Reticle {
    u8 pad00[0x18];
    s32 target;
    u8 pad1C[0x3A - 0x1C];
    u8 fadeVal;
    u8 fadeDir;
    u8 pad3C[0x50 - 0x3C];
    s32 altFlag;
    u8 pad54[0x64 - 0x54];
    u8 state;
    u8 size;
    u8 timer;
    s8 flag67;
    u8 pad68[0x74 - 0x68];
    s32 angle;
    s16 baseAngle;
    u8 pad7A[2];
    Pt cur;
    Pt dst;
    u8 pad84[4];
    u8 f88;
    u8 pad89[0xB4 - 0x89];
    s32 rectVal;
    s32 colR;
    s32 colG;
    s32 colB;
    s32 range;
} Reticle;

typedef struct Weapon { s32 range; u8 pad[0x1BC]; } Weapon;
typedef struct Sprite { u8 pad[4]; s16 w; u16 h; } Sprite;

extern s32 g_FrameCounter;
extern s32 D_80056B68;
extern void *g_CurrentCamera;
extern s16 D_80058DCC;
extern Weapon D_8005BDA8[];
extern s16 D_8005C368[];
extern s16 D_8005C36C[];
extern s16 g_TurretMode;
extern void *D_8011E7E0;

s32 Reticle_IsTargetInRange(void *, void *);
void Reticle_ReturnLockMarkers(void *, void *);
void Reticle_DrawLockTriangle(void *, void *, s32, s32, s32, s32);
void Hud_DrawRect(s32, s32, s32, s32, s32, s32);
void Hud_DrawSprite(void *, s32, s32, s32, s32, s32);
void Hud_StepColorFade(void *, void *, void *, void *, s32, s32, s32, s32, s32, s32);
void Hud_StepValueFade(void *, void *, s32, s32);

void Reticle_DrawCrosshair(Reticle *r, Pt *p) {
    s16 sv[2];
    s16 x, y;
    Sprite *spr;
    s32 col;
    s32 range;
    s32 size;
    s32 adv;
    s32 d;
    s32 a, b, t;
    u8 sz;
    Pt *src;
    u8 st;
    s32 st2;

    range = 0;
    if (g_TurretMode == 0) {
        s32 *cam = (s32 *)g_CurrentCamera;
        spr = (Sprite *)(D_80056B68 + 0x11C0);
        if (((s16 *)cam)[0x98 / 2] != 0) {
            s32 *obj = (s32 *)cam[1];
            range = 0x7E;
            if (obj[0x104 / 4] & 0x10000) {
                range = 0x10A;
            } else {
                s32 a = ((s32 *)obj[0])[0x2C / 4];
                if (a > 0) {
                    s32 m = D_8005BDA8[D_80058DCC].range;
                    if (m < a) {
                        a = m;
                    }
                    range = (a * 140 / m) + 0x7E;
                }
            }
        }
        r->range = range;
        if ((r->target != 0 && Reticle_IsTargetInRange(&D_8005BDA8[D_80058DCC], r) != 0)
            || (((s32 *)((s32 *)g_CurrentCamera)[1])[0x104 / 4] & 0x10000)) {
            if (r->colR != 0xFF) {
                r->fadeDir = 0;
                Hud_StepColorFade(&r->fadeDir, &r->colR, &r->colG, &r->colB, 0x64, 0x64, 0xFA, 0xFF, 0, 0);
            }
            Hud_StepValueFade(&r->fadeVal, &r->rectVal, 0, 0xCC);
            Hud_DrawRect(r->rectVal, p->x - 1, p->y - 1, 2, 2, 1);
        } else if (r->colR != 0x64) {
            r->fadeDir = 1;
            Hud_StepColorFade(&r->fadeDir, &r->colR, &r->colG, &r->colB, 0x64, 0x64, 0xFA, 0xFF, 0, 0);
        }
        col = (r->colB << 16) | (r->colG << 8) | r->colR;
        Hud_DrawSprite(spr, p->x - spr->w * 2, p->y - ((s32)(spr->h << 16) >> 17), 1, col, range);
    }
    st = r->state;
    src = p;
    if (st != 0) {
        p = &r->cur;
        if (st < 3) {
            if (g_FrameCounter & 1) {
                col = 0x55;
                if (r->altFlag != 0) {
                    col = 0xAAAA;
                }
            } else {
                col = 0x88;
                if (r->altFlag != 0) {
                    col = 0x55;
                }
            }
        } else {
            col = 0x201010;
        }
    } else {
        col = 0x201010;
        src = 0;
    }
    D_8011E7E0 = &r->f88;
    if (r->timer >= 2) {
        r->timer = r->timer - 1;
    }
    size = r->size;
    if (size >= 0xE) {
        size = ((size - 0xD) >> 2) + 0xD;
    }
    Reticle_DrawLockTriangle(r, p, size, r->angle, col, range);
    Reticle_DrawLockTriangle(r, p, size, r->angle + 0x58E, col, range);
    Reticle_DrawLockTriangle(r, p, size, r->angle + 0xA71, col, range);
    if (r->state != 0) {
        if (r->state == 2 && r->target != 0) {
            r->cur = r->dst;
        }
        st2 = r->state;
        r->timer = 0;
        adv = (r->size - 8) * 2;
        r->angle = r->angle + adv;
        switch (st2) {
        case 1:
            if (r->size == 0xD) {
                r->cur = *src;
            }
            sv[0] = ((r->dst.x - r->cur.x) * (r->size - 0xD)) / 67;
            sv[1] = ((r->dst.y - r->cur.y) * (r->size - 0xD)) / 67;
            while (__builtin_abs(sv[0]) >= (D_8005C368[0] >> 4)) {
                sv[0] >>= 1;
            }
            y = sv[1];
            while (__builtin_abs(y) >= (D_8005C36C[0] >> 4)) {
                sv[1] = y >> 1;
                y = sv[1];
            }
            r->cur.x += sv[0];
            r->cur.y += sv[1];
            r->size += 4;
            if (r->size >= 0x50) {
                r->baseAngle = r->angle & 0xFFF;
                r->state++;
                return;
            }
            break;
        case 2:
            if (r->target == 0) {
                r->flag67 = 0;
                r->state = r->state + 1;
                return;
            }
            break;
        case 3:
            Reticle_ReturnLockMarkers(r, src);
            d = (r->angle & 0xFFF) - r->baseAngle;
            if (d < 0) {
                d = -d;
            }
            if (adv >= d) {
                r->state = r->state + 1;
                return;
            }
            break;
        case 4:
            Reticle_ReturnLockMarkers(r, src);
            r->size = r->size - 4;
            if (r->size < 0xE) {
                r->size = 0xD;
                r->state = 0;
                r->angle = 0;
                r->timer = 3;
            }
            break;
        }
    }
}
