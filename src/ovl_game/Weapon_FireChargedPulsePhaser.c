#include "common.h"
/** Weapon_FireChargedPulsePhaser @ 0x800FA8C4 (GAME.OVL) [confirmed]
 * Read: WeaponCharge_Stop, ShieldBubble_Start(ship,viewport), bubble reserve 8005BF20[p] = table +0x28
 * (docs/ships.md 3.1), sounds 0x7E x3 and 0xAE.
 */

typedef struct Ship { u8 pad0[0xFC]; u32 flags; } Ship;
typedef struct Slot { s32 f0; u8 pad[0x1BC]; } Slot;
typedef struct Pulse { u8 pad0[8]; s32 type; } Pulse;
typedef struct WeaponDef { u8 pad0[0x28]; u16 charge; u8 pad2A[0xA]; } WeaponDef;
extern s16 D_80058DCC;
extern Slot D_8005BDC4[];
extern Slot D_8005BF20[];
extern WeaponDef *D_8011C308;
extern void WeaponCharge_Stop(Ship *s);
extern void ShieldBubble_Start(Ship *s, void *p);
extern void Snd_Play(s32 id, s32 pan);

void Weapon_FireChargedPulsePhaser(Ship *ship, Pulse *pulse) {
    void *target;
    if (ship->flags & 0x60000) {
        target = &D_8005BDC4[D_80058DCC];
    } else {
        target = (u8 *)ship + 0x10C;
    }
    WeaponCharge_Stop(ship);
    ShieldBubble_Start(ship, target);
    D_8005BF20[D_80058DCC].f0 = D_8011C308[pulse->type].charge;
    Snd_Play(0x7E, 0xF);
    Snd_Play(0x7E, 0xF);
    Snd_Play(0x7E, 0xF);
    Snd_Play(0xAE, 0xF);
}
