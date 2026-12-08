#include "common.h"
/** Obj_UpdateModelAnims @ 0x8001A4A0 (SLUS_009.24) [confirmed]
 * model parts at (0x8005C9C4+idx*100) with short count at 0x8005C9C0+idx*100, stride 0x3C; calls
 * Anim_UpdateNode(part, obj+0x144+i*0x10); called from Obj_Create, Obj_DrawModel and Obj_UpdateAllAnims.
 */

extern s32 D_8005C9B0;
void Anim_UpdateNode(void *, s32);

void Obj_UpdateModelAnims(void *arg0) {
    u8 *entry;
    u8 *node;
    s32 params;
    s32 i;

    entry = (u8 *)&D_8005C9B0 + (*(s16 *)((u8 *)arg0 + 0x160) * 0x64);
    node = *(u8 **)(entry + 0x14);
    if (*(s32 *)(node + 0x20) != 0) {
        params = *(s32 *)((u8 *)arg0 + 0x144);
        for (i = 0; i < *(s16 *)(entry + 0x10); i++) {
            Anim_UpdateNode(node, params);
            node += 0x3C;
            params += 0x10;
        }
    }
}
