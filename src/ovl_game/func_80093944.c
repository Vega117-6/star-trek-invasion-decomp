/** Path_GetSegment @ 0x80093944 (GAME.OVL) [confirmed]
 * Node index from Path_GetNodeIndex; copies endpoints (+0,+0x10), tangents (+0x20,+0x30) and length (+0xf0) from
 * 80058cb4+idx*0xf4 into the buffer param_1; callers Ai_FollowPath, Cutscene_Start, Cutscene_Update.
 */
#include "common.h"

s32 Path_GetNodeIndex(s32);
extern u8 *D_80058CB4;

void Path_GetSegment(void *arg0, s32 arg1) {
    u8 *node;
    u8 *base;
    s32 idx;
    s32 part;

    idx = Path_GetNodeIndex(arg1) & 0xFFFF;
    part = idx * 15;
    base = D_80058CB4;
    node = base + ((part * 4 + idx) * 4);
    *(s32 *)((u8 *)arg0 + 0x00) = *(s32 *)(node + 0x00);
    *(s32 *)((u8 *)arg0 + 0x04) = *(s32 *)(node + 0x04);
    *(s32 *)((u8 *)arg0 + 0x08) = *(s32 *)(node + 0x08);
    *(s32 *)((u8 *)arg0 + 0x10) = *(s32 *)(node + 0x10);
    *(s32 *)((u8 *)arg0 + 0x14) = *(s32 *)(node + 0x14);
    *(s32 *)((u8 *)arg0 + 0x18) = *(s32 *)(node + 0x18);
    *(s32 *)((u8 *)arg0 + 0x20) = *(s32 *)(node + 0x20);
    *(s32 *)((u8 *)arg0 + 0x24) = *(s32 *)(node + 0x24);
    *(s32 *)((u8 *)arg0 + 0x28) = *(s32 *)(node + 0x28);
    *(s32 *)((u8 *)arg0 + 0x30) = *(s32 *)(node + 0x30);
    *(s32 *)((u8 *)arg0 + 0x34) = *(s32 *)(node + 0x34);
    *(s32 *)((u8 *)arg0 + 0x38) = *(s32 *)(node + 0x38);
    *(s32 *)((u8 *)arg0 + 0xF0) = *(s32 *)(node + 0xF0);
}
