/** Borg_UpdateLevel @ 0x800D2960 (GAME.OVL) [confirmed]
 * From Game_Main if DAT_80058de4!=0: saves the previous state (+0x67c), switch on 80117144+0x678 (1..8,
 * 9=stopped) to 800d20c4/2030/2368/24b4/252c/25bc/283c/28e8, then projectile collisions, player ship and
 * BorgTube_UpdateActiveElements for tubes 8011de08 and 8011dd58.
 */
#include "common.h"

extern s16 D_80058DE4;
extern u8 *D_80117144;
extern s16 D_8011DE62;
extern s16 D_8011DDB2;
extern u8 D_8011A1E4[];
extern u8 D_8011DE08[];
extern u8 D_8011DD58[];
extern s32 Borg_UpdateStateOutsideTubes(void);
extern s32 Borg_UpdateStateAfterEntryTube(void);
extern s32 Borg_UpdateStateEntryTubeStart(void);
extern s32 Borg_UpdateStateEntryTubeInner(void);
extern s32 Borg_UpdateStateCoreBattle(void);
extern s32 Borg_UpdateStateExitTubeEnd(void);
extern s32 Borg_UpdateStateExitTubeMiddle(void);
extern s32 Borg_UpdateStateExitTubeStart(void);
extern void BorgTube_CollideNodesWithProjectiles(void *t, s32 p);
extern void Borg_CollidePlayerShip(void *t);
extern void BorgTube_UpdateActiveElements(void *t, s32 a, s32 b);
void Borg_UpdateLevel(void) {
    s32 a, b;
    s32 state;
    if (D_80058DE4 != 0) {
        *(s32 *)(D_80117144 + 0x67C) = *(s32 *)(D_80117144 + 0x678);
        a = D_8011DE62;
        b = D_8011DDB2;
        state = *(s32 *)(D_80117144 + 0x678);
        switch (state) {
        case 1: *(s32 *)(D_80117144 + 0x678) = Borg_UpdateStateOutsideTubes(); break;
        case 2: *(s32 *)(D_80117144 + 0x678) = Borg_UpdateStateAfterEntryTube(); break;
        case 3: *(s32 *)(D_80117144 + 0x678) = Borg_UpdateStateEntryTubeStart(); break;
        case 4: *(s32 *)(D_80117144 + 0x678) = Borg_UpdateStateEntryTubeInner(); break;
        case 5: *(s32 *)(D_80117144 + 0x678) = Borg_UpdateStateCoreBattle(); break;
        case 6: *(s32 *)(D_80117144 + 0x678) = Borg_UpdateStateExitTubeEnd(); break;
        case 7: *(s32 *)(D_80117144 + 0x678) = Borg_UpdateStateExitTubeMiddle(); break;
        case 8: *(s32 *)(D_80117144 + 0x678) = Borg_UpdateStateExitTubeStart(); break;
        case 9: break;
        }
        BorgTube_CollideNodesWithProjectiles(D_8011DE08, *(s32 *)D_8011A1E4);
        BorgTube_CollideNodesWithProjectiles(D_8011DD58, *(s32 *)D_8011A1E4);
        Borg_CollidePlayerShip(D_8011DE08);
        Borg_CollidePlayerShip(D_8011DD58);
        BorgTube_UpdateActiveElements(D_8011DE08, a, D_8011DE62);
        BorgTube_UpdateActiveElements(D_8011DD58, b, D_8011DDB2);
    }
}
