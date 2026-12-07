/** Weapon_SplitClusterMissile @ 0x800FBD14 (GAME.OVL) [confirmed]
 * Read: called from Proj_UpdateClass9; keeps the 5 nearest targets (Weapon_CollectSwarmTargets/DropFarthest) and
 * creates 5 projectiles Proj_Alloc(owner,9,6) with trail 0x804080, target +0x74, directions 8011A018 rotated by
 * the parent, damage table entry 6 +0x20/+0x22, velocity +0x2C.
 */
#include "common.h"

typedef struct Swarm {
    s32 target;
    u8 field78;
    u8 clear5;
    u8 clear6;
    u8 clear7;
    u16 speed;
    u16 speed2;
    u8 type;
    u8 pad[7];
    s32 zero[3];
} Swarm;

typedef struct Proj {
    u8 pad0[4];
    s16 life;
    u8 pad6[2];
    u16 flags;
    u8 padA[0xE];
    u8 matrix[0x14];
    s32 pos[3];
    s32 startPos[3];
    s32 vel[3];
    s16 pitch;
    s16 yaw;
    u8 pad54[4];
    void *trail;
    u8 pad5C[0x18];
    Swarm swarm;
} Proj;

typedef struct Stats {
    u8 pad0[0x1A];
    u16 f1A;
    u8 pad1C[4];
    u16 f20;
    u16 f22;
    u8 pad24[8];
    u16 f2C;
} Stats;

typedef struct Owner {
    u8 pad[0xFC];
    s32 flags;
} Owner;

typedef struct Missile {
    u8 pad0[0xC];
    s32 shooter;
    Owner *owner;
    u8 pad14[4];
    u8 matrix[0x14];
    s32 pos[3];
    u8 pad38[0x44];
    u16 swarmSpeed;
} Missile;

typedef struct Global {
    u8 pad[0x138];
    Stats stats;
} Global;

typedef struct Target {
    s32 ptr;
    s32 aux;
} Target;

extern Target D_80059AD8[];
extern Target D_8011A018[];
extern Global *D_8011C308;

s32 Weapon_CollectSwarmTargets(s32 *pos, Target *tab, s32 mode, Owner *owner);
s32 Weapon_DropFarthestTarget(Target *tab, s32 n);
Proj *Proj_Alloc(s32 shooter, s32 a, s32 b);
void Proj_RegisterIncoming(Proj *p);
void *Trail_Spawn(Proj *p, s32 color);
void ApplyMatrix(void *mat, void *in, void *out);
void Math_MatrixFromDirection(void *mat, void *dir);

void Weapon_SplitClusterMissile(Missile *m) {
    s32 count;
    Owner *owner;
    s32 next;
    s32 i;
    Proj *p;
    Swarm *sw;
    Global *g;
    Stats *st;
    Target *tab2;
    u16 speed;
    u16 speed2;
    Target *tab;
    void *trail;
    s32 dir[3];

    tab2 = D_8011A018;
    owner = m->owner;
    if (owner == 0) {
        count = Weapon_CollectSwarmTargets(m->pos, D_80059AD8, 2, 0);
    } else if (owner->flags & 0x4000) {
        count = Weapon_CollectSwarmTargets(m->pos, D_80059AD8, 1, owner);
    } else {
        count = Weapon_CollectSwarmTargets(m->pos, D_80059AD8, 2, owner);
    }
    while (count >= 6) {
        count = Weapon_DropFarthestTarget(D_80059AD8, count);
    }
    next = 0;
    tab = D_80059AD8;
    speed = m->swarmSpeed;
    for (i = 0; i < 5; i++) {
        g = D_8011C308;
        st = &g->stats;
        p = Proj_Alloc(m->shooter, 9, 6);
        if (p != 0) {
            p->flags |= 0x60;
            p->pos[0] = p->startPos[0] = m->pos[0];
            p->pos[1] = p->startPos[1] = m->pos[1];
            p->pos[2] = p->startPos[2] = m->pos[2];
            p->life = 1000;
            p->flags &= 0xFFFE;
            sw = &p->swarm;
            p->swarm.field78 = g->stats.f1A * 15;
            if (count != 0) {
                p->swarm.target = tab[next].ptr;
                next = (next + 1) % count;
            } else {
                p->swarm.target = 0;
            }
            Proj_RegisterIncoming(p);
            sw->clear5 = 0;
            trail = Trail_Spawn(p, 0x804080);
            p->trail = trail;
            if (trail != 0) {
                p->flags |= 0x2000;
            }
            speed2 = st->f2C;
            sw->speed = speed;
            sw->type = 5;
            sw->clear7 = 0;
            sw->clear6 = 0;
            sw->speed2 = speed2;
            p->pitch = st->f22;
            p->yaw = st->f20;
            ApplyMatrix(m->matrix, tab2, dir);
            Math_MatrixFromDirection(p->matrix, dir);
            tab2++;
            if (m->owner != 0 && (m->owner->flags & 0x60000)) {
                sw->speed = sw->speed * 3 >> 1;
                sw->speed2 = sw->speed2 * 3 >> 1;
                sw->clear7 = sw->clear7 << 1;
            }
            sw->zero[0] = 0;
            sw->zero[1] = 0;
            sw->zero[2] = 0;
            p->vel[0] = (dir[0] * sw->speed) >> 12;
            p->vel[1] = (dir[1] * sw->speed) >> 12;
            p->vel[2] = (dir[2] * sw->speed) >> 12;
        }
    }
}
