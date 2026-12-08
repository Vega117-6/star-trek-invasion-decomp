#include "common.h"
/** Model_SelectLod @ 0x8001BF18 (SLUS_009.24) [confirmed]
 * distance Math_ApproxDistance3 from the camera (saved at 0x80056AD0), int thresholds at model+0xC with short
 * count +0x44, shifted by the scale; returns the first index with distance<=threshold, otherwise count-1.
 */

int abs(int);
s32 Math_ApproxDistance3(s32, s32, s32);
s32 D_80056AD0;
extern s32 *g_CurrentCamera;

typedef struct {
    u8 pad0[0xC];
    s32 *levels;
    u8 pad10[0x34];
    s16 lodCount;
} Model;

s32 Model_SelectLod(Model *model, s32 *pos, s32 shift, s32 distance) {
    s32 i;
    s32 count;
    s32 *levels;
    s32 value;
    s32 *camera;

    if (distance == 0) {
        camera = g_CurrentCamera;
        distance = Math_ApproxDistance3(pos[0] - camera[2], pos[1] - camera[3], pos[2] - camera[4]);
    }
    count = model->lodCount;
    D_80056AD0 = distance;
    if (count >= 2) {
        levels = model->levels;
        for (i = 0; i < count; i++) {
            value = *levels++;
            if (shift >= 0) {
                value <<= shift;
            } else {
                value >>= abs(shift);
            }
            if (value >= distance) {
                return i;
            }
        }
        return model->lodCount - 1;
    }
    return 0;
}
