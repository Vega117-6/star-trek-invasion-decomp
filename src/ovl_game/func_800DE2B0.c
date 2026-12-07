/** Gate_SetCurrent @ 0x800DE2B0 (GAME.OVL) [confirmed]
 * Zeroes ext+8..+0x12 and ext+0x18..+0x22 and the counter +0x58 of the previous gate (8011E0EC), then installs
 * the new one: update +0x48 = 800DDE74, flag +0x100 |= 0x4000000, ext+8..+0x12 = 1, ext+0x18..+0x22 =
 * 4000,3000,2000,1000,0,0, ext+0 = -500, and saves the player's initial side in 8011DE68/8011E100 (second object
 * in 8011DE70/74); callers script commands 98 and 99.
 */
#include "common.h"

typedef struct { s32 dist; s32 pad4; s16 lit[8]; s16 delay[6]; } GateData;
typedef struct { GateData *data; u8 pad4[0x44]; void (*update)(void); u8 pad4c[0xC]; s32 f58; u8 pad5c[0xA4]; s32 flags; } Gate;
extern Gate *D_8011E0EC;
extern void *g_PlayerShips;
extern s32 D_80118874;
extern s32 D_8011DE68;
extern s32 D_8011DE70;
extern s32 D_8011DE74;
extern s32 D_8011E100;
extern s32 D_8011E1E8;
extern s16 D_8011E22C;
void Gate_UpdateGlowAndCrossing(void);
s32 Gate_GetSideOfObject(Gate *gate, s32 obj);

void Gate_SetCurrent(Gate *gate)
{
    Gate *old;
    s32 i;
    s32 side;
    s32 s2;

    if (D_8011E0EC != NULL) {
        i = 0;
        old = D_8011E0EC;
        for (; i < 6; i++) {
            old->data->lit[i] = 0;
            old->data->delay[i] = 0;
        }
        D_8011E0EC->f58 = 0;
    }
    D_8011E0EC = gate;
    if (gate != NULL) {
        gate->update = Gate_UpdateGlowAndCrossing;
        gate->flags |= 0x04000000;
        gate->data->lit[0] = 1;
        gate->data->lit[1] = 1;
        gate->data->lit[2] = 1;
        gate->data->lit[3] = 1;
        gate->data->lit[4] = 1;
        gate->data->lit[5] = 1;
        gate->data->delay[0] = 4000;
        gate->data->delay[1] = 3000;
        gate->data->delay[2] = 2000;
        gate->data->delay[3] = 1000;
        gate->data->delay[4] = 0;
        gate->data->delay[5] = 0;
        D_80118874 = 0;
        gate->data->dist = -500;
        side = Gate_GetSideOfObject(gate, (s32)g_PlayerShips);
        D_8011DE68 = side;
        D_8011E100 = side;
        D_8011DE74 = -1;
        D_8011DE70 = -1;
        if (D_8011E22C != 0 && D_8011E1E8 != 0) {
            D_80118874 = D_8011E1E8;
        } else {
            D_8011DE74 = -1;
            D_8011DE70 = -1;
        }
        s2 = -1;
        if (D_80118874 != 0) {
            s2 = Gate_GetSideOfObject(D_8011E0EC, D_80118874);
        }
        *(volatile s32 *)&D_8011DE74 = s2;
        *(volatile s32 *)&D_8011DE70 = s2;
        (*(Gate * volatile *)&D_8011E0EC)->f58 = 0;
    }
}
