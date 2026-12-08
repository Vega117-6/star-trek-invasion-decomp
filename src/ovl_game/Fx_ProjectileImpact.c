#include "common.h"
/** Fx_ProjectileImpact @ 0x800B7728 (GAME.OVL) [confirmed]
 * Verified: if the weapon type (byte param_1+4) is in mask 0x1FFE it takes the race template 0x80116B5C[target
 * ship model +0x6E, 0 if absent] + type*0x10 and calls Fx_SpawnImpactFlash(8010DFC0) at the projectile point
 * (param_1+0xB0) with the template colors (+4,+8) and the short parameter +0x140; called by
 * Collision_ProjectilesVsShip (800B77C0 line 117).
 */

typedef struct {
    u8 pad0[0x6E];
    s16 kind;
} Owner;

typedef struct {
    u8 pad0[1];
    u8 type;
    u8 pad2[0xE];
    Owner **owner;
    u8 pad14[0x18];
    u8 pos[0x24];
    s16 param;
} Projectile;

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} ImpactDef;

void Fx_SpawnImpactFlash(void *pos, s32 arg1, s32 a, s32 b, s32 c, s32 d);
extern ImpactDef *D_80116B5C[];

void Fx_ProjectileImpact(Projectile *p) {
    s32 kind;
    ImpactDef *def;

    kind = 0;
    if ((0x1FFE >> p->type) & 1) {
        if (p->owner != NULL && *p->owner != NULL) {
            kind = (*p->owner)->kind;
        }
        def = D_80116B5C[kind];
        Fx_SpawnImpactFlash(p->pos, 0, def[p->type].b, def[p->type].c, 0, p->param);
    }
}
