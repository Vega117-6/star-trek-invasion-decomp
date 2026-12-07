/** Ai_FlyToPointFast @ 0x80083098 (GAME.OVL) [confirmed]
 * Multiplies by 2^n type+0x1A (turn acceleration) and ext+0x186, calls Ai_MoveShip and Ai_SteerTowards, restores
 * and returns dist <= threshold param_3. Sole caller Ai_UpdateAttack (threshold 12000).
 */
#include "common.h"

typedef struct Type { u8 pad[0x1A]; s16 f; u8 pad2[0x44-0x1C]; } Type;
typedef struct Info { u8 pad[0x1A]; u8 type; } Info;
typedef struct Body { u8 pad[0x50]; Info *info; u8 pad2[0x186-0x54]; s16 spd; } Body;
typedef struct Ship { Body *body; u8 pad[0x10]; s32 x; s32 y; s32 z; } Ship;
typedef struct Vec { s32 x, y, z; } Vec;
s32 Ai_MoveShip(Ship *, s32);
s32 Ai_SteerTowards(Ship *, Vec *, s32, s32, s32);
s32 Math_ApproxDistance3(s32, s32, s32);
extern Type *D_8011C2FC;
s32 Ai_FlyToPointFast(Ship *s, Vec *p, s32 range, s32 sh) {
    s32 d;
    D_8011C2FC[s->body->info->type].f <<= sh;
    s->body->spd <<= sh;
    Ai_MoveShip(s, 0);
    Ai_SteerTowards(s, p, 1, 0, 0);
    d = Math_ApproxDistance3(s->x - p->x, s->y - p->y, s->z - p->z);
    s->body->spd >>= sh;
    D_8011C2FC[s->body->info->type].f >>= sh;
    return range >= d;
}
