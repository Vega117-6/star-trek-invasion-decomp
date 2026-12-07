/** Weapon_FireChargedPulseDisruptor @ 0x800FA19C (GAME.OVL) [confirmed]
 * Read: WeaponCharge_Stop and Beam_Alloc(ship,4,0) with length 40000 (+0x94/+0x98), table duration +0x18*30
 * (+0x9C), damage +0x1E/+0x1C in +0x10/+0x12, color 0x209090, sounds 0x25 (player) or 0x2E; matches the type 4
 * beam of docs/ships.md 3.5.
 */
#include "common.h"

struct V4 { s32 v[4]; };
struct Beam {
    u8 pad0[8];
    u32 flags;
    u8 padC[4];
    u16 f10;
    u16 f12;
    u8 pad14[4];
    void *f18;
    struct V4 vec;
    u8 pad2C[0x14];
    s32 f40;
    s32 f44;
    s32 f48;
    u8 pad4C[0x48];
    s32 f94;
    s32 f98;
    s32 f9C;
    u8 padA0[8];
    s32 fA8;
    s32 fAC;
    u8 padB0[0x18];
    s32 fC8;
    u8 padCC[0xC];
    s32 fD8;
    s32 fDC;
};
struct Ship {
    u8 pad0[0x14];
    s32 pos;
    u8 pad18[0xE4];
    u32 flags;
};
struct Weapon { u8 pad[8]; s32 type; };
struct WeaponDef { u8 pad[0x18]; u16 f18; u8 pad1A[2]; u16 f1C; u16 f1E; u8 pad20[0x14]; };
struct HardpointRow { s32 id; u8 pad[0x1C0 - 4]; };
struct Row { u8 data[0x1C0]; };

extern s16 D_80058DCC[];
extern struct HardpointRow D_8005BF04[];
extern struct Row D_8005BDC4[];
extern struct WeaponDef *D_8011C308;
void WeaponCharge_Stop(struct Ship *ship);
void Ship_GetHardpointPos(struct Ship *ship, s32 id, struct V4 *out);
struct Beam *Beam_Alloc(struct Ship *ship, s32 a, s32 b);
s32 Snd_PlayAtPosition(void *pos, s32 id);

void Weapon_FireChargedPulseDisruptor(struct Ship *ship, struct Weapon *weapon) {
    struct V4 vec;
    void *src;
    struct Beam *beam;

    WeaponCharge_Stop(ship);
    if (ship->flags & 0x60000) {
        Ship_GetHardpointPos(ship, D_8005BF04[D_80058DCC[0]].id, &vec);
        if (vec.v[1] < 0x8C) {
            vec.v[1] = 0x8C;
        }
        src = &D_8005BDC4[D_80058DCC[0]];
    } else {
        src = (u8 *)ship + 0x10C;
        vec.v[0] = 0;
        vec.v[1] = 0;
        vec.v[2] = 0;
    }
    beam = Beam_Alloc(ship, 4, 0);
    if (beam != 0) {
        beam->flags |= 0x1013;
        beam->f18 = src;
        beam->vec = vec;
        beam->f98 = 0x9C40;
        beam->f94 = 0x9C40;
        beam->fA8 = 0;
        beam->fAC = 0;
        beam->fC8 = 0x209090;
        beam->f9C = D_8011C308[weapon->type].f18 * 30;
        beam->f10 = D_8011C308[weapon->type].f1E;
        beam->f12 = D_8011C308[weapon->type].f1C;
        beam->f40 = 0;
        beam->f44 = 0;
        beam->f48 = 0x1000;
        if (ship->flags & 0x60000) {
            beam->fDC = 0x25;
        } else {
            beam->fDC = 0x2E;
        }
        beam->fD8 = Snd_PlayAtPosition(&ship->pos, beam->fDC);
    }
}
