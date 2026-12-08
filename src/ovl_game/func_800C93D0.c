#include "common.h"
/** Versus_ResetRound @ 0x800C93D0 (GAME.OVL) [confirmed]
 * Read: zeroes the score and statistics of the two players (0x8005BE50.., step 0x1C0), timer 0x8011DAE6 =
 * 0x8011DAEC and the first time creates bot 0x8005BD32 with Versus_SpawnBotShip.
 */

extern u8 D_8005BD30;
extern u8 D_8005BD32;
extern u8 D_8005BE50;
extern u8 D_8005BE53;
extern s32 D_8005BE58;
extern s32 D_8005BF2C;
extern u8 D_8005BE84;
extern u8 D_8005BE98;
extern u8 D_8005BEAC;
extern u8 D_8005BEC0;
extern u16 D_8011DAE6;
extern s16 D_8011DAE8;
extern s16 D_8011DAEA;
extern u16 D_8011DAEC;
extern s16 D_8011DAEE;
extern s16 D_8011DAF4;

void Versus_SpawnBotShip(void);

void Versus_ResetRound(void) {
    s32 i;
    s32 off;
    u16 resetA;
    u16 resetB;

    i = 0;
    resetA = 0x118;
    resetB = 0xA0;
    off = 0;
    for (i = 0; i < 2; i++) {
        *(u16 *)((u8 *)&D_8005BE50 + off) = 0;
        *(s32 *)((u8 *)&D_8005BE58 + off) = 0;
        *(u8 *)((u8 *)&D_8005BE53 + off) = 0;
        *(s32 *)((u8 *)&D_8005BF2C + off) = 0;
        *(u16 *)((u8 *)&D_8005BE84 + off) = resetA;
        *(u16 *)((u8 *)&D_8005BE98 + off) = resetA;
        *(u16 *)((u8 *)&D_8005BEAC + off) = resetB;
        *(u16 *)((u8 *)&D_8005BEC0 + off) = resetB;
        off += 0x1C0;
    }

    D_8011DAEA = 0;
    D_8011DAE8 = 0;
    D_8011DAF4 = 0;
    D_8011DAE6 = D_8011DAEC;

    if (D_8011DAEE == 0) {
        if (D_8005BD30 != 0) {
            for (i = 0; i < (s32)D_8005BD32; i++) {
                Versus_SpawnBotShip();
            }
        }
        D_8011DAEE = 1;
    }
}
