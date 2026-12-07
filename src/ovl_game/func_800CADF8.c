/** Hud_DrawOtherPlayerMarker @ 0x800CADF8 (GAME.OVL) [confirmed]
 * With 80059042!=0: target param_1 or the other player's ship (80115ed4/80115ed8 for 80058dcc), relative vector
 * to 80058c98 scaled, RotTransPers with matrix 8005b400 and Hud_DrawSprite 800f1b60 of entry
 * 80056b68+0x1240/0x1250; callers Game_Main and Decoy_Draw.
 */
#include "common.h"

typedef struct Ship {
    u8 pad0[0x14];
    s32 x;
    s32 y;
    s32 z;
    u8 pad20[0x3C - 0x20];
    s32 hp;
    u8 pad40[0xFC - 0x40];
    u32 flags;
} Ship;

typedef struct Cam {
    u8 pad0[8];
    s32 x;
    s32 y;
    s32 z;
} Cam;

typedef struct HudSprite {
    u8 pad0[4];
    u16 w;
    u16 h;
} HudSprite;

extern s32 SetRotMatrix(s32 *m);
extern s32 SetTransMatrix(s32 *m);
extern s32 RotTransPers(s16 *v, u16 *xy, s32 *p, s32 *flag);
extern void Hud_DrawSprite(HudSprite *spr, s32 x, s32 y, s32 semi, s32 color, s32 layer);

extern s16 D_80059042;
extern s16 D_80058DCC;
extern u8 *D_80056B68;
extern Ship *D_80115ED8;
extern Ship *D_80115ED4;
extern Cam *D_80058C98;
extern s32 D_8005B414[];
extern s32 D_8005B418;
extern s32 D_8005B41C;

void Hud_DrawOtherPlayerMarker(Ship *ship) {
    u16 sxy[2];
    s32 d[3];
    s16 vec[3];
    s32 sp38;
    s32 sp3C;
    s32 *mat;
    s32 *t;
    HudSprite *spr;
    s32 shift;
    s32 m;
    s32 ax;
    s32 ay;
    s32 az;
    s32 depth;
    Cam *cam;

    if (D_80059042 == 0) {
        return;
    }
    if (D_80058DCC == 0) {
        spr = (HudSprite *)(D_80056B68 + 0x1250);
        if (ship != 0) {
            goto body;
        }
        ship = D_80115ED8;
    } else {
        spr = (HudSprite *)(D_80056B68 + 0x1240);
        if (ship != 0) {
            goto body;
        }
        ship = D_80115ED4;
    }
    if (ship->hp <= 0) {
        return;
    }
body:
    if (ship->flags & 0x10) {
        return;
    }
    shift = 0;
    cam = D_80058C98;
    ax = ship->x - cam->x;
    d[0] = ax;
    ay = ship->y - cam->y;
    d[1] = ay;
    az = ship->z - cam->z;
    m = (__builtin_abs(ax) | __builtin_abs(ay) | __builtin_abs(az)) >> 14;
    d[2] = az;
    while (m != 0) {
        m >>= 1;
        shift++;
    }
    t = D_8005B414;
    mat = t - 5;
    t[0] = 0;
    D_8005B418 = 0;
    D_8005B41C = 0;
    vec[0] = d[0] >> shift;
    vec[1] = d[1] >> shift;
    vec[2] = d[2] >> shift;
    SetRotMatrix(mat);
    SetTransMatrix(mat);
    depth = RotTransPers(vec, sxy, &sp38, &sp3C);
    depth <<= shift + 2;
    if (depth > 0 && (sp38 & 0xFFFF0000) == 0) {
        do {
            s32 x;
            s32 z;
            z = sxy[0];
            x = spr->w;
            z -= 8;
            ship = (Ship *)(z - x);
            sxy[0] = (s32)ship;
            x = sxy[1] - 0x14;
            x -= (s16)spr->h >> 1;
            sxy[1] = x;
        } while (0);
        depth = 0x14;
        Hud_DrawSprite(spr, (s16)sxy[0], (s16)sxy[1], 0, 0x808080, depth);
    }
}
