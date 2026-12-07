/** BorgTube_SpawnElementShip @ 0x800D1618 (GAME.OVL) [confirmed]
 * Creates with Ship_Create the model bgdrne (0x40, g80117144+0x5dc), bgsphr (0x80, +0x5e8) or bgtutu (0x800,
 * +0x5f4) at the node position (Model_NodeToWorld), hull 1000 and shields 3000 on 6 sides, installs Update and
 * callback; caller ActivateElement.
 */
#include "common.h"

#define FLD(t, p, o) (*(t *)((u8 *)(p) + (o)))

extern u8 *D_80117144;
extern s32 D_800569BC;
extern s16 D_8005C9DA[];
extern u8 BorgTube_OnElementShipDestroyed[];
extern u8 BorgTube_UpdateDrone[];
extern u8 BorgTube_UpdateSphere[];
extern u8 BorgTube_OnSpinnerHit[];
extern u8 BorgTube_UpdateDisabledSpinner[];
extern u8 BorgTube_UpdateSpinner[];
extern u8 Obj_DrawModel[];

extern void Model_NodeToWorld(void *model, void *node, s32 idx, s32 *out);
extern u8 *Ship_Create(s32 type, s32 x, s32 y, s32 z, s32 flag);
extern void Math_LookAtMatrix(s32 *a, s32 *b, void *out);
extern void memset_80042F00(void *p, s32 v, s32 n);
extern s32 Math_RandRange(s32 lo, s32 hi);
extern void Obj_RestoreTransform(void *ship, void *elem, void *owner, s32 off);

void BorgTube_SpawnElementShip(void *owner, u8 *elem) {
    s32 shipType;
    s32 variant;
    s32 handler;
    u8 *ship;
    s32 i;
    s32 pos[3];
    s32 up[3];
    s32 fwd[3];
    s32 v;
    s32 sh;
    s32 r0, r1, r2;
    s32 fl, mk;
    s32 odd;

    if (FLD(s32, elem, 0) == 0x40) {
        shipType = FLD(s32, D_80117144, 0x5DC);
        variant = FLD(s32, D_80117144, 0x5E0);
        handler = FLD(s32, D_80117144, 0x5E4);
    } else if (FLD(s32, elem, 0) == 0x80) {
        shipType = FLD(s32, D_80117144, 0x5E8);
        variant = FLD(s32, D_80117144, 0x5EC);
        handler = FLD(s32, D_80117144, 0x5F0);
    } else {
        shipType = FLD(s32, D_80117144, 0x5F4);
        variant = FLD(s32, D_80117144, 0x5F8) + 1;
        handler = FLD(s32, D_80117144, 0x5FC);
    }
    Model_NodeToWorld(FLD(void *, owner, 0), elem + 0x24, FLD(s32, elem, 0x58), pos);
    ship = Ship_Create(shipType, pos[0], pos[1], pos[2], 1);
    FLD(s32, ship, 0x100) |= 0x4000000;
    for (i = 0; i < 6; i++) {
        FLD(s16, FLD(u8 *, ship, 0), 8 + i * 2) = 3000;
        FLD(s16, FLD(u8 *, ship, 0), 0x18 + i * 2) = 3000;
        FLD(s32, FLD(u8 *, ship, 0), 0) = 1000;
    }
    up[0] = FLD(s16, elem, 8);
    up[1] = FLD(s16, elem, 0xE);
    up[2] = FLD(s16, elem, 0x14);
    r0 = FLD(s16, elem, 6);
    fwd[0] = -r0;
    r1 = FLD(s16, elem, 0xC);
    fwd[1] = -r1;
    r2 = FLD(s16, elem, 0x12);
    fwd[2] = -r2;
    if (FLD(s32, elem, 0) == 0x40 && FLD(s16, owner, 0x5A) >= 0x28) {
        fwd[0] = r0;
        fwd[1] = r1;
        fwd[2] = r2;
    }
    Math_LookAtMatrix(up, fwd, ship + 0x10C);
    FLD(s32, ship, 0x50) = (s32)BorgTube_OnElementShipDestroyed;
    FLD(s8, ship, 0xD) = variant;
    mk = 0x8004084;
    fl = FLD(s32, ship, 0xFC);
    fl |= 0x10000;
    fl |= mk;
    FLD(s32, ship, 0xFC) = fl;
    FLD(s32, ship, 0x100) |= 0x2000;
    memset_80042F00(ship + 0x68, 0, 0x4C);
    FLD(s32, FLD(u8 *, ship, 0), 0x50) = handler;
    FLD(s32, ship, 0x40) = (s32)Obj_DrawModel;
    FLD(void *, ship, 0x54) = owner;
    FLD(void *, ship, 0x58) = elem;
    FLD(s32, ship, 0x5C) = 0;
    FLD(s32, ship, 0x60) = Math_RandRange(0x3C, 0xF0);
    FLD(s32, ship, 0x64) = 0;
    switch (FLD(s32, elem, 0)) {
    case 0x40:
        FLD(s32, ship, 0x48) = (s32)BorgTube_UpdateDrone;
        if (FLD(u16, elem, 0x56) != 0) {
            Obj_RestoreTransform(ship, elem, owner, 0x34);
        }
        break;
    case 0x80:
        FLD(s32, ship, 0x48) = (s32)BorgTube_UpdateSphere;
        if (FLD(u16, elem, 0x56) != 0) {
            Obj_RestoreTransform(ship, elem, owner, 0x4C);
        }
        break;
    case 0x800:
        FLD(s32, ship, 0x50) = (s32)BorgTube_OnSpinnerHit;
        if (FLD(s32, elem, 0x38) > 999999) {
            FLD(s32, ship, 0x48) = (s32)BorgTube_UpdateDisabledSpinner;
        } else {
            FLD(s32, ship, 0x48) = (s32)BorgTube_UpdateSpinner;
        }
        break;
    }
    FLD(s32, ship, 0x38) = FLD(s32, elem, 0x34);
    FLD(s32, ship, 0x3C) = FLD(s32, elem, 0x38);
    FLD(void *, elem, 0x5C) = ship;
    v = D_8005C9DA[FLD(s16, ship, 0x160) * 50];
    FLD(s32, ship, 0xF8) = v;
    sh = FLD(s8, ship, 0xD);
    if (sh >= 0) {
        FLD(s32, ship, 0xF8) = v << sh;
    } else {
        FLD(s32, ship, 0xF8) = v >> -sh;
    }
    odd = D_800569BC & 1;
    FLD(s16, elem, 0x50) = 0;
    if (odd) {
        FLD(s16, elem, 0x52) = FLD(u16, FLD(u8 *, elem, 0x68), 4);
    } else {
        FLD(s16, elem, 0x52) = -FLD(u16, FLD(u8 *, elem, 0x68), 4);
    }
    FLD(u16, elem, 0x56) = FLD(u16, elem, 0x56) + 1;
    FLD(s32, elem, 0x60) = 0;
    FLD(s32, elem, 0x64) = 0;
}
