/** Trk_NextEngineMesh @ 0x80038410 (SLUS_009.24) [confirmed]
 * Returns the next ENGI record from the queue 0x80066A40 (index 0x80056A88 < count 0x80056A84, filled by
 * Trk_LoadEngi). Only caller: Trk_Finalize.
 */
#include "common.h"

s32 D_80056A84;
s32 D_80056A88;
extern s32 D_80066A40[];

s32 Trk_NextEngineMesh(void) {
    s32 idx = D_80056A88;
    s32 mesh;

    if (idx < D_80056A84) {
        mesh = D_80066A40[idx];
        idx += 1;
        D_80056A88 = idx;
    } else {
        mesh = D_80066A40[idx];
    }
    return mesh;
}
