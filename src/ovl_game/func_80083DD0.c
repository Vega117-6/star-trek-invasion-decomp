/** Ship_LocalToWorldScaled @ 0x80083DD0 (GAME.OVL) [confirmed]
 * Read: ApplyMatrixLV(+0x10c), then Ship_ScaleByModelShift and adds ship pos +0x14..1C.
 */
#include "common.h"

extern void ApplyMatrixLV(void *matrix, s32 arg1, void *arg2);
extern void Ship_ScaleByModelShift(void *ship, void *out);

void Ship_LocalToWorldScaled(void *arg0, s32 arg1, void *arg2) {
    s32 *out = arg2;

    ApplyMatrixLV((u8 *) arg0 + 0x10C, arg1, arg2);
    Ship_ScaleByModelShift(arg0, arg2);
    out[0] = out[0] + *(s32 *) ((u8 *) arg0 + 0x14);
    out[1] = out[1] + *(s32 *) ((u8 *) arg0 + 0x18);
    out[2] = out[2] + *(s32 *) ((u8 *) arg0 + 0x1C);
}
