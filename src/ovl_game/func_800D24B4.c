#include "common.h"
/** Borg_UpdateStateEntryTubeInner @ 0x800D24B4 (GAME.OVL) [confirmed]
 * State 4: ->3 (restores +0x40=Obj_DrawModel) if 8011de62<2; at node 0x67 calls Borg_StartCoreBattle 801095b4
 * and goes to 5; otherwise stays at 4.
 */

extern void BorgTube_UpdatePlayerNode(void *node);
extern void Borg_StartCoreBattle(void);
extern void Obj_DrawModel(void *obj);
extern void *D_80117144;
extern u8 D_8011DE08[];
extern s16 D_8011DE62;

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))

s32 Borg_UpdateStateEntryTubeInner(void) {
    s32 state;

    BorgTube_UpdatePlayerNode(D_8011DE08);
    state = D_8011DE62;
    if (state < 2) {
        FIELD(FIELD(D_80117144, void *, 0x5C4), void *, 0x40) = (void *)Obj_DrawModel;
        return 3;
    }
    if (state == 0x67) {
        Borg_StartCoreBattle();
        return 5;
    }
    return 4;
}
