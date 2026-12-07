/** Weapon_FireType9Phaser @ 0x800B2D6C (GAME.OVL) [confirmed]
 * Fire handler of slot 'TYPE-9 PHASER' (Weapon_BuildPrimaryList 0x8007c24c): a type 2 beam (Beam_Alloc) per
 * hardpoint, flag |= 3, matrix +0x18 = player state+0x1C (obj+0x10C for AI ships), local direction (0,0,0x1000),
 * maximum length +0xB0 = 40000 (ori at 0x800B2F5C), growth +0xB4 = weapon speed. F044.
 */
#include "common.h"

typedef struct Row448 { s16 v; u8 pad[446]; } Row448;
typedef struct ShipType { u8 pad[0xC8]; s16 index; } ShipType;
typedef struct Ship { ShipType *type; u8 pad0[0x10]; s32 pos[3]; u8 pad1[0xDC]; u32 flags; } Ship;
typedef struct Slot { u8 pad[8]; s32 id; } Slot;
typedef struct Hardpoints { u8 pad[0x28]; u32 *masks; u8 count; u8 padEnd[0x17]; } Hardpoints;
typedef struct WeaponDef { u8 pad0[4]; u16 a; u8 pad1[0xE]; u16 b; u8 pad2[0x1E]; } WeaponDef;
typedef struct Vec4 { s32 x, y, z, w; } Vec4;
typedef struct BeamFx { s32 w0; s32 w4; s8 d[16]; } BeamFx;
typedef struct Beam {
    u8 pad0[8]; u32 flags; u8 pad1[0xC]; void *src; Vec4 p; u8 pad2[0x14];
    s32 v40, v44, v48; u8 pad3[0x48]; s32 v94, v98, v9C; u8 pad4[8];
    s32 vA8, vAC; BeamFx fx; s32 vC8; u8 pad6[0xC]; s32 snd; s32 sndId;
} Beam;

extern struct { s16 v; } D_80058DCC;
extern Row448 D_8005BDC4[];
extern Row448 D_8005BDE8[];
extern struct { s32 v; } D_80058C9C;
extern Hardpoints *g_ShipTypes;
extern WeaponDef *D_8011C308;
extern s32 WeaponType_CanFire(s32);
extern Beam *Beam_Alloc(Ship *, s32, s32);
extern void Ship_GetHardpointPos(Ship *, s32, Vec4 *);
extern s32 Math_RandRange(s32, s32);
extern s32 Snd_PlayAtPosition(s32 *, s32);

void Weapon_FireType9Phaser(Ship *ship, Slot *slot) {
    Vec4 pos;
    void *src;
    Hardpoints *hp;
    u32 *mask;
    Beam *beam;
    BeamFx *fx;
    s32 i;

    if (ship->flags & 0x60000) {
        src = &D_8005BDC4[D_80058DCC.v];
    } else {
        if (!WeaponType_CanFire(slot->id)) return;
        src = (u8 *)ship + 0x10C;
    }
    hp = &g_ShipTypes[ship->type->index];
    mask = hp->masks;
    for (i = 0; i < hp->count; i++, mask += 4) {
        if ((*mask & (1 << slot->id)) == 0) continue;
        beam = Beam_Alloc(ship, 2, slot->id);
        if (beam == 0) continue;
        beam->src = src;
        beam->flags |= 3;
        Ship_GetHardpointPos(ship, i, &pos);
        fx = &beam->fx;
        if (pos.y < 0x8C) pos.y = 0x8C;
        beam->p = pos;
        beam->v40 = 0;
        beam->v44 = 0;
        beam->v48 = 0x1000;
        beam->v98 = 0;
        beam->v94 = 0;
        beam->vA8 = D_80058C9C.v;
        beam->vAC = D_8005BDE8[D_80058DCC.v].v;
        beam->vC8 = 0xFF4010;
        if (ship->flags & 0x60000) {
            beam->v9C = 0;
        } else {
            beam->v9C = D_8011C308[slot->id].b * 30;
        }
        fx->w0 = 0x9C40;
        fx->w4 = D_8011C308[slot->id].a;
        fx->d[0] = Math_RandRange(-10, 10);
        fx->d[1] = Math_RandRange(-10, 10);
        fx->d[2] = Math_RandRange(-10, 10);
        fx->d[3] = Math_RandRange(-10, 10);
        fx->d[4] = Math_RandRange(-10, 10);
        fx->d[5] = Math_RandRange(-10, 10);
        fx->d[6] = Math_RandRange(-10, 10);
        fx->d[7] = Math_RandRange(-10, 10);
        fx->d[8] = Math_RandRange(-2, 2);
        fx->d[9] = Math_RandRange(-2, 2);
        fx->d[10] = Math_RandRange(-2, 2);
        fx->d[11] = Math_RandRange(-2, 2);
        fx->d[12] = Math_RandRange(-2, 2);
        fx->d[13] = Math_RandRange(-2, 2);
        fx->d[14] = Math_RandRange(-2, 2);
        fx->d[15] = Math_RandRange(-2, 2);
        if (ship->flags & 0x60000) {
            beam->sndId = 0x25;
        } else {
            beam->sndId = 0x2E;
        }
        beam->snd = Snd_PlayAtPosition(ship->pos, beam->sndId);
    }
}
