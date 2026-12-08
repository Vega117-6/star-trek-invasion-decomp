#include "common.h"
/** Beam_FireAtPoint @ 0x800EC764 (GAME.OVL) [confirmed]
 * Creates a type 4 beam (Beam_Alloc(ship,4,0)) with muzzle offset scaled by +0xD and world end point given in
 * param_3 copied to +0x50; if param_5==0 colors/delays/scale come from table 80118888 stride 0x18 indexed by the
 * byte +0x2D of the ship class (8011C2FC+id*0x44); sound 0x2E; callers Borg*, BorgTube*, Carrier_FireBayBeam.
 */

typedef struct Vec3 { s32 x, y, z; } Vec3;
typedef struct Quad { s32 a, b, c, d; } Quad;

typedef struct Beam {
    u8 pad0[8];
    u32 flags;
    u8 padC[4];
    u16 id10;
    u16 id12;
    u8 pad14[4];
    void *attach;
    Vec3 pos;
    u8 pad28[0x28];
    Quad quad;
    u8 pad60[0x34];
    s32 v94;
    s32 v98;
    s32 v9C;
    s32 vA0;
    s32 vA4;
    s32 vA8;
    s32 vAC;
    u8 padB0[0x18];
    s32 vC8;
    s32 vCC;
    u8 padD0[4];
    s32 vD4;
    s32 vD8;
    s32 vDC;
} Beam;

typedef struct ShipDef { u8 pad[0x1A]; u8 type; } ShipDef;
typedef struct ShipObj { u8 pad[0x50]; ShipDef *def; } ShipObj;
typedef struct Ship {
    ShipObj *obj;
    u8 pad4[9];
    s8 shift;
    u8 padE[6];
    u8 attachPoint[4];
    u8 pad18[0xF4];
} Ship;

typedef struct ShipType { u8 pad[0x2D]; u8 beamKind; u8 pad2[0x16]; } ShipType;

typedef struct BeamKind { s32 v0, v4, v8, vC, v10, v14; } BeamKind;

extern ShipType *D_8011C2FC;
extern BeamKind D_80118888[];

extern Beam *Beam_Alloc(Ship *ship, s32 type, s32 flag);
extern s32 Snd_PlayAtPosition(void *pos, s32 id);

Beam *Beam_FireAtPoint(Ship *ship, Vec3 *target, Quad *q, s32 a3, s32 colorA, s32 id10, s32 id12) {
    u8 kind = 0;
    s32 v2 = 0x1000;
    s32 v1 = 0;
    s32 v0 = 0;
    s32 colorB;
    Beam *b;
    s32 *parameter;

    colorB = colorA;
    if (ship->obj != 0) {
        if (ship->obj->def != 0) {
            kind = D_8011C2FC[ship->obj->def->type].beamKind;
        }
    }
    if (colorA == 0) {
        parameter = &D_80118888[kind].v0;
        colorA = *parameter;
        parameter = &D_80118888[kind].v10;
        v2 = *parameter;
        parameter = &D_80118888[kind].v8;
        v1 = *parameter;
        parameter = &D_80118888[kind].v4;
        colorB = *parameter;
        parameter = &D_80118888[kind].vC;
        v0 = *parameter;
    }
    b = Beam_Alloc(ship, 4, 0);
    if (b != 0) {
        b->attach = (u8 *)ship + 0x10C;
        b->flags |= 5;
        if (ship->shift < 0) {
            b->pos.x = target->x >> -ship->shift;
            b->pos.y = target->y >> -ship->shift;
            b->pos.z = target->z >> -ship->shift;
        } else {
            b->pos.x = target->x << ship->shift;
            b->pos.y = target->y << ship->shift;
            b->pos.z = target->z << ship->shift;
        }
        b->v98 = 0;
        b->v94 = 0;
        b->vA8 = 0;
        b->vAC = 0;
        b->vC8 = colorA;
        b->vCC = colorB;
        b->v9C = a3;
        b->id10 = id10;
        b->id12 = id12;
        b->quad = *q;
        b->vD4 = v2;
        b->vA0 = v1;
        b->vA4 = v0;
        b->vDC = 0x2E;
        b->vD8 = Snd_PlayAtPosition(ship->attachPoint, 0x2E);
    }
    return b;
}
