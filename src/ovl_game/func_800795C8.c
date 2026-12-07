/** Player_ReadFlightButtons @ 0x800795C8 (GAME.OVL) [confirmed]
 * Switch on scheme 8005bd2c: 0-2 digital, 3/5 analog (Player_ReadAnalogStick), 4 dual stick; masks state+0x48
 * and 0x4a yaw, 0x4c and 0x4e pitch, 0x54 and 0x56 roll, 0x50 accel, 0x52 brake, 0x68 and 0x6a maneuvers against
 * 80058c9c[0]/[2] (pressed/edge) written to the flags 8011ac24 b400 b3fe a5c0 b3e4 b3fc ab90 a5d8 ac12 ab80 b3fa
 * ac26 b402 b3f8; ac10/ac14 = active pitch/yaw.
 */
#include "common.h"

typedef struct PlayerPad {
    u8 pad0[0x48];
    s16 f48;
    s16 f4A;
    s16 f4C;
    s16 f4E;
    u16 f50;
    u16 f52;
    u16 f54;
    u16 f56;
    u8 pad58[0x10];
    u16 f68;
    u16 f6A;
} PlayerPad;

typedef struct AnalogState {
    u8 b0, b1, b2, b3;
    u8 b4, b5, b6, b7;
    u8 b8, b9, bA, bB;
} AnalogState;

extern void Player_ReadAnalogStick(AnalogState *a);

typedef struct PadState {
    u32 held;
    u32 f4;
    u32 pressed;
} PadState;

extern PadState *D_80058C9C;
extern s16 D_80058DCC;
extern s16 D_8005BD2C[];
extern AnalogState D_8005C2E8[];
extern s16 D_8011AC10;
extern s16 D_8011AC14;
extern u16 D_8011AC24;
extern u16 D_8011B400;
extern u16 D_8011B3FE;
extern u16 D_8011A5C0;
extern u16 D_8011B3E4;
extern u16 D_8011B3FC;
extern u16 D_8011AB90;
extern u16 D_8011A5D8;
extern u16 D_8011AC12;
extern u16 D_8011AB80;
extern u16 D_8011B3FA;
extern u16 D_8011AC26;
extern u16 D_8011B402;
extern u16 D_8011B3F8;
extern s16 D_8011A5DC[];

void Player_ReadFlightButtons(PlayerPad *p) {
    AnalogState *an;

    an = &D_8005C2E8[D_80058DCC];
    if ((D_80058C9C->held & p->f4C) || (D_80058C9C->held & p->f4E)) {
        D_8011AC10 = 1;
    } else {
        D_8011AC10 = 0;
    }
    if ((D_80058C9C->held & p->f48) || (D_80058C9C->held & p->f4A)) {
        D_8011AC14 = 1;
    } else {
        D_8011AC14 = 0;
    }
    switch (D_8005BD2C[D_80058DCC]) {
    case 0:
    case 1:
    case 2:
        D_8011AC24 = (u16)p->f4C & D_80058C9C->held;
        D_8011B400 = (u16)p->f4E & D_80058C9C->held;
        D_8011B3FE = (u16)p->f48 & D_80058C9C->held;
        D_8011A5C0 = (u16)p->f4A & D_80058C9C->held;
        D_8011B3E4 = p->f54 & D_80058C9C->held;
        D_8011B3FC = p->f56 & D_80058C9C->held;
        D_8011AB90 = p->f50 & D_80058C9C->held;
        D_8011A5D8 = p->f50 & D_80058C9C->pressed;
        D_8011AC12 = p->f52 & D_80058C9C->held;
        D_8011AB80 = p->f52 & D_80058C9C->pressed;
        D_8011B3FA = p->f68 & D_80058C9C->held;
        D_8011AC26 = p->f68 & D_80058C9C->pressed;
        D_8011B402 = p->f6A & D_80058C9C->held;
        D_8011B3F8 = p->f6A & D_80058C9C->pressed;
        break;
    case 3:
    case 5:
        Player_ReadAnalogStick(an);
        if (D_8005BD2C[D_80058DCC] == 5) {
            D_8011AC24 ^= D_8011B400;
            D_8011B400 ^= D_8011AC24;
            D_8011AC24 ^= D_8011B400;
        }
        D_8011B3E4 = p->f54 & D_80058C9C->held;
        D_8011B3FC = p->f56 & D_80058C9C->held;
        D_8011AB90 = p->f50 & D_80058C9C->held;
        D_8011A5D8 = p->f50 & D_80058C9C->pressed;
        D_8011AC12 = p->f52 & D_80058C9C->held;
        D_8011AB80 = p->f52 & D_80058C9C->pressed;
        D_8011B3FA = p->f68 & D_80058C9C->held;
        D_8011AC26 = p->f68 & D_80058C9C->pressed;
        D_8011B402 = p->f6A & D_80058C9C->held;
        D_8011B3F8 = p->f6A & D_80058C9C->pressed;
        break;
    case 4:
        Player_ReadAnalogStick(an);
        D_8011B3FA = 0;
        D_8011AC26 = 0;
        D_8011A5DC[D_80058DCC] = 0;
        if (an->b8) {
            if (an->b3) {
                D_8011B3FA = 1;
                D_8011AC26 = 1;
            }
            D_8011B3E4 = 1;
        } else {
            D_8011B3E4 = 0;
        }
        D_8011B402 = 0;
        D_8011B3F8 = 0;
        if (an->b9) {
            if (an->b3) {
                D_8011B402 = 1;
                D_8011B3F8 = 1;
            }
            D_8011B3FC = 1;
        } else {
            D_8011B3FC = 0;
        }
        D_8011A5D8 = 0;
        D_8011AB90 = 0;
        if (an->bA) {
            D_8011AB90 = 1;
            if (an->b3 && D_8011A5DC[D_80058DCC] == 0) {
                D_8011A5D8 = 1;
            }
            D_8011A5DC[D_80058DCC] = 1;
        }
        D_8011AB80 = 0;
        D_8011AC12 = 0;
        if (an->bB) {
            D_8011AC12 = 1;
            if (an->b3 && D_8011A5DC[D_80058DCC] == 0) {
                D_8011AB80 = 1;
            }
            D_8011A5DC[D_80058DCC] = 1;
        }
        break;
    }
}
