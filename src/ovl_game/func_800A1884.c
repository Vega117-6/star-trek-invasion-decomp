#include "common.h"
/** Script_Cmd_SpawnGroupAtGroup @ 0x800A1884 (GAME.OVL) [confirmed]
 * Command 21 (3 args): randomly picks (xorshift 8005695c) min(arg2, not yet created) uncreated members of group
 * arg0, creates them with Mission_SpawnShip at the poses (live entity or placed position) of the members of
 * group arg1 in shuffled order; event 0x23 for each. Max 20 members. 11 uses/9 files.
 */

typedef struct Owner {
    u8 pad00[0x50];
    s32 id;
} Owner;

typedef struct Ship {
    Owner *owner;
    u8 pad04[0x10];
    s32 pos[3];
    s32 prevPos[3];
    u8 pad2C[0x10C - 0x2C];
    u8 matrix[0x30];
} Ship;

typedef struct ShipDef {
    u8 pad00[8];
    s32 pos[3];
    u16 rot[3];
    u8 pad1A[2];
    Ship *ship;
} ShipDef;

typedef struct Group {
    u8 pad00[9];
    u8 count;
    u8 pad0A[2];
    s32 firstIndex;
} Group;

extern ShipDef **D_80115F94;
extern s32 g_RandomSeed;

s32 Math_RandRange(s32 lo, s32 hi);
void Mission_NopPreSpawnHook(ShipDef *def, s32 arg);
Ship *Mission_SpawnShip(ShipDef *def);
void Math_CopyMatrixRot(void *src, void *dst);
void Math_SetIdentityMatrix(void *m);
void Math_RotateMatrixYXZ(void *m, s32 y, s32 x, s32 z);
void Mission_PostShipEvent(s32 a, s32 b, s32 c, s32 d, s32 e);

s32 Script_Cmd_SpawnGroupAtGroup(void *ctx, Group **args) {
    Group *src;
    Group *dst;
    u32 wanted;
    u32 freeCount;
    s32 i;
    s32 count;
    s16 idx[2][20];
    s16 *p;
    s32 a, b;
    s32 rounds;
    ShipDef *def;
    ShipDef *tmpl;
    Ship *ship;
    s32 t;
    s32 k;

    src = *args;
    args++;
    wanted = (u32)args[1];
    dst = *args;

    freeCount = 0;
    for (i = 0; i < src->count; i++) {
        def = D_80115F94[src->firstIndex + i];
        if (def->ship == 0) {
            idx[0][freeCount++] = i;
        }
    }
    if (freeCount < wanted) {
        wanted = freeCount;
    }

    count = dst->count;
    for (i = 0; i < count; i++) {
        idx[1][i] = i;
    }
    if (count >= 2) {
        a = 0;
        b = 1;
        rounds = count * 5;
        for (i = 0; i < rounds; i++) {
            g_RandomSeed = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5);
            if (g_RandomSeed & 1) {
                t = idx[1][a];
                idx[1][a] = idx[1][b];
                idx[1][b] = t;
            }
            a++;
            if (a >= count) {
                a = t = 0;
            }
            b++;
            if (b >= count) {
                b = t = 0;
            }
        }
    }

    for (i = 0; i < wanted; i++) {
        k = idx[1][i];
        tmpl = D_80115F94[dst->firstIndex + k];
        do {
            k = idx[0][Math_RandRange(0, freeCount - 1)];
            def = D_80115F94[src->firstIndex + k];
        } while (def->ship != 0);
        Mission_NopPreSpawnHook(def, 0);
        ship = Mission_SpawnShip(def);
        if (tmpl->ship != 0) {
            ship->pos[0] = tmpl->ship->pos[0];
            ship->pos[1] = tmpl->ship->pos[1];
            ship->pos[2] = tmpl->ship->pos[2];
            Math_CopyMatrixRot(tmpl->ship->matrix, ship->matrix);
        } else {
            ship->pos[0] = tmpl->pos[0];
            ship->pos[1] = tmpl->pos[1];
            ship->pos[2] = tmpl->pos[2];
            Math_SetIdentityMatrix(ship->matrix);
            Math_RotateMatrixYXZ(ship->matrix, tmpl->rot[0], tmpl->rot[1], tmpl->rot[2]);
        }
        ship->prevPos[0] = ship->pos[0];
        ship->prevPos[1] = ship->pos[1];
        ship->prevPos[2] = ship->pos[2];
        Mission_PostShipEvent(ship->owner->id, 0x23, ship->owner->id, 1, 1);
    }
    return 1;
}
