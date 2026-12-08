#include "common.h"
/** Proj_GetNearestIncoming @ 0x80075748 (GAME.OVL) [confirmed]
 * Read: for player param_1 discards projectiles with live byte +0 at zero (swap with last) and returns the
 * minimum Math_ApproxDistance3<<6 | 1, 0 if the list is empty; caller Game_Main.
 */

typedef struct Target {
    u8 alive;
    u8 pad[0x2B];
    s32 pos[3];
} Target;

typedef struct Ship {
    u8 pad[0x14];
    s32 pos[3];
} Ship;

typedef struct ShipSlot {
    Ship *ship;
    u8 pad[0xAC];
} ShipSlot;

extern s32 Math_ApproxDistance3(s32, s32, s32);
extern ShipSlot D_8005B53C[];
extern s32 D_8011A4D8[];
extern u8 D_8011A4E0[];

#define LIST(off) (*(Target **)(D_8011A4E0 + (off)))

s32 Proj_GetNearestIncoming(s32 idx) {
    Ship *ship;
    s32 *count;
    s32 best;
    s32 d[3];
    s32 dist;
    s16 i;
    s16 n;
    Target *t;
    s32 e;
    s32 off;
    s32 *base;
    s32 off2;
    s32 *cnt2;

    ship = D_8005B53C[idx].ship;
    base = D_8011A4D8;
    off = idx * 4;
    count = (s32 *)((u8 *)base + off);
    if (*count != 0) {
    d[0] = (LIST(off)->pos[0] - ship->pos[0]) >> 6;
    d[1] = (LIST(off)->pos[1] - ship->pos[1]) >> 6;
    d[2] = (LIST(off)->pos[2] - ship->pos[2]) >> 6;
    best = Math_ApproxDistance3(d[0], d[1], d[2]) << 6;
    n = *count;
    i = 0;
    if (i < n) {
    off2 = off;
    cnt2 = count;
    do {
        e = off2 + i * 8;
        t = LIST(e);
        if (t->alive != 0) {
            d[0] = (t->pos[0] - ship->pos[0]) >> 6;
            d[1] = (LIST(e)->pos[1] - ship->pos[1]) >> 6;
            d[2] = (LIST(e)->pos[2] - ship->pos[2]) >> 6;
            dist = Math_ApproxDistance3(d[0], d[1], d[2]) << 6;
            if (dist < best) {
                best = dist;
            }
        } else {
            {
                s32 last = off2 + (n - 1) * 8;
                LIST(e) = LIST(last);
            }
            n--;
            (*cnt2)--;
        }
        i++;
    } while (i < n);
    }
    return best | 1;
    }
    return 0;
}
