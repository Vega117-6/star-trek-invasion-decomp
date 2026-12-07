/** Model_FreeMeshTable @ 0x8002AF74 (SLUS_009.24) [confirmed]
 * Mem_FreeAndClear on the first 0x800569E8 entries (8-byte stride) of the global mesh table 0x8005C4D8. Only
 * caller: Model_FreeAll. Previously Trk_FreeMeshTable: the table is used by models (8-byte vertices, see
 * Obj_AddBlinkLight), not only by TRK.
 */
#include "common.h"

typedef struct { void *ptr; s32 unk4; } MeshEntry;
void Mem_FreeAndClear(void *p);
s32 D_800569E8;
extern MeshEntry D_8005C4D8[];
void Model_FreeMeshTable(void) {
    s32 i;
    for (i = 0; i < D_800569E8; i++) {
        Mem_FreeAndClear(&D_8005C4D8[i]);
    }
}
