#include "common.h"
/** Obj_UnregisterEngineMesh @ 0x80038D20 (SLUS_009.24) [confirmed]
 * Removes the object from 0x80066988 by replacing it with the last element and decrementing 0x80056A80. Called
 * from Obj_Destroy and Obj_RegisterEngineMesh.
 */

s32 D_80056A80;
extern s32 D_80066988[];

void Obj_UnregisterEngineMesh(s32 mesh) {
    s32 unused[2];
    s32 *last;
    s32 tmp;
    s32 count;
    s32 i;

    count = D_80056A80;
    i = 0;
    if (count > 0) {
        do {
            if (D_80066988[i] == mesh) {
                last = &D_80066988[count - 1];
                tmp = *last;
                D_80056A80 = count - 1;
                D_80066988[i] = tmp;
                *last = 0;
            }
            i++;
            count = D_80056A80;
        } while (i < count);
    }
}
