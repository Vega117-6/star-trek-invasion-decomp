/** Ai_ComputeBrakeIndex @ 0x80080468 (GAME.OVL) [confirmed]
 * Sums distances backwards between samples (Ai_GetPathPoint) until they exceed the braking distance
 * ((dv/2+vmin)*(dv/decel_type+0x1C))>>9; writes path+6 = index from which to brake, path+8 = target speed.
 */
#include "common.h"

typedef struct { s32 x, y, z; } BrkVec;
typedef struct { u8 pad[0x1C]; s32 decel; u8 pad2[0x44 - 0x20]; } BrkShipType;
typedef struct { u8 pad[0x7C]; void *path; u8 pad2[0xC8 - 0x80]; s16 type; } BrkShip;
typedef struct { u8 pad[6]; u8 index; u8 pad7; s32 speed; } BrkState;
extern BrkShipType *g_ShipTypes;
void Ai_GetPathPoint(void *path, BrkVec *out, s32 idx, BrkState *st);
s32 Math_ApproxDistance3(s32 x, s32 y, s32 z);

void Ai_ComputeBrakeIndex(BrkShip **ai, BrkState *st, s32 speed, s32 target, s16 from, s16 to)
{
    BrkVec a;
    BrkVec b;
    BrkShip *ship;
    s32 diff;
    s32 limit;
    s32 dist;
    s16 i;

    ship = *ai;
    diff = speed - target;
    {
        BrkShipType *t = g_ShipTypes;
        t += ship->type;
        limit = ((diff >> 1) + target) * (diff / t->decel) >> 9;
    }
    i = from;
    Ai_GetPathPoint(ship->path, &a, from + 1, st);
    dist = 0;
    if (from < to) goto clamp;
    {
        do {
            Ai_GetPathPoint((*ai)->path, &b, i, st);
            dist += Math_ApproxDistance3(a.x - b.x, a.y - b.y, a.z - b.z);
            if (limit < dist) break;
            i--;
            a.x = b.x; a.y = b.y; a.z = b.z;
        } while (i >= to);
    }
    if (i < to) {
clamp:
        i = to;
    }
    st->index = i + 1;
    st->speed = target;
}
