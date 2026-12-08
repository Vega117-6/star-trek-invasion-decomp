#include "common.h"
/** Script_CheckProximity @ 0x800AD540 (GAME.OVL) [confirmed]
 * If the ships of both records exist and Ship_GetDistanceInRadii (distance / diameter 2*radius +0xf8 of ship A)
 * is < threshold +8, raises event +0xf (5 or 6) on node A with arguments (other object, distance).
 */

typedef struct Ship { u8 pad0[0x1C]; void *body; } Ship;
typedef struct Prox {
    Ship *a;
    Ship *b;
    s32 dist;
    u8 padC[3];
    u8 evt;
} Prox;
s32 Ship_GetDistanceInRadii(void *, void *);
s32 Script_RaiseEvent(s32, s32, u8, void *, s32);

void Script_CheckProximity(Prox *p) {
    void *x;
    void *y;
    s32 d;
    void *args[2];

    x = p->a->body;
    y = p->b->body;
    if (x != 0) {
        if (y != 0) {
            d = Ship_GetDistanceInRadii(x, y);
            if (d < p->dist) {
                args[0] = p->b;
                args[1] = (void *)d;
                Script_RaiseEvent(*(s32 *)p->a, 0xFF, p->evt, args, 2);
            }
        }
    }
}
