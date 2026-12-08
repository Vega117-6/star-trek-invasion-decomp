#include "common.h"
/** Weapon_ApplyFireRates @ 0x8007C0A4 (GAME.OVL) [confirmed]
 * Read: for the selected primary and secondary (8005BE32 / 8005BE36) reads entry 8011C308+id*0x34 and passes
 * +0x10 (cooldown) and +6 (autofire period) to Pad_SetRepeatA/B; copies +0x10 to 8011A118/8011A11C.
 */

struct WeaponDef {
    u8 pad0[6];
    s16 f6;
    u8 pad8[8];
    s16 f10;
    u8 pad12[0x34 - 0x12];
};
struct Slot {
    u8 pad0[8];
    s32 weapon;
    u8 padC[0x20 - 0xC];
};
struct SlotB {
    u8 pad0[8];
    s32 weapon;
    u8 padC[0x2C - 0xC];
};
struct Ship {
    u8 pad0[0x8A];
    s16 primary;
    u8 pad8C[2];
    s16 secondary;
    u8 pad90[0x1C0 - 0x90];
};
struct PadRep {
    u8 data[0x2C];
};
extern struct Ship D_8005BDA8[];
extern struct PadRep D_8011A108[];
extern u16 D_8011A118[];
extern u16 D_8011A11C[];
extern struct Slot D_8011A5E0[][15];
extern struct SlotB D_8011AC28[][15];
extern struct WeaponDef *D_8011C308;

void Pad_SetRepeatA(void *, s16, s16);
void Pad_SetRepeatB(void *, s16, s16);

void Weapon_ApplyFireRates(s32 arg0) {
    struct Ship *ship;
    struct Slot *slot;
    struct SlotB *slotB;
    struct PadRep *pad;

    ship = &D_8005BDA8[arg0];
    slot = &D_8011A5E0[arg0][ship->primary];
    pad = &D_8011A108[arg0];
    Pad_SetRepeatA(pad, D_8011C308[slot->weapon].f10, D_8011C308[slot->weapon].f6);
    D_8011A118[arg0 * 22] = D_8011C308[slot->weapon].f10;
    slotB = &D_8011AC28[arg0][ship->secondary];
    Pad_SetRepeatB(pad, D_8011C308[slotB->weapon].f10, D_8011C308[slotB->weapon].f6);
    D_8011A11C[arg0 * 22] = D_8011C308[slotB->weapon].f10;
}
