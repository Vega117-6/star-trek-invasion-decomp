#include "common.h"
/** Versus_StartMatchEnd @ 0x800C94FC (GAME.OVL) [confirmed]
 * Read: makes the two ships invulnerable (bit 0x800000 in +0xFC), saves the winner in 0x8011DAF8, state 3, turns
 * off lock mode and installs a callback with a 0x78-frame timer; called by Player_OnShipDestroyed.
 */

typedef struct Ship { u8 pad0[0x48]; void (*update)(void); u8 pad1[0xB8 - 0x4C]; s32 timer; u8 pad2[0xFC - 0xBC]; u32 flags; } Ship;
typedef struct PlayerState { u8 pad0[0xC]; s16 lockMode; u8 pad1[0x1C0 - 0xE]; } PlayerState;
extern Ship *g_PlayerShips;
extern Ship *D_80115ED8;
extern PlayerState D_8005BDA8[];
extern s16 D_8011DAF8[];
extern s16 D_8011DAF0[];
extern void Player_DisableLockMode(s32 idx);
extern void Versus_UpdateDestroyedPlayer(void);
void Versus_StartMatchEnd(Ship *ship) {
    g_PlayerShips->flags |= 0x800000;
    D_80115ED8->flags |= 0x800000;
    D_8011DAF8[0] = ship != g_PlayerShips;
    D_8011DAF0[0] = 3;
    if (D_8005BDA8[0].lockMode == 1) Player_DisableLockMode(0);
    if (D_8005BDA8[1].lockMode == 1) Player_DisableLockMode(1);
    ship->timer = 0x78;
    ship->update = Versus_UpdateDestroyedPlayer;
}
