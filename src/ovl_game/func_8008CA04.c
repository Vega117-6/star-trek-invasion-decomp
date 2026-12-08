#include "common.h"
/** Tractor_DrawShipLink @ 0x8008CA04 (GAME.OVL) [confirmed]
 * +0x40 callback: start point on the source (Ship_TransformHullPoint if +0xfc&0x100), end point interpolated by
 * +0xd0/+0xd2 toward +0x88..0x90, then Tractor_DrawBeamStrip with tint if +0xbc.
 */

typedef struct ShipDef {
    u8 pad0[0xBA];
    s16 fieldBA;
    s16 fieldBC;
} ShipDef;

typedef struct Ship {
    ShipDef *def;
    u8 pad4[0x9];
    s8 fieldD;
    u8 padE[0x6];
    s32 x;
    s32 y;
    s32 z;
    u8 pad20[0xDC];
    u32 flags;
    u8 pad100[0x60];
    s16 type;
} Ship;

typedef struct Link {
    Ship *ship;
    u8 pad4[0x30];
    s32 tx;
    s32 ty;
    s32 tz;
    u8 pad40[0x34];
    u16 val74;
    u16 val76;
    u8 pad78[4];
    s16 step;
    s16 steps;
} Link;

void Ship_TransformHullPoint(s32 *out, Ship *ship);
void Tractor_DrawBeamStrip(s32 *a, s32 *b, Link *link, s32 flag);
extern s32 D_8005C9B8[];
extern u16 D_8011D748;
extern u16 D_8011D74A[];
extern s32 D_8011D74C;
extern s32 D_8011D750;
extern Ship *D_8011D754;

void Tractor_DrawShipLink(u8 *arg0) {
    s32 p[3];
    s32 q[3];
    s32 d[3];
    Link *link;
    s32 flag;
    s32 v;
    Ship *ship;

    link = (Link *)(arg0 + 0x54);
    ship = link->ship;
    flag = 1;
    if (ship->def != 0 && ship->def->fieldBA != 0) {
        flag = ship->def->fieldBC != 0;
    }
    if (link->ship->flags & 0x100) {
        D_8011D74A[0] = link->val74;
        D_8011D754 = ship;
        D_8011D748 = link->val76;
        v = ship->fieldD;
        if (v < 0) {
            D_8011D74C = -v;
        } else {
            D_8011D74C = v;
        }
        D_8011D750 = D_8005C9B8[ship->type * 0x19];
        Ship_TransformHullPoint(p, ship);
        p[0] += link->ship->x;
        p[1] += link->ship->y;
        p[2] += link->ship->z;
    } else {
        p[0] = link->ship->x;
        p[1] = link->ship->y;
        p[2] = link->ship->z;
    }
    if (link->step == link->steps) {
        q[0] = link->tx;
        q[1] = link->ty;
        q[2] = link->tz;
    } else {
        d[0] = ((link->tx - p[0]) << 4) / link->steps;
        d[1] = ((link->ty - p[1]) << 4) / link->steps;
        d[2] = ((link->tz - p[2]) << 4) / link->steps;
        q[0] = p[0] + ((d[0] * link->step) >> 4);
        q[1] = p[1] + ((d[1] * link->step) >> 4);
        q[2] = p[2] + ((d[2] * link->step) >> 4);
    }
    Tractor_DrawBeamStrip(p, q, link, flag);
}
