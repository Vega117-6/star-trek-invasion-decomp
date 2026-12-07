/** Tim_LoadToRect @ 0x80029F74 (SLUS_009.24) [confirmed]
 * GsGetTimInfo reads the TIM header (param_1); LoadImage copies pixels into RECT (param_2..param_5);
 * DrawSync(0). Called from Frontend_Main and Gfx_ClearAllVram.
 */
#include "common.h"

extern void GsGetTimInfo(void *tim, void *info);
extern void LoadImage(void *rect, s32 addr);
extern void DrawSync(s32 mode);
void Tim_LoadToRect(void *tim, s32 x, s32 y, s32 w, s32 h) {
    s16 rect[4];
    s32 info[8];
    GsGetTimInfo(tim, info);
    rect[0] = x; rect[1] = y; rect[2] = w; rect[3] = h;
    LoadImage(rect, info[3]);
    DrawSync(0);
}
