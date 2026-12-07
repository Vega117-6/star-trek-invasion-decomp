/** Beam_CreatePressorBeam @ 0x800EC078 (GAME.OVL) [confirmed]
 * Creates (one per owner) a type 1 beam with Beam_Alloc(owner,1,weapon index 0=PRESSOR BEAM), flag |0x43, matrix
 * 8005BDC4+vp*0xE0, muzzle point from Ship_GetHardpointPos, key *(+0xA8)&+0xAC, random oscillations
 * +0xB4..+0xBF; only caller Weapon_FireChargedPressorBeam.
 */
#include "common.h"

typedef struct Beam {
    u8 pad0[8];
    u32 flags;
    u8 padC[4];
    u16 id10;
    u16 id12;
    void *owner;
    void *def;
    u8 pos[0x24];
    s32 v40;
    s32 v44;
    s32 v48;
    u8 pad4C[0x48];
    s32 v94;
    s32 v98;
    s32 v9C;
    u8 padA0[8];
    s32 vA8;
    s32 vAC;
    u8 padB0[4];
    s8 rnd[12];
    u8 padC0[8];
    s32 vC8;
    u8 padCC[0x20];
    struct Beam *next;
} Beam;

typedef struct HardDef { u8 pad[0x24]; s16 v24; } HardDef;
typedef struct Cam { u8 pad[0x1C]; u16 a; u16 b; } Cam;

extern Beam *Beam_Alloc(void *owner, s32 type, s32 flag);
extern s32 Math_RandRange(s32 lo, s32 hi);
extern void Ship_GetHardpointPos(void *owner, s32 idx, void *out);
extern s32 D_80058C9C;
extern s16 D_80058DCC[];
extern u8 D_8005BDC4[];
extern u8 D_8005BF04[];
extern u8 D_8005BDE8[];
extern Cam *D_8011C308;
extern Beam *D_8011E518;

Beam *Beam_CreatePressorBeam(void *owner) {
    Beam *found = 0;
    Beam *p;
    Beam *b;
    for (p = D_8011E518; p != 0; p = p->next) {
        if (p->owner == owner) {
            found = p;
        }
    }
    if (found == 0) {
        b = Beam_Alloc(owner, 1, 0);
        found = b;
        if (b != 0) {
            b->flags = (b->flags | 0x43) & ~0x20;
            b->def = D_8005BDC4 + D_80058DCC[0] * 0x1C0;
            Ship_GetHardpointPos(owner, *(s32 *)(D_8005BF04 + D_80058DCC[0] * 0x1C0), b->pos);
            b->v9C = 0;
            b->id10 = D_8011C308->b;
            b->id12 = D_8011C308->a;
            b->v40 = 0;
            b->v44 = 0;
            b->v48 = 0x1000;
            b->v98 = 0;
            b->v94 = 0;
            *(s32 *)((u8 *)b + 0xAC) = *(s16 *)(D_8005BDE8 + D_80058DCC[0] * 0x1C0);
            b->vC8 = 0x303030;
            b->vA8 = D_80058C9C;
            b->rnd[0] = Math_RandRange(-10, 10);
            b->rnd[1] = Math_RandRange(-10, 10);
            b->rnd[2] = Math_RandRange(-10, 10);
            b->rnd[3] = Math_RandRange(-10, 10);
            b->rnd[4] = Math_RandRange(-10, 10);
            b->rnd[5] = Math_RandRange(-10, 10);
            b->rnd[6] = Math_RandRange(-2, 2);
            b->rnd[7] = Math_RandRange(-2, 2);
            b->rnd[8] = Math_RandRange(-2, 2);
            b->rnd[9] = Math_RandRange(-2, 2);
            b->rnd[10] = Math_RandRange(-2, 2);
            b->rnd[11] = Math_RandRange(-2, 2);
        }
    }
    return found;
}
