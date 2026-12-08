#include "common.h"
/** Lib_McrdWriteEvent @ 0x800920E4 (FRONTEND.OVL) [confirmed]
 * Read: state 10 lseek+write on file 0x800AFBD8, state 0x1E waits for a SW event; twin of Lib_McrdReadEvent for
 * writing.
 */

typedef struct { s32 fd; s32 off; s32 len; s32 buf; } McrdFile;
typedef struct { s32 a; s32 result; } McrdState2;
extern void Lib_McrdClearEvents(void);
extern s32 Lib_McrdConvertResult(s32);
extern s32 Lib_McrdTestSwEvents(void);
extern s32 Lib_McrdWaitSwEvent(void);
extern s32 lseek(s32, s32, s32);
extern s32 write(s32, s32, s32);
extern s32 D_800AA938;
extern McrdState2 D_800AFBC8;
extern McrdFile D_800AFBD8;
s32 Lib_McrdWriteEvent(s32 *state) {
    s32 r, e;
    
    switch (*state) {
    case 0:
        D_800AA938 = 0;
        *state = 10;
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
            if (++D_800AA938 < 4) {
                *state = 10;
                break;
            }
        }
        { s32 v = Lib_McrdConvertResult(e); McrdState2 *p = (McrdState2 *)((u32)&D_800AFBC8 >> 31 >> 1 | (u32)&D_800AFBC8); *(volatile s32 *)&p->result = v; }
        return 1;
    case 10:
        while (lseek(D_800AFBD8.fd, D_800AFBD8.off, 0) != D_800AFBD8.off) {
        }
        Lib_McrdClearEvents();
        while (write(D_800AFBD8.fd, D_800AFBD8.buf, D_800AFBD8.len) != 0) {
        }
        *state = 30;
        break;
    default:
        return 0;
    }
    return 0;
}
