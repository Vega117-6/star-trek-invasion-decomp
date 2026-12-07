/** Ai_UpdateCaptureBeam @ 0x800A86A8 (GAME.OVL) [confirmed]
 * Read: from the type 3 part point (table 8005C9EC), state 0 searches with Ai_FindShipInCone(50000), locks it
 * (empty callback, +0xFC|=0x1000) and starts Tractor_InitBeamStrip; state 1 pulls it in and draws
 * Tractor_DrawBeamStrip; state 2 (distance <3000): after a few frames Mission_PostShipEvent(0x2C) and destroys
 * the captured ship.
 */
#include "common.h"

typedef struct Obj Obj;
typedef struct { s16 x; s16 y; s16 z; s16 pad6; s32 pad8; s32 padC; s16 idx; s16 kind; } Hp;
typedef struct { u8 pad0[0x14]; u8 *poss; u8 pad18[0x1E]; s16 count; u8 pad38[4]; Hp *hp; u8 pad40[0x24]; } Def;
typedef struct { u8 pad0[0x50]; s32 id; } Info;
typedef struct Beam {
    s32 state;
    Obj *target;
    s32 strip;
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pull;
    s32 dist;
    s16 pad18;
    u16 alpha;
} Beam;
struct Obj {
    Info *info;
    u8 pad4[8];
    s8 alive;
    s8 shift;
    u8 padE[6];
    s32 x, y, z;
    s32 px, py, pz;
    s32 vx, vy, vz;
    u8 pad38[8];
    void (*drawFn)(void);
    u8 pad44[4];
    void (*cbFn)(void);
    void (*updFn)(Obj *);
    u8 pad50[4];
    Beam beam;
    u8 pad70[0xD0 - 0x70];
    void *owner;
    u8 padD4[0xFC - 0xD4];
    u32 flags;
    u8 pad100[0x10C - 0x100];
    u8 mat[0x20];
    u8 pad12C[0x160 - 0x12C];
    s16 type;
};

extern Def D_8005C9B0[];
extern struct { s16 value; } D_80058DCC;
extern s32 D_80056AF0;

void ApplyMatrixLV(void *m, s32 *in, s32 *out);
void ApplyMatrix(void *m, void *in, s32 *out);
void Math_NormalizeVector(s32 *in, s32 *out);
s32 Math_DotProduct(s32 *a, s32 *b);
s32 Math_ApproxDistance3(s32 x, s32 y, s32 z);
Obj *Ai_FindShipInCone(s32 *pos, s32 *dir, s32 range);
void Callback_Nop(void);
void Ai_DrawCapturedShip(void);
void Tractor_InitBeamStrip(Obj *ship, Obj *target, s32 strip, s32 dist);
void Tractor_DrawBeamStrip(s32 *pos, void *p, s32 strip, s32 f);
void Mission_PostShipEvent(s32 a, s32 b, s32 c, s32 d, s32 e);

#define ABS(a) ((a) >= 0 ? (a) : -(a))

void Ai_UpdateCaptureBeam(Obj *self) {
    Obj *ship;
    Obj *target;
    Beam *beam;
    Def *def;
    Hp *hp;
    Hp *found;
    u8 *pt;
    s32 i;
    s32 n;
    s32 v[3];
    s32 dir[3];
    s32 w[3];
    s32 dist;

    ship = self->owner;
    if (!ship->alive) {
        self->updFn(self);
        return;
    }
    def = &D_8005C9B0[ship->type];
    beam = &self->beam;
    found = 0;
    hp = def->hp;
    for (i = 0; i < def->count; i++, hp++) {
        if (hp->kind == 3) found = hp;
    }
    if (!found) return;
    pt = def->poss + found->idx * 60;
    v[0] = *(s32 *)(pt + 8) + found->x;
    v[1] = *(s32 *)(pt + 12) + found->y;
    v[2] = *(s32 *)(pt + 16) + found->z;
    ApplyMatrixLV(ship->mat, v, v);
    if (ship->shift >= 0) {
        v[0] = v[0] << ship->shift;
        v[1] = v[1] << ship->shift;
        v[2] = v[2] << ship->shift;
    } else {
        v[0] = v[0] >> ABS(ship->shift);
        v[1] = v[1] >> ABS(ship->shift);
        v[2] = v[2] >> ABS(ship->shift);
    }
    v[0] += ship->x;
    v[1] += ship->y;
    v[2] += ship->z;
    ApplyMatrix(ship->mat, (u8 *)found + 8, dir);
    Math_NormalizeVector(dir, dir);

    switch (beam->state) {
    case 0:
        target = Ai_FindShipInCone(v, dir, 50000);
        beam->target = target;
        if (!target) return;
        target->cbFn = Callback_Nop;
        beam->target->drawFn = Ai_DrawCapturedShip;
        beam->target->owner = self;
        beam->target->vx = beam->target->vy = beam->target->vz = 0;
        beam->target->flags |= 0x1000;
        beam->state = 1;
        beam->vx = beam->target->x - beam->target->px;
        beam->vy = beam->target->y - beam->target->py;
        beam->vz = beam->target->z - beam->target->pz;
        beam->dist = 0x98967F;
        beam->pull = 0;
        beam->pad18 = 0;
        beam->alpha = 0x100;

        Tractor_InitBeamStrip(ship, beam->target, beam->strip,
                              Math_ApproxDistance3(v[0] - beam->target->x, v[1] - beam->target->y, v[2] - beam->target->z));
        break;
    case 1:
        beam->target->x += beam->vx;
        beam->target->y += beam->vy;
        beam->target->z += beam->vz;
        if (D_80058DCC.value == 0) {
            beam->vx = beam->vx >> 1;
            beam->vy = beam->vy >> 1;
            beam->vz = beam->vz >> 1;
        }
        dist = Math_ApproxDistance3(v[0] - beam->target->x, v[1] - beam->target->y, v[2] - beam->target->z);
        if (dist > 8000) {
            w[0] = beam->target->x - v[0];
            w[1] = beam->target->y - v[1];
            w[2] = beam->target->z - v[2];
            Math_NormalizeVector(w, w);
            Math_DotProduct(dir, w);
            w[0] = (dir[0] - w[0]) >> 1;
            w[1] = (dir[1] - w[1]) >> 1;
            w[2] = (dir[2] - w[2]) >> 1;
            beam->target->x += w[0];
            beam->target->y += w[1];
            beam->target->z += w[2];
        }
        if (beam->pull < 300) beam->pull += 10;
        w[0] = beam->target->x - v[0];
        w[1] = beam->target->y - v[1];
        w[2] = beam->target->z - v[2];
        Math_NormalizeVector(w, w);
        beam->target->x -= (w[0] * beam->pull) >> 12;
        beam->target->y -= (w[1] * beam->pull) >> 12;
        beam->target->z -= (w[2] * beam->pull) >> 12;
        if (dist < 3000 && beam->dist < dist) beam->state = 2;
        beam->dist = dist;
        Tractor_DrawBeamStrip(v, &beam->target->x, beam->strip, 1);
        break;
    case 2:
        beam->alpha -= 30;
        if (D_80056AF0 < 31) {
            Mission_PostShipEvent(ship->info->id, 0x2C, ship->info->id, 1, 0);
            beam->target->updFn(beam->target);
            beam->state = 0;
        }
    }
}
