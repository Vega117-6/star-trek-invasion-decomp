#include "common.h"
/** ScreenAdjust_Restore @ 0x8007DE8C (FRONTEND.OVL) [confirmed]
 * Read: copies the saved values (+0xA/+0xE) into the current offsets (+4/+6) of the context; restores the screen
 * position that was cancelled.
 */

typedef struct { s16 pad[2]; s16 x; s16 y; s16 pad2; s16 x0; s16 pad3; s16 y0; } RectW;
void ScreenAdjust_Restore(void *screen, void **item) {
    RectW *w;
    s32 x, y;
    w = item[1];
    x = w->x0;
    y = w->y0;
    w->x = x;
    w->y = y;
}
