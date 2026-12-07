/** Gfx_CheckPrimBufferOverflow @ 0x80029A2C (SLUS_009.24) [confirmed]
 * if the sentinel 0x06031769 at the end of either primitive buffer has been overwritten, paints all visible VRAM
 * green (ClearImage 0,0xFF,0) and deliberately causes a division by zero (trap 0x1C00).
 */
#include "common.h"

typedef struct {
    s16 x, y, w, h;
} RECT;

extern s32 D_8005C47C;
extern s32 *D_8005C3EC;
extern s32 *D_8005C464;
extern s32 g_FrameCounter;

int DrawSync(int mode);
int ClearImage(RECT *rect, u8 r, u8 g, u8 b);

void Gfx_CheckPrimBufferOverflow(void)
{
    RECT rect;
    s32 i;
    s32 bad;
    s32 n;
    s32 *p;
    s32 *q;

    n = D_8005C47C;
    p = D_8005C3EC;
    bad = 0;
    q = p + n / 4;
    if (q[-1] != 0x6031769) {
        bad = 1;
    }
    p = D_8005C464;
    q = p + n / 4;
    if (q[-1] != 0x6031769) {
        bad = 1;
    }

    if (bad) {
        DrawSync(0);
        for (i = 0; i < 2; i++) {
            rect.x = 0;
            if (i == 0) {
                rect.y = 0;
            } else {
                rect.y = 256;
            }
            rect.w = 512;
            rect.h = 256;
            ClearImage(&rect, 0, 0xFF, 0);
            DrawSync(0);
        }
        g_FrameCounter = g_FrameCounter / 0;
    }
}
