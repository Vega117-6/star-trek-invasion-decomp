#include "common.h"
/** Weapon_OnWarheadHitSplit @ 0x800B0D4C (GAME.OVL) [confirmed]
 * Read and verified: 800b122c case 0x12 (TRILITHIUM WARHEAD) installs +0x54; flash on the ship, 3 children
 * Proj_Alloc(owner,9,0x18) with trail 0x208080, directions from table 80116AF4 (SVECTOR x3) rotated by the
 * parent's matrix, speed of entry 24 +0x04 (8011C308+0x4E4), sound 0x45.
 */

typedef struct Ship {
    u8 pad00[0x164];
    s16 id;                 /* 0x164 */
} Ship;

typedef struct Link {
    u8 pad00[0x1C];
    Ship *ship;             /* 0x1C */
} Link;

typedef struct Warhead {
    u8 pad00[0xC];
    Link *link;             /* 0x0C */
    u8 pad10[8];
    u8 matrix[0x14];        /* 0x18 */
    s32 pos[3];             /* 0x2C */
    u8 pad38[0x50];
    s32 vel[3];             /* 0x88 */
} Warhead;

typedef struct Proj {
    u8 pad00[4];
    s16 life;               /* 0x04 */
    u8 pad06[2];
    u16 flags;              /* 0x08 */
    u8 pad0A[6];
    void *owner;            /* 0x10 */
    s32 ownerId;            /* 0x14 */
    u8 matrix[0x14];        /* 0x18 */
    s32 posA[3];            /* 0x2C */
    s32 posB[3];            /* 0x38 */
    s32 vel[3];             /* 0x44 */
    u8 pad50[8];
    s32 trail;              /* 0x58 */
    u8 pad5C[0x18];
    void *hit;              /* 0x74 */
    u8 dmg;                 /* 0x78 */
    u8 field_79;
    u8 field_7A;
    u8 field_7B;
    u16 speed;              /* 0x7C */
    u16 field_7E;
    u8 field_80;
    u8 pad81[7];
    s32 inherit[3];         /* 0x88 */
} Proj;

typedef struct Hit {
    u8 pad00[0xC];
    s8 active;              /* 0x0C */
} Hit;

typedef struct Globals {
    u8 pad00[0x4E4];
    u16 speedBase;          /* 0x4E4 */
    u8 pad4E6[0xE];
    u16 dmgBase;            /* 0x4F4 */
} Globals;

typedef struct SVec {
    s16 x, y, z, pad;
} SVec;

extern SVec D_80116AF4[];
extern Globals *D_8011C308;

void ApplyMatrix(void *, SVec *, s32 *);
void Fx_StartShipGroupHullArcs(Hit *, s32, s32);
void Math_MatrixFromDirection(void *, s32 *);
Proj *Proj_Alloc(Link *, s32, s32);
void Proj_RegisterIncoming(Proj *);
void Snd_PlayAtPosition(s32 *, s32);
s32 Trail_Spawn(Proj *, s32);

void Weapon_OnWarheadHitSplit(Warhead *self, Hit *hit, s32 *dir) {
    s32 v[3];
    SVec *tbl;
    s32 i;
    Globals *g;
    Proj *p;
    u32 speed;

    tbl = D_80116AF4;
    if (hit->active != 0) {
        Fx_StartShipGroupHullArcs(hit, 0x96, 0x20A020);
    } else {
        hit = 0;
    }
    i = 0;
    do {
        g = D_8011C308;
        p = Proj_Alloc(self->link, 9, 0x18);
        if (p != 0) {
            p->owner = self->link->ship;
            p->ownerId = self->link->ship->id;
            p->posA[0] = p->posB[0] = dir[0];
            p->posA[1] = p->posB[1] = dir[1];
            p->posA[2] = p->posB[2] = dir[2];
            p->life = 0x3E8;
            p->flags = (p->flags & 0xFFFE) | 0xC0;
            p->dmg = g->dmgBase * 0xF;
            p->hit = hit;
            Proj_RegisterIncoming(p);
            p->field_79 = 0;
            p->trail = Trail_Spawn(p, 0x208080);
            p->flags |= 0x2000;
            speed = g->speedBase;
            p->field_7A = 0;
            p->field_80 = 5;
            p->field_7B = 0x3C;
            p->field_7E = speed;
            p->speed = speed / 6;
            ApplyMatrix(self->matrix, tbl, v);
            v[0] = -v[0];
            v[1] = -v[1];
            v[2] = -v[2];
            Math_MatrixFromDirection(p->matrix, v);
            p->vel[0] = (v[0] * p->speed) >> 12;
            p->vel[1] = (v[1] * p->speed) >> 12;
            p->vel[2] = (v[2] * p->speed) >> 12;
            p->inherit[0] = self->vel[0];
            p->inherit[1] = self->vel[1];
            p->inherit[2] = self->vel[2];
            tbl++;
        }
        i++;
    } while (i < 3);
    Snd_PlayAtPosition(self->pos, 0x45);
}
