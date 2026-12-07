/** BorgTube_UpdateDrone @ 0x80104560 (GAME.OVL) [confirmed]
 * Update (+0x48) of the drone: state +0x96 (0 InitElementMotion, 1 rotates and checks UpdateSweepBeams, if it
 * hits Ship_ApplyDamage 0x14 on the player, green flash and message, 2 UpdateSweepBeams and Ai_TryFireAtPlayer)
 */
#include "common.h"

typedef struct Motion {
    u8 pad[0x2C];
    u8 hit;
    u8 flags;
    u8 state;
} Motion;

typedef struct Part {
    s32 type;
    u8 pad4[0x58];
    struct Part *link;
    u8 pad60[4];
    s32 mark;
} Part;

typedef struct Element {
    u8 pad[0xC];
    s32 flag;
    u8 pad2[0x1C - 0x10];
} Element;

typedef struct Shot {
    u8 pad[0x14];
    s32 x, y, z;
} Shot;

typedef struct Tube {
    u8 pad0[0xC];
    Element *elements;
    u8 pad10[4];
    Part *parts[15];
} Tube;

typedef struct Owner {
    u8 pad[0x52];
    s16 rotRate;
    u8 pad54[2];
    u16 kind;
    s32 index;
    Shot *shot;
} Owner;

typedef struct Drone {
    u8 pad0[0xE];
    u16 angle;
    u8 pad10[4];
    s32 x, y, z;
    u8 pad20[0x54 - 0x20];
    Tube *tube;
    Owner *owner;
    u8 pad5C[0x64 - 0x5C];
    s32 mark;
    Motion motion;
} Drone;

typedef struct Vec3 { s32 x, y, z; } Vec3;

extern s32 BorgTube_AlwaysFalse(Drone *, Motion *, Tube *, Element *);
extern void BorgTube_InitElementMotion(Motion *, Owner *, Drone *, Tube *, s32);
extern void BorgTube_TryFireAtPlayer(Drone *, s32, s32, s32);
extern s32 BorgTube_UpdateSweepBeams(Drone *, Motion *);
extern void Borg_QueueRandomVoiceLine();
extern void Fx_AddScreenFlash(s32, s32, s32);
extern void Ship_ApplyDamage(Shot *, s32, void *, Vec3 *, s32, s32, s32);
extern Shot *D_80115ED4;

void BorgTube_UpdateDrone(Drone *d) {
    Owner *owner = d->owner;
    Tube *tube = d->tube;
    u8 state = d->motion.state;
    Element *elem = (Element *)((u8 *)tube->elements + owner->index * 0x1C);
    Motion *mo = &d->motion;
    Vec3 diff;
    s32 i;

    switch (state) {
    case 0:
        BorgTube_InitElementMotion(mo, owner, d, tube, 1);
        d->motion.hit = 0;
        if (elem->flag == -1) {
            d->motion.flags = 0;
        } else {
            d->motion.flags = elem->flag;
            if (owner->kind < 2) {
                owner->shot->y -= 0xDAC;
            }
        }
        mo->state++;
        break;
    case 1:
        if (d->motion.flags & 0x80) {
            BorgTube_AlwaysFalse(d, mo, tube, elem);
        }
        d->angle += owner->rotRate >> 2;
        if (BorgTube_UpdateSweepBeams(d, mo)) {
            Fx_AddScreenFlash(0, 0xFF, 0);
            diff.x = D_80115ED4->x - d->x;
            diff.y = D_80115ED4->y - d->y;
            diff.z = D_80115ED4->z - d->z;
            Ship_ApplyDamage(D_80115ED4, 0, &d->x, &diff, 0x14, 0x14, 0);
            d->motion.hit = 1;
            d->mark = state;
            for (i = 0; i < 15; i++) {
                Part *p = tube->parts[i];
                if (p != 0 && p->type == 0x40 && p->link != 0) {
                    p->link->mark = 1;
                }
            }
            mo->state++;
            Borg_QueueRandomVoiceLine();
        }
        break;
    case 2:
        BorgTube_UpdateSweepBeams(d, mo);
        BorgTube_TryFireAtPlayer(d, 0, 0, 3);
        break;
    }
}
