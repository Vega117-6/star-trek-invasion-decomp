/** Player_MoveShip @ 0x800776C0 (GAME.OVL) [confirmed]
 * Copies pos +0x14 to +0x20; velocity = state+0xE4 + state+0xD0 + (ext+0x2c>>8) forward along the Z column
 * (+0x110/+0x116/+0x11c) >>12; lateral state+0xF8 or +0x10C along the X column (+0x10c/+0x112/+0x118); skips if
 * obj+0x100 bit 0x400000; called by Game_Main and Decoy_Update.
 */
#include "common.h"

typedef struct ShipOwner {
    u8 pad[0x2C];
    s32 speedScale;
} ShipOwner;

typedef struct Ship {
    ShipOwner *owner;
    u8 pad04[0x10];
    s32 x, y, z;
    s32 prevX, prevY, prevZ;
    u8 pad2C[0xD4];
    s32 flags;
    u8 pad104[8];
    s16 dirB_x;
    s16 dirA_x;
    s16 dirA_xx;
    s16 dirA_y;
    s16 dirB_y;
    s16 dirB_yy;
    s16 dirB_z;
    s16 dirA_z;
    s16 dirB_zz;
} Ship;

typedef struct Slot {
    u8 pad00[0x98];
    s16 speed;
    s16 boost;
    u8 pad9C[0x34];
    u16 baseA;
    u8 padD2[0x12];
    u16 baseB;
    u8 padE6[0x12];
    u16 boostDefault;
    u8 padFA[0x12];
    s16 boostOverride;
    u8 pad10E[0xB2];
} Slot;

extern s32 D_80058DB4[];
extern Slot D_8005BDA8[];
extern s32 D_8011AB94;
extern s32 D_8011A5C8;
extern s32 D_8011A5CC;
extern s32 D_8011A5D0;

extern void Math_NormalizeVector(s32 *a, s32 *out);
extern void Math_LookAtMatrix(s32 *a, s32 *b, void *out);

void Player_MoveShip(Ship *ship, s32 index) {
    s32 v[3];
    s32 w[3];
    Slot *slot;
    s16 speed;
    s16 boost;

    ship->prevX = ship->x;
    ship->prevY = ship->y;
    ship->prevZ = ship->z;
    if (!(ship->flags & 0x400000)) {
        slot = &D_8005BDA8[index];
        speed = slot->baseA + (ship->owner->speedScale >> 8) + slot->baseB;
        slot->speed = speed;
        ship->x += (ship->dirA_xx * speed) >> 12;
        ship->y += (ship->dirB_yy * slot->speed) >> 12;
        ship->z += (ship->dirB_zz * slot->speed) >> 12;
        slot->boost = slot->boostDefault;
        boost = slot->boostOverride;
        if (boost != 0) {
            slot->boost = boost;
        }
        if (slot->boost != 0) {
            ship->x += (ship->dirB_x * slot->boost) >> 12;
            ship->y += (ship->dirA_y * slot->boost) >> 12;
            ship->z += (ship->dirB_z * slot->boost) >> 12;
        }
        if (D_80058DB4[0] != 0) {
            v[0] = ship->dirA_xx;
            v[1] = ship->dirB_yy;
            v[2] = ship->dirB_zz;
            Math_NormalizeVector(D_80058DB4 - 4, w);
            w[0] = -w[0];
            w[1] = -w[1];
            w[2] = -w[2];
            w[0] = -(ship->dirA_x + ((w[0] - ship->dirA_x) >> 6));
            w[1] = -(ship->dirB_y + ((w[1] - ship->dirB_y) >> 6));
            w[2] = -(ship->dirA_z + ((w[2] - ship->dirA_z) >> 6));
            Math_LookAtMatrix(v, w, &ship->dirB_x);
        }
        if (D_8011AB94 != 0) {
            *(volatile s32 *)&ship->x = D_8011A5C8;
            *(volatile s32 *)&ship->y = D_8011A5CC;
            *(volatile s32 *)&ship->z = D_8011A5D0;
        }
    }
}
