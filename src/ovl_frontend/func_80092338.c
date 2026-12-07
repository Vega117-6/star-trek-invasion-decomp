/** Lib_McrdReadFileEvent @ 0x80092338 (FRONTEND.OVL) [confirmed]
 * Read: state 0 queues Lib_McrdExistEvent, state 10 open(path,0x8001) and Lib_McrdReadEvent, close; callback of
 * MemCardReadFile.
 */
#include "common.h"

extern s32 D_800AA93C;
extern s32 D_800AFBCC;
extern s32 D_800AFBD8;
s32 Lib_McrdExistEvent();
s32 Lib_McrdReadEvent();
void Lib_McrdPushEvent(void *);
s32 open(char *, s32);
s32 close(s32);
#define ADDR(T, G) ((T *)((u32)&G >> 31 >> 1 | (u32)&G))
s32 Lib_McrdReadFileEvent(s32 *state) {
    s32 *p;
    s32 fd;
    s32 *q;

    switch (*state) {
    case 0:
        D_800AA93C = 0;
        Lib_McrdPushEvent(Lib_McrdExistEvent);
        *state = 10;
        break;
    case 10:
        p = ADDR(s32, D_800AFBCC);
        if (p[0] != 0) {
            return 1;
        }
        if ((p[3] = open((char *)(p + 7), 0x8001)) < 0) {
            fd = (s32)(p - 1); q = (s32 *)((u32)fd >> 31 >> 1 | (u32)fd);
            *(volatile s32 *)&q[1] = 5;
            return 1;
        }
    case 11:
        *state = 20;
        Lib_McrdPushEvent(Lib_McrdReadEvent);
        break;
    case 20:
        p = ADDR(s32, D_800AFBD8);
        close(*p);
        *p = -1;
        return 1;
    }
    return 0;
}
