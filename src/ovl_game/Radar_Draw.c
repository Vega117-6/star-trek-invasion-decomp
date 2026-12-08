#include "common.h"
/** Radar_Draw @ 0x800A5288 (GAME.OVL) [confirmed]
 * Called by Hud_Draw 800ef6c8: iterates Obj_GetListHead(1), vector relative to the viewport 80058c98
 * (+8/+0xc/+0x10)>>10 rotated by 8005b400, ellipse x*0x26>>8 and z*0xb>>8, colour +0x140/faction/target
 * 0x5050ff, Gfx_AddLineG2 per point and stick.
 */

typedef struct Ship { u8 pad00[0x2D]; u8 kind; u8 pad2E[0x44 - 0x2E]; } Ship;

typedef struct ObjData { u8 pad00[0xC8]; s16 shipType; } ObjData;

typedef struct Obj {
    ObjData *data;
    u8 pad04[0x14 - 4];
    s32 x;
    s32 y;
    s32 z;
    u8 pad20[0xD0 - 0x20];
    struct Obj *owner;
    u8 padD4[4];
    struct Obj *owner2;
    u8 padDC[0xFC - 0xDC];
    s32 flags;
    s32 flags100;
    s32 flags104;
    u8 pad108[0x130 - 0x108];
    struct Obj *next;
    u8 pad134[0x140 - 0x134];
    s32 color;
    u8 pad144[0x167 - 0x144];
    u8 sizeKind;
    u8 pad168[2];
    u8 type;
} Obj;

typedef struct Player { u8 pad00[0x18]; Obj *target; u8 pad1C[0xC8 - 0x1C]; } Player;

typedef struct Cam {
    u8 pad00[4];
    Obj *obj;
    s32 x;
    s32 y;
    s32 z;
    u8 pad14[0x98 - 0x14];
    s16 mode;
} Cam;

extern s32 g_FrameCounter;
extern Cam *g_CurrentCamera;
extern s16 D_80058DCC;
extern s32 D_8005B400;
extern Ship *g_ShipTypes;
extern s32 D_8011D5A0;
extern s32 D_8011D5A4;
extern s16 D_8011D5C0;
extern s16 D_8011D5C2;
extern Player D_8011E650[];

void ApplyMatrixLV(void *, s32 *, s32 *);
void Gfx_AddLineG2(s32, s32, s32, s32, s32, s32);
s32 Gfx_ScaleColor(s32, s32);
void Hud_AdjustIconOffset(void *, s32 *, s32 *);
s32 Math_ApproxDistance3(s32, s32, s32);
void Math_NormalizeVector(s32 *, s32 *);
Obj *Obj_GetListHead(s32);

void Radar_Draw(void) {
    s32 v[3];
    s16 pos[2];
    s32 ic[3];
    Ship *ship;
    Player *pl;
    Obj *o;
    s32 colA;
    s32 colB;
    s32 colC;
    s32 ly;
    s32 dist;
    s32 sh;
    s32 a;
    s32 b;
    s32 c;
    s32 show;
    s32 lineLen;
    s32 lineExt;
    s32 flag;
    u8 k;
    s32 rx;
    s32 idx;
    ObjData *dt;

    idx = (s32)g_CurrentCamera->obj->data;
    idx = ((ObjData *)idx)->shipType;
    rx = D_8011D5C0;
    ic[0] = D_8011D5A0 + rx;
    ic[1] = D_8011D5A4 + D_8011D5C2 + 0xA;
    ship = &g_ShipTypes[idx];
    colC = 0x5050FF;
    k = ship->kind;
    colA = 0xC8;
    colB = 0xC800;
    if (k == 5) {
        goto swap;
    }
    if (k == 2) {
swap:
        colB = 0xC8;
        colA = 0xC800;
    }
    rx = (s32)&ic[1];
    Hud_AdjustIconOffset(ship, &ic[0], (s32 *)rx);
    pl = &D_8011E650[D_80058DCC];
    for (o = Obj_GetListHead(1); o != 0; o = o->next) {
        if ((o->flags & 0x8010) != 0x8000) continue;
        if (D_80058DCC == 0 && (o->flags104 & 0x10000000)) continue;
        if (D_80058DCC == 1 && (o->flags104 & 0x20000000)) continue;
        show = 1;
        if ((o->flags & 0x40000000) || o->flags104 < 0) {
            if (g_FrameCounter & 8) {
                show = 0;
                sh = 0;
            }
        }
        if (o->flags100 & 0x8000) {
            if (o->owner == g_CurrentCamera->obj) {
                show = 0;
                sh = 0;
            }
        }
        if (o->type == 4) {
            if (o->owner2 != g_CurrentCamera->obj) {
                show = 0;
                sh = 0;
            }
        }
        if (show == 0) continue;
        v[0] = (o->x - g_CurrentCamera->x) >> 10;
        v[1] = (o->y - g_CurrentCamera->y) >> 10;
        v[2] = (o->z - g_CurrentCamera->z) >> 10;
        ApplyMatrixLV(&D_8005B400, v, v);
        dist = Math_ApproxDistance3(v[0], v[1], v[2]);
        ly = v[1];
        if (dist > 0x100 || (o->flags100 & 0x800000)) {
            a = __builtin_abs(v[0]) | __builtin_abs(ly) | __builtin_abs(v[2]);
            a >>= 14;
            sh = 0;
            while (a != 0) {
                a >>= 1;
                sh++;
            }
            v[0] = v[0] >> sh;
            v[1] = v[1] >> sh;
            v[2] = v[2] >> sh;
            Math_NormalizeVector(v, v);
            v[0] = v[0] >> 4;
            v[2] = v[2] >> 4;
        }
        if (o->flags100 & 0x800000) {
            v[0] = v[0] << 4;
            v[2] = v[2] << 4;
            v[0] = (v[0] * 38) >> 12;
            v[2] = (v[2] * 11) >> 12;
        } else {
            v[0] = (v[0] * 38) >> 8;
            v[2] = (v[2] * 11) >> 8;
        }
        pos[0] = v[0] + ic[0];
        pos[1] = -v[2] + ic[1] - 7;
        v[1] = (((ly << 8) / dist) * 10) >> 8;
        if (o->sizeKind == 0) {
            lineLen = 2;
            lineExt = 0;
        } else if (o->sizeKind == 1) {
            lineLen = 0;
            lineExt = 0;
        } else {
            lineLen = 4;
            lineExt = 1;
        }
        if (g_CurrentCamera->mode == 1) {
            v[1] += 2;
        }
        if (o->color != 0) {
            ic[2] = o->color;
            flag = 0;
        } else if (o->flags & 0x20000000) {
            ic[2] = 0xB4B4B4;
            flag = 0;
        } else if (o->flags & 0x4000) {
            if (o == pl->target) {
                ic[2] = colC;
            } else {
                ic[2] = colA;
            }
            flag = 0;
        } else {
            ic[2] = colB;
            flag = 1;
        }
        if (v[1] >= 0) {
            ic[2] = Gfx_ScaleColor(ic[2], 0x800);
        }
        Gfx_AddLineG2(pos[0] - 1, pos[1] + v[1], pos[0] + lineLen, pos[1] + v[1], ic[2], flag);
        if (lineExt != 0) {
            Gfx_AddLineG2(pos[0] - 1, pos[1] + v[1] + lineExt, pos[0] + lineLen, pos[1] + v[1] + lineExt, ic[2], flag);
        }
        Gfx_AddLineG2(pos[0], pos[1], pos[0], pos[1] + v[1], ic[2], flag);
    }
}
