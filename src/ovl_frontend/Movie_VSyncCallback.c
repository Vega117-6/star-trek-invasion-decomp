#include "common.h"
/** Movie_VSyncCallback @ 0x80090638 (FRONTEND.OVL) [confirmed]
 * Read: at each VSync decrements 0x800AFB70 and, if Movie_Play signaled a ready frame (0x800AFB78==1),
 * PutDispEnv + SetDispMask(1); with -1 SetDispMask(0).
 */

typedef struct {
    s32 count;
    s32 reload;
    volatile s32 state;
    u8 env[0x14];
} MovieVSync;

void PutDispEnv(void *env);
void SetDispMask(s32 mask);
extern MovieVSync D_800AFB70;
extern s32 D_800AFB74;

void Movie_VSyncCallback(void) {
    MovieVSync *p = (MovieVSync *)((u32)&D_800AFB70 >> 31 >> 1 | (u32)&D_800AFB70);
    s32 n; s32 count; s32 state;

    count = p->count - 1;
    p->count = count; if (count <= 0) {
        n = p->state; if (n != 0) {
            state = p->state; if (state == -1) {
                SetDispMask(0);
                p->count = 0;
                p->state = 0;
                return;
            }
            PutDispEnv(p->env);
            SetDispMask(1);
            n = D_800AFB74;
            p->state = 0;
        } else n = 1;
        *(volatile s32 *)&p->count = n;
    }
}
