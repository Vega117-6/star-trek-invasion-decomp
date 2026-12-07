/** Ai_StartAttack @ 0x80081C9C (GAME.OVL) [confirmed]
 * Read: saves target in ext+0x134, obj+0xBC/0xC4 and pct in obj+0xC4, target speed ext+0x28 = type+0x10*pct/100,
 * obj+0xC3 = mode (0 = random choice among the allowed modes, 1 hardpoint, 2 subobject, 3 node, 4/5 passes),
 * obj+0xC2 = target point index, obj+0xC1 = initial state (arg5); for a capital attacker vs non-capital calls
 * Ai_StartCapitalAttack; installs Ai_UpdateAttack in obj+0x48. Callers Ai_OrderAttackMode (order 32) and
 * Ai_UpdateAttack.
 */
#include "common.h"

extern s32 Ai_StartCapitalAttack(void *, void *, void *);
extern s32 Ship_CountSubobjects(void *);
extern s32 strcmp(const char *, const char *);
extern void Ai_UpdateAttack(void);
extern s32 g_RandomSeed;
extern char D_8006C5A0[];

typedef struct ShipType {
    char *name;
    u8 pad04[0xC];
    s32 f10;
    u8 pad14[0x18];
    u8 f2C;
    u8 pad2D[0x17];
} ShipType;

typedef struct Other {
    u8 pad00[0x10];
    s16 f10;
    u8 pad12[0x52];
} Other;

typedef struct Ship {
    u8 pad00[0x28];
    s32 f28;
    u8 pad2C[0x90 - 0x2C];
    s32 f90;
    u8 pad94[0x9C - 0x94];
    s32 f9C;
    u8 padA0[0xC8 - 0xA0];
    s16 type;
    u8 padCA[0x134 - 0xCA];
    void *target;
} Ship;

typedef struct AttackState {
    u8 pad00[0x6C];
    u8 f6C;
    u8 f6D;
    u8 f6E;
    u8 f6F;
    u8 pad70[6];
    u8 f76;
} AttackState;

typedef struct Ai {
    Ship *ship;
    u8 pad04[0x44];
    void (*update)(void);
    u8 pad4C[0xBC - 0x4C];
    void *target;
    u8 padC0[4];
    s16 fC4;
    u8 fC6;
    u8 padC7[4];
    u8 fCB;
    u8 padCC[0xD8 - 0xCC];
    struct Ai *targetAi;
    u8 padDC[0xFC - 0xDC];
    s32 flags;
    u8 pad100[0x160 - 0x100];
    s16 f160;
} Ai;

typedef struct Obj {
    u8 pad00[0x1C];
    Ai *ai;
} Obj;

extern ShipType *g_ShipTypes;
extern Other D_8005C9B0[];

s32 Ai_StartAttack(Obj *self, Obj *tgt, s32 arg2, s32 arg3, u8 arg4) {
    u8 flags[6];
    Ai *ai;
    ShipType *types;
    ShipType *weapon;
    Other *other;
    AttackState *slot;
    u16 i;
    u16 j;
    u8 count;
    u8 mode;
    s32 pick;
    s32 rem;
    s32 s2;
    s32 seed;
    s32 r;
    ShipType *st;
    Ship *ship;
    u8 s6;

    s6 = arg4;
    s2 = arg3;
    if (tgt->ai == 0) {
        return 0;
    }
    ai = self->ai;
    types = g_ShipTypes;
    weapon = &types[tgt->ai->ship->type];
    ship = ai->ship;
    ship->target = tgt;
    st = &types[ship->type];
    ai->targetAi = tgt->ai;
    ai->target = tgt;
    ai->fC4 = arg2;
    ai->ship->f28 = (st->f10 * arg2) / 100;
    ai->ship->f90 = 0;
    slot = (AttackState *)((u8 *)ai + 0x54);
    other = &D_8005C9B0[tgt->ai->f160];
    ai->fC6 = s2;
    ai->fCB = strcmp(weapon->name, D_8006C5A0) == 0;
    if (ai->flags & 0x100000) {
        s2 = 3;
        if (!(tgt->ai->flags & 0x100000)) {
            Ai_StartCapitalAttack(ai, tgt->ai, slot);
            return 1;
        }
    }
    if (s2 == 0) {
        flags[0] = 0;
        flags[1] = weapon->f2C != 0;
        s6 = 0;
        flags[2] = tgt->ai->ship->f9C != 0;
        flags[3] = other->f10 > 0;
        flags[4] = 1;
        flags[5] = 1;
        count = 0;
        for (i = 0; i < 6; i++) {
            if (flags[i] != 0) {
                count++;
            }
        }
        seed = g_RandomSeed;
        r = (-seed >> 3) ^ (seed << 5);
        mode = 0;
        rem = (r & 0x7FFFFFFF) % count;
        g_RandomSeed = r;
        pick = rem;
        for (i = 0; i < 6; i++) {
            if (flags[i] != 0) {
                if (mode++ == pick) {
                    s2 = i;
                    break;
                }
            }
        }
    }
    slot->f6C = 0;
    if (s2 == 4) {
        slot->f76 = 0;
        slot->f6C = 1;
    } else if (s2 == 5) {
        slot->f76 = 1;
        slot->f6C = 1;
    }
    slot->f6D = s6;
    slot->f6F = s2;
    if (slot->f6C == 0) {
        switch ((u8)s2) {
        case 1: {
            s32 seed1 = g_RandomSeed;
            s32 r1 = (-seed1 >> 3) ^ (seed1 << 5);
            g_RandomSeed = r1;
            slot->f6E = (r1 & 0x7FFFFFFF) % weapon->f2C;
            break;
        }
        case 2: {
            s32 n2 = Ship_CountSubobjects(tgt->ai);
            s32 seed2 = g_RandomSeed;
            s32 r2 = (-seed2 >> 3) ^ (seed2 << 5);
            g_RandomSeed = r2;
            slot->f6E = (r2 & 0x7FFFFFFF) % n2;
            break;
        }
        case 3: {
            s32 seed3 = g_RandomSeed;
            s32 r3 = (-seed3 >> 3) ^ (seed3 << 5);
            g_RandomSeed = r3;
            slot->f6E = (r3 & 0x7FFFFFFF) % other->f10;
            break;
        }
        }
    }
    ai->update = Ai_UpdateAttack;
    return 1;
}
