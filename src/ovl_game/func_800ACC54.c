#include "common.h"
/** Obj_UpdateFollowParent @ 0x800ACC54 (GAME.OVL) [confirmed]
 * Installed by Obj_AttachToParent: if the parent +0x54 is not alive (+0xc==0) calls +0x4c, otherwise position
 * +0x14..+0x1c = parent + offset +0x58..+0x60.
 */

void Obj_UpdateFollowParent(void *arg0) {
    u8 *parent = *(u8 **)((u8 *)arg0 + 0x54);

    if (*(s8 *)(parent + 0xC) == 0) {
        ((void (*)(void *, void *))*(void **)((u8 *)arg0 + 0x4C))(arg0, parent);
        return;
    }
    *(s32 *)((u8 *)arg0 + 0x14) = *(s32 *)(parent + 0x14) + *(s32 *)((u8 *)arg0 + 0x58);
    *(s32 *)((u8 *)arg0 + 0x18) = *(s32 *)(parent + 0x18) + *(s32 *)((u8 *)arg0 + 0x5C);
    *(s32 *)((u8 *)arg0 + 0x1C) = *(s32 *)(parent + 0x1C) + *(s32 *)((u8 *)arg0 + 0x60);
}
