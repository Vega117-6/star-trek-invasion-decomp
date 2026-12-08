#include "common.h"
/** Borg_UpdateStateExitTubeMiddle @ 0x800D283C (GAME.OVL) [confirmed]
 * State 7 on tube 8011dd58: at node 0x1e Obj_SetNodeSpin(ship,0,0,0x400), at node 0x2d restores
 * +0x40=Obj_DrawModel, DAT_80056a9c=1, installs +0x48=Borg_UpdateCoreExplosions and ->6.
 */

extern u8 D_8011DD58[];
extern s16 D_8011DDB2;
extern u8 *D_80117144;
extern s32 D_80056A9C;

void BorgTube_UpdatePlayerNode(void *node);
void Obj_SetNodeSpin(void *node, s32 axisX, s32 axisY, s32 speed);
void Obj_DrawModel(void);
void Borg_UpdateCoreExplosions(void);

s32 Borg_UpdateStateExitTubeMiddle(void) {
    u8 *node;
    s16 state;

    BorgTube_UpdatePlayerNode(D_8011DD58);
    state = D_8011DDB2;
    if (state == 0x1E) {
        Obj_SetNodeSpin(*(void **)(D_80117144 + 0x5C4), 0, 0, 0x400);
    }
    state = D_8011DDB2;
    if (state == 0x2D) {
        *(void **)(*(u8 **)(D_80117144 + 0x5C4) + 0x40) = (void *)Obj_DrawModel;
        node = *(u8 **)(D_80117144 + 0x5C4);
        D_80056A9C = 1;
        *(void **)(node + 0x48) = (void *)Borg_UpdateCoreExplosions;
        return 6;
    }
    return 7;
}
