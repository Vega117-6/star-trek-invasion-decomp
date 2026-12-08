#include "common.h"
/** Obj_GetFirstPartData @ 0x800D2150 (GAME.OVL) [guessed]
 * If (8005C9C4[model obj+0x160]+0x20) is non-null returns *(*(obj+0x144)+4)+4 (second field of the first part
 * entry, array obj+0x144 with step 0x10 as in Obj_SpinSubMeshes), otherwise 0; sole caller Borg_UpdateState6,
 * meaning of field +4 not identified.
 */

extern void *D_8005C9C4;

s32 Obj_GetFirstPartData(void *obj) {
    s16 index = *(s16 *)((u8 *)obj + 0x160);
    void *slot = *(void **)((u8 *)&D_8005C9C4 + index * 100);

    if (*(s32 *)((u8 *)slot + 0x20) == 0) {
        return 0;
    }
    return *(s32 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)obj + 0x144) + 4) + 4);
}
