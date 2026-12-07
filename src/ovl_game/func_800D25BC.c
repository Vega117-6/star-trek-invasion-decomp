/** Borg_UpdateStateExitTubeEnd @ 0x800D25BC (GAME.OVL) [confirmed]
 * State 6 on tube 8011dd58: at node 0x2e Obj_SetNodeSpin(ship,0,1,0x200) if part data is missing, at node 0x2f
 * Mission_PostShipEvent(event 0x25), frees the objects +0x594/+0x598 (callback +0x4c), deactivates the elements,
 * Borg_EmptyHook and ->1; ->1 also if 8011ddb2==-1.
 */
#include "common.h"

extern void BorgTube_UpdatePlayerNode(void *node);
extern s32 Obj_GetFirstPartData(void *obj);
extern void Obj_SetNodeSpin(void *obj, s32 axis, s32 flag, s32 speed);
extern void Mission_PostShipEvent(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
extern void BorgTube_DeactivateAllElements(s16 *elements);
extern void Borg_EmptyHook(void);
extern s32 D_8011DD58;
extern s16 D_8011DDB2[];
extern void *D_80117144;
extern void *D_80058C98;
s32 Borg_UpdateStateExitTubeEnd(void) {
    void *obj;
    void *callback;
    s32 ret;

    BorgTube_UpdatePlayerNode(&D_8011DD58);
    if (D_8011DDB2[0] == -1) {
        return 1;
    }
    if ((D_8011DDB2[0] == 0x2E) && (Obj_GetFirstPartData(*(void **)((u8 *)D_80117144 + 0x5C4)) == 0)) {
        Obj_SetNodeSpin(*(void **)((u8 *)D_80117144 + 0x5C4), 0, 1, 0x200);
    }
    if (D_8011DDB2[0] == 0x2F) {
    obj = *(void **)((u8 *)D_80058C98 + 4);
    obj = *(void **)obj;
    Mission_PostShipEvent(*(s32 *)((u8 *)obj + 0x50), 0x25, 0, 0, 0);
    callback = *(void **)((u8 *)D_80117144 + 0x598);
    if (callback != NULL) {
        ((void (*)(void *))(*(s32 *)((u8 *)callback + 0x4C)))(callback);
        *(void **)((u8 *)D_80117144 + 0x598) = NULL;
    }
    callback = *(void **)((u8 *)D_80117144 + 0x594);
    if (callback != NULL) {
        ((void (*)(void *))(*(s32 *)((u8 *)callback + 0x4C)))(callback);
        *(s32 *)((u8 *)D_80117144 + 0x594) = 0;
    }
    BorgTube_DeactivateAllElements((s16 *)((u8 *)D_8011DDB2 - 0x5A));
    Borg_EmptyHook();
        return 1;
    }
    return 6;
}
