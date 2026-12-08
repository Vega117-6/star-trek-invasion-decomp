#include "common.h"
/** Cloak_Update @ 0x8007DCB8 (GAME.OVL) [confirmed]
 * Verified: composes +0x134 = R(+0x60>>8)|G(+0x64>>8)<<8|B(+0x68>>8)<<16; state 0 = fade-in (45 frames, then
 * state 1), state 1 = hold (if +0x88==0 calls Player_DrainWeaponEnergy(state,0x3C) per frame and ends when
 * +0x128<1, otherwise counts down +0x88), state 2 = exit (at 0 calls +0x50 = Cloak_End); in states 0/1 a fire
 * button (short masks +0x40/+0x42 against DAT_80058c9c+8) calls Cloak_StartDecloak. Linked from Cloak_Start
 * (+0x48)
 */

typedef struct Ship {
    u8 pad0[0x40];
    s16 btnA;
    s16 btnB;
    u8 pad44[0x128 - 0x44];
    s32 energy;
    u8 pad12C[0x134 - 0x12C];
    s32 color;
    s32 value;
} Ship;

typedef struct Cloak {
    u8 pad0[0x50];
    void (*onDone)(struct Cloak *);
    Ship *ship;
    s32 unk58;
    s32 state;
    s32 x;
    s32 y;
    s32 z;
    u8 pad6C[0x78 - 0x6C];
    s32 vx;
    s32 vy;
    s32 vz;
    u16 timer;
    s16 delta;
    s16 hold;
} Cloak;

typedef struct Input {
    u8 pad0[8];
    s32 mask;
} Input;

extern void Cloak_StartDecloak(Ship *ship);
extern void Player_DrainWeaponEnergy(Ship *ship, s32 amount);
extern Input *D_80058C9C;

void Cloak_Update(Cloak *cloak) {
    Ship *ship;
    struct { s32 a; s32 b; s32 state; } *pstate;
    s32 mask;

    pstate = (void *)((u8 *)cloak + 0x54);
    ship = cloak->ship;
    ship->color = (cloak->x >> 8) + ((cloak->y >> 8) << 8) + ((cloak->z >> 8) << 16);
    switch (cloak->state) {
    case 0:
        cloak->x += cloak->vx;
        cloak->y += cloak->vy;
        cloak->z += cloak->vz;
        ship->value += cloak->delta;
        cloak->timer--;
        if ((cloak->timer << 16) <= 0) {
            cloak->state = 1;
        }
        break;
    case 1:
        if (cloak->hold != 0) {
            cloak->hold--;
            if ((cloak->hold << 16) <= 0) {
                Cloak_StartDecloak(ship);
            }
        } else {
            Player_DrainWeaponEnergy(ship, 60);
            if (ship->energy <= 0) {
                Cloak_StartDecloak(ship);
            }
        }
        break;
    case 2:
        cloak->x += cloak->vx;
        cloak->y += cloak->vy;
        cloak->z += cloak->vz;
        ship->value += cloak->delta;
        cloak->timer--;
        if ((cloak->timer << 16) <= 0) {
            cloak->onDone(cloak);
        }
        break;
    }
    if (pstate->state != 2) {
        if ((D_80058C9C->mask & ship->btnA) != 0 || (D_80058C9C->mask & ship->btnB) != 0) {
            Cloak_StartDecloak(ship);
        }
    }
}
