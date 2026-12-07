/** Weapon_UpdateTurretBurst @ 0x80094A48 (GAME.OVL) [confirmed]
 * Read: every +0x64 frames computes the muzzle with ApplyMatrixLV(obj+0x10C) and fires with
 * Proj_FireGlowingShot(source,pos,dir,0x1A,0x17); random spread +-(10-skill)*50 on the vector; when the shots
 * are done calls +0x4C; stops if source or target is dead, delays if target is hidden (+0xFC&0x10).
 */
#include "common.h"

typedef struct Ship {
    u8 pad0[0xC];
    s8 alive;
    s8 shift;
    u8 pad1[6];
    s32 pos[3];
    u8 pad2[0xDC];
    u32 flags;
    u8 pad3[0xC];
    u8 matrix[0x50];
    s32 padm;
    s16 type;
} Ship;

typedef struct Mount {
    s16 x;
    s16 y;
    s16 z;
    u8 pad[0xA];
    s16 index;
} Mount;

typedef struct Entry {
    u8 pad[8];
    s32 x;
    s32 y;
    s32 z;
} Entry;

typedef struct TurretDef {
    u8 pad[0x14];
    u8 *entries;
} TurretDef;

typedef struct Proj {
    u8 pad[0x10];
    Ship *owner;
} Proj;

typedef struct Sub {
    Mount *mount;
    Ship *target;
    Ship *shooter;
    s32 timer;
    s32 reload;
    s32 count;
    s32 mode;
    s32 spread;
    s16 off[3];
    s16 pad2;
    s16 vel[3];
} Sub;

typedef struct Burst {
    u8 pad0[0x4C];
    void (*onDone)(struct Burst *);
    u8 pad1[4];
    Sub s;
} Burst;

extern u8 D_8005C9B0[];
extern void ApplyMatrixLV(void *, void *, void *);
extern void Math_NormalizeVector(void *, void *);
extern s32 Math_RandRange(s32, s32);
extern Proj *Proj_FireGlowingShot(Ship *, void *, void *, s32, s32);

void Weapon_UpdateTurretBurst(Burst *b) {
    Ship *shooter;
    Ship *target;
    TurretDef *def;
    Entry *e;
    Mount *m;
    s32 start[3];
    s32 dir[3];
    s32 pos[3];
    s32 *p;
    s32 sh;
    s32 r;
    s32 amt;
    Proj *proj;
    Sub *s;

    s = &b->s;
    shooter = s->shooter;
    if (shooter->alive == 0) goto done;
    target = s->target;
    if (target->alive == 0) goto done;
    if (target->flags & 0x10) goto end;
    def = (TurretDef *)(D_8005C9B0 + shooter->type * 100);
    if (--s->timer > 0) goto end;
    s->timer = s->reload;
    m = s->mount;
    sh = s->shooter->shift;
    e = (Entry *)(def->entries + m->index * 60);
    pos[0] = e->x + m->x;
    pos[1] = e->y + s->mount->y;
    pos[2] = e->z + s->mount->z;
    r = __builtin_abs(sh);
    ApplyMatrixLV(s->shooter->matrix, pos, start);
    if (s->shooter->shift >= 0) {
        start[0] <<= r;
        start[1] <<= r;
        start[2] <<= r;
    } else {
        start[0] >>= r;
        start[1] >>= r;
        start[2] >>= r;
    }
    start[0] += s->shooter->pos[0];
    start[1] += s->shooter->pos[1];
    start[2] += s->shooter->pos[2];
    dir[0] = s->target->pos[0] - start[0];
    dir[1] = s->target->pos[1] - start[1];
    dir[2] = s->target->pos[2] - start[2];
    Math_NormalizeVector(dir, dir);
    amt = (10 - s->spread) * 50;
    if (amt != 0) {
        dir[0] += Math_RandRange(-amt, amt);
        dir[1] += Math_RandRange(-amt, amt);
        dir[2] += Math_RandRange(-amt, amt);
    }
    if (s->mode == 0) {
    } else if (s->mode == 1) {
        dir[0] += s->off[0];
        dir[1] += s->off[1];
        dir[2] += s->off[2];
        s->off[0] += s->vel[0];
        s->off[1] += s->vel[1];
        s->off[2] += s->vel[2];
    }
    p = dir;
    Math_NormalizeVector(p, p);
    proj = Proj_FireGlowingShot(s->shooter, start, p, 0x1A, 0x17);
    if (proj != 0 && proj->owner != 0 && (proj->owner->flags & 0x60000)) {
        proj->owner = 0;
    }
    if (--s->count > 0) goto end;
done:
    b->onDone(b);
end:
    return;
}
