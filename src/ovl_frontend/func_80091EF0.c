#include "common.h"
/** Lib_McrdReadEvent @ 0x80091EF0 (FRONTEND.OVL) [confirmed]
 * Read: state 10 lseek+read, state 0x1E waits for a SW event with counter 0x800AA934, up to 4 attempts; queued
 * by MemCardReadData/ReadFile.
 */

typedef struct { s32 fd; s32 off; s32 len; s32 buf; } McrdFile;
typedef struct { s32 a; s32 result; } McrdState2;
extern void Lib_McrdClearEvents(void);
extern s32 Lib_McrdConvertResult(s32);
extern s32 Lib_McrdTestSwEvents(void);
extern s32 Lib_McrdWaitSwEvent(void);
extern s32 lseek(s32, s32, s32);
extern s32 read(s32, s32, s32);
extern s32 D_800AA934;
extern McrdState2 D_800AFBC8;
extern McrdFile D_800AFBD8;

s32 Lib_McrdReadEvent(s32 *state) {
    s32 r, e;

    switch (*state) {
    case 0:
        D_800AA934 = 0;
        *state = 10;
    case 10:
        while (lseek(D_800AFBD8.fd, D_800AFBD8.off, 0) != D_800AFBD8.off) {
        }
        Lib_McrdClearEvents();
        while (read(D_800AFBD8.fd, D_800AFBD8.buf, D_800AFBD8.len) != 0) {
        }
        *state = 30;
        break;
    case 30:
        if (Lib_McrdTestSwEvents() == 0) {
            return 0;
        }
        r = Lib_McrdWaitSwEvent();
        if (r == 0) {
            e = 0;
        } else {
            e = r;
            if (++D_800AA934 < 4) {
                *state = 10;
                break;
            }
        }
        { s32 v = Lib_McrdConvertResult(e); McrdState2 *p = (McrdState2 *)((u32)&D_800AFBC8 >> 31 >> 1 | (u32)&D_800AFBC8); *(volatile s32 *)&p->result = v; }
        return 1;
    default:
        return 0;
    }
    return 0;
}
